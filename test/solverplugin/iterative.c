/* Example of an ITERATIVE solver plugin for CalculiX
   (interface: src/solverplugin.h, guide: doc/solverplugin.md)

   Conjugate gradients with an incomplete Cholesky factorization as
   preconditioner:

   setup:   declines what the method cannot solve; calculates the
            preconditioner, or keeps the one of an earlier matrix
   solve:   the complete iteration, every time
   release: nothing is freed: the preconditioner may be useful again

   No library is needed. This is teaching code for small models.

   The preconditioner has two parts, which are added:
   1. incomplete Cholesky: good for errors which change from node to node
   2. coarse correction: good for errors in which large parts of the model
      move together. The model is cut into NPART slices, and each slice may
      move like a rigid body. This needs the coordinates of the nodes

   Part 1 is M=C*C^T. C is a lower triangular matrix which has
   entries only where the lower triangle of A has entries. C is stored like
   A: row i is cstart[i],...,cstart[i+1]-1, the diagonal is the last entry
   of the row.

   Part 2 is a small matrix E with six rows for each slice: the stiffness of
   the model if the slices can only move like rigid bodies. Equation i
   belongs to the slice part[i]; mode[6*i],...,mode[6*i+5] are the values of
   the six rigid body modes in this equation (0 for thermal equations).  */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "solverplugin.h"

#define TOLERANCE 1.e-8    /* |b-A*x|<=TOLERANCE*|b| ends the iteration */
#define MAXITERATION 2000
#ifndef NPART
#define NPART 10           /* slices; 0: no coarse correction */
#endif

static int64_t n=0;
static int64_t *cstart=NULL,*ccolumn=NULL;
static double *c=NULL;
static double *r=NULL;     /* residual b-A*x */
static double *z=NULL;     /* preconditioned residual: about A^(-1)*r */
static double *p=NULL;     /* search direction: x is changed along p */
static double *q=NULL;     /* A*p */
static int ncoarse=0;       /* number of rows of E; 0: no coordinates */
static int *part=NULL;     /* slice of each equation */
static double *mode=NULL;  /* six values for each equation */
static double *coarse=NULL;/* E, afterwards its Cholesky factor */
static int newiter=0;      /* iterations with the new preconditioner */
static int lastiter=0;     /* iterations of the last solution */

static void freeall(void){
  free(cstart); free(ccolumn); free(c);
  free(r); free(z); free(p); free(q);
  free(part); free(mode); free(coarse);
  cstart=NULL; ccolumn=NULL; c=NULL;
  r=NULL; z=NULL; p=NULL; q=NULL;
  part=NULL; mode=NULL; coarse=NULL;
  ncoarse=0;
  return;
}

/* memory and positions of C: the lower triangle of A */

static int createpattern(const ccx_matrix *a){
  int64_t i,k,m=0;

  freeall();
  n=a->n;
  cstart=malloc((size_t)(n+1)*sizeof(int64_t));
  ccolumn=malloc((size_t)(a->nnz+n)/2*sizeof(int64_t));
  c=malloc((size_t)(a->nnz+n)/2*sizeof(double));
  r=malloc((size_t)n*sizeof(double));
  z=malloc((size_t)n*sizeof(double));
  p=malloc((size_t)n*sizeof(double));
  q=malloc((size_t)n*sizeof(double));
  if((cstart==NULL)||(ccolumn==NULL)||(c==NULL)||(r==NULL)||(z==NULL)||
     (p==NULL)||(q==NULL)){
    freeall();
    return 0;
  }
  for(i=0;i<n;i++){
    cstart[i]=m;
    for(k=a->rowstart[i];a->column[k]<=i;k++){
      ccolumn[m++]=a->column[k];
      if(a->column[k]==i) break;
    }
  }
  cstart[n]=m;
  return 1;
}

/* incomplete Cholesky factorization of A with (1+shift) times its diagonal.
   Returns 0 if a pivot is not positive. This can happen also if A is positive
   definite, because the entries outside the pattern of A are left out. A
   larger diagonal helps, see setup */

static int incompletecholesky(const ccx_matrix *a,double shift){
  int64_t i,j,k,ki,kj,diagonal;
  double sum;

  for(i=0;i<n;i++){
    diagonal=cstart[i+1]-1;
    for(k=cstart[i];k<=diagonal;k++){
      j=ccolumn[k];
      sum=a->value[a->rowstart[i]+k-cstart[i]];
      if(k==diagonal) sum*=1.+shift;

      /* subtract the product of the rows i and j of C (columns < j) */

      ki=cstart[i];
      kj=cstart[j];
      while((ki<k)&&(kj<cstart[j+1]-1)){
	if(ccolumn[ki]==ccolumn[kj]){
	  sum-=c[ki++]*c[kj++];
	}else if(ccolumn[ki]<ccolumn[kj]){
	  ki++;
	}else{
	  kj++;
	}
      }
      if(k<diagonal){
	c[k]=sum/c[cstart[j+1]-1];
      }else{
	if(!(sum>0.)) return 0;
	c[k]=sqrt(sum);
      }
    }
  }
  return 1;
}

/* the slice and the rigid body modes of each equation (see section 7.2 of the
   guide). Returns 0 if there is no memory */

static int rigidbodymodes(const ccx_matrix *a){
  int64_t i;
  int j,k,axis=0;
  double low[3],high[3],x[3],*m;
  const int64_t *e;

  if((a->nnode==0)||(a->nmechanical==0)||(NPART==0)) return 1;
  part=calloc((size_t)n,sizeof(int));
  mode=calloc((size_t)(6*n),sizeof(double));
  if((part==NULL)||(mode==NULL)) return 0;

  /* size of the model (only nodes with unknowns); longest direction */

  for(j=0;j<3;j++){low[j]=HUGE_VAL; high[j]=-HUGE_VAL;}
  for(i=0;i<a->nnode;i++){
    e=&a->equation[4*i];
    if((e[0]<0)&&(e[1]<0)&&(e[2]<0)) continue;
    for(j=0;j<3;j++){
      low[j]=fmin(low[j],a->coordinate[3*i+j]);
      high[j]=fmax(high[j],a->coordinate[3*i+j]);
    }
  }
  for(j=1;j<3;j++){if(high[j]-low[j]>high[axis]-low[axis]) axis=j;}

  for(i=0;i<a->nnode;i++){
    e=&a->equation[4*i];
    if((e[0]<0)&&(e[1]<0)&&(e[2]<0)) continue;

    /* x, y and z are measured from the center of the model */

    for(j=0;j<3;j++){x[j]=a->coordinate[3*i+j]-0.5*(low[j]+high[j]);}
    if(e[0]>=0){m=&mode[6*e[0]]; m[0]=1.; m[4]= x[2]; m[5]=-x[1];}
    if(e[1]>=0){m=&mode[6*e[1]]; m[1]=1.; m[3]=-x[2]; m[5]= x[0];}
    if(e[2]>=0){m=&mode[6*e[2]]; m[2]=1.; m[3]= x[1]; m[4]=-x[0];}

    k=0;
    if(high[axis]>low[axis]){
      k=(int)(NPART*(x[axis]/(high[axis]-low[axis])+0.5));
      if(k==NPART) k=NPART-1;
    }
    for(j=0;j<3;j++){if(e[j]>=0) part[e[j]]=k;}
  }
  ncoarse=6*NPART;
  return 1;
}

/* E=Z^T*A*Z, where Z has the modes of the slices as columns, and its Cholesky
   factorization. A motion which is not possible (e.g. all nodes on a line)
   gives a zero pivot; it is left out */

static int coarsematrix(const ccx_matrix *a){
  int64_t i,k;
  int s,t,u,row,column;
  double sum,diagonal;

  if(ncoarse==0) return 1;
  free(coarse);
  coarse=calloc((size_t)(ncoarse*ncoarse),sizeof(double));
  if(coarse==NULL) return 0;
  for(i=0;i<n;i++){
    for(k=a->rowstart[i];k<a->rowstart[i+1];k++){
      row=6*part[i];
      column=6*part[a->column[k]];
      for(s=0;s<6;s++){
	for(t=0;t<6;t++){
	  coarse[(row+s)*ncoarse+column+t]+=
	    mode[6*i+s]*a->value[k]*mode[6*a->column[k]+t];
	}
      }
    }
  }
  for(s=0;s<ncoarse;s++){
    diagonal=coarse[s*ncoarse+s];
    for(t=0;t<=s;t++){
      sum=coarse[s*ncoarse+t];
      for(u=0;u<t;u++){sum-=coarse[s*ncoarse+u]*coarse[t*ncoarse+u];}
      if(t<s){
	coarse[s*ncoarse+t]=
	  (coarse[t*ncoarse+t]>0.)?sum/coarse[t*ncoarse+t]:0.;
      }else{
	coarse[s*ncoarse+s]=(sum>1.e-10*diagonal)?sqrt(sum):0.;
      }
    }
  }
  return 1;
}

/* z=z+Z*E^(-1)*Z^T*r: the rigid motions of the slices which fit to r */

static void coarsecorrection(void){
  int64_t i;
  int s,t;
  double y[NPART*6+1];

  for(s=0;s<ncoarse;s++){y[s]=0.;}
  for(i=0;i<n;i++){
    for(s=0;s<6;s++){y[6*part[i]+s]+=mode[6*i+s]*r[i];}
  }
  for(s=0;s<ncoarse;s++){
    for(t=0;t<s;t++){y[s]-=coarse[s*ncoarse+t]*y[t];}
    y[s]=(coarse[s*ncoarse+s]>0.)?y[s]/coarse[s*ncoarse+s]:0.;
  }
  for(s=ncoarse-1;s>=0;s--){
    for(t=s+1;t<ncoarse;t++){y[s]-=coarse[t*ncoarse+s]*y[t];}
    y[s]=(coarse[s*ncoarse+s]>0.)?y[s]/coarse[s*ncoarse+s]:0.;
  }
  for(i=0;i<n;i++){
    for(s=0;s<6;s++){z[i]+=mode[6*i+s]*y[6*part[i]+s];}
  }
  return;
}

/* part 1: solves C*y=r, then C^T*z=y; part 2 is added */

static void precondition(void){
  int64_t i,k,diagonal;

  for(i=0;i<n;i++){
    diagonal=cstart[i+1]-1;
    z[i]=r[i];
    for(k=cstart[i];k<diagonal;k++){z[i]-=c[k]*z[ccolumn[k]];}
    z[i]/=c[diagonal];
  }
  for(i=n-1;i>=0;i--){
    diagonal=cstart[i+1]-1;
    z[i]/=c[diagonal];
    for(k=cstart[i];k<diagonal;k++){z[ccolumn[k]]-=c[k]*z[i];}
  }
  if(ncoarse>0) coarsecorrection();
  return;
}

/* y=A*x, always with the values of the present matrix */

static void multiply(const ccx_matrix *a,const double *x,double *y){
  int64_t i,k;

  for(i=0;i<n;i++){
    y[i]=0.;
    for(k=a->rowstart[i];k<a->rowstart[i+1];k++){
      y[i]+=a->value[k]*x[a->column[k]];
    }
  }
  return;
}

static double product(const double *x,const double *y){
  int64_t i;
  double sum=0.;

  for(i=0;i<n;i++){sum+=x[i]*y[i];}
  return sum;
}

/* the iteration did not work: message, new preconditioner the next time */

static int failure(const char *reason){
  printf(" example plugin: %s\n",reason);
  lastiter=2*newiter+1;
  return CCX_FAILED;
}

/* the matrix is not for this solver. Nothing is kept: the pattern of this
   matrix is not the pattern of the old preconditioner */

static int decline(void){
  freeall();
  return CCX_DECLINED;
}

/* setup: decline what the method cannot solve, prepare the preconditioner */

static int setup(const ccx_matrix *a){
  int64_t i,k;
  int same;
  double shift;

  /* conjugate gradients need a symmetric, positive definite matrix. A
     matrix with a negative diagonal term is not positive definite. The
     opposite cannot be seen here: see p*A*p in solve */

  if(!a->symmetric) return decline();
  for(i=0;i<a->n;i++){
    for(k=a->rowstart[i];a->column[k]<i;k++){}
    if(!(a->value[k]>0.)) return decline();
  }

  /* an old preconditioner costs only iterations, not accuracy: keep it as
     long as the number of iterations has not grown by one half */

  same=((a->samepattern)&&(c!=NULL)&&(a->n==n));
  if((same)&&(2*lastiter<=3*newiter)) return CCX_OK;

  if(((!same)&&((!createpattern(a))||(!rigidbodymodes(a))))||
     (!coarsematrix(a))){
    freeall();
    return CCX_FAILED;
  }
  newiter=0;

  /* without shift C*C^T is closest to A. If this factorization does not exist,
     the diagonal is made larger, by as little as possible: 0.1 %, then four
     times more in each trial, up to about 25 %. If this is not enough, A is
     probably not positive definite */

  shift=0.;
  while(!incompletecholesky(a,shift)){
    shift=(shift==0.)?1.e-3:4.*shift;
    if(shift>1.) return decline();
  }
  return CCX_OK;
}

/* solve: conjugate gradients. x is the start vector on entry (zero in this
   version). One step of the inner loop:

   q=A*p                 forces which belong to the direction p
   alpha=r*z/(p*q)       how far to go along p: to the smallest energy
   x=x+alpha*p           new solution
   r=r-alpha*q           new residual, without a second product A*x
   z=preconditioner(r)   direction in which the error is expected
   beta=new r*z/old r*z  how much of the old direction is kept, so that the
                         new p does not spoil what was reached before
   p=z+beta*p            new direction                                    */

static int solve(const ccx_matrix *a,const double *b,double *x){
  int64_t i;
  int iteration=0;
  double limit,norm,rz,rznew,pq,alpha,beta;

  /* a comparison with NaN is always false: the loops below would not end */

  limit=TOLERANCE*sqrt(product(b,b));
  if(!isfinite(limit)) return failure("the load is not a finite number");

  while(1){

    /* the true residual. In the loop below r is only updated; after many
       iterations it is not b-A*x any more. Only the true one counts */

    multiply(a,x,q);
    for(i=0;i<n;i++){r[i]=b[i]-q[i];}
    norm=sqrt(product(r,r));
    if(norm<=limit) break;
    if(!isfinite(norm)) return failure("the residual is not a finite number");

    precondition();
    for(i=0;i<n;i++){p[i]=z[i];}
    rz=product(r,z);

    /* 0.5: the r of this loop and the true residual differ a little. If the
       loop ended exactly at the limit, the true residual would often be just
       above it, and everything would start again with a new p */

    while(sqrt(product(r,r))>0.5*limit){

      /* never return CCX_OK with "the best x so far" */

      if(iteration==MAXITERATION) return failure("no convergence");
      iteration++;

      multiply(a,p,q);
      pq=product(p,q);
      if(!(pq>0.)) return failure("the matrix is not positive definite");
      alpha=rz/pq;
      for(i=0;i<n;i++){x[i]+=alpha*p[i];}
      for(i=0;i<n;i++){r[i]-=alpha*q[i];}
      precondition();
      rznew=product(r,z);
      beta=rznew/rz;
      rz=rznew;
      for(i=0;i<n;i++){p[i]=z[i]+beta*p[i];}
    }
  }

  if(newiter==0) newiter=iteration;
  lastiter=iteration;
  printf(" example plugin: %d iterations\n",iteration);
  return CCX_OK;
}

static void release(void){
  return;
}

static const ccx_solver solver={CCX_SOLVER_VERSION,CCX_ITERATIVE,
				"EXAMPLE-PCG",setup,solve,release};

const ccx_solver *ccx_get_solver(void){
  return &solver;
}
