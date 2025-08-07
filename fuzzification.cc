#include <iostream>
#include <fstream>
#include <cstring>
#include <cstdlib>
#include <vector>
#include <algorithm>
#include "functions.h"
using namespace std;

int main(int argc, char **argv)
{
    if (argc!=2){
        cout<<argv[0]<<" a.csv"<<endl;
        exit(0);
    }
    vector <char> feature_category;
    vector <int> objid;
    vector <vector<double>> all_features;
    vector <vector<double>> fuzzified_features;
    feature_category.clear();
    objid.clear();
    all_features.clear();
    fuzzified_features.clear();
    char delim[2]=",";
    string line;
    fstream fs;
    int lineno=0;
    fs.open(argv[1]);
    size_t NR_conds;
    while(getline(fs,line)) {
        char *p=strtok((char *)line.c_str(),delim);
        if (lineno==0){
            NR_conds=atoi(p);//第一行第一列是属性数目
            p=strtok(NULL,delim);
            while (p){
                feature_category.push_back(p[0]);
                vector <double> cur_fea;
                cur_fea.clear();
                all_features.push_back(cur_fea);
                p=strtok(NULL,delim);
            }
        }else{
            objid.push_back(atoi(p));
            p=strtok(NULL,delim);
            int fea_id=0;
            while (p){
                all_features[fea_id].push_back(atof(p));
                fea_id++;
                p=strtok(NULL,delim);
            }
        }
        lineno++;
    }
    int NR_fuzz_feas=0;
    int cur_fuzz_fea=0;
    int NR_fuzzy_conds=0;
    int NR_fuzzy_decs=0;
    for(size_t i=0;i<all_features.size();i++){
        double max=*max_element(all_features[i].begin(),all_features[i].end());
        double min=*min_element(all_features[i].begin(),all_features[i].end());
        if(feature_category[i]=='C'){//类别数据
            //先看有多少类别
            NR_fuzz_feas+=int(max+1);
            if(i<NR_conds) NR_fuzzy_conds+=int(max+1);
            for(int fno=0;fno<int(max+1);fno++){
                vector <double> cur_fea;
                fuzzified_features.push_back(cur_fea);
            }
            //所有对象一一赋值
            for(size_t oid=0;oid<all_features[0].size();oid++){
                for(int fno=0;fno<int(max+1);fno++){
                    fuzzified_features[cur_fuzz_fea+fno].push_back(fno==int(all_features[i][oid]));
                }
            }
            cur_fuzz_fea+=int(max+1);
        }
        if(feature_category[i]=='R'){//连续值决策
            //归一化
            NR_fuzz_feas++;
            if(i<NR_conds) NR_fuzzy_conds+=1;
            vector <double> cur_fea;
            cur_fea.clear();
            for(size_t oid=0;oid<all_features[0].size();oid++){
                double new_fea=(all_features[i][oid]-min)/(max-min);
                cur_fea.push_back(new_fea);
            }
            fuzzified_features.push_back(cur_fea);
            cur_fuzz_fea+=1;
        }
        if(feature_category[i]=='D'){//连续值决策
            //这里要先归一化到[0,1]区间，然后再根据梯形分布进行模糊化。a,b,c,d分别为0.1,0.4,0.6,0.9
            NR_fuzz_feas+=3;
            if(i<NR_conds) NR_fuzzy_conds+=3;
            for(int fno=0;fno<3;fno++){
                vector <double> cur_fea;
                fuzzified_features.push_back(cur_fea);
            }
            for(size_t oid=0;oid<all_features[0].size();oid++){
                double new_fea=(all_features[i][oid]-min)/(max-min);
                double fvalue=trapezoid_S(new_fea,0.1,0.4);
                fuzzified_features[cur_fuzz_fea+0].push_back(fvalue);
                fvalue=trapezoid_M(new_fea,0.1,0.4,0.6,0.9);
                fuzzified_features[cur_fuzz_fea+1].push_back(fvalue);
                fvalue=trapezoid_L(new_fea,0.6,0.9);
                fuzzified_features[cur_fuzz_fea+2].push_back(fvalue);
            }
            cur_fuzz_fea+=3;
        }
    }
    NR_fuzzy_decs=NR_fuzz_feas-NR_fuzzy_conds;
    cout<<NR_fuzzy_conds<<","<<NR_fuzzy_decs<<",";
    for (int i = 0; i < NR_fuzz_feas-1; ++i) {
        cout<<"0";
        if (NR_fuzz_feas-3!=i) cout<<",";
    }
    cout<<endl;
    for(size_t i=0;i<objid.size();i++){
        cout<<objid[i]<<",";
        for (int fno = 0; fno < NR_fuzz_feas; ++fno) {
            cout<<fuzzified_features[fno][i];
            if (NR_fuzz_feas-1!=fno) cout<<",";
        }
        cout<<endl;
    }
    fs.close();
}
