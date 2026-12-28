# How to connect an equation solver to CalculiX

> **Early draft, 28 December 2026.** This is a proposal, not a part of the official
> CalculiX, and it has not been reviewed by its authors. The interface can still
> change. Three points are open for a vote in the
> [forum](https://calculix.discourse.group/t/4416/14) until 31 January 2027. The
> code, the examples and this guide were written with the help of AI (Claude).

This guide explains how to connect an external solver for A\*x=b to CalculiX
without changing CalculiX. The solver is put in a shared library, called a
plugin here. There are two kinds of solvers, direct and iterative. They need
different things from CalculiX and promise different things to it. Sections 3
to 5 are about this difference. Section 7 explains the coordinates of the nodes:
a direct solver ignores them, an iterative solver can use them.

| file | contents |
|---|---|
| `src/solverplugin.h` | the interface: two structures, one exported function |
| `src/solverplugin.c` | the part of CalculiX which calls the plugin |
| `test/solverplugin/direct.c` | example of a direct plugin |
| `test/solverplugin/iterative.c` | example of an iterative plugin |
| `test/solverplugin/rigidbody.c` | test of the coordinates and equation numbers |
| `test/solverplugin/run` | small tests for a plugin |

The examples are complete and need no library. They are written to be read,
not for speed. The plugin interface comes without any warranty.

## 1. Quick start

Build CalculiX and the examples (or type `make` in `test/solverplugin`):

```
cmake --preset gnu-lp64 -DPLUGIN_EXAMPLES=ON
cmake --build --preset gnu-lp64 -j
```

CMake puts CalculiX and the examples into `build/gnu-lp64`, `make` puts the
examples into `test/solverplugin`. The input decks are in `test/solverplugin`.

Choose a plugin with an environment variable and run any input deck:

```
export CCX_SOLVER_PLUGIN=/full/path/to/libccx_direct.so
CalculiX -i block
```

The output contains the name of the plugin, and one line for each system which
it solved:

```
 Solver plugin EXAMPLE-BAND-LU (direct): /full/path/to/libccx_direct.so
 Solving the system of equations using the plugin EXAMPLE-BAND-LU (error measure 1.8e-16)
```

Without the variable CalculiX works as before.

> **Open point 1.** How the user chooses the plugin is not decided: with this
> environment variable, with a parameter in the input deck, or with both. This
> version uses the variable. The plugin itself does not depend on the choice.

The parameter SOLVER in the input deck (or the default solver) is still
needed. It names the solver which takes over if the plugin does not solve a
system. The plugin is asked if this solver is SPOOLES, PARDISO or PaStiX. It is
not asked with SOLVER=ITERATIVE SCALING or ITERATIVE CHOLESKY, for the
radiation equations of cavity radiation, for massless contact, and for systems
with fewer than two equations.

A plugin is a program which runs with your rights. Load only libraries you
trust.

## 2. What happens in one solution

CalculiX has one matrix and one right hand side, e.g. in one iteration of a
\*STATIC step:

1. CalculiX writes the matrix in the form of section 6 and adds where the
   equations are in the model (section 7).
2. `setup(a)`: the plugin prepares the solution. It can say no
   (`CCX_DECLINED`).
3. `solve(a,b,x)`: the plugin calculates x.
4. CalculiX checks x with the matrix (section 8).
5. If x is not good enough, CalculiX calculates r=b-A\*x and calls
   `solve(a,r,d)` with the same matrix. Then x=x+d is checked. This is done at
   most three times. Rows of r which cannot be improved any more are set to
   zero, so that the correction works on the others.
6. `release()`: the matrix is not valid any more.
7. If one of the steps 2 to 5 did not work, the solver of the input deck solves
   the system. It gets the original right hand side.

Some procedures need many solutions with one matrix. The example `beamf.inp` of
the directory `test`, with 10 frequencies, needs about 50. Then the order is:

    setup   solve solve solve ... solve   release

The first `solve` is a trial by CalculiX with a known solution. If the trial
fails, the solver of the input deck does the complete work. After the trial
there is no way back: the matrix of CalculiX may be gone, and two different
solvers in one eigenvalue iteration would be two different operators. In this
version a failure then stops the calculation with an error message. A plugin
which is only just accurate enough can pass the trial and fail later.

> **Open point 2.** What CalculiX does after such a late failure is not decided:
> stop with a message, as in this version, or start the eigenvalue calculation
> again with the solver of the input deck.

## 3. Direct and iterative solvers

Both kinds have the same three functions. The work is done in different places:

| | direct | iterative |
|---|---|---|
| idea | A=L\*U, then two triangular systems | improve x step by step until b-A\*x is small |
| `setup` | ordering and factorization: nearly all of the work | preconditioner only |
| `solve` | cheap, always the same work | the complete iteration, every time |
| `release` | frees the factors | may keep the preconditioner |
| memory | the factors: much more than the matrix | about the size of the matrix |
| needs from the model | the matrix, nothing else | the matrix; coordinates of the nodes for a good preconditioner |

This leads to different rules:

| | direct | iterative |
|---|---|---|
| many solutions with one matrix (`reused=1`) | yes, this is its strength | never asked |
| may be kept if `samepattern=1` | the ordering | the preconditioner |
| must always be new | the factors and the test of the pivots | the matrix in the product A\*x |
| the price of keeping too much | a wrong result | more iterations |
| start value in x | not used | used (zero in this version) |
| when is it finished? | after the last equation | when the true residual b-A\*x is small enough |
| a correction by CalculiX costs | little | one more complete iteration |
| symmetric, not positive definite | needs pivoting; Cholesky is not enough | conjugate gradients are not allowed |
| singular matrix | visible in the pivots: must be reported | usually not visible |
| usual reason to give up | not enough memory | too many iterations |

How to choose: if your library calculates factors of the matrix and solves with
them, it is direct. If it needs a tolerance, it is iterative. If it factorizes
in single precision and then iterates to double precision, it may be direct, as
long as each solution takes only a few steps and singular matrices are
reported.

### 3.1 Why an iterative solver gets no eigenvalue problem

\*FREQUENCY and \*BUCKLE use ARPACK. ARPACK asks for y=(K-sigma\*M)^(-1)\*z
again and again, and expects exactly the same operator each time.

- A direct solver delivers this: same factors, same operator.
- An iterative solver stops at a tolerance. The part which is missing is
  different for each z, so the operator is a little different each time.
- The missing part is mostly in the soft modes. These are the modes one looks
  for, and the residual hardly shows them.
- Each solution would be a complete iteration.

CalculiX does not allow its own iterative solvers there either.
\*GREEN and \*SUBSTRUCTURE GENERATE have independent right hand sides and
would be possible. But at the place where the plugin is called they look like an
eigenvalue problem. In this version they are left out too.

### 3.2 Why an iterative solver also wants the geometry

Take a long bar, clamped at the left end, with a force at the right end.

A **direct** solver eliminates one equation after the other. When it has
finished, every equation has been taken into account exactly. Where the nodes
are in space makes no difference for it. It needs only the matrix.

An **iterative** solver starts with x=0 and corrects x again and again. In the
matrix each node is connected only with its neighbours. So in one correction the
news "there is a force at the right end" moves only a small distance along the
bar. Errors which change from node to node disappear quickly. But an error in
which a large part of the bar is moved or turned as a whole disappears very
slowly: seen from inside this part nothing is wrong. The part moves like a
rigid body, this gives no strain, and nearly no residual.

The remedy is a second, very small system of equations. Cut the bar into a few
pieces and ask only: how must each piece move and turn as a whole? A piece can
move in three directions and turn about three axes. This makes six unknowns for
each piece, e.g. 60 for ten pieces. Such a small system is solved directly, in
each step of the iteration. Multigrid methods use the same idea on several
levels.

To write down "this piece turns about the z-axis" one must know where its nodes
are, and which row of the matrix belongs to which node and direction. The matrix
does not contain this. Therefore CalculiX gives it to the plugin.

The example `iterative.c` does this with ten slices (`NPART`). Number of
iterations of the first solution, measured with models of C3D8 elements which
are clamped at one end and loaded by a transverse force at the other:

| model | elements | no slices | translations only | translations and rotations |
|---|---|---|---|---|
| bar 1200 x 40 x 40 | 120 x 4 x 4 | 577 | 350 | 96 |
| bar 600 x 40 x 40 | 60 x 4 x 4 | 201 | 147 | 61 |
| plate 400 x 400 x 20 | 40 x 40 x 2 | 299 | 312 | 260 |
| cube 100 x 100 x 100 | 12 x 12 x 12 | 45 | 50 | 43 |

The table compares the example with itself. It is about iterations, not about
computing time, and says nothing about other solvers.

The rotations are important: bending is mostly a rotation of the pieces. The
cube shows that there is nothing to win if the model is not slender. For the
plate slices in one direction are the wrong pieces; a real multigrid method
makes the pieces from the connections in the matrix. The displacements
agree in all columns: a preconditioner changes the number of iterations, not the
solution. For the column without slices compile with `-DNPART=0`.

It does not always help. In 290 examples of the directory `test` the slices
reduced the sum of all iterations from 218357 to 135736. The number was smaller
in 193 examples and larger in 63. Where it was larger, the incomplete Cholesky
factorization alone often needed only a few iterations.

### 3.3 Why "converged" is not enough

1. Many methods update the residual with a short formula. After many iterations
   this is not b-A\*x any more. Calculate it again before you stop.
2. Many libraries test the preconditioned residual. This belongs to another
   system.
3. One norm for all equations is ruled by the stiff part of the model. The soft
   part can be wrong and nobody sees it.
4. A small residual does not mean a small error in x. Roughly:
   error <= condition number \* residual.

The check of CalculiX helps with 1 to 3. It does not help with 4, for neither
kind.

## 4. Rules for a direct plugin

1. Do everything expensive in `setup`. One `solve` can follow, or a thousand.
2. If `samepattern=1` you may keep the ordering and the symbolic factorization.
   Never keep numbers. With contact the values can change by orders of
   magnitude while the pattern stays the same.
3. A symmetric matrix can be indefinite: K-sigma\*M in a buckling analysis, for
   instance. Use L\*D\*L^T with pivoting, or L\*U.
4. A pivot which is zero or only rounding error means that the matrix is
   singular, e.g. because a part has no supports. Return `CCX_SINGULAR`. Many
   libraries replace such a pivot by a small number and go on. Ask the library
   how many were replaced. **CalculiX cannot find this out:** if x is a
   solution, then x plus a free motion of the part has the same residual.

   What is "rounding error"? There is no exact limit. The example scales the
   rows (rule 6) and calls a pivot singular if it is not larger than
   100\*DBL_EPSILON (2.2e-14) times the largest entry of its column in the
   scaled matrix. This is a choice: for `free.inp` the pivot is about 1.e-16.
   A model which is only nearly singular, e.g. `truss2.inp` of the directory
   `test`, is on one side of the limit or on the other, depending on the
   ordering and the scaling. A wrong "singular" costs only time: the solver of
   the input deck takes over. A singular matrix which is not reported can give
   a wrong result. If in doubt, report it.
5. A factorization in single precision is allowed. The corrections bring the
   accuracy back, or x is rejected.
6. The matrix contains stiff and soft parts side by side, and it is not scaled.
   If your library does not scale it, do it yourself. The example makes the
   largest entry of each row equal to 1; without this some contact models of the
   test directory did not pass the check.
7. If the system is too large, return `CCX_DECLINED`, before the work if
   possible. Never call `exit`.
8. Ignore `nnode`, `coordinate`, `equation` and `nmechanical`. You do not have
   to free them or to answer them in any way.

## 5. Rules for an iterative plugin

1. Say no early. A solution which fails after 2000 iterations costs the time of
   these iterations and then the time of the other solver.
2. Keep the preconditioner as long as it works, also if the values have
   changed. The example calculates a new one if the pattern has changed or if
   the number of iterations has grown by one half.
3. The product A\*x always uses the values of the present matrix.
4. Stop on the true residual, relative to the b of this call. In a correction b
   is very small, so an absolute tolerance does not work. The example uses the
   usual norm, the square root of the sum of the squares, for both:
   |b-A\*x|<=1.e-8\*|b|. This is good enough to end the iteration, although one
   norm for all equations can hide an error in a soft part (section 3.3):
   CalculiX checks each equation and asks for the rest with a correction.
   A stricter plugin can calculate the measure of section 8 itself and
   compare it with `limit`.
5. Set a limit for the iterations. If it is reached, return `CCX_FAILED`. Never
   return `CCX_OK` with the best x found so far.
6. Conjugate gradients need a symmetric and positive definite matrix. Decline if
   `symmetric=0`. Return `CCX_FAILED` if p\*A\*p<=0.
   Test it as `!(p*A*p>0)`: each comparison with NaN is false. If b or the
   matrix contains NaN, a loop `while(residual>limit)` around such an iteration
   may never end. Test that |b| and the residual are finite.
7. Use the coordinates only in the preconditioner, never in the product A\*x or
   in the test of convergence. Then data which do not fit (section 7.4) cost
   iterations, but do not give a wrong solution. The plugin must also work if
   they are missing (`nnode=0`).
8. The small matrix of the coarse motions (section 3.2) can be singular, even if
   the model is well supported. See the end of section 7.2.

These cases are difficult for an iterative solver:

| case | why | what the plugin can see |
|---|---|---|
| friction | unsymmetric matrix | `symmetric=0` |
| thin shells, slender beams | CalculiX expands them to solids; bending is much softer than stretching | slow convergence |
| nearly incompressible material | volume change much stiffer than shear | slow convergence |
| large deformations, plasticity | the matrix of a single iteration can be indefinite, although the model is stable | p\*A\*p<=0 |
| contact, stiff springs | a few very large terms, changing in each iteration | `samepattern=0`, slow convergence |
| multiple point constraints, rigid bodies | long rows; not three equations per node any more | long rows, n not a multiple of 3 |
| model without supports | it may converge to one of many solutions | **nothing; write it in your manual** |

## 6. The matrix

`setup` and `solve` get the structure `ccx_matrix`:

- Row by row. Row i has the entries `rowstart[i]<=k<rowstart[i+1]`, with the
  column `column[k]` and the value `value[k]`. Everything is counted from 0.
- The columns of a row are ascending. The diagonal term is always there.
- Both triangles are stored, also for a symmetric matrix. If your library wants
  one triangle, skip the entries with `column[k]<i` (or `>i`).
- If `symmetric=0`, the positions can be unsymmetric too: there can be an entry
  (i,j) but no entry (j,i), e.g. with mortar contact. Some orderings need
  symmetric positions; then add the missing ones with the value zero. If
  `symmetric=1`, positions and values are symmetric.
- The matrix is not scaled. For eigenvalue problems sigma\*M is already
  subtracted.
- The integers have always 64 bits, also if CalculiX uses 32 bits. So one plugin
  works with both. If your library uses 32 bits, copy the indices, and decline
  if `n` or `nnz` is too large.
- The arrays stay unchanged until `release`. You need no copy.
- CalculiX does not look for NaN or infinite values in the matrix or in b before
  it calls the plugin. They come from a calculation which has already failed.
  Return `CCX_FAILED`, or an x with NaN: CalculiX refuses both. What matters is
  that the plugin returns at all.

Example: the symmetric matrix

    4 1 0
    1 5 2      n=3, nnz=7
    0 2 6

    rowstart   0 2 5 7
    column     0 1   0 1 2   1 2
    value      4 1   1 5 2   2 6

Other entries:

| name | meaning |
|---|---|
| `symmetric` | 1: symmetric, maybe not positive definite |
| `samepattern` | 1: `rowstart`, `column` and `equation` (section 7) have the same values as in the last `setup`. Always 0 after a system which the plugin declined or did not solve |
| `reused` | 1: many solutions will follow |
| `nthread` | number of threads to use, from the variables which CalculiX uses for its own solvers. Give it to your library. The examples use one thread and ignore it |
| `limit` | largest accepted error measure, 1.e-12, see section 8. For information: a plugin can check itself before it returns. The examples leave this to CalculiX and ignore it |
| `nnode`, `coordinate`, `equation`, `nmechanical` | where the equations are in the model, see section 7 |

CalculiX keeps this matrix next to its own one. It needs 16 bytes for each
entry: for 1 million equations with 80 entries per row about 1.3 GB.

## 7. Where the equations are in the model

> **Open point 3.** Whether the plugin gets this at all is not decided: only the
> matrix and the right hand side, or also the coordinates and equation numbers,
> as in this version.

Every plugin gets these four entries of `ccx_matrix`. **If you connect a direct
solver, skip this section.**

As in the matrix, everything is counted from 0. Node i is the node with the
number i+1 in the input deck. Example: a bar of two elements and three nodes.
Here only its nodes and equations matter; no node is supported, the bar lies on
the x-axis, the elements are 10 mm long.

    node number in the deck      1        2        3
    i                            0        1        2
                                 o--------o--------o  ---> x
                               x=0      x=10     x=20

### 7.1 The four entries

**`nnode`: the number of nodes.** It is the largest node number of CalculiX, in
the example 3. Numbers which are not used in the deck are counted too. Nodes
which CalculiX creates itself, e.g. if it expands shells and beams to solids,
come after the nodes of the deck; they are included.

- Direct solver: not used.
- Iterative solver: the length of the loop over the nodes, and the question
  whether there are nodes at all.
- If it is 0: this matrix has no nodes (section 7.4). `coordinate` and `equation`
  are then `NULL`: use a preconditioner which needs only the matrix.

**`coordinate`: where the nodes are.** 3 values for each node: `coordinate[3*i]`
is x, `coordinate[3*i+1]` is y, `coordinate[3*i+2]` is z.

- System: always the global system, also if \*TRANSFORM is used.
- Unit: the length unit of the deck. CalculiX has no fixed units.
- State: undeformed, also with NLGEOM. The deformed positions are not given.
- Example: the 9 values are 0,0,0, 10,0,0, 20,0,0. The x of node 2 (i=1) is
  `coordinate[3*1+0]`=10.
- Direct solver: not used. Iterative solver: for the rotations in section 7.2.
- Without it: translations are still possible, rotations are not. In the table of
  section 3.2 this is the column "translations only".

**`equation`: which row belongs to which node and direction.** 4 values for each
node: `equation[4*i+j]` is the row of the matrix, with

| j | unknown | unit of the unknown |
|---|---|---|
| 0, 1, 2 | displacement in global x, y, z | length unit of the deck |
| 3 | temperature | temperature unit of the deck |

The value is -1 if there is no such unknown: the displacement is prescribed, it
is the dependent term of a multiple point constraint, the node is not used, or
the calculation has no temperatures.

In the example there are 9 equations. **Node 2, direction y is the fifth
equation.** So i=1, j=1 and `equation[4*1+1]`=4, because row 4 is the fifth row.
The complete field:

    i   node     x   y   z   T
    0     1      0   1   2  -1
    1     2      3   4   5  -1
    2     3      6   7   8  -1

If node 1 is clamped, its rows disappear and all others move up. Now node 2,
direction y is the second equation:

    0     1     -1  -1  -1  -1
    1     2      0   1   2  -1
    2     3      3   4   5  -1

- Do not calculate a row from the node number. Read it from this field.
- Direct solver: not used. It may number the equations as it likes.
- Iterative solver: to write the motion of a node into the right rows, or to
  treat the rows of one node together (block preconditioner).
- Without it: the coordinates are useless.

**`nmechanical`: which equations are mechanical and which are thermal.** The
rows 0,...,`nmechanical`-1 are mechanical: the unknown is a displacement, the
right hand side a force. The rows from `nmechanical` on are thermal: the unknown
is a temperature, the right hand side a heat flow. In each part the rows are
ascending with the node.

| calculation | rows of the bar without supports | `nmechanical` |
|---|---|---|
| mechanical | 0-8 | 9 |
| heat transfer | 0-2 | 0 |
| coupled temperature-displacement | 0-8 mechanical, 9-11 thermal | 9 |

In the coupled case the temperature of node 2 is `equation[4*1+3]`=10.

- Direct solver: not used.
- Iterative solver: the two parts have different units and need different
  coarse motions. For the mechanical part these are the six modes of section
  7.2, for the thermal part one constant temperature. The example uses slices
  only if there is a mechanical part.
- Without it: look at j in `equation`; the information is the same.

### 7.2 The six rigid body modes

A mode is a vector with one number for each equation. It says how much this
unknown changes if the whole body moves. A node at (x,y,z) moves by

| mode | x | y | z |
|---|---|---|---|
| 0: translation in x | 1 | 0 | 0 |
| 1: translation in y | 0 | 1 | 0 |
| 2: translation in z | 0 | 0 | 1 |
| 3: rotation about x | 0 | -z | y |
| 4: rotation about y | z | 0 | -x |
| 5: rotation about z | -y | x | 0 |

The rotations are small rotations: unit angle times distance from the axis. In C,
with `mode[6*k+j]` the value of mode j in row k, zero at the beginning:

```c
for(i=0;i<a->nnode;i++){
  x=&a->coordinate[3*i]; e=&a->equation[4*i];
  if(e[0]>=0){m=&mode[6*e[0]]; m[0]=1.; m[4]= x[2]; m[5]=-x[1];}
  if(e[1]>=0){m=&mode[6*e[1]]; m[1]=1.; m[3]=-x[2]; m[5]= x[0];}
  if(e[2]>=0){m=&mode[6*e[2]]; m[2]=1.; m[3]= x[1]; m[4]=-x[0];}
}
```

In the example, node 2 is at (10,0,0). If the bar turns about the z-axis, node 2
moves by (-y,x,0)=(0,10,0): the value of mode 5 in row 4 is 10.

Measure x, y and z from the center of the model, or of the piece: far from the
origin the rotations look like translations, and digits are lost.

**Test.** If a body has no supports, a rigid motion needs no force: A\*mode=0,
apart from rounding. "Small" needs a comparison. The plugin `rigidbody.c` prints
for each mode m the largest value over all rows i of

    |A*m|(i) / ( (sum over j of |A(i,j)|) * (largest |m(j)|) )

For `free.inp` this is about 1.e-16. A wrong sign or a wrong row gives a value
like 0.1. If there are supports, A\*mode is not zero near them. This is correct:
the supports are in the matrix, not in the modes.

**The small matrix can be singular.** With the modes of all pieces as columns of
Z, the small matrix is E=Z^T\*A\*Z. Some of its rows are zero or depend on
others if

- all nodes of a piece are on one line: the rotation about this line moves
  nothing. With one node, each rotation is the same as a translation;
- the model is plane or has one direction only: some directions have no
  equations;
- all displacements of a piece are prescribed, or it has no nodes.

This happens already with `rod.inp`. The example leaves out each motion with a
pivot below 1.e-10 of its diagonal term in the Cholesky factorization of E, see
`coarsematrix`. A library which factorizes E without such a test stops or gives
NaN.

Many libraries for multigrid want exactly this field, often under the name "near
null space" or "near kernel". Look up whether the library wants it row by row, as
here, or mode by mode.

### 7.3 When they change, and who owns them

- They are written anew before each `setup`. They always belong to the matrix of
  the same `setup`, also after a new step, new contact, or a change of the
  multiple point constraints.
- If `samepattern=1`, `equation` has not changed. The coordinates belong to the
  undeformed model; if you keep something built from them, this can only cost
  iterations.
- They belong to CalculiX. Do not change or free them. They stay valid until
  `release`, like the matrix. Both are copies made for the plugin; `coordinate`
  is copied once, at the start of the step.
- `coordinate` needs 24 bytes for each node, `equation` 32.

### 7.4 When they are empty, and what is not promised

`nnode=0`, `coordinate=NULL`, `equation=NULL` and `nmechanical=0`:

- frequencies with cyclic symmetry (each node has two sets of equations), and
  modal dynamics or steady state dynamics with cyclic symmetry;
- electromagnetic calculations (the unknowns are potentials);
- the thermal part of \*UNCOUPLED TEMPERATURE-DISPLACEMENT, which is solved as a
  separate matrix;
- matrices which do not belong to nodes and directions: filters and other
  auxiliary matrices of sensitivity analyses, random fields, pressure equations
  of fluid calculations.

Not promised:

- **That each row is in `equation`.** C3D8I elements have extra unknowns for
  bending (incompatible modes). S4 and B31 are expanded to C3D8I and have them
  too. They are no displacements of a node, so they are not in the list. User
  elements can have more than three unknowns per node. Leave the mode zero in
  these rows; for the incompatible modes this is exactly right.
- **That each entry is a displacement.** \*RIGID BODY, \*COUPLING and knots of
  beams and shells use auxiliary nodes whose three unknowns are, for instance,
  rotations. For some of these nodes the coordinates are not a position either.
  They cannot be recognized from this field. The modes are wrong in these rows.
  This costs iterations.
- **That A\*mode is zero**, even far from supports: contact, springs to the
  ground, inertia (dynamics) and large rotations (the coordinates are undeformed,
  the matrix belongs to the deformed body) change it.
- **That a mode belongs to a movable body.** Two bodies which do not touch have
  twelve modes. The connections in the matrix show which rows belong together.
- That n is a multiple of 3, or that a node has all three directions.

## 8. What CalculiX checks

For each solution CalculiX calculates, with its own copy of the matrix,

    largest value over all rows i of   |b-A*x|(i) / (|A|*|x|+|b|)(i)

This is the smallest relative change of the entries of A and b for which x is
the exact solution (Oettli and Prager, 1964). A good direct solver reaches about
1.e-16 to 1.e-14. The solution is accepted up to 1.e-12.

The measure looks at each equation separately. A soft part of the model counts
as much as a stiff part, and a separate part which moves very little as much as
a separate part which moves a lot. The unit of an equation does not matter.

If the parts are connected this is only true within limits. In a test a thin
strip was fixed to a part which moved 1 m. A bending of the strip of about
1.e-6 of this motion was lost, and the check did not see it.

One small addition is needed. If the exact displacements in a row are zero, e.g.
because of symmetry, the calculated ones are only rounding error, and so are
all terms of this row. Then the residual is as large as the terms, although the
solution is good. Therefore something is added to the denominator:

    1.e-3 * sum over j of |A(i,j)|*u(j),   u(j)=(|A|*|x|+|b|)(j)/(largest |A(j,k)|)

u(j) is the size of the displacements which belong to the terms of row j. So a
residual up to 1.e-15 of the terms of the rows j which are connected with row i
is accepted. Rows which are not connected with row i have no influence.

A part of the model without any load is a special case: there the exact x is
zero. If an iterative solver leaves a rounding error in it, no comparison with
the terms of this part helps. If x is not accepted after the corrections,
CalculiX tries x=0 in the equations in which |x| is below the rounding error of
the largest |x|. The same check decides whether this is accepted. If there is a
load in this part, it is not.

What the check says: x solves a system which is very close to yours. What it
does **not** say: that x is accurate if the system is badly conditioned, or that
the model has enough supports.

The error in x can be as large as the measure times the condition number. For
usual parts this is small. For very slender parts it is not. Measured with a
plugin which was made wrong on purpose, on separate steel strips of 1 mm x 1 mm
in bending:

| length of the strip | wrong x given by the plugin | result |
|---|---|---|
| 200 mm | 1 percent too large | accepted, 0.01 percent error left |
| 300 mm | 1 percent too large | accepted, 1 percent error left |
| 1000 mm (20 elements) | wrong sign | accepted |

On the last strip also a correct direct solver has only about four correct
digits. Compare such models with another solver or with a calculation by hand.
A much smaller limit than 1.e-12 is no way out: it could refuse correct
solutions.

Return values:

| value | when | CalculiX |
|---|---|---|
| `CCX_OK` | x is a solution | checks x |
| `CCX_DECLINED` | not a system for this solver; no error | uses the solver of the input deck |
| `CCX_SINGULAR` | zero pivot, or pivot at rounding level | the same, with a warning |
| `CCX_FAILED` | no memory, no convergence, other error | the same, with a warning |

After three failures in a row the plugin is not asked any more. Declining is not
a failure. If a solution fails after the trial with a matrix which is used many
times, the calculation stops.

A wrong path, a missing function or another version of the interface stops the
calculation too: you asked for the plugin and should know that it is not used.

## 9. Write your plugin in ten steps

Copy `direct.c` or `iterative.c` and replace its parts one by one.

1. **Choose the kind.** See section 3.
2. **Start with a plugin which always says no.** Check that CalculiX loads it:

   ```c
   #include "solverplugin.h"

   static int setup(const ccx_matrix *a){return CCX_DECLINED;}
   static int solve(const ccx_matrix *a,const double *b,double *x){
     return CCX_FAILED;
   }
   static void release(void){}

   static const ccx_solver solver={CCX_SOLVER_VERSION,CCX_DIRECT,"MYSOLVER",
                                   setup,solve,release};

   const ccx_solver *ccx_get_solver(void){return &solver;}
   ```

   ```
   gcc -O2 -fPIC -shared -I /path/to/CalculiX/src mysolver.c -o libmysolver.so
   export CCX_SOLVER_PLUGIN=$PWD/libmysolver.so
   ```

   In C++ the function is exported with `extern "C"`; the header does this.
3. **Convert the matrix** if your library needs another form: one triangle,
   counting from 1, 32-bit integers.

   **Does your library use BLAS or LAPACK?** Then look first which BLAS CalculiX
   uses, and with which integers:

   ```
   ldd CalculiX | grep -i -E "blas|lapack|mkl"
   ```

   and look up how CalculiX was built: the preset `gnu-lp64` uses 32-bit
   integers, `gnu-ilp64` and `intel-llvm-ilp64` use 64-bit integers. Often both
   kinds have the same function names, e.g. `dgetrf_`. The loader then connects
   your plugin with the BLAS which CalculiX has already loaded, not with yours.
   If the integers differ, the program crashes, e.g. with "stack smashing
   detected". Three ways out:

   - build the plugin with the same BLAS and the same integers as CalculiX;
   - use a BLAS with other names, e.g. `dgetrf_64_`;
   - link BLAS statically into the plugin and hide its names
     (`-Wl,--exclude-libs,ALL` with GNU ld).
4. **Decline** what your solver cannot do: too large, unsymmetric, and so on.
5. **Write `setup`.** Direct: `createordering` and `factorize` in the example.
   Iterative: `createpattern` and `incompletecholesky`; when this works, add
   `rigidbodymodes` and `coarsematrix`.
6. **Write `solve`.** Do not change b. If your library solves in place, copy b to
   x first. Iterative: test the true residual.
7. **Write `release`.** It is called once after each `setup`, also if `setup`
   returned an error, and always before the next `setup`. Afterwards the arrays
   of the matrix are gone. One exception: if the factors were kept for many
   solutions and no other system follows, the program may end without this call
   (with PaStiX, e.g. after \*FREQUENCY in the last step). So `release` is the
   place to free memory, not to write results or to close files.
8. **Report singular matrices** (direct) or **limit the iterations**
   (iterative).
9. **Keep what is worth keeping** if `samepattern=1`. Do this last: first get
   correct results without it.
10. **Test** (section 11), and write down which systems your plugin declines.

## 10. Typical mistakes

- The factors of the last matrix are used because the pattern is the same.
  `samepattern` says nothing about the values.
- The addresses in `a` are stored in `setup` and used after `release`.
- The row of a node is calculated as 3\*i+j. This is right only if nothing is
  supported and there are no constraints. Use `equation`.
- Memory is lost if `setup` returns an error. `release` is called then too: free
  everything there.
- Only one triangle is read, but the library expects both, or the other way
  round. For a symmetric matrix this gives wrong numbers, not a crash. The check
  finds it.
- Rows and columns are exchanged. This is visible only for unsymmetric matrices:
  test with friction.
- Cholesky is used because the matrix is symmetric. It fails for K-sigma\*M.
- Small pivots are replaced silently (section 4).
- The tolerance is absolute. The corrections then do nothing.
- BLAS with other integers in the plugin than in CalculiX, see step 3 in
  section 9. The examples avoid this: they use no BLAS.
- A loop waits for a comparison which is never true, because b contains NaN.
- After `CCX_DECLINED` something from an earlier matrix is still there, and a
  later `setup` uses it. Free everything when you decline.
- The plugin changes environment variables or the number of threads of the
  whole process. Use `nthread` in your own library only.
- An exception of C++ leaves the plugin. Catch all of them and return
  `CCX_FAILED`.

## 11. How to test

1. The four small examples, with exact results in the comments of the decks:

   ```
   cd test/solverplugin
   make
   ./run /path/to/CalculiX $PWD
   ```

   With your own plugin, give the library and its kind:

   ```
   ./run /path/to/CalculiX /full/path/to/libmysolver.so direct
   ./run /path/to/CalculiX /full/path/to/libmysolver.so iterative
   ```

   | deck | tests | direct | iterative |
   |---|---|---|---|
   | `block.inp` | one solution | solves | solves |
   | `rod.inp` | frequencies, then a static step | solves both, factors kept | static step only |
   | `friction.inp` | unsymmetric matrix | solves | the example declines; another method may solve it |
   | `free.inp` | no supports | reports a singular matrix | not visible |

   With the examples `run` also starts `free.inp` with `rigidbody.c` and checks
   the six modes.

2. All examples of CalculiX: set `CCX_SOLVER_PLUGIN` and start `compare` in the
   directory `test`. Compare the file with the differences with that of a run
   without plugin. Look also at how many systems your plugin solved, declined
   and failed: a run in which it solved nothing proves nothing.
3. A memory checker, e.g. `valgrind`, on a deck with several iterations.
4. Your own large models: first the time and the memory, then the results,
   always against another solver.
5. One plugin which always returns `CCX_FAILED`, and one which returns a wrong
   x. On the small decks in `test/solverplugin` CalculiX gives the correct
   result in both cases. For very slender parts see the limits in section 8.

## 12. Limits of this version

- Tested on Linux only. The code for Mac and Windows is there, but it has not
  been built.
- Tested with CalculiX built with PaStiX 6.5.0 on x86-64, not with 6.4.0. The
  calls in `spooles.c` and `pardiso.c` were tested only with small substitutes
  which have the same function names, not with the real libraries. The change in
  `src/pastix.c`, for the older PaStiX, was not tested.
- With 32-bit integers (preset `gnu-lp64`) only static and contact examples were
  run, and only with the substitutes; frequencies were not. The old Makefiles
  were not used for a complete build, and the LaTeX manual was not compiled.
- One right hand side for each call, one matrix at a time, real numbers. Cyclic
  symmetry leads to a real matrix of double size.
- The plugin does not know the procedure, the contact state, the elements or the
  deformed coordinates.
- If `ccx_matrix` or `ccx_solver` changes, `CCX_SOLVER_VERSION` is raised.
  CalculiX accepts only its own version.
