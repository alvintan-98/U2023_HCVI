//
// main
//
#include <iostream>
#include <fstream>
#include <string.h>
#include "IT_ProfileReaderInterface.h"

using namespace std;

int
main( int argc, char*argv[])
{
	//
	// status return 0 = pass
	// status return 1 = fail
	//
	const int	PASS = 0;
	const int	FAIL = 1;
	const int	NUM_TESTS = 4;
	int	status = PASS;
	int	i = 0;
	const char	*char_ptr = NULL;
	IT_ProfileReaderInterface	*pri = NULL;
	ofstream	fout_good( "good.prf" );
	ofstream	fout_bad_data( "bad_data.prf" );
	ofstream	fout_bad_tokens( "bad_tokens.prf" );

	char	*test_tokens[ NUM_TESTS ] =
	{
		"TEST_1",
		"TEST_2",
		"TEST_3",
		"TEST_4"
	};

	char 	*test_names[ NUM_TESTS ] =
	{
		"pass",
		"fail",
		"seg_fault",
		"verbose"
	};

	cout << "Starting UT_ProfileReader" << endl;

	try
	{	
		//
		// first, write the profiles to use
		// (1) Good profile
		// (2) bad profile, tokens but no data
		// (3) bad profile, no tokens or data
		//
		fout_good << "NUM_TESTS\t\t" << NUM_TESTS << endl;
		fout_good << "LOGFILE_NAME\t\tgood.log" << endl;
		fout_good << "VERBOSE_MODE\t\tfalse" << endl;
		for( i=0 ; i<NUM_TESTS ; i++ )
		{
			fout_good << test_tokens[ i ] << "\t\t" << test_names[ i ] << endl;
		}
		fout_good.close();

		fout_bad_data << "NUM_TESTS\t\tjunk" << endl;
		fout_bad_data << "LOGFILE_NAME" << endl;
		fout_bad_data << "VERBOSE_MODE\t\t4" << endl;
		fout_bad_data << "TEST_1" << endl;
		fout_bad_data.close(); 
	
		fout_bad_tokens  << "NUM_TESTS_JUNK\t\t" << NUM_TESTS << endl;
		fout_bad_tokens  << "LOGFILE_NAME_JUNK\t\tgood.log" << endl;
		fout_bad_tokens  << "VERBOSE_MODE_JUNK\t\tfalse" << endl;
		fout_bad_tokens  << "TEST_1_JUNK\t\tpass" << endl;
		fout_bad_tokens.close();

		//
		// construct object
		//
		if( status == PASS )
		{
			pri = new( IT_ProfileReaderInterface );
			cout << "constructor ";
			if( pri == NULL )
			{
				cout << "fails" << endl;
				status = FAIL;
			}
			else
			{
				cout << "passes" << endl;
			}
		}

		// ==> GOOD PROFILE, good data <==
		cout << endl;
		cout << "Testing profile with good data" << endl;
		cout << "==============================" << endl;
		//
		// set profile name
		//
		if( status == PASS )
		{
			cout << "SetProfileName() ";
			if( pri->SetProfileName( "good.prf" ) == true )
			{
				cout << "passes" << endl;
			}
			else
			{
				cout << "fails" << endl;
				status = FAIL;
			}
		}

		//
		// get number of tests
		//
		if( status == PASS )
		{
			cout << "GetNumTests() ";
			if( pri->GetNumTests() == NUM_TESTS )
			{
				cout << "passes" << endl;
			}
			else
			{
				cout << "fails" << endl;
				status = FAIL;
			}
		}

		//
		// get test by index number
		//
		for( i=0 ; i<NUM_TESTS && status==PASS ; i++ )
		{
			cout << "GetTestName() for index '" << i << "' ";
			char_ptr = pri->GetTestName( i+1 );
			if( char_ptr != NULL && strcmp( char_ptr, test_names[ i ]) == 0 )
			{
				cout << "passes" << endl;
			}
			else
			{
				cout << "fails" << endl;
				status = FAIL;
			}
		}
		
		//
		// get log file name
		//
		if( status == PASS )
		{
			cout << "GetLogfileName() ";
			char_ptr = pri->GetLogfileName();
			if( char_ptr != NULL && strcmp( "good.log", char_ptr ) == 0 )
			{
				cout << "passes" << endl;
			}
			else
			{
				cout << "fails" << endl;
				status = FAIL;
			}
		}

		// 
		// get verbose mode
		//
		if( status == PASS )
		{
			cout << "GetVerboseMode() ";
			if( pri->GetVerboseMode() == false )
			{
				cout << "passes" << endl;
			}
			else
			{
				cout << "fails" << endl;
				status = FAIL;
			}
		}
		
		//
		// get test with negative index and 
		// index too high
		//
		if( status == PASS )
		{
			cout << "GetTestName() for index '1000' ";
			char_ptr = pri->GetTestName( 1000 );
			if( char_ptr == NULL )
			{
				cout << "passes" << endl;
			}
			else
			{
				cout << "fails" << endl;
				status = FAIL;
			}
		}

		if( status == PASS )
		{
			cout << "GetTestName() for index '-1000' ";
			char_ptr = pri->GetTestName( -1000 );
			if( char_ptr == NULL )
			{
				cout << "passes" << endl;
			}
			else
			{
				cout << "fails" << endl;
				status = FAIL;
			}
		}

		//
		// set profile name
		// 
		if( status == PASS )
		{
			cout << endl;
			cout << "Testing profile with bad data" << endl;
			cout << "=============================" << endl;
			// ==> BAD PROFILE, tokens but no data <==
			cout << "SetProfileName() ";
			if( pri->SetProfileName( "bad_data.prf" ) == true )
			{
				cout << "passes" << endl;
			}
			else
			{
				cout << "fails" << endl;
				status = FAIL;
			}
		}

		//
		// number of tests
		//
		if( status == PASS )
		{
			cout << "GetNumTests() ";
			if( pri->GetNumTests() == 0 )
			{
				cout << "passes";
			}
			else
			{
				cout << "fails";
				status = FAIL;
			}
		}


		//
		// test by index number
		//
		if( status == PASS )
		{
			cout << "GetTestName() for index '1' ";
			char_ptr = pri->GetTestName( 1 );
			if( char_ptr == NULL )
			{
				cout << "passes" << endl;
			}
			else
			{
				cout << "fails" << endl;
				status = FAIL;
			}
		}

		// 
		// log file name
		//
		if( status == PASS )
		{
			cout << "GetLogfileName() ";
			char_ptr = pri->GetLogfileName();
			if( char_ptr == NULL )
			{
				cout << "passes" << endl;
			}
			else
			{
				cout << "fails" << endl;
				status = FAIL;
			}
		}

		//
		// verbose mode
		// default is true
		//
		if( status == PASS )
		{
			cout << "GetVerboseMode() ";
			if( pri->GetVerboseMode() == true )
			{
				cout << "passes" << endl;
			}
			else
			{
				cout << "fails" << endl;
				status = FAIL;
			}
		}

		//
		// set profile name
		//
		if( status == PASS )
		{
			// ==> BAD PROFILE, no tokens <==
			cout << endl;
			cout << "Testing profile with bad tokens" << endl;
			cout << "===============================" << endl;
			cout << "SetProfileName() ";
			if( pri->SetProfileName( "bad_tokens.prf" ) == true )
			{
				cout << "passes" << endl;
			}
			else
			{
				cout << "fails" << endl;
				status = FAIL;
			}
		}

		//
		// number of tests
		//
		if( status == PASS )
		{
			cout << "GetNumTests() ";
			if( pri->GetNumTests() == 0 )
			{
				cout << "passes";
			}
			else
			{
				cout << "fails";
				status = FAIL;
			}
		}

		//
		// test by index number
		//
		if( status == PASS )
		{
			cout << "GetTestName() for index '1' ";
			char_ptr = pri->GetTestName( 1 );
			if( char_ptr == NULL )
			{
				cout << "passes" << endl;
			}
			else
			{
				cout << "fails" << endl;
				status = FAIL;
			}
		}

		// 
		// log file name
		//
		if( status == PASS )
		{
			cout << "GetLogfileName() ";
			char_ptr = pri->GetLogfileName();
			if( char_ptr == NULL )
			{
				cout << "passes" << endl;
			}
			else
			{
				cout << "fails" << endl;
				status = FAIL;
			}
		}

		//
		// verbose mode
		// default is true
		//
		if( status == PASS )
		{
			cout << "GetVerboseMode() ";
			if( pri->GetVerboseMode() == true )
			{
				cout << "passes" << endl;
			}
			else
			{
				cout << "fails" << endl;
				status = FAIL;
			}
		}

		//
		// set profile name
		//
		if( status == PASS )
		{
			// ==> NON-EXISTENT PROFILE <==
			cout << endl;
			cout << "Testing profile with non-existent name" << endl;
			cout << "======================================" << endl;
			cout << "SetProfileName() ";
			if( pri->SetProfileName( "junkyty_junk_junk.prf" ) != true )
			{
				cout << "passes" << endl;
			}
			else
			{
				cout << "fails" << endl;
				status = FAIL;
			}
		}

		//
		// destroy object
		//
		delete( pri );
	}
	catch( ... )
	{
		cout << "Exception caught in main" << endl;
		status = FAIL;
	}

	cout << endl;
	if( status == 0 )
	{
		cout << "==> UT_ProfileReader Passes <==" << endl;
	}
	else
	{
		cout << "==> UT_ProfileReader Fails <==" << endl;
	}

	return( status );
}
