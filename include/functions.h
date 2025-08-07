#ifndef FUNCTIONS 
#include <cmath>

double normal(double x, double a, double sigma);
double cauchy(double x, double a, double alpha, double beta);
double normal_S(double x, double a, double sigma, double limit);
double normal_L(double x, double a, double sigma, double limit);
double normal_S(double x, double a, double alpha,  double beta, double limit);
double cauchy_S(double x, double a, double alpha,  double beta, double limit);
double cauchy_L(double x, double a, double alpha,  double beta, double limit); 
//梯形
double trapezoid_M(double x, double a, double b,double c, double d);
double trapezoid_S(double x, double a, double b);
double trapezoid_L(double x, double a, double b);
//抛物线型
double parabolic_M(double x, double a, double b,double c, double d, double k);
double parabolic_S(double x, double a, double b, double k);
double parabolic_L(double x, double a, double b, double k);

//gamma
double gamma_M(double x, double a ,double b, double k);
double gamma_S(double x, double a, double k);
double gamma_L(double x, double a, double k);
double ridge_S(double x, double a, double b);
double ridge_M(double x, double a, double b, double c, double d);
double ridge_L(double x, double c, double d);
#define FUNCTIONS
#endif /* ifndef  */
