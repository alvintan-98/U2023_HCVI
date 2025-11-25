//
// main for tracerCal
//
#include <iostream>
#include <fstream>
#include <sstream>
#include <assert.h>
#include "TC_calInterface.h"

using namespace std;

int
main( int argc, char *argv[])
{	
#ifdef CSC_BENCHMARK_EN
	double	cal_rate = 0;
	double	rate = 0;
	double	offset = 0;
	double 	stdDev = 0;

	TC_calInterface	myCal;

	//
	// calibration
	//
	cal_rate = myCal.cal();
	if( cal_rate <= 0 )
	{
		cout << "\nERROR: tracerCal fails with cal_rate of " << cal_rate << "\n";
		return( -1 );
	}

	//
	// recheck cals
	//
	rate = myCal.getRate();
	offset = myCal.getOffset();
	stdDev = myCal.getStdDev();

	cout << "TRACERCAL_RATE: " << rate << "\n";
	cout << "TRACERCAL_OFFSET: " << offset << "\n";
	cout << "TRACERCAL_STD_DEV: " << stdDev << "\n";

	return( 0 );
#else
	cout << "\nERROR: built without using the benchmark target\n";

	return( -1 );
#endif
}
