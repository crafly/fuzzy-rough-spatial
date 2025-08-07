#include "spdata.h"
#include "hyptest.h"
#include <iostream>
#include <cstdlib>
#include <cstring>
#include <algorithm>
using namespace std;
int main(int argc, char **argv)
{
    if(argc!=6){
        cout<<argv[0]<<" a.shp bandwidth 1,2,3 4,5,6 0.5"<<endl;
        exit(0);
    }
    double alpha=atof(argv[5]);
    char *fn=argv[1];
    char *attstr1=argv[3];
    char *attstr2=argv[4];
    int att1_size,att2_size;
    int i=0;
    const char *sep = ",";
    char *p;
    att1_size=1+count(attstr1,attstr1+strlen(attstr1),',');
    att2_size=1+count(attstr2,attstr2+strlen(attstr2),',');
    int *attset1=new int[att1_size];
    p = strtok(attstr1, sep);
    i=0;
    while(p){
        attset1[i]=atoi(p);
        p = strtok(NULL, sep);
        i++;
    }    
    i=0;
    int *attsetafter=new int[att2_size];
    p = strtok(attstr2, sep);
    while(p){
        attsetafter[i]=atoi(p);
        p = strtok(NULL, sep);
        i++;
    }
    SPDATA *sp=new SPDATA;
    int NR_obj=read_spdata(sp, fn, atof(argv[2]));
    int samplesize=NR_obj;
    strrpc(fn,(char *)".shp",(char *)".csv");
    load_attributes(sp,fn);
    int * ranobjid=new int [NR_obj];//[samplesize];
    srand(987654321);
    for (int i=0;i<NR_obj;i++)
    {
        ranobjid[i]=i;//rand()%sp->NR_objs;
    }
    double local_aq_sample[NR_obj*2];
    double aq_before,aq_before_se;
    double aq_after,aq_after_se;
    cal_all_local_relation(sp,attset1,att1_size);
    cal_all_aq(sp);
    if(alpha>0){
        cal_avg_aq(sp,alpha,&aq_before,&aq_before_se);
        get_local_alpha_measure(sp,local_aq_sample,samplesize,ranobjid,alpha);
        cout<<aq_before<<", ";
    }else{
        cal_origin_avg_aq(sp,&aq_before,&aq_before_se);
        get_local_measure(sp,local_aq_sample,samplesize,ranobjid);
        cout<<aq_before<<", ";
    }
    cal_all_local_relation(sp,attsetafter,att2_size);
    cal_all_aq(sp);
    if(alpha>0){
        cal_avg_aq(sp,alpha,&aq_after,&aq_after_se);
        get_local_alpha_measure(sp,local_aq_sample+samplesize,samplesize,ranobjid,alpha);
        cout<<aq_after<<endl;
    }else{
        cal_origin_avg_aq(sp,&aq_after,&aq_after_se);
        get_local_measure(sp,local_aq_sample+samplesize,samplesize,ranobjid);
        cout<<aq_after<<endl;
    }
    cout<<"************aq  test****************"<<endl;
    cout<<two_T_Test(local_aq_sample,local_aq_sample+samplesize,samplesize,samplesize)<<endl;
    return 0;
}
