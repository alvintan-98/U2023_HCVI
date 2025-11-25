//
// main for tracerCal
//
#include <iostream>
#include <fstream>
#include <sstream>
#include <assert.h>
#include <string.h>
#include <math.h>
#include <unistd.h>
#include "CSCTracer.h"
#include "test.h"

using namespace std;

const long NUM_LOOPS = 1000;

int
main( int argc, char *argv[])
{
	char	timerName[ 1000 ];
	int	i;
	double  results[ NUM_LOOPS ];
	double  total = 0;
        double  std_dev = 0;
        double  average = 0;
        double  variance = 0;
        double  sq_sum = 0;

	CSC_BENCHMARK_CREATE( test_normal, "test_normal" );
	CSC_BENCHMARK_NORMALIZE( test_normal, CPU_SPEED );

	for( i=0 ; i<100 ; i++ )
	{
		//sprintf( timerName, "timer_%i", i );
		usleep( 1 );
		CSC_BENCHMARK_START( test_normal, timerName, "start" );
		results[ i ] = CSC_BENCHMARK_END( test_normal, timerName, "end", false );
		//cout << results[ i ] << endl;
		usleep( 1 );
	}

	//
	// calculate average
	//
	for( i=0 ; i<NUM_LOOPS ; i++ )
        {
                total += results[ i ];
		//cout << "results[" << i << "] = " << results[ i ] << " total = " << total << endl;
        }
        average = total/NUM_LOOPS;
	//cout << "average = " << average << endl;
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
