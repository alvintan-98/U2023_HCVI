#include <iostream>
#include <fstream>
#include <string.h>
#include "XW_Interface.h"

using namespace std;

int 
main( int argc, char *argv[])
{
	int result = -1;
	int interpretedResult = -1;
	float benchmark = -1;
	float compareValue = 42;  // fail value
	char benchString[ 1000 ];
	char compString[ 1000 ];

	//
	// path and name of executable
	// start path with './'
	//
	char *pathName = "$DMD/../distribution/qa_tools/benchmark_tests/scripts/sysMark_dsc.csh omni.stil";

	if( pathName == 0 || strcmp( pathName, "" ) == 0 )
	{
		cout << "Bad path/filename for the executable: " << __LINE__ << __FILE__ << endl;
		return( 1 );
	}
	
	result = system( pathName );
	
	//
	// check for 0
	//
	// this is the only place that pass should show up
	//
	if( result == 0 )
	{
		ifstream finput( "dsc_benchmark" );
		if( finput == 0 )
		{
			cout << "missing dsc benchmark file " << __LINE__ << __FILE__ << endl;
			return( 1 );
		}

		//
		// get rid of leading phrase "Benchmark time = "
		//
		char myString[ 100 ];
		finput >> myString >> myString >> myString >> benchmark;
		finput.close();

		sprintf( benchString, "%f", benchmark );

		//
		// compareValue = -1 means it is not used, everything passes
		//
		XW_Interface *con = new XW_Interface ( "UNUSED 1", "UNUSED 2" );
		con->DataSetName( "Stil Compiler Benchmark" );
		if( compareValue >= 0 )
		{
			sprintf( compString, "Uses Omni patterns, Fail value = %f", compareValue );
			con->DataSetComments( compString );
			con->DataSetValue( benchString );
			con->BenchmarkValue( benchString );
			if( benchmark < compareValue )
			{
				con->ExitCondition( "0" );
				con->Write( "benchmark.xml" );
				delete( con );
				return( 0 );
			}
			else
			{
				con->ExitCondition( "1" );
				con->Write( "benchmark.xml" );
				delete( con );
				return( 1 );
			}
		}
		else
		{
			con->DataSetComments( "No compare value, all values pass" );
			con->DataSetValue( benchString );
			con->BenchmarkValue( benchString );
			con->ExitCondition( "benchmark passes" );
			con->Write( "benchmark.xml" );
			delete( con );
			return( 0 );
		}
	}

	//
	// reach here, we have failed
	//
	cout << "A problem occured during the running of the benchmark program: ";
	cout << __LINE__ << __FILE__ << endl; 
    
	return( 1 );
}

