#include "fuzzy_op.h"
#include "spdata.h"
#include <iostream>
#include <cmath>
using namespace std;

double Rel_euclid_dec(SPDATA *sp, int obji, int objj)
{
    double dist=0;
    double relation=1;
    for(int i=0;i<sp->NR_decs;i++){
        dist+=((sp->decs[obji*sp->NR_decs+i]-sp->decs[objj*sp->NR_decs+i])*(sp->decs[obji*sp->NR_decs+i]-sp->decs[objj*sp->NR_decs+i]));
    }
    relation-=sqrt(dist/sp->NR_decs);
    return relation;
}

double Rel_euclid_cond(SPDATA *sp, int obji, int objj)
{
    double dist=0;
    double relation=1;
    for(int i=0;i<sp->NR_atts;i++){
        dist+=((sp->cate[obji*sp->NR_atts+i]-sp->cate[objj*sp->NR_atts+i])*(sp->cate[obji*sp->NR_atts+i]-sp->cate[objj*sp->NR_atts+i]));
    }
    relation-=sqrt(dist/sp->NR_atts);
    return relation;
}

void relation_composition(double *result, double *a, double *b, int m, int s, int n)
{
    for (int i=0; i<m; i++){ //拿出数组a的每一行
        for (int j=0; j<n; j++){ //分别和数组b的每一列进行相乘
            double max_e = 0; 
            for(int k=0;k<s;k++){
                double min_e = MIN(a[i*s+k], b[k*n+j]);
                max_e=MAX(max_e,min_e);
            }
            result[i*n+j] = max_e;
        }
    }
}

void enclosure(double *result, double *relation, int NR_objs)
//计算相似关系的闭包得到等价关系
{
    double *mid=new double [NR_objs*NR_objs]; 
    memcpy(mid,relation,sizeof(double)*NR_objs*NR_objs);
    for(int i=0;i<(NR_objs>>1)+1;i++){
        relation_composition(result,mid,mid,NR_objs,NR_objs,NR_objs);
        memcpy(mid,result,sizeof(double)*NR_objs*NR_objs);
    }
    delete mid;
}

double Rel_gaussian_weighted_cond(SPDATA *sp, int obji, int objj, int *attset, int attsize, double sigma)
{
    double dist=0;
    double tcos=1;
    for(int atti=0;atti<attsize;atti++){
        int i=attset[atti];
        //dist*=sqrt((sp->cate[obji*sp->NR_atts+i]-sp->cate[objj*sp->NR_atts+i])*(sp->cate[obji*sp->NR_atts+i]-sp->cate[objj*sp->NR_atts+i]));
        dist=exp(-1.0*sqrt((sp->cate[obji*sp->NR_atts+i]-sp->cate[objj*sp->NR_atts+i])*(sp->cate[obji*sp->NR_atts+i]-sp->cate[objj*sp->NR_atts+i])/attsize)/sigma);
        tcos=tcos*dist;
    }
    return tcos;
}

double Rel_gaussian_cond(SPDATA *sp, int obji, int objj, int *attset, int attsize, double sigma)
{
    double dist=0;
    double tcos=1;
    for(int atti=0;atti<attsize;atti++){
        int i=attset[atti];
        //dist*=sqrt((sp->cate[obji*sp->NR_atts+i]-sp->cate[objj*sp->NR_atts+i])*(sp->cate[obji*sp->NR_atts+i]-sp->cate[objj*sp->NR_atts+i]));
        dist=exp(-1.0*sqrt((sp->cate[obji*sp->NR_atts+i]-sp->cate[objj*sp->NR_atts+i])*(sp->cate[obji*sp->NR_atts+i]-sp->cate[objj*sp->NR_atts+i]))/sigma);
        tcos=tcos*dist;
    }
    return tcos;
}


double SCOS(double a, double b)
//cosin S模
{
    double result=a+b-a*b+sqrt(2*a-a*a)*sqrt(2*b-b*b);
    return MIN(1,result);
    //return NS(TCOS(NS(a),NS(b)));
}

double TCOS(double a, double b)
//cosin T模
{
    double result=a*b-sqrt(1-a*a)*sqrt(1-b*b);
    return MAX(result,0);
}
