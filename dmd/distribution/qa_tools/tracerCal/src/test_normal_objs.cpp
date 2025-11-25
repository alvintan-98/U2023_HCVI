//
// main for tracerCal
//
#include <iostream>
#include <fstream>
#include <sstream>
#include <assert.h>
#include <unistd.h>
#include "CSCTracer.h"
#include "test.h"

using namespace std;

const long NUM_OBJS = 1000;

int
main( int argc, char *argv[])
{
	CSCTracer	*tracer_array[ NUM_OBJS ];
	int	i = 0;
	char	temp[ 1000 ];
	double  results[ NUM_OBJS ];
	double  total = 0;
        double  std_dev = 0;
        double  average = 0;
        double  variance = 0;
        double  sq_sum = 0;
	
	//
	// create tracers
	//
	for( i=0 ; i<NUM_OBJS ; i++ )
	{
		sprintf( temp, "obj_%i", i );
		tracer_array[ i ] = new( CSCTracer )( temp );
		( tracer_array[ i ])->Normalize( CPU_SPEED );
	}

	//
	// do the test
	//
	for( i=0 ; i<NUM_OBJS ; i++ )
	{
		sprintf( temp, "test_obj_%i", i );
		usleep( 1 );
		( tracer_array[ i ])->TimeStart( "TRACER_TEST", temp );
		results[ i ] = ( tracer_array[ i ])->TimeEnd( "TRACER_TEST", temp, false );
	}

	//
	// destroy tracers
	//
	for( i=0 ; i<NUM_OBJS ; i++ )
	{
		delete( tracer_array[ i ]);
	}

	//
	// calculate average
	//
	for( i=0 ; i<NUM_OBJS ; i++ )
	{
		total += results[ i ];
	}
	average = total/NUM_OBJS;

	//
	// calculate std dev
	//
	for( i=0 ; i<NUM_OBJS ; i++ )
	{
		sq_sum = ( results[ i ] - average ) * ( results[ i ] - average );
	}
	variance = sq_sum/NUM_OBJS;
	std_dev = sqrt( variance );

	cout << "std_dev = " << std_dev << endl;

#if 0
	CSC_BENCHMARK_CREATE( test1, "test1", CPU_SPEED );
	CSC_BENCHMARK_CREATE( test2, "test2", CPU_SPEED );
	CSC_BENCHMARK_CREATE( test3, "test3", CPU_SPEED );
	CSC_BENCHMARK_CREATE( test4, "test4", CPU_SPEED );
	CSC_BENCHMARK_CREATE( test5, "test5", CPU_SPEED );
	CSC_BENCHMARK_CREATE( test6, "test6", CPU_SPEED );
	CSC_BENCHMARK_CREATE( test7, "test7", CPU_SPEED );
	CSC_BENCHMARK_CREATE( test8, "test8", CPU_SPEED );
	CSC_BENCHMARK_CREATE( test9, "test9", CPU_SPEED );
	CSC_BENCHMARK_CREATE( test10, "test10", CPU_SPEED );
	
	CSC_BENCHMARK_START( test1, "TRACER_TEST", "START_1" );
	CSC_BENCHMARK_END( test1, "TRACER_TEST", "END_1", true );
	usleep( 1 );
	CSC_BENCHMARK_START( test1, "TRACER_TEST", "START_1" );
	CSC_BENCHMARK_END( test1, "TRACER_TEST", "END_1", true );
	usleep( 1 );
	
	CSC_BENCHMARK_START( test2, "TRACER_TEST", "START_2" );
	CSC_BENCHMARK_END( test2, "TRACER_TEST", "END_2", true );
	usleep( 1 );
	CSC_BENCHMARK_START( test2, "TRACER_TEST", "START_2" );
	CSC_BENCHMARK_END( test2, "TRACER_TEST", "END_2", true );
	usleep( 1 );
	
	CSC_BENCHMARK_START( test3, "TRACER_TEST", "START_3" );
	CSC_BENCHMARK_END( test3, "TRACER_TEST", "END_3", true );
	usleep( 1 );
	CSC_BENCHMARK_START( test3, "TRACER_TEST", "START_3" );
	CSC_BENCHMARK_END( test3, "TRACER_TEST", "END_3", true );
	usleep( 1 );
	
	CSC_BENCHMARK_START( test4, "TRACER_TEST", "START_4" );
	CSC_BENCHMARK_END( test4, "TRACER_TEST", "END_4", true );
	usleep( 1 );
	CSC_BENCHMARK_START( test4, "TRACER_TEST", "START_4" );
	CSC_BENCHMARK_END( test4, "TRACER_TEST", "END_4", true );
	usleep( 1 );
	
	CSC_BENCHMARK_START( test5, "TRACER_TEST", "START_5" );
	CSC_BENCHMARK_END( test5, "TRACER_TEST", "END_5", true );
	usleep( 1 );
	CSC_BENCHMARK_START( test5, "TRACER_TEST", "START_5" );
	CSC_BENCHMARK_END( test5, "TRACER_TEST", "END_5", true );
	usleep( 1 );
	
	CSC_BENCHMARK_START( test6, "TRACER_TEST", "START_6" );
	CSC_BENCHMARK_END( test6, "TRACER_TEST", "END_6", true );
	usleep( 1 );
	CSC_BENCHMARK_START( test6, "TRACER_TEST", "START_6" );
	CSC_BENCHMARK_END( test6, "TRACER_TEST", "END_6", true );
	usleep( 1 );
	
	CSC_BENCHMARK_START( test7, "TRACER_TEST", "START_7" );
	CSC_BENCHMARK_END( test7, "TRACER_TEST", "END_7", true );
	usleep( 1 );
	CSC_BENCHMARK_START( test7, "TRACER_TEST", "START_7" );
	CSC_BENCHMARK_END( test7, "TRACER_TEST", "END_7", true );
	usleep( 1 );
	
	CSC_BENCHMARK_START( test8, "TRACER_TEST", "START_8" );
	CSC_BENCHMARK_END( test8, "TRACER_TEST", "END_8", true );
	usleep( 1 );
	CSC_BENCHMARK_START( test8, "TRACER_TEST", "START_8" );
	CSC_BENCHMARK_END( test8, "TRACER_TEST", "END_8", true );
	usleep( 1 );
	
	CSC_BENCHMARK_START( test9, "TRACER_TEST", "START_9" );
	CSC_BENCHMARK_END( test9, "TRACER_TEST", "END_9", true );
	usleep( 1 );
	CSC_BENCHMARK_START( test9, "TRACER_TEST", "START_9" );
	CSC_BENCHMARK_END( test9, "TRACER_TEST", "END_9", true );
	usleep( 1 );
	
	CSC_BENCHMARK_START( test10, "TRACER_TEST", "START_10" );
	CSC_BENCHMARK_END( test10, "TRACER_TEST", "END_10", true );
	usleep( 1 );
	CSC_BENCHMARK_START( test10, "TRACER_TEST", "START_10" );
	CSC_BENCHMARK_END( test10, "TRACER_TEST", "END_10", true );
#endif	
	return( 0 );
}
