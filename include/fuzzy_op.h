#ifndef FUZZY_OP
#include "spdata.h"
#ifndef MIN
#define MIN(a,b) ((a) < (b) ? (a) : (b))
#define MAX(a,b) ((a) > (b) ? (a) : (b))
#endif

#define TM(a,b) ((a) < (b) ? (a) : (b))
//T范数:Mamdani算子，即求最小 
#define SM(a,b) ((a) > (b) ? (a) : (b))
//S范数:max算子
#define NS(a) 1-(a)
//Ns:求反

//#define TCOS(a,b) MAX(0,((a) * (b) - sqrt(1-(a)*(a))*sqrt(1-(a)*(a))))
//T范数:cos算子 
//#define SCOS(a,b) MIN(1, ((1-(a))*(1-(b))-sqrt(1-(1-(a))*(1-(a)))*sqrt(1-(1-(b))*(1-(b)))))
//S范数:scos算子
double SCOS(double a, double b);
double TCOS(double a, double b);
double Rel_euclid_dec(SPDATA *sp, int obji, int objj);
double Rel_euclid_cond(SPDATA *sp, int obji, int objj);
double Rel_gaussian_weighted_cond(SPDATA *sp, int obji, int objj, int *attset, int attsize, double sigma);
double Rel_gaussian_cond(SPDATA *sp, int obji, int objj, int *attset, int attsize, double sigma);
void relation_composition(double *result, double *a, double *b, int m, int s, int n);
void enclosure(double *result, double *relation, int NR_objs);
#define FUZZY_OP
#endif /* ifndef FUZZY_OP */
