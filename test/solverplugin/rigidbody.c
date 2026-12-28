/* Test of the coordinates and the equation numbers which CalculiX gives to
   a solver plugin (interface: src/solverplugin.h). This is no solver.

   A body without supports can move without any force. So for each of the six
   rigid body modes m, built from the coordinates, A*m must be zero apart
   from rounding. If a coordinate, a direction or an equation number were
   wrong, this would not be the case. For the thermal equations the same is
   true for a constant temperature.

   setup prints for each mode the largest value over all rows i of |A*m|(i),
   divided by the sum of the absolute values of row i and by the largest
   value of m: about 1.e-16 for a body without supports, much more if there
   are supports. Then it declines, so that the solver of the input
   deck solves the system.                                               */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "solverplugin.h"

#define NMODE 7   /* six rigid body modes and a constant temperature */

/* mode[NMODE*k+j] is the value of mode j in equation k; zero on entry */

static void createmodes(const ccx_matrix *a,double *mode){
  int64_t i;
  double *m;
  const double *x;
  const int64_t *e;

  for(i=0;i<a->nnode;i++){
    x=&a->coordinate[3*i];
    e=&a->equation[4*i];
    if(e[0]>=0){m=&mode[NMODE*e[0]]; m[0]=1.; m[4]= x[2]; m[5]=-x[1];}
    if(e[1]>=0){m=&mode[NMODE*e[1]]; m[1]=1.; m[3]=-x[2]; m[5]= x[0];}
    if(e[2]>=0){m=&mode[NMODE*e[2]]; m[2]=1.; m[3]= x[1]; m[4]=-x[0];}
    if(e[3]>=0) mode[NMODE*e[3]+6]=1.;
  }
  return;
}

/* the value described above for mode j */

static double measure(const ccx_matrix *a,const double *mode,int j){
  int64_t i,k;
  double value,sum,rowsum,largest=0.,mmax=0.;

  for(i=0;i<a->n;i++){mmax=fmax(mmax,fabs(mode[NMODE*i+j]));}
  for(i=0;i<a->n;i++){
    sum=0.;
    rowsum=0.;
    for(k=a->rowstart[i];k<a->rowstart[i+1];k++){
      value=a->value[k];
      sum+=value*mode[NMODE*a->column[k]+j];
      rowsum+=fabs(value);
    }
    if(fabs(sum)>largest*rowsum*mmax) largest=fabs(sum)/(rowsum*mmax);
  }
  return largest;
}

static int setup(const ccx_matrix *a){
  static const char *name[NMODE]={"translation x","translation y",
				  "translation z","rotation x","rotation y",
				  "rotation z","temperature"};
  double *mode;
  int j;

  printf(" nodes %lld equations %lld mechanical %lld\n",(long long)a->nnode,
	 (long long)a->n,(long long)a->nmechanical);
  if(a->nnode==0) return CCX_DECLINED;

  mode=calloc((size_t)(NMODE*a->n),sizeof(double));
  if(mode==NULL) return CCX_FAILED;
  createmodes(a,mode);
  for(j=0;j<NMODE;j++){
    if((j<6)&&(a->nmechanical==0)) continue;
    if((j==6)&&(a->nmechanical==a->n)) continue;
    printf(" %s: %.1e\n",name[j],measure(a,mode,j));
  }
  free(mode);
  return CCX_DECLINED;
}

static int solve(const ccx_matrix *a,const double *b,double *x){
  return CCX_FAILED;
}

static void release(void){
  return;
}

static const ccx_solver solver={CCX_SOLVER_VERSION,CCX_DIRECT,"RIGIDBODY",
				setup,solve,release};

const ccx_solver *ccx_get_solver(void){
  return &solver;
}
