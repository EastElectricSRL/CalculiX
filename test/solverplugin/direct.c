/* Example of a DIRECT solver plugin for CalculiX
   (interface: src/solverplugin.h, guide: doc/solverplugin.md)

   LU factorization of a band matrix with partial pivoting:

   setup:   1. new numbering of the equations with a small band width
               (reverse Cuthill-McKee): only if the pattern has changed
            2. scaling: the largest entry of each row is 1. Otherwise
               the pivoting compares stiff with soft equations
            3. numerical factorization P*A=L*U: always
   solve:   forward and backward substitution with L and U: cheap
   release: L and U are freed, the numbering is kept

   a->coordinate and a->equation are not used: a factorization needs only
   the matrix.

   No library is needed. This is teaching code for small models: a real
   direct solver uses a better ordering and works on blocks of the matrix.

   Row i of the band is stored in lu[i*width],...,lu[(i+1)*width-1]:
   column j is found at position j-i+lower. The part above upper is
   needed because the pivoting exchanges rows.                           */

#include <stdlib.h>
#include <math.h>
#include <float.h>
#include "solverplugin.h"

#define MAXENTRIES 60000000   /* largest band: 480 MB */
#define MAXWORK 6.e10         /* largest number of multiplications */

static int64_t n=0;           /* number of equations */
static int64_t *newnum=NULL;  /* newnum[i]: new number of equation i */
static int64_t lower,upper;   /* band width of A below and above diagonal */
static int64_t width;         /* length of one row of the band, see bandwidth */
static double *lu=NULL;       /* L and U */
static int64_t *pivotrow=NULL;/* row exchanged with row k in step k */
static double *work=NULL;     /* right hand side in the new numbering */
static double *scale=NULL;    /* factor for each row of A */

/* one search through the graph of the matrix, level by level, starting at
   equation "start"; neighbours with few entries come first. The equations
   are written to list; the function returns their number. visited[i]=mark
   means: equation i was found in this search */

static int64_t search(const ccx_matrix *a,int64_t start,int64_t *list,
		      int64_t *visited,int64_t mark){
  int64_t first=0,number=1,begin,i,j,k,m,length;

  list[0]=start;
  visited[start]=mark;
  while(first<number){
    i=list[first++];
    begin=number;
    for(k=a->rowstart[i];k<a->rowstart[i+1];k++){
      j=a->column[k];
      if((visited[j]==mark)||(visited[j]<0)) continue;
      visited[j]=mark;
      length=a->rowstart[j+1]-a->rowstart[j];

      /* insert j among the neighbours of i, short rows first */

      for(m=number;m>begin;m--){
	if(a->rowstart[list[m-1]+1]-a->rowstart[list[m-1]]<=length) break;
	list[m]=list[m-1];
      }
      list[m]=j;
      number++;
    }
  }
  return number;
}

/* ordering: reverse Cuthill-McKee. Returns 0 if there is no memory.
   A may have an entry (i,j) without an entry (j,i), e.g. with mortar contact.
   Then a search which starts somewhere else may not find equation i again.
   So the search is repeated until equation i has a number */

static int createordering(const ccx_matrix *a){
  int64_t *list=NULL,*visited=NULL,i,k,number,done=0,start,mark=0;

  n=a->n;
  free(newnum);
  newnum=malloc((size_t)n*sizeof(int64_t));
  list=malloc((size_t)n*sizeof(int64_t));
  visited=calloc((size_t)n,sizeof(int64_t));
  if((newnum==NULL)||(list==NULL)||(visited==NULL)){
    free(newnum);
    newnum=NULL;
    free(list);
    free(visited);
    return 0;
  }

  for(i=0;i<n;i++){
    while(visited[i]>=0){

      /* the last equation found is far away from the first one: it is a good
	 start. The search is done twice, then the numbers are given */

      start=i;
      for(k=1;k<=3;k++){
	number=search(a,start,list,visited,++mark);
	if(k<3) start=list[number-1];
      }
      for(k=0;k<number;k++){
	newnum[list[k]]=n-1-done;
	visited[list[k]]=-1;
	done++;
      }
    }
  }
  free(list);
  free(visited);
  return 1;
}

/* band width in the new numbering, and the space for one row:

      lower   entries of L, to the left of the diagonal
      1       the diagonal
      upper   entries of A to the right of the diagonal
      lower   new entries of U: the pivoting can bring a row from up to
              "lower" rows below to this place, and this row reaches
              "lower" columns further to the right

   together 2*lower+upper+1 */

static void bandwidth(const ccx_matrix *a){
  int64_t i,k,distance;

  lower=0;
  upper=0;
  for(i=0;i<n;i++){
    for(k=a->rowstart[i];k<a->rowstart[i+1];k++){
      distance=newnum[a->column[k]]-newnum[i];
      if(distance>upper) upper=distance;
      if(-distance>lower) lower=-distance;
    }
  }
  width=2*lower+upper+1;
  return;
}

/* LU factorization. largest[j] is the largest entry of column j of the scaled
   matrix: a pivot which is much smaller is only rounding error. Then the
   matrix is singular, e.g. because the model can move freely. This has to be
   said here: CalculiX cannot see it in the solution.

   The limit 100*DBL_EPSILON (2.2e-14) is a choice. If a pivot should be zero,
   the subtractions leave some units of the last digit, i.e. a few times
   DBL_EPSILON (2.2e-16) times the largest entry; the factor 100 is the
   distance to be safe. A larger limit also rejects very soft models which can
   still be solved, a smaller one overlooks models without supports */

static int factorize(const double *largest){
  int64_t i,j,k,p,lastrow,lastcol;
  double *rowk,*rowi,factor,help;

  for(k=0;k<n;k++){
    lastrow=(k+lower<n)?k+lower:n-1;
    lastcol=(k+lower+upper<n)?k+lower+upper:n-1;

    /* the largest entry in the column is the pivot; without this step
       the factorization is not safe for K-sigma*M, which is symmetric
       but not positive definite */

    p=k;
    for(i=k+1;i<=lastrow;i++){
      if(fabs(lu[i*width+k-i+lower])>fabs(lu[p*width+k-p+lower])) p=i;
    }
    if(!(fabs(lu[p*width+k-p+lower])>100.*DBL_EPSILON*largest[k])){
      return CCX_SINGULAR;
    }
    pivotrow[k]=p;
    rowk=&lu[k*width-k+lower];   /* now rowk[j] is column j */
    if(p!=k){
      rowi=&lu[p*width-p+lower];
      for(j=k;j<=lastcol;j++){
	help=rowk[j];
	rowk[j]=rowi[j];
	rowi[j]=help;
      }
    }

    for(i=k+1;i<=lastrow;i++){
      rowi=&lu[i*width-i+lower];
      if(rowi[k]==0.) continue;
      factor=rowi[k]/rowk[k];
      rowi[k]=factor;            /* L is stored in place of the zero */
      for(j=k+1;j<=lastcol;j++){rowi[j]-=factor*rowk[j];}
    }
  }
  return CCX_OK;
}

/* setup: everything that is expensive */

static int setup(const ccx_matrix *a){
  int64_t i,j,k;
  double *largest,value;
  int result;

  /* ordering: depends only on the positions of the entries */

  if((!a->samepattern)||(newnum==NULL)||(a->n!=n)){
    if(!createordering(a)) return CCX_FAILED;
  }
  bandwidth(a);

  /* a system which is too large is declined before the work starts */

  if((n<1)||(n>MAXENTRIES/width)||
     ((double)n*lower*(lower+upper)>MAXWORK)) return CCX_DECLINED;

  lu=calloc((size_t)(n*width),sizeof(double));
  pivotrow=malloc((size_t)n*sizeof(int64_t));
  work=malloc((size_t)n*sizeof(double));
  scale=calloc((size_t)n,sizeof(double));
  largest=calloc((size_t)n,sizeof(double));
  if((lu==NULL)||(pivotrow==NULL)||(work==NULL)||
     (scale==NULL)||(largest==NULL)){
    free(largest);
    return CCX_FAILED;
  }

  /* numerical values: never keep these from an earlier matrix */

  for(i=0;i<n;i++){
    for(k=a->rowstart[i];k<a->rowstart[i+1];k++){
      if(fabs(a->value[k])>scale[i]) scale[i]=fabs(a->value[k]);
    }
    scale[i]=(scale[i]>0.)?1./scale[i]:1.;
    for(k=a->rowstart[i];k<a->rowstart[i+1];k++){
      j=newnum[a->column[k]];
      value=scale[i]*a->value[k];
      lu[newnum[i]*width+j-newnum[i]+lower]=value;
      if(fabs(value)>largest[j]) largest[j]=fabs(value);
    }
  }
  result=factorize(largest);
  free(largest);
  return result;
}

/* solve: L*y=P*b, then U*x=y */

static int solve(const ccx_matrix *a,const double *b,double *x){
  int64_t i,k,last;
  double help,*row;

  for(i=0;i<n;i++){work[newnum[i]]=scale[i]*b[i];}

  /* L*y=P*b. The rows of b are exchanged in the same order as the rows of the
     matrix in factorize: exchange number k comes right before step k. It is
     not possible to do all exchanges first: the factors in lu which were
     calculated in the steps before k have not been exchanged */

  for(k=0;k<n;k++){
    help=work[pivotrow[k]];
    work[pivotrow[k]]=work[k];
    work[k]=help;
    last=(k+lower<n)?k+lower:n-1;
    for(i=k+1;i<=last;i++){work[i]-=lu[i*width+k-i+lower]*help;}
  }

  /* U*x=y, from the last equation to the first */

  for(k=n-1;k>=0;k--){
    row=&lu[k*width-k+lower];
    last=(k+lower+upper<n)?k+lower+upper:n-1;
    for(i=k+1;i<=last;i++){work[k]-=row[i]*work[i];}
    work[k]/=row[k];
  }

  for(i=0;i<n;i++){x[i]=work[newnum[i]];}
  return CCX_OK;
}

/* release: comes after each setup, also after a setup which failed */

static void release(void){
  free(lu);
  free(pivotrow);
  free(work);
  free(scale);
  lu=NULL;
  pivotrow=NULL;
  work=NULL;
  scale=NULL;
  return;
}

static const ccx_solver solver={CCX_SOLVER_VERSION,CCX_DIRECT,"EXAMPLE-BAND-LU",
				setup,solve,release};

const ccx_solver *ccx_get_solver(void){
  return &solver;
}
