#include "spdata.h"
#include "hyptest.h"
#include <iostream>
#include <cstdlib>
#include <algorithm>
using namespace std;
int main(int argc, char **argv)
{
    if(argc!=5){
        cout<<argv[0]<<" a.shp bandwidth 1,2,3,4 0.5"<<endl;
        exit(0);
    }
    int samplesize=20;
    srand(clock());
    char *fn=argv[1];
    char *attstr=argv[3];
    int att_size;
    int i=0;
    const char *sep = ",";
    char *p;
    att_size=1+count(attstr,attstr+strlen(attstr),',');
    int *attset=new int[att_size];
    p = strtok(attstr, sep);
    i=0;
    while(p){
        attset[i]=atoi(p);
        p = strtok(NULL, sep);
        i++;
    }    
    SPDATA *sp=new SPDATA;
    int rtoall=read_spdata(sp, fn, atof(argv[2]));
    strrpc(fn,(char *)".shp",(char *)".csv");
    load_attributes(sp,fn);
    cal_all_local_relation(sp,attset,att_size);
    cal_all_aq(sp);
    double aq,aq_se;
    double alpha=atof(argv[4]);
    int * ranobjid=new int [samplesize];
    srand(clock());
    srand(987654321);
    for (int i=0;i<samplesize;i++)
    {
        ranobjid[i]=rand()%sp->NR_objs;
    }
    double local_aq_sample[samplesize];
    cal_origin_avg_aq(sp,&aq,&aq_se);
    get_local_measure(sp,local_aq_sample,samplesize,ranobjid);
    float score=log(rtoall+2)+(1-aq_se/8.839);
    cout<<aq<<" "<<aq_se<<" "<<two_0_Test(local_aq_sample,local_aq_sample,samplesize,samplesize)<<endl;
    //cout<<rtoall<<" "<<aq_se/8.866<<" "<<(1-aq_se/8.866)<<endl;
    //cal_avg_aq(sp,alpha,&aq,&aq_se);
    //get_local_alpha_measure(sp,local_aq_sample,samplesize,ranobjid,alpha);
    //cout<<"alpha="<<alpha<<" "<<aq<<" "<<aq_se<<" ";
    //cout<<two_0_Test(local_aq_sample,local_aq_sample,samplesize,samplesize)<<endl;
    return 0;
}

