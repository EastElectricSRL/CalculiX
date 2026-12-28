/*     CalculiX - A 3-dimensional finite element program                 */

/*     This program is free software; you can redistribute it and/or     */
/*     modify it under the terms of the GNU General Public License as    */
/*     published by the Free Software Foundation(version 2);             */
/*                                                                       */

/*     This program is distributed in the hope that it will be useful,   */
/*     but WITHOUT ANY WARRANTY; without even the implied warranty of    */
/*     MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the      */
/*     GNU General Public License for more details.                      */

/*     You should have received a copy of the GNU General Public License */
/*     along with this program; if not, write to the Free Software       */
/*     Foundation, Inc., 675 Mass Ave, Cambridge, MA 02139, USA.         */

/* Interface between CalculiX and an external equation solver ("plugin").

   A plugin is a shared library which exports one function,
   ccx_get_solver(). In this version CalculiX loads the library if its full
   path is given in the environment variable CCX_SOLVER_PLUGIN. (Open point:
   a parameter in the input deck instead, or both. This header does not
   depend on it.)

   There are two kinds. They use the same three functions, but the work is
   done in a different place:

              DIRECT                         ITERATIVE
   setup      ordering and factorization     preconditioner
              (expensive)                    (cheap to moderate)
   solve      two triangular solves          the complete iteration
              (cheap, any number of times)   (expensive, every time)
   release    free the factor                free what is not needed again

   CalculiX gives the same data to both kinds: the matrix, and where the
   equations are in the model (coordinates of the nodes, equation numbers).
   A DIRECT plugin needs only the matrix. An ITERATIVE plugin can use the
   rest for a better preconditioner.

   A DIRECT plugin gets every system. An ITERATIVE plugin gets only systems
   which are solved once: no frequencies, no buckling (reused=0).

   CalculiX checks each solution with its own copy of the matrix:

      largest value over all rows i of |b-A*x|(i)/(|A|*|x|+|b|)(i) <= limit

   (with a small addition for rows which are only rounding error, see
   doc/solverplugin.md). If this is not reached, CalculiX calls solve again
   for the correction d, A*d=b-A*x, at most three times. If the plugin
   declines or fails, the solver of the input deck solves the system. If it
   fails after many solutions with the same matrix (reused=1), this version
   stops with a message. (Open point: start the eigenvalue calculation again
   with the solver of the input deck instead.)                           */

#ifndef CCX_SOLVERPLUGIN_H
#define CCX_SOLVERPLUGIN_H

#include <stdint.h>

#define CCX_SOLVER_VERSION 1

/* kind of solver */
#define CCX_DIRECT    1
#define CCX_ITERATIVE 2

/* return values of setup and solve */
#define CCX_OK        0
#define CCX_DECLINED  1   /* not a system for this solver; no error */
#define CCX_SINGULAR  2   /* zero pivot, or pivot at rounding level */
#define CCX_FAILED    3   /* no memory, no convergence, other error */

/* The matrix, row by row. Row i (0<=i<n) has the entries
   rowstart[i]<=k<rowstart[i+1] with the column column[k] (from 0,
   ascending) and the value value[k]. Both triangles are stored, also if
   the matrix is symmetric. If it is not, there can be an entry (i,j)
   without an entry (j,i). The diagonal is always stored. The matrix is not
   scaled. The arrays stay unchanged until release. */
typedef struct {
  int64_t n;                /* number of equations */
  int64_t nnz;              /* number of stored entries */
  const int64_t *rowstart;  /* n+1 values */
  const int64_t *column;    /* nnz values */
  const double *value;      /* nnz values */
  int symmetric;            /* 1: symmetric, but maybe not positive definite */
  int samepattern;          /* 1: rowstart, column and equation as in the
			       last setup; 0 after a system which the plugin
			       declined or did not solve */
  int reused;               /* 1: many solves with this matrix will follow */
  int nthread;              /* number of threads to use */
  double limit;             /* see above; for information */

  /* Where the equations are in the model. A DIRECT solver does not need
     this. An ITERATIVE solver can build the rigid body motions from it, see
     doc/solverplugin.md. Everything is counted from 0: node i is the node
     with the number i+1 in CalculiX. */

  int64_t nnode;            /* number of nodes; 0: the matrix does not belong
			       to the nodes, the next three are empty */

  const double *coordinate; /* 3*nnode values: coordinate[3*i+j] is the
			       global x (j=0), y (j=1) or z (j=2) of node i,
			       undeformed, in the length unit of the deck.
			       A copy made at the start of the step, valid
			       until release like the matrix */

  const int64_t *equation;  /* 4*nnode values: equation[4*i+j] is the row of
			       the matrix for node i and
			       j=0,1,2: displacement in global x, y, z
			       j=3:     temperature
			       -1: not an unknown (support, dependent in a
			       multiple point constraint, not used).
			       Example: three nodes, all displacements free,
			       9 equations. Node 2, direction y is the fifth
			       equation: equation[4*1+1]=4.
			       Unknowns which are no displacement of a node
			       (incompatible modes of C3D8I, S4 and B31, more
			       than 3 unknowns per node in user elements) are
			       not in this list */

  int64_t nmechanical;      /* the rows 0,..,nmechanical-1 are mechanical
			       (force/displacement), the rows from nmechanical
			       on are thermal (heat flow/temperature) */
} ccx_matrix;

typedef struct {
  int version;              /* CCX_SOLVER_VERSION; must stay the first entry */
  int kind;                 /* CCX_DIRECT or CCX_ITERATIVE */
  const char *name;         /* printed by CalculiX */

  /* prepares the solution of A*x=b; replaces everything from before.
     A solver which does not want the system returns CCX_DECLINED here */
  int (*setup)(const ccx_matrix *a);

  /* solves A*x=b for one right hand side; b must not be changed.
     x: on entry the start vector (zero in this version; a DIRECT solver
     ignores it), on exit the solution. x is used only after CCX_OK */
  int (*solve)(const ccx_matrix *a,const double *b,double *x);

  /* the matrix is no longer valid: free the factor. The ordering or the
     preconditioner may be kept for the next setup. Called before the next
     setup at the latest; not always at the end of the program */
  void (*release)(void);
} ccx_solver;

#ifdef _WIN32
#define CCX_EXPORT __declspec(dllexport)
#else
#define CCX_EXPORT
#endif

/* the exported function; the result is static and never freed */
#ifdef __cplusplus
extern "C"
#endif
CCX_EXPORT const ccx_solver *ccx_get_solver(void);

#endif
