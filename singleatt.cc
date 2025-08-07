#include "spdata.h"
#include "hyptest.h"
#include <iostream>
#include <cstdlib>
#include <cstring>
using namespace std;
int main(int argc, char **argv)
{
    if(argc!=5){
        cout<<argv[0]<<" a.shp bandwidth samplesize alpha"<<endl;
        exit(0);
    }
    char *fn=argv[1];
    int samplesize=atoi(argv[3]);
    double alpha=atof(argv[4]);
    SPDATA *sp=new SPDATA;
    read_spdata(sp, fn,atof(argv[2]));
    strrpc(fn,(char *)".shp",(char *)".csv");
    load_attributes(sp,fn);
    int no_atts=sp->NR_atts;
    double *aq=new double[sp->NR_atts];
    int att[1];
    int att_2[1];
    double local_aq_sample[samplesize*no_atts];
    srand(987654321);
    int *ranobjid=new int [samplesize];
    for (int i=0;i<samplesize;i++){
        ranobjid[i]=rand()%sp->NR_objs;
    }
    double aq_se;
    for(att[0]=0;att[0]<no_atts;att[0]++){
        cal_all_local_relation(sp,att,1);
        cal_all_aq(sp);
        if(alpha>0){
            cal_origin_avg_aq(sp,aq+att[0],&aq_se);
            cal_avg_aq(sp,alpha,aq+att[0],&aq_se);
            cout<<aq[att[0]]<<",";
            cout<<aq_se<<" ";
            int attno=att[0];
            get_local_alpha_measure(sp,local_aq_sample+attno*samplesize,samplesize,ranobjid,alpha);
        }else{
            cal_origin_avg_aq(sp,aq+att[0],&aq_se);
            cout<<aq[att[0]]<<",";
            cout<<aq_se<<" ";
            int attno=att[0];
            get_local_measure(sp,local_aq_sample+attno*samplesize,samplesize,ranobjid);
        }
    }
    cout<<endl<<"AQ"<<endl;
    for(att[0]=0;att[0]<no_atts;att[0]++){
        for(att_2[0]=0;att_2[0]<no_atts;att_2[0]++){
            cout<<two_T_Test(local_aq_sample+att[0]*samplesize,local_aq_sample+att_2[0]*samplesize,samplesize,samplesize)<<"\t";
        }
        cout<<endl;
    }
    cout<<"whether too weak?\n";
    for(att[0]=0;att[0]<no_atts;att[0]++){
        cout<<two_0_Test(local_aq_sample+att[0]*samplesize,local_aq_sample+att[0]*samplesize,samplesize,samplesize)<<"\t";
    }
    cout<<endl;
    return 0;
}
