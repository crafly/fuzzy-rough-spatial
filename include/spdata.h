#ifndef _SPDATA
#define _SPDATA
#include <vector>
#include <gdal/ogrsf_frmts.h>
using namespace std;
typedef vector <int> neighbor_id;
#define random(x) (rand()%x)

typedef struct{
    double *mat;
    int m;  //m行
    int n;  //n列
} FSMat;

typedef struct{
    int NR_objs;            //一共有多少个对象
    int NR_atts;            //一共有多少个属性
    int NR_decs;            //一共有多少个决策
    int TOL_NR_atts;        //一共有多少个属性
    double bandwidth;        //类似带宽
    double *cate;           //对象的决策属性
    double *decs;        //对象的条件属性
    vector <neighbor_id> Neighbor;//邻居
    map <int,FSMat> local_R;
    double *local_aq;
} SPDATA;

typedef struct{
    int id;
    SPDATA *sp;
    char *filename;
    OGRPolygon *poly;
    OGRPoint *point;
    int type;
} tparam;

SPDATA * reshuffledata(SPDATA *sp);
char *strrpc(char *str,char *oldstr,char *newstr);
void reshuffle(double *data, size_t NR_obj);
void release_SPDATA(SPDATA *sp);
int get_attval(SPDATA *sp, string str);
float read_spdata(SPDATA *sp, char *fn, double bandwidth=3000);
void load_attributes(SPDATA *sp, char *fn);
void cal_all_local_relation(SPDATA *sp,int *attset, int attsize);
double cal_local_aq(SPDATA *sp, int id);
void cal_all_aq(SPDATA *sp);
void cal_avg_aq(SPDATA *sp, double alpha, double *avgd, double *entropy);
void cal_origin_avg_aq(SPDATA *sp, double *avgd, double *entropy);
void get_local_alpha_measure(SPDATA *sp,double *sample_aq, int samplesize, int *ranobjid,double alpha);
void get_local_measure(SPDATA *sp,double *sample_aq, int samplesize, int *ranobjid);
#endif /* ifndef  _SPDATA */
