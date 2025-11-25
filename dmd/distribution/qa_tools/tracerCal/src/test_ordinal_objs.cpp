//****************************************************************************
//
//   Revision Information:
//
//   $Revision: $
//   $Date:    $
//   $Author:  $
//
//****************************************************************************
//
//   $Workfile: test_ordinal_objs.cpp $ 
//
//=============================================================================
//
//   Copyright(c) Credence Systems Inc., 2004
//
//   Version:        1.0
//
//   Date:           02/27/2004
//
//   Author:         D. Hoskin
//
//   Description:    Apps to test & evaluate CSCTracer ordinal timmers
//
//
//=============================================================================
//
//   Change log:
//
//   Date     Rev ID.      Author  Description
//   -------- ----------   ------  --------------------------------------------
//
//
//=============================================================================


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
		usleep( 1 );
		( tracer_array[ i ])->TimeStart( (unsigned int)0 );
		results[ i ] = ( tracer_array[ i ])->TimeEnd( 0, false );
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
	
	CSC_BENCHMARK_START_ORD( test1, 1 );
	CSC_BENCHMARK_END_ORD( test1, 1, true );
	usleep( 1 );
	CSC_BENCHMARK_START_ORD( test1, 1 );
	CSC_BENCHMARK_END_ORD( test1, 1, true );
	usleep( 1 );
	
	CSC_BENCHMARK_START_ORD( test2, 2 );
	CSC_BENCHMARK_END_ORD( test2, 2, true );
	usleep( 1 );
	CSC_BENCHMARK_START_ORD( test2, 2 );
	CSC_BENCHMARK_END_ORD( test2, 2, true );
	usleep( 1 );
	
	CSC_BENCHMARK_START_ORD( test3, 3 );
	CSC_BENCHMARK_END_ORD( test3, 3, true );
	usleep( 1 );
	CSC_BENCHMARK_START_ORD( test3, 3 );
	CSC_BENCHMARK_END_ORD( test3, 3, true );
	usleep( 1 );
	
	CSC_BENCHMARK_START_ORD( test4, 4 );
	CSC_BENCHMARK_END_ORD( test4, 4, true );
	usleep( 1 );
	CSC_BENCHMARK_START_ORD( test4, 4 );
	CSC_BENCHMARK_END_ORD( test4, 4, true );
	usleep( 1 );
	
	CSC_BENCHMARK_START_ORD( test5, 5 );
	CSC_BENCHMARK_END_ORD( test5, 5, true );
	usleep( 1 );
	CSC_BENCHMARK_START_ORD( test5, 5 );
	CSC_BENCHMARK_END_ORD( test5, 5, true );
	usleep( 1 );
	
	CSC_BENCHMARK_START_ORD( test6, 6 );
	CSC_BENCHMARK_END_ORD( test6, 6, true );
	usleep( 1 );
	CSC_BENCHMARK_START_ORD( test6, 6 );
	CSC_BENCHMARK_END_ORD( test6, 6, true );
	usleep( 1 );
	
	CSC_BENCHMARK_START_ORD( test7, 7 );
	CSC_BENCHMARK_END_ORD( test7, 7, true );
	usleep( 1 );
	CSC_BENCHMARK_START_ORD( test7, 7 );
	CSC_BENCHMARK_END_ORD( test7, 7, true );
	usleep( 1 );
	
	CSC_BENCHMARK_START_ORD( test8, 8 );
	CSC_BENCHMARK_END_ORD( test8, 8, true );
	usleep( 1 );
	CSC_BENCHMARK_START_ORD( test8, 8 );
	CSC_BENCHMARK_END_ORD( test8, 8, true );
	usleep( 1 );
	
	CSC_BENCHMARK_START_ORD( test9, 9 );
	CSC_BENCHMARK_END_ORD( test9, 9, true );
	usleep( 1 );
	CSC_BENCHMARK_START_ORD( test9, 9 );
	CSC_BENCHMARK_END_ORD( test9, 9, true );
	usleep( 1 );
	
	CSC_BENCHMARK_START_ORD( test10, 10 );
	CSC_BENCHMARK_END_ORD( test10, 10, true );
	usleep( 1 );
	CSC_BENCHMARK_START_ORD( test10, 10 );
	CSC_BENCHMARK_END_ORD( test10, 10, true );
#endif
	return( 0 );
}
