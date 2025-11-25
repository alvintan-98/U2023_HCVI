//
// main for tracerCal
//
#include <iostream>
#include <fstream>
#include <sstream>
#include <assert.h>
#include <string.h>
#include <math.h>
#include <sys/time.h>
#include <sys/times.h>
#include <unistd.h>
#include "CSCTracer.h"
#include "test.h"

using namespace std;

const long NUM_LOOPS = 1000;

int
main( int argc, char *argv[])
{
	int	i;
	int	j;
	struct timeval	start;
	struct timeval 	end;
	double	interval;
	
	double  results[ NUM_LOOPS ];
	double  total = 0;
        double  std_dev = 0;
        double  average = 0;
        double  variance = 0;
        double  sq_sum = 0;
					
	//
	// to elminate overhead with first use of gettimeofday
	//
	//gettimeofday( &start, 0 );
	//gettimeofday( &end, 0 );

	//for( i=0 ; i<10 ; i++ )
	for( i=0 ; i<NUM_LOOPS ; i++ )
	{
		//cout << "Empty loops = " << i*100 << endl;
		gettimeofday( &start, 0 );
		//
		// empty loops for timing
		//
		//for( j=0 ; j<(100*i) ; j++ );
		for( j=0 ; j<(1000) ; j++ );
		gettimeofday( &end, 0 );
		
		interval = ( double )( end.tv_sec - start.tv_sec ) + ( double )( end.tv_usec - start.tv_usec )/( double )( 1000000 );
		cout << /*"gettimeofday() method, interval = " <<*/ interval << endl;
		results [ i ] = interval;
		//cout << endl;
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


#if 0
	//
	// first start is to create object only
	//
	CSC_BENCHMARK_CREATE( test_gettimeofday, "test_gettimeofday", CPU_SPEED );
	
	for( i=0 ; i<10 ; i++ )
	{
		cout << "Empty loops = " << i*100 << endl;
		cout << "Tracer array method, ";
		
		CSC_BENCHMARK_START_ORD( test_gettimeofday, 0 );
		//
		// empty loops for timing
		//
		for( j=0 ; j<(100*i) ; j++ );
		CSC_BENCHMARK_END_ORD( test_gettimeofday, 0, false );
		cout << endl;
		usleep( 1 );
	}
#endif
	return( 0 );
}
