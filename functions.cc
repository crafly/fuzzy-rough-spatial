#include "functions.h"
double normal(double x, double a, double sigma)
{
    return exp(-1.0*pow((x-a)/sigma,2));
}

double cauchy(double x, double a, double alpha, double beta)
{
    return 1/(1+alpha*pow(x-a,beta));
}

double normal_S(double x, double a, double sigma, double limit) 
{
    if (x<limit) return 1;
    return normal(x,a,sigma);
}

double normal_L(double x, double a, double sigma, double limit) 
{
    if (x<limit) return 0;
    return 1-normal(x,a,sigma);
}

double normal_S(double x, double a, double alpha,  double beta, double limit) 
{
    if (x<limit) return 1;
    return cauchy(x,a,alpha,beta);
}

double cauchy_S(double x, double a, double alpha,  double beta, double limit) 
{
    if (x<limit) return 1;
    return cauchy(x,a,alpha,beta);
}

double cauchy_L(double x, double a, double alpha,  double beta, double limit) 
{
    if (x<limit) return 0;
    return cauchy(x,a,alpha,-1.0*beta);
}

//梯形
double trapezoid_M(double x, double a, double b,double c, double d)
{
    if (x<=a) return 0;
    if (x>=d) return 0;
    if ((x>a) && (x<b)) return (x-a)/(b-a);
    if ((x>=b) && (x<=c)) return 1;
    if ((x>c) && (x<d)) return (d-x)/(d-c);
}
double trapezoid_S(double x, double a, double b)
{
    if (x<=a) return 1;
    if (x>=b) return 0;
    return (b-x)/(b-a);
}
double trapezoid_L(double x, double a, double b)
{
    if (x<=a) return 0;
    if (x>=b) return 1;
    return (x-a)/(b-a);
}

//抛物线型
double parabolic_M(double x, double a, double b,double c, double d, double k)
{
    return pow(trapezoid_M(x,a,b,c,d),k);
}
double parabolic_S(double x, double a, double b, double k)
{
    return pow(trapezoid_S(x,a,b),k);
}
double parabolic_L(double x, double a, double b, double k)
{
    return pow(trapezoid_L(x,a,b),k);
}

//gamma
double gamma_M(double x, double a ,double b, double k)
{
    if (x<a) return exp(k*(x-a));
    if (x>b) return exp(-1*k*(x-a));
    return 1;
}
double gamma_S(double x, double a, double k)
{
    if (x<a) return 1;
    return exp(-1*k*(x-a));
}
double gamma_L(double x, double a, double k)
{
    if (x<a) return 0;
    return 1-exp(-1*k*(x-a));
}

double ridge_S(double x, double a, double b)
{
    if(x<a) return 1;
    if(x>b) return 0;
    return 0.5-0.5*sin((M_PI/(b-a))*(x-(a+b)/2));
}
double ridge_M(double x, double a, double b, double c, double d)
{
    if(x<a) return 1;
    if(x>d) return 0;
    if ((x>a) && (x<b)) return 0.5-0.5*sin((M_PI/(b-a))*(x-(a+b)/2));
    if ((x>=b) && (x<=c)) return 1;
    if ((x>c) && (x<d)) return 0.5-0.5*sin((M_PI/(d-c))*(x-(c+d)/2));
}
double ridge_L(double x, double c, double d)
{
    if(x<c) return 0;
    if(x>d) return 1;
    return 0.5-0.5*sin((M_PI/(d-c))*(x-(c+d)/2));
}
