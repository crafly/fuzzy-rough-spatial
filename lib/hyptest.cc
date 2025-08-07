#include "include/hyptest.h"
#include <iostream>
#include <cmath>
using std::cout; using std::endl;
using std::left; using std::fixed; using std::right; using std::scientific;
#include <iomanip>
using std::setw;
using std::setprecision;

#include <boost/math/distributions/students_t.hpp>
using boost::math::students_t;

int two_T_Test(double *ary1,double *ary2,int size1,int size2)
{
	double meanstd[4];
	mean_variance(ary1,size1,meanstd,meanstd+1);
	mean_variance(ary2,size2,meanstd+2,meanstd+3);
	//return two_samples_t_test_unequal_sd(meanstd[0],meanstd[1],size1,meanstd[2],meanstd[3],size2,0.05);
	//std::cout<<meanstd[0]<<" "<<meanstd[1]<<" "<<meanstd[2]<<" "<<meanstd[3]<<endl;
	return two_samples_t_test_unequal_sd(meanstd[0],meanstd[1],size1,meanstd[2],meanstd[3],size2,0.05);
}

int two_0_Test(double *ary1,double *ary2,int size1,int size2)
{
	double meanstd[4];
	mean_variance(ary1,size1,meanstd,meanstd+1);
	//return two_samples_t_test_unequal_sd(meanstd[0],meanstd[1],size1,meanstd[2],meanstd[3],size2,0.05);
	//std::cout<<"||"<<meanstd[0]<<" "<<meanstd[1]<<" "<<meanstd[2]<<" "<<meanstd[3]<<"||"<<endl;
	return two_samples_t_test_equal_sd(meanstd[0],meanstd[1],size1,0,meanstd[1],size2,0.05);
}

void mean_variance(double *array, int size, double *mean, double *std)
{
	//First calculate mean
	double sum=0;
	for(int i=0;i<size;i++){
		sum+=array[i];
	}
	(*mean)=sum/size;
	double avg=(*mean);
	double variance=0;
	for(int i=0;i<size;i++){
		variance+=(array[i]-avg)*(array[i]-avg);
	}
	variance=variance/(size-1);
	*std=sqrt(variance);
	return;
}

int two_samples_t_test_equal_sd(
		double Sm1, // Sm1 = Sample Mean 1.
		double Sd1,   // Sd1 = Sample Standard Deviation 1.
		unsigned Sn1,   // Sn1 = Sample Size 1.
		double Sm2,   // Sm2 = Sample Mean 2.
		double Sd2,   // Sd2 = Sample Standard Deviation 2.
		unsigned Sn2,   // Sn2 = Sample Size 2.
		double alpha)   // alpha = Significance Level.
{
	// A Students t test applied to two sets of data.
	// We are testing the null hypothesis that the two
	// samples have the same mean and that any difference
	// if due to chance.
	// See http://www.itl.nist.gov/div898/handbook/eda/section3/eda353.htm
	//
	using namespace std;
	// using namespace boost::math;

	using boost::math::students_t;

	// Print header:
	//cout <<
	//   "_______________________________________________\n"
	//   "Student t test for two samples (equal variances)\n"
	//   "_______________________________________________\n";
	//cout << setprecision(5);
	//cout << setw(55) << left << "Number of Observations (Sample 1)" << "=  " << Sn1 << "\n";
	//cout << setw(55) << left << "Sample 1 Mean" << "=  " << Sm1 << "\n";
	//cout << setw(55) << left << "Sample 1 Standard Deviation" << "=  " << Sd1 << "\n";
	//cout << setw(55) << left << "Number of Observations (Sample 2)" << "=  " << Sn2 << "\n";
	//cout << setw(55) << left << "Sample 2 Mean" << "=  " << Sm2 << "\n";
	//cout << setw(55) << left << "Sample 2 Standard Deviation" << "=  " << Sd2 << "\n";
	//
	// Now we can calculate and output some stats:
	//
	// Degrees of freedom:
	double v = Sn1 + Sn2 - 2;
	//cout << setw(55) << left << "Degrees of Freedom" << "=  " << v << "\n";
	// Pooled variance and hence standard deviation:
	double sp = sqrt(((Sn1-1) * Sd1 * Sd1 + (Sn2-1) * Sd2 * Sd2) / v);
	//cout << setw(55) << left << "Pooled Standard Deviation" << "=  " << sp << "\n";
	// t-statistic:
	double t_stat = (Sm1 - Sm2) / (sp * sqrt(1.0 / Sn1 + 1.0 / Sn2));
	//cout << setw(55) << left << "T Statistic" << "=  " << t_stat << "\n";
	//
	// Define our distribution, and get the probability:
	//
	students_t dist(v);
	double q = cdf(complement(dist, fabs(t_stat)));
	if(q < alpha / 2)
		return 1;
	else
		return 0;
}

int two_samples_t_test_unequal_sd(
		double Sm1,   // Sm1 = Sample Mean 1.
		double Sd1,   // Sd1 = Sample Standard Deviation 1.
		unsigned Sn1,   // Sn1 = Sample Size 1.
		double Sm2,   // Sm2 = Sample Mean 2.
		double Sd2,   // Sd2 = Sample Standard Deviation 2.
		unsigned Sn2,   // Sn2 = Sample Size 2.
		double alpha)   // alpha = Significance Level.
{
	// A Students t test applied to two sets of data.
	// We are testing the null hypothesis that the two
	// samples have the same mean and 
	// that any difference is due to chance.
	// See http://www.itl.nist.gov/div898/handbook/eda/section3/eda353.htm
	//
	using namespace std;
	using boost::math::students_t;

	// Print header:
	//cout <<
	//   "_________________________________________________\n"
	//   "Student t test for two samples (unequal variances)\n"
	//   "_________________________________________________\n";
	//cout << setprecision(5);
	//cout << setw(55) << left << "Number of Observations (Sample 1)" << "=  " << Sn1 << "\n";
	//cout << setw(55) << left << "Sample 1 Mean" << "=  " << Sm1 << "\n";
	//cout << setw(55) << left << "Sample 1 Standard Deviation" << "=  " << Sd1 << "\n";
	//cout << setw(55) << left << "Number of Observations (Sample 2)" << "=  " << Sn2 << "\n";
	//cout << setw(55) << left << "Sample 2 Mean" << "=  " << Sm2 << "\n";
	//cout << setw(55) << left << "Sample 2 Standard Deviation" << "=  " << Sd2 << "\n";
	//
	// Now we can calculate and output some stats:
	//
	// Degrees of freedom:
	double v = Sd1 * Sd1 / Sn1 + Sd2 * Sd2 / Sn2;
	v *= v;
	double t1 = Sd1 * Sd1 / Sn1;
	t1 *= t1;
	t1 /=  (Sn1 - 1);
	double t2 = Sd2 * Sd2 / Sn2;
	t2 *= t2;
	t2 /= (Sn2 - 1);
	v /= (t1 + t2);
	//cout << setw(55) << left << "Degrees of Freedom" << "=  " << v << "\n";
	// t-statistic:
	double t_stat = (Sm1 - Sm2) / sqrt(Sd1 * Sd1 / Sn1 + Sd2 * Sd2 / Sn2);
	//cout << setw(55) << left << "T Statistic" << "=  " << t_stat << "\n";
	//
	// Define our distribution, and get the probability:
	//
	students_t dist(v);
	double q = cdf(complement(dist, fabs(t_stat)));
	//cout <<"p-value : " << setprecision(3) << scientific << 2 * q << "\t";
	//cout <<"alpha : " << setprecision(4) << fixed << alpha << "\t";
	if(fabs(2*q) < alpha){
		return 1;
	}else{
		return 0;
		//cout << "== " ;
	}
	//cout<<endl;
}
