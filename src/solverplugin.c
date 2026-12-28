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

/* Connection of an external equation solver ("plugin"), a shared library
   named in the environment variable CCX_SOLVER_PLUGIN. The interface is
   described in solverplugin.h and in doc/solverplugin.md.

   plugin_mesh:    where to find the nodes and the equation numbers
   plugin_main:    one matrix, one right hand side
   plugin_factor:  one matrix, which is kept for many right hand sides
   plugin_solve:   one right hand side for the matrix which was kept
   plugin_cleanup: the matrix is no longer needed

   plugin_mesh is called once in each step, before the procedure starts.
   The others are called at the start of the functions of spooles.c,
   pardiso.c and pastix.c with the same task. They return 1 if the plugin
   did the work and 0 if the calling function has to do it.

   Two points are open: how the user chooses the plugin (loadplugin), and
   what happens if it fails after the factorization (plugin_solve).      */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <float.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <dlfcn.h>
#endif
#include "CalculiX.h"
#include "solverplugin.h"

#define LIMIT 1.e-12       /* largest accepted error measure */
#define ROUNDING 1.e-15    /* rounding error of a good solution, see errormeasure */
#define MAXCORRECTION 3    /* corrections of one solution */
#define MAXFAILURE 3       /* failures in a row before the plugin is left */

static const ccx_solver *solver=NULL;
static ccx_matrix a;
static int64_t *rowstart=NULL,*column=NULL,*equation=NULL;
static double *value=NULL;
static ITG kept=0,nfailure=0;

/* fields of the present step, see plugin_mesh. comesh is a copy of the
   coordinates; nactdof and neq are not copied. internal[i]=1: node i+1 has no displacements, its unknowns
   are the incompatible modes of a C3D8I element */

static ITG nkmesh=0,mtmesh=0,*nactdofmesh=NULL,*neqmesh=NULL,*internal=NULL;
static double *comesh=NULL;

/* address of the function ccx_get_solver in the library */

static void *findfunction(const char *library){
  void *function=NULL;
#ifdef _WIN32
  HMODULE handle=LoadLibraryA(library);

  if(handle) function=(void *)GetProcAddress(handle,"ccx_get_solver");
  if(!function) printf(" Windows error %lu\n",GetLastError());
#else
  void *handle=dlopen(library,RTLD_NOW|RTLD_LOCAL);

  if(handle) function=dlsym(handle,"ccx_get_solver");
  if(!function) printf(" %s\n",dlerror());
#endif
  return(function);
}

/* loads the plugin at the first call; returns 1 if there is one to be used */

static ITG loadplugin(){
  static ITG first=1;
  const ccx_solver *(*getsolver)(void);
  const char *library;
  void *function;

  if(!first) return((solver!=NULL)&&(nfailure<MAXFAILURE));
  first=0;

  library=getenv("CCX_SOLVER_PLUGIN");
  if((library==NULL)||(library[0]=='\0')) return(0);

  function=findfunction(library);
  if(function==NULL){
    printf(" *ERROR in solverplugin: %s\n",library);
    printf("        is not a solver plugin which can be loaded\n");
    FORTRAN(stop,());
  }

  /* getsolver=function; C has no conversion from a data pointer to a function
     pointer, so the address is copied */

  memcpy(&getsolver,&function,sizeof(function));
  solver=getsolver();
  if((solver==NULL)||(solver->version!=CCX_SOLVER_VERSION)||
     ((solver->kind!=CCX_DIRECT)&&(solver->kind!=CCX_ITERATIVE))){
    printf(" *ERROR in solverplugin: %s\n",library);
    printf("        does not fit to interface version %d\n",CCX_SOLVER_VERSION);
    FORTRAN(stop,());
  }
  printf(" Solver plugin %s (%s): %s\n\n",solver->name,
	 solver->kind==CCX_DIRECT?"direct":"iterative",library);
  return(1);
}

/* number of threads: same rule as in pardiso.c */

static int numberofthreads(){
  char *env;
  int nthread=1,nlimit;

  env=getenv("MKL_NUM_THREADS");
  if(!env) env=getenv("OMP_NUM_THREADS");
  if(env) nthread=atoi(env);
  env=getenv("CCX_NPROC_EQUATION_SOLVER");
  if(env){
    nlimit=atoi(env);
    if(nlimit<nthread) nthread=nlimit;
  }
  if(nthread<1) nthread=1;
  return(nthread);
}

/* adds one entry at the end of a row; next[row] is the first free place */

static void addentry(int64_t *next,ITG row,ITG col,double val){
  int64_t k=next[row]++;

  column[k]=col;
  value[k]=val;
  return;
}

/* sorts the entries of each row by column; usually they are sorted already */

static void sortrows(){
  int64_t i,j,k,col;
  double val;

  for(i=0;i<a.n;i++){
    for(k=rowstart[i]+1;k<rowstart[i+1];k++){
      col=column[k];
      val=value[k];
      for(j=k;(j>rowstart[i])&&(column[j-1]>col);j--){
	column[j]=column[j-1];
	value[j]=value[j-1];
      }
      column[j]=col;
      value[j]=val;
    }
  }
  return;
}

/* stores the matrix ad,au-sigma*(adb,aub) of CalculiX row by row in "a"

   both triangles are needed. In au:
   symmetric:                    lower triangle, column by column
   unsymmetric, inputformat=1:   lower triangle, column by column, then
                                 (from nzs3 on) upper triangle, row by row
   unsymmetric, inputformat=3:   all terms, column by column             */

static void creatematrix(double *ad,double *au,double *adb,double *aub,
			 double sigma,ITG *icol,ITG *irow,ITG neq,
			 ITG symmetryflag,ITG inputformat,ITG *nzs3){
  int64_t *oldstart=rowstart,*oldcolumn=column,*next=NULL,oldn=a.n,k,shift;
  ITG i,j,row,onetriangle;
  double val;

  onetriangle=((symmetryflag==0)||(inputformat==1));
  shift=0;
  if((symmetryflag!=0)&&(inputformat==1)) shift=*nzs3;

  /* length of the rows */

  NNEW(rowstart,int64_t,neq+1);
  k=0;
  for(i=0;i<neq;i++){
    rowstart[i+1]++;
    if(onetriangle) rowstart[i+1]+=icol[i];
    for(j=0;j<icol[i];j++){rowstart[irow[k++]]++;}
  }
  for(i=0;i<neq;i++){rowstart[i+1]+=rowstart[i];}

  a.n=neq;
  a.nnz=rowstart[neq];
  NNEW(column,int64_t,a.nnz);
  NNEW(value,double,a.nnz);
  NNEW(next,int64_t,neq);
  memcpy(next,rowstart,sizeof(int64_t)*neq);

  /* entries */

  k=0;
  for(i=0;i<neq;i++){
    val=ad[i];
    if(sigma!=0.) val-=sigma*adb[i];
    addentry(next,i,i,val);
    for(j=0;j<icol[i];j++){
      row=irow[k]-1;
      val=au[k];
      if(sigma!=0.) val-=sigma*aub[k];
      addentry(next,row,i,val);
      if(onetriangle){
	val=au[k+shift];
	if(sigma!=0.) val-=sigma*aub[k+shift];
	addentry(next,i,row,val);
      }
      k++;
    }
  }
  SFREE(next);
  sortrows();

  /* same positions as in the matrix before? */

  a.samepattern=((oldstart!=NULL)&&(oldn==neq)&&
		 (memcmp(oldstart,rowstart,sizeof(int64_t)*(neq+1))==0)&&
		 (memcmp(oldcolumn,column,sizeof(int64_t)*a.nnz)==0));
  SFREE(oldstart);
  SFREE(oldcolumn);

  a.rowstart=rowstart;
  a.column=column;
  a.value=value;
  a.symmetric=(symmetryflag==0);
  a.nthread=numberofthreads();
  a.limit=LIMIT;
  return;
}

/* adds the nodes to "a": coordinates and equation numbers. "neq" is the
   argument of the solver function. The matrix belongs to the nodes if this
   is &neq[0] (mechanical equations) or &neq[1] (all equations) of the step.
   Other matrices, e.g. of a filter in a sensitivity analysis, do not */

static void addmesh(ITG *neq){
  int64_t *oldequation=equation,oldnnode=a.nnode;
  ITG i,j,k,nfound=0;

  a.nnode=0;
  a.nmechanical=0;
  equation=NULL;

  if((nkmesh>0)&&((neq==neqmesh)||(neq==neqmesh+1))){
    NNEW(equation,int64_t,4*nkmesh);
    for(i=0;i<4*nkmesh;i++){equation[i]=-1;}

    /* nactdof: 0=temperature, 1..3=displacements, more for user elements;
       positive: equation number (from 1), else no unknown */

    for(i=0;i<nkmesh;i++){
      for(j=0;j<mtmesh;j++){
	k=nactdofmesh[mtmesh*i+j];
	if((k<=0)||(k>*neq)) continue;
	nfound++;
	if(internal[i]) continue;
	if(j==0){
	  equation[4*i+3]=k-1;
	}else if(j<4){
	  equation[4*i+j-1]=k-1;
	}
      }
    }

    /* nactdof must contain each equation of the matrix */

    if(nfound==*neq){
      a.nnode=nkmesh;
      a.nmechanical=neqmesh[0];
    }else{
      SFREE(equation);
      equation=NULL;
    }
  }
  a.coordinate=(a.nnode>0)?comesh:NULL;
  a.equation=equation;

  if((oldnnode!=a.nnode)||
     ((a.nnode>0)&&
      (memcmp(oldequation,equation,sizeof(int64_t)*4*a.nnode)!=0))){
    a.samepattern=0;
  }
  SFREE(oldequation);
  return;
}

/* calculates r=b-A*x and returns the error measure of x, i.e. the largest value
   over all rows i of

      |r(i)|/(own(i)+ROUNDING/LIMIT*near(i))

   So x is accepted if |r(i)|<=LIMIT*own(i)+ROUNDING*near(i) in each row.

   own(i)=(|A|*|x|+|b|)(i): the terms of the row itself (Oettli and Prager,
   1964). This decides in nearly all rows.

   near(i)=sum over j of |A(i,j)|*level(j), where level(j) is own(j) divided
   by the largest |A(j,k)|: the size of x which belongs to the terms of row j.
   This is needed if the exact x is zero in all terms of row i, e.g. because
   of symmetry. Then the calculated x is only rounding error, and r(i) is as
   large as own(i) although the solution is good. This rounding error comes
   from the rows j with which row i is connected. Therefore a few units of the
   last digit of their terms are accepted.

   Rows without a connection to row i have no influence: a wrong solution in
   a separate or in a lightly loaded part of the model is not hidden by large
   displacements somewhere else. The units of the rows do not matter either.

   On exit r is zero in the rows which cannot be improved any more. So a
   correction with r as right hand side works on the other rows, even if an
   iterative solver stops at a tolerance relative to all rows together */

static double errormeasure(const double *b,const double *x,double *r){
  int64_t i,k;
  double res,sum,largest,measure=0.,*own=NULL,*level=NULL;

  for(i=0;i<a.n;i++){
    if(!isfinite(x[i])) return(HUGE_VAL);
  }
  NNEW(own,double,a.n);
  NNEW(level,double,a.n);

#pragma omp parallel for private(k,res,sum,largest) num_threads(a.nthread)
  for(i=0;i<a.n;i++){
    res=b[i];
    sum=fabs(b[i]);
    largest=0.;
    for(k=a.rowstart[i];k<a.rowstart[i+1];k++){
      res-=a.value[k]*x[a.column[k]];
      sum+=fabs(a.value[k]*x[a.column[k]]);
      if(fabs(a.value[k])>largest) largest=fabs(a.value[k]);
    }
    r[i]=res;
    own[i]=sum;
    if(largest>0.) level[i]=sum/largest;
  }

#pragma omp parallel for private(k,sum) reduction(max:measure) \
  num_threads(a.nthread)
  for(i=0;i<a.n;i++){
    sum=own[i];
    for(k=a.rowstart[i];k<a.rowstart[i+1];k++){
      sum+=ROUNDING/LIMIT*fabs(a.value[k])*level[a.column[k]];
    }
    if((!isfinite(r[i]))||(!isfinite(sum))){
      measure=HUGE_VAL;
    }else if(fabs(r[i])>measure*sum){
      measure=fabs(r[i])/sum;
    }
    if(fabs(r[i])<=10.*DBL_EPSILON*sum) r[i]=0.;
  }
  SFREE(own);
  SFREE(level);
  return(measure);
}

/* in a part of the model without any load the exact x is zero. An iterative
   solver can leave a rounding error there, and compared with itself this is
   never small. So x=0 is tried where |x(i)| is below the rounding error of
   the largest x. This is only a proposal: it is used if the same strict
   measure accepts it, and it does not if there is a load. y: work space */

static double tryzero(const double *b,double *x,double *y,double *r,
		      double measure){
  int64_t i;
  double xmax=0.,trial;

  for(i=0;i<a.n;i++){if(fabs(x[i])>xmax) xmax=fabs(x[i]);}
  for(i=0;i<a.n;i++){y[i]=(fabs(x[i])>DBL_EPSILON*xmax)?x[i]:0.;}
  trial=errormeasure(b,y,r);
  if(trial<=LIMIT){
    memcpy(x,y,sizeof(double)*a.n);
    return(trial);
  }
  return(measure);
}

/* solves A*x=b with the plugin, checks x and corrects it if needed:
   A*d=b-A*x, x=x+d. Returns CCX_OK only for an accepted x. A correction which
   does not reduce the measure is no reason to stop: rows with small terms are
   often reached only by the next one */

static int solveandcheck(const double *b,double *x,double *measure){
  int result;
  int64_t i;
  ITG icorrection;
  double *r=NULL,*d=NULL;

  memset(x,0,sizeof(double)*a.n);
  result=solver->solve(&a,b,x);
  if(result!=CCX_OK) return(result);

  NNEW(r,double,a.n);
  *measure=errormeasure(b,x,r);

  for(icorrection=0;icorrection<MAXCORRECTION;icorrection++){
    if((*measure<=LIMIT)||(*measure==HUGE_VAL)) break;
    if(d==NULL) NNEW(d,double,a.n);
    memset(d,0,sizeof(double)*a.n);
    if(solver->solve(&a,r,d)!=CCX_OK) break;
    for(i=0;i<a.n;i++){x[i]+=d[i];}
    *measure=errormeasure(b,x,r);
  }
  if((*measure>LIMIT)&&(d!=NULL)) *measure=tryzero(b,x,d,r,*measure);
  SFREE(r);
  SFREE(d);

  if(*measure<=LIMIT) return(CCX_OK);
  printf(" *WARNING in solverplugin: error measure %e is too large\n",
	 *measure);
  return(CCX_FAILED);
}

/* ends the use of the matrix; the positions of the entries stay for the
   comparison with the next matrix, unless "all" is set */

static void releasematrix(ITG all){
  solver->release();
  kept=0;
  SFREE(value);
  value=NULL;
  if(all){
    SFREE(rowstart);
    SFREE(column);
    SFREE(equation);
    rowstart=NULL;
    column=NULL;
    equation=NULL;
    a.nnode=0;
  }
  return;
}

/* the plugin did not solve the system: message, everything is freed */

static void refused(int result){
  releasematrix(1);
  if(result==CCX_DECLINED){
    printf(" The plugin %s declines this system of equations:",solver->name);
  }else{
    nfailure++;
    printf(" *WARNING in solverplugin: %s %s:",solver->name,
	   result==CCX_SINGULAR?"found a singular matrix":"failed");
  }
  printf("\n          the solver of the input deck is used\n\n");
  if(nfailure==MAXFAILURE){
    printf(" *WARNING in solverplugin: %d failures in a row:\n",MAXFAILURE);
    printf("          the plugin is not used any more\n\n");
  }
  return;
}

/* 1 if the system can be given to the plugin. A matrix which was kept is
   dropped in any case: it belongs to an earlier part of the calculation */

static ITG useplugin(ITG *neq,ITG *symmetryflag,ITG *inputformat){
  if(kept) releasematrix(0);
  if(!loadplugin()) return(0);
  if(*neq<2) return(0);
  return((*symmetryflag==0)||(*inputformat==1)||(*inputformat==3));
}

/* the fields for addmesh. The coordinates are copied: nonlingeo.c moves the
   field co to another address if there is cavity radiation with cyclic
   symmetry (radcyc.c). The procedures change the content of nactdof and neq
   (e.g. if the constraints change), but not their address. This is different
   in modal dynamics with cyclic symmetry. In a frequency analysis
   with cyclic symmetry each node has two sets of equations, and the unknowns
   of electromagnetic calculations are no displacements: no nodes for these */

void plugin_mesh(ITG *nk,double *co,ITG *ne,ITG *kon,ITG *ipkon,char *lakon,
		 ITG *nactdof,ITG *mi,ITG *neq,ITG *nmethod,ITG *iperturb,
		 ITG *mcs,double *cs){
  ITG i,j;

  nkmesh=0;
  if(!loadplugin()) return;
  if((*nmethod>7)&&(*nmethod<11)) return;
  if(*mcs>0){
    if(cs[1]>=0.) return;
    if((*nmethod>3)&&(*nmethod<8)&&(iperturb[0]<=1)) return;
  }
  nkmesh=*nk;
  mtmesh=mi[1]+1;
  nactdofmesh=nactdof;
  neqmesh=neq;

  SFREE(comesh);
  NNEW(comesh,double,3**nk);
  memcpy(comesh,co,sizeof(double)*3**nk);

  /* the incompatible modes are stored as nodes 9 to 11 of the element */

  SFREE(internal);
  NNEW(internal,ITG,*nk);
  for(i=0;i<*ne;i++){
    if((ipkon[i]<0)||(strcmp1(&lakon[8*i],"C3D8I")!=0)) continue;
    for(j=8;j<11;j++){internal[kon[ipkon[i]+j]-1]=1;}
  }
  return;
}

ITG plugin_main(double *ad,double *au,double *adb,double *aub,double *sigma,
		double *b,ITG *icol,ITG *irow,ITG *neq,ITG *symmetryflag,
		ITG *inputformat,ITG *nzs3){
  int result;
  ITG i;
  double *x=NULL,measure;

  if(!useplugin(neq,symmetryflag,inputformat)) return(0);

  /* solution for a zero right hand side */

  for(i=0;i<*neq;i++){if(b[i]!=0.) break;}
  if(i==*neq) return(1);

  creatematrix(ad,au,adb,aub,*sigma,icol,irow,*neq,*symmetryflag,
	       *inputformat,nzs3);
  addmesh(neq);
  a.reused=0;
  NNEW(x,double,*neq);
  result=solver->setup(&a);
  if(result==CCX_OK) result=solveandcheck(b,x,&measure);

  if(result==CCX_OK){
    memcpy(b,x,sizeof(double)**neq);
    printf(" Solving the system of equations using the plugin %s"
	   " (error measure %.1e)\n\n",solver->name,measure);
    nfailure=0;
    releasematrix(0);
  }else{
    refused(result);
  }
  SFREE(x);
  return(result==CCX_OK);
}

ITG plugin_factor(double *ad,double *au,double *adb,double *aub,double *sigma,
		  ITG *icol,ITG *irow,ITG *neq,ITG *symmetryflag,
		  ITG *inputformat,ITG *nzs3){
  int result;
  int64_t i,k;
  double *b=NULL,*x=NULL,measure;

  if(!useplugin(neq,symmetryflag,inputformat)) return(0);
  if(solver->kind==CCX_ITERATIVE){
    printf(" Many solutions with one matrix: not for the iterative plugin %s\n",
	   solver->name);
    return(0);
  }

  creatematrix(ad,au,adb,aub,*sigma,icol,irow,*neq,*symmetryflag,
	       *inputformat,nzs3);
  addmesh(neq);
  a.reused=1;
  result=solver->setup(&a);

  /* trial, as long as the solver of the input deck can still take over:
     load for x(i)=1,2,..,7,1,2,.. (x=constant would be a rigid body
     motion, with a load of zero) */

  if(result==CCX_OK){
    NNEW(b,double,*neq);
    NNEW(x,double,*neq);
    for(i=0;i<a.n;i++){
      for(k=rowstart[i];k<rowstart[i+1];k++){
	b[i]+=value[k]*(1+column[k]%7);
      }
    }
    result=solveandcheck(b,x,&measure);
    SFREE(b);
    SFREE(x);
  }

  if(result!=CCX_OK){
    refused(result);
    return(0);
  }
  printf(" Factoring the system of equations using the plugin %s"
	 " (error measure %.1e)\n\n",solver->name,measure);
  nfailure=0;
  kept=1;
  return(1);
}

ITG plugin_solve(double *b,ITG *neq){
  int result=CCX_FAILED;
  ITG i;
  double *x=NULL,measure;

  if(!kept) return(0);

  for(i=0;i<*neq;i++){if(b[i]!=0.) break;}
  if(i==*neq) return(1);

  NNEW(x,double,*neq);
  if(a.n==*neq) result=solveandcheck(b,x,&measure);
  if(result!=CCX_OK){
    printf(" *ERROR in solverplugin: %s failed after the factorization;\n",
	   solver->name);
    printf("        please run the job without CCX_SOLVER_PLUGIN\n");
    FORTRAN(stop,());
  }
  memcpy(b,x,sizeof(double)**neq);
  SFREE(x);
  return(1);
}

ITG plugin_cleanup(){
  if(!kept) return(0);
  releasematrix(0);
  return(1);
}
