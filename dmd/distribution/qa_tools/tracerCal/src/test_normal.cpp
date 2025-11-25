//
// main for tracerCal
//
#include <iostream>
#include <fstream>
#include <sstream>
#include <assert.h>
#include <math.h>
#include <string.h>
#include <unistd.h>
#include "CSCTracer.h"
#include "test.h"

using namespace std;

const long NUM_LOOPS = 1000;

int
main( int argc, char *argv[])
{
	double	results[ NUM_LOOPS ];
	char	testName[ 1000 ];
	int	i;
	double	total = 0;
	double  std_dev = 0;
	double	average = 0;
	double  variance = 0;
	double	sq_sum = 0;

	CSC_BENCHMARK_CREATE( test_normal, "test_normal" );
	CSC_BENCHMARK_NORMALIZE( test_normal, CPU_SPEED );

	for( i=0 ; i<NUM_LOOPS ; i++ )
	{
		//sprintf( testName, "test_%i", i );
		usleep( 1 );
		CSC_BENCHMARK_START( test_normal, "TRACER_TEST", testName );
		results[ i ] = CSC_BENCHMARK_END( test_normal, "TRACER_TEST", testName, false );
		//cout << results[ i ] << endl;
		usleep( 1 );
	}

	//
	// calculate average
	//
	for( i=0 ; i<NUM_LOOPS ; i++ )
	{
		total += results[ i ];
	}
	average = total/NUM_LOOPS;
	//
	// calculate std dev
	//
	for( i=0 ; i<NUM_LOOPS ; i++ )
	{
		sq_sum = ( results[ i ] - average ) * ( results[ i ] - average );
	}
	variance = sq_sum/NUM_LOOPS;
	std_dev = sqrt( variance );

	cout << "std_dev = " << std_dev << endl;

	return( 0 );
}
