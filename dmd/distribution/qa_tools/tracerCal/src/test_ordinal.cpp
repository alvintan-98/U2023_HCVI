//
//   Revision Information:
//
//   $Revision: $
//   $Date:    $
//   $Author:  $
//
//****************************************************************************
//
//   $Workfile: test_ordinal.cpp $ 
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
#include <math.h>
#include <assert.h>
#include <string.h>
#include <unistd.h>
#include "CSCTracer.h"
#include "test.h"

using namespace std;

const long NUM_LOOPS = 1000;

int
main( int argc, char *argv[])
{
	int	i;
	double  results[ NUM_LOOPS ];
	double  total = 0;
        double  std_dev = 0;
        double  average = 0;
        double  variance = 0;
        double  sq_sum = 0;

	CSC_BENCHMARK_CREATE( test_ordinal, "test_ordinal" );
        CSC_BENCHMARK_NORMALIZE( test_ordinal, CPU_SPEED );

	for( i=0 ; i<NUM_LOOPS ; i++ )
	{
		CSC_BENCHMARK_START_ORD( test_ordinal, i );
		results[ i ] = CSC_BENCHMARK_END_ORD( test_ordinal, i, true );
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
