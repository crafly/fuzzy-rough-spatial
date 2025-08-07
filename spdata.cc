#include "spdata.h"
#include "fuzzy_op.h"
#include <iostream>
#include <pthread.h>
#include <semaphore.h>
#include <cstring>
#include <fstream>
#include <iostream>
#include <algorithm>
#include <ctime>
#include <cstdlib>
#include <boost/filesystem.hpp>
using namespace std;
sem_t sem_nothread;        //并行数
float total_neighbor=0;     //邻居总数

void *gen_neighbor(void *param)
{
    sem_wait(&sem_nothread);
    tparam *tp=(tparam *)param;
    GDALAllRegister();
    GDALDataset *poDS; 
    poDS = (GDALDataset*)GDALOpenEx( tp->filename, GDAL_OF_VERBOSE_ERROR|GDAL_OF_READONLY|GDAL_OF_SHARED, NULL, NULL, NULL );
    if( poDS == NULL ) {
        cout<<"inner Open failed."<<endl;
        exit(1);
    }
    OGRPoint *cen=new OGRPoint;
    OGRLayer *poLayer = poDS->GetLayer(0);
    //tp->poly->Centroid(cen);
    poLayer->ResetReading();
    //poLayer->SetSpatialFilter(cen->Buffer(tp->sp->bandwidth));
    if (tp->type==0)
        poLayer->SetSpatialFilter(tp->poly->Buffer(tp->sp->bandwidth));
    else
        poLayer->SetSpatialFilter(tp->point->Buffer(tp->sp->bandwidth));
    OGRFeature *poFeature;
    while( (poFeature = poLayer->GetNextFeature()) != NULL ) {
        unsigned short fid=poFeature->GetFieldAsInteger(0);//属性必须是从0开始的
        fid=fid-1;
        tp->sp->Neighbor[tp->id].push_back(fid);
        total_neighbor+=1;
        OGRFeature::DestroyFeature(poFeature);
    }
    GDALClose(poDS);
    delete cen;
    sem_post(&sem_nothread);
}

float read_spdata(SPDATA *sp, char *fn, double bandwidth)
{
    OGRPolygon **geoms;
    OGRPoint **geoms_p;
    GDALAllRegister();
    GDALDataset *poDS;
    poDS = (GDALDataset*)GDALOpenEx(fn, GDAL_OF_VERBOSE_ERROR|GDAL_OF_READONLY|GDAL_OF_SHARED, NULL, NULL, NULL );
    if( poDS == NULL ) {
        cout<<"Open failed."<<endl;
        exit(1);
    }
    OGRLayer *poLayer = poDS->GetLayer(0);
    sp->NR_objs=poLayer->GetFeatureCount();
    geoms=new OGRPolygon *[sp->NR_objs];
    geoms_p=new OGRPoint *[sp->NR_objs];
    sp->Neighbor.clear();
    for(int i=0;i<sp->NR_objs;i++){
        vector <int> tmp;
        tmp.clear();
        sp->Neighbor.push_back(tmp);
    }
    sp->bandwidth=bandwidth;
    //OGRFeatureDefn *poFDefn = poLayer->GetLayerDefn();
    poLayer->ResetReading();
    OGRFeature *poFeature;
    char *str;
    int type=0;
    while( (poFeature = poLayer->GetNextFeature()) != NULL ) {
        //OGRFieldDefn *poFieldDefn = poFDefn->GetFieldDefn( 0 );
        unsigned int fid=poFeature->GetFieldAsInteger(0);//属性必须是从0开始的
        fid=fid-1;
        OGRGeometry *poGeometry = poFeature->GetGeometryRef();
        poGeometry->exportToWkt(&str);
        if (wkbFlatten(poGeometry->getGeometryType()) == wkbPoint){
            *(geoms_p+fid)=new OGRPoint;
            (*(geoms_p+fid))->importFromWkt(&str);
            type=1;
        }
        else{
            *(geoms+fid)=new OGRPolygon;
            (*(geoms+fid))->importFromWkt(&str);
            type=0;
        }
        OGRFeature::DestroyFeature(poFeature);
    }
    GDALClose(poDS);
    sem_init(&sem_nothread,0,200);//尽量限制线程数
    //开始计算邻接矩阵
    //并行算法
    tparam *tp=new tparam[sp->NR_objs];
    pthread_t *pid=new pthread_t[sp->NR_objs];
    for(int i=0;i<sp->NR_objs;i++){
        tp[i].filename=fn;
        tp[i].sp=sp;
        tp[i].poly=*(geoms+i);
        tp[i].point=*(geoms_p+i);
        tp[i].id=i;
        tp[i].type=type;
        pthread_create(pid+i,NULL,gen_neighbor,(void *)(tp+i));    
    }
    for(int i=0;i<sp->NR_objs;i++){
        pthread_join(pid[i],NULL);
    }
    sp->local_R.clear();
    //cout<<total_neighbor/sp->NR_objs<<" ";
    return sp->NR_objs;//total_neighbor/sp->NR_objs/sp->NR_objs;
}

void release_SPDATA(SPDATA *sp)
{
    delete sp->cate;
    delete sp->decs;
}

void reshuffle(double *data, size_t NR_obj)
{
    //打乱属性数据，并返回新的数据
    srand(clock());
    for(size_t i=0;i<NR_obj;i++){
        int pos=random(NR_obj);
        double tmp;
        tmp=data[i];
        data[i]=data[pos];
        data[pos]=tmp;
    }
}

SPDATA * reshuffledata(SPDATA *sp)
{
    //打乱属性数据，并返回新的数据
    SPDATA *res=new SPDATA;
    memcpy(res,sp,sizeof(SPDATA));
    res->cate=new double [sp->NR_objs*sp->NR_atts];
    res->decs=new double [sp->NR_objs];
    memcpy(res->cate,sp->cate,sizeof(double)*sp->NR_objs*sp->NR_atts);
    memcpy(res->decs,sp->decs,sizeof(double)*sp->NR_objs);
    for(int i=0;i<sp->NR_objs;i++){
        int pos=rand()%sp->NR_objs;
        int tmp;
        for (int attno=0;attno<sp->NR_atts;attno++){
            tmp=res->cate[i*res->NR_atts+attno];
            res->cate[i*res->NR_atts+attno]=res->cate[pos*res->NR_atts+attno];
            res->cate[pos*res->NR_atts+attno]=tmp;
        }
        tmp=res->decs[i];
        res->decs[i]=res->decs[pos];
        res->decs[pos]=tmp;
    }
    return res;
}

void load_attribute_shp(SPDATA *sp, char *fn)
{
    GDALAllRegister();
    GDALDataset *poDS; 
    poDS = (GDALDataset*)GDALOpenEx(fn, GDAL_OF_VECTOR|GDAL_OF_VERBOSE_ERROR|GDAL_OF_READONLY|GDAL_OF_SHARED, NULL, NULL, NULL );
    if( poDS == NULL ) {
        cout<<"Attribute file Open failed."<<endl;
        exit(1);
    }
    OGRLayer *poLayer = poDS->GetLayer(0);
    poLayer->ResetReading();
    OGRFeature *poFeature;
    OGRFeatureDefn *poFDefn = poLayer->GetLayerDefn();
    int feacount=poFDefn->GetFieldCount()-2;//第一列是id，最后一列是决策
    sp->NR_atts=feacount;
    sp->cate=new double [sp->NR_objs*feacount];
    sp->decs=new double [sp->NR_objs];//最后一列是决策
    while ((poFeature = poLayer->GetNextFeature()) != NULL) {
        unsigned int fid=poFeature->GetFieldAsInteger(0);//属性必须是从0开始的
        fid=fid-1;
        for (int iField = 0; iField < feacount; iField++){
            //OGRFieldDefn *poFieldDefn = poFDefn->GetFieldDefn(iField);
            sp->cate[fid*feacount+iField]=poFeature->GetFieldAsDouble(iField+1);
        }
        sp->decs[fid]=poFeature->GetFieldAsDouble(feacount+1);
        OGRFeature::DestroyFeature(poFeature);
    }
    GDALClose(poDS);
}

void load_attribute_csv(SPDATA *sp, char *fn)
{
    char delim[2]=",";
    string line;
    ifstream fs;
    fs.open(fn);
    int i=0;
    int feaid;
    while(getline(fs,line)) {
        if(0==i){
            char *p=strtok((char *)line.c_str(),delim);
            sp->NR_atts=atoi(p);
            p=strtok(NULL,delim);
            sp->NR_decs=atoi(p);
            sp->cate=new double [sp->NR_atts*sp->NR_objs];
            sp->decs=new double [sp->NR_objs*sp->NR_decs];
            i++;
        }
        else{
            feaid=0;
            int objid;
            char *p=strtok((char *)line.c_str(),delim);
            while (p){
                if (feaid==0){
                    objid=atoi(p);
                    p=strtok(NULL,delim);
                }else if(feaid>=sp->NR_atts+1){
                    sp->decs[(objid-1)*sp->NR_decs+feaid-sp->NR_atts-1]=atof(p);
                    p=strtok(NULL,delim);
                }else{
                    sp->cate[(objid-1)*sp->NR_atts+feaid-1]=atof(p);
                    p=strtok(NULL,delim);
                }
                feaid++;
            }
        }
    }
    fs.close();
}

void load_attributes(SPDATA *sp, char *fn)
{
    string ext=boost::filesystem::extension(fn);
    if (ext==".csv"){
        load_attribute_csv(sp,fn);
        return;
    }
    if (ext==".shp"){
        load_attribute_shp(sp,fn);
        return;
    }
    cout<<"Not supported"<<endl;
    exit(0);
}

char *strrpc(char *str,char *oldstr,char *newstr)
{
   /* 功  能：将str字符串中的oldstr字符串替换为newstr字符串
    * 参  数：str：操作目标 oldstr：被替换者 newstr：替换者
    * 返回值：返回替换之后的字符串
    * 版  本： V0.2
    */
    char bstr[strlen(str)];//转换缓冲区
    memset(bstr,0,sizeof(bstr));

    for(int i = 0;i < strlen(str);i++){
        if(!strncmp(str+i,oldstr,strlen(oldstr))){//查找目标字符串
            strcat(bstr,newstr);
            i += strlen(oldstr) - 1;
        }else{
            strncat(bstr,str + i,1);//保存一字节进缓冲区

        }

    }

    strcpy(str,bstr);
    return str;

}

void cal_all_local_relation(SPDATA *sp, int *attset, int attsize)
{
    double (*Rel)(SPDATA *, int, int, int*, int, double)=Rel_gaussian_cond;
    //计算模糊等价关系矩阵
    for(int objid=0;objid<sp->NR_objs;objid++){
        size_t nsize=sp->Neighbor[objid].size();
        FSMat lmat;
        lmat.m=nsize;
        lmat.n=nsize;
        lmat.mat=new double [lmat.m*lmat.n];
        //计算相似矩阵
        for (size_t i = 0; i < nsize; ++i) {
            lmat.mat[i*lmat.n+i]=1;
            for (size_t j = i+1; j < nsize; ++j) {
                lmat.mat[i*lmat.n+j]=Rel(sp,sp->Neighbor[objid][i],sp->Neighbor[objid][j],attset,attsize,1);
                lmat.mat[j*lmat.n+i]=lmat.mat[i*lmat.n+j];
            }
        }
        sp->local_R[objid]=lmat;
    }
}

double cal_local_aq(SPDATA *sp, int id)
{
    int nsize=sp->local_R[id].m;
    double result=0;
    for(int objid=0;objid < nsize;objid++){
        //int real_id=sp->Neighbor[id][objid]; //真正邻居编号
        double *min_explain=new double[sp->NR_decs];
        double localmax=0;
        for(int dec_no=0;dec_no<sp->NR_decs;dec_no++){
            min_explain[dec_no]=1;
        }
        //在C(x)内进行计算
        //cout<<"======"<<endl;
        for(int y=0;y<nsize;y++){
            double cneg=NS(sp->local_R[id].mat[objid*nsize+y]);
            int real_y_id=sp->Neighbor[id][y];
            for(int dec_no=0;dec_no<sp->NR_decs;dec_no++){
                double cscos=SCOS(cneg,sp->decs[real_y_id*sp->NR_decs+dec_no]);
                min_explain[dec_no]=MIN(min_explain[dec_no],cscos);
                //cout<<cneg<<","<<sp->decs[real_y_id*sp->NR_decs+dec_no]<<","<<cscos<<","<<min_explain[dec_no];
            }
            //cout<<"........."<<endl;
        }
        for(int dec_no=0;dec_no<sp->NR_decs;dec_no++){
            localmax=MAX(localmax,min_explain[dec_no]);
        }
        //exit(0);
        result+=localmax;
    }
    if(nsize==0) return 1;
    return result/nsize;
}

void cal_origin_avg_aq(SPDATA *sp, double *D, double *SE)
{
    double sum=0;
    double entropy=0;
    double *laq=new double [sp->NR_objs];
    for(int i=0;i<sp->NR_objs;i++){
        laq[i]=sp->local_aq[i];
        //这里输出的是局部特征//////////// 
        cout<<laq[i]<<endl;
        sum+=laq[i];
    }
    for(int i=0;i<sp->NR_objs;i++){
        laq[i]=laq[i]/sum;
        if (laq[i]==0){
            entropy+=0;
        }else{
            entropy+=(laq[i]*log2(laq[i]));
        }
    }
    *D=sum/sp->NR_objs;
    *SE=-1.0*entropy;
}

void cal_avg_aq(SPDATA *sp, double alpha, double *D, double *SE)
{
    double sum=0;
    double entropy=0;
    double *laq=new double [sp->NR_objs];
    for(int i=0;i<sp->NR_objs;i++){
        laq[i]=(sp->local_aq[i]>alpha);
        sum+=laq[i];
    }
    for(int i=0;i<sp->NR_objs;i++){
        laq[i]=laq[i]/sum;
        if (laq[i]==0){
            entropy+=0;
        }else{
            entropy+=(laq[i]*log2(laq[i]));
        }
    }
    *D=sum/sp->NR_objs;
    *SE=-1.0*entropy;
}

void cal_all_aq(SPDATA *sp)
{
    sp->local_aq=new double[sp->NR_objs];
    for (int i = 0; i < sp->NR_objs; ++i) {
        sp->local_aq[i]=cal_local_aq(sp,i);
    }
}

void get_local_alpha_measure(SPDATA *sp,double *sample_aq, int samplesize, int *ranobjid,double alpha)
{
    for(int i=0;i<samplesize;i++){
        int id=ranobjid[i];
        if(sp->local_aq[id]>alpha){
            sample_aq[i]=1;
        }else{
            sample_aq[i]=0;
        }
    }
    return;
}

void get_local_measure(SPDATA *sp,double *sample_aq, int samplesize, int *ranobjid)
{
    for(int i=0;i<samplesize;i++){
        int id=ranobjid[i];
        sample_aq[i]=sp->local_aq[id];
    }
}
/*
void cal_all_local_relation(SPDATA *sp)
{
    //计算模糊等价关系矩阵
    for(int objid=0;objid<sp->NR_objs;objid++){
        size_t nsize=sp->Neighbor[objid].size();
        FSMat lmat;
        lmat.m=nsize;
        lmat.n=nsize;
        lmat.mat=new double [lmat.m*lmat.n];
        double *tmpmat=new double[lmat.m*lmat.n];
        //计算相似矩阵
        for (size_t i = 0; i < nsize; ++i) {
            tmpmat[i*lmat.n+i]=1;
            for (size_t j = i+1; j < nsize; ++j) {
                tmpmat[i*lmat.n+j]=Rel_euclid_cond(sp,sp->Neighbor[objid][i],sp->Neighbor[objid][j]);
                tmpmat[j*lmat.n+i]=tmpmat[i*lmat.n+j];
            }
        }
        enclosure(lmat.mat,tmpmat,nsize);
        sp->local_R[objid]=lmat;
    }
}

double cal_local_aq(SPDATA *sp, int id)
{
    int nsize=sp->local_R[id].m;
    double result=0;
    for(size_t objid=0;objid < sp->Neighbor[id].size();objid++){
        int real_id=sp->Neighbor[id][objid];
        double *min_explain=new double[sp->NR_decs];
        double localmax=0;
        for(int dec_no=0;dec_no<sp->NR_decs;dec_no++){
            min_explain[dec_no]=1;
        }
        //在C(x)内进行计算
        for(int y=0;y<nsize;y++){
            double cneg=NS(sp->local_R[id].mat[objid*nsize+y]);
            for(int dec_no=0;dec_no<sp->NR_decs;dec_no++){
                double csm=SM(cneg,sp->decs[real_id*sp->NR_decs+0]);
                min_explain[dec_no]=MIN(min_explain[0],csm);
            }
        }
        for(int dec_no=0;dec_no<sp->NR_decs;dec_no++){
            localmax=MAX(localmax,min_explain[dec_no]);
        }
        result+=localmax;
    }
    return result/sp->Neighbor[id].size();
}

void cal_origin_avg_aq(SPDATA *sp, double *D, double *SE)
{
    double sum=0;
    double entropy=0;
    double *laq=new double [sp->NR_objs];
    for(int i=0;i<sp->NR_objs;i++){
        laq[i]=sp->local_aq[i];
        sum+=laq[i];
    }
    for(int i=0;i<sp->NR_objs;i++){
        laq[i]=laq[i]/sum;
        if (laq[i]==0){
            entropy+=0;
        }else{
            entropy+=(laq[i]*log2(laq[i]));
        }
    }
    *D=sum/sp->NR_objs;
    *SE=entropy;
}

void cal_avg_aq(SPDATA *sp, double alpha, double *D, double *SE)
{
    double sum=0;
    double entropy=0;
    double *laq=new double [sp->NR_objs];
    for(int i=0;i<sp->NR_objs;i++){
        laq[i]=(sp->local_aq[i]>alpha);
        sum+=laq[i];
    }
    for(int i=0;i<sp->NR_objs;i++){
        laq[i]=laq[i]/sum;
        if (laq[i]==0){
            entropy+=0;
        }else{
            entropy+=(laq[i]*log2(laq[i]));
        }
    }
    *D=sum/sp->NR_objs;
    *SE=entropy;
}

void cal_all_aq(SPDATA *sp)
{
    sp->local_aq=new double[sp->NR_objs];
    for (int i = 0; i < sp->NR_objs; ++i) {
        sp->local_aq[i]=cal_local_aq(sp,i);
    }
}
*/
