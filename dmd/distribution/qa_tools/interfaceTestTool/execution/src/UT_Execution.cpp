//
// main
//
#include <iostream>
#include <fstream>
#include <sstream>
#include <string.h>
#include <time.h>
#include "IT_ExecutionInterface.h"
#include "IT_ExecutionController.h"	// expect results file name
#include "IT_StateTableController.h"	// file #defines
#include "Test_Defs.h"

#define PASS 0
#define FAIL 1

using namespace std;

int
main( int argc, char*argv[])
{
	int 	status	= PASS;
	int	i = 0;
	IT_ExecutionInterface	*itt = NULL;
	char	*pattern_name = "ut_e.pat";
	char	*link_messages = "link_messages";
	char 	*restart_messages = "restart_messages";
	
	char	*file_path = "${DMD}/../distribution/qa_tools/interfaceTestTool/execution/files";
	char	temp[ 1000 ];

	//
	// values to setup the state table files
	//
	char	*ctrl_start = "FT_SF_NoStr_2\tfalse\tfalse";
	char    *test_results_start[] =
	{
		"1\tFT_SF_NoStr_1\tIT_PASS",
		NULL
	};
	//
	// what the state tables should be initialized to
	//
	char	*ctrl_init = "no_test\tfalse\ttrue";
	char	*test_results_init[] =
	{
		"0\tTEST\tRESULTS",
		NULL
	};
	char	*fail_messages[] =
	{
		"invalid spawn",
		"segmentation",
		"Abort",
		"exception",
		NULL
	};

	try
	{
		//
		// check for DMD_TESTER_MODE
		//
		if( getenv( "DMD_TESTER_MODE" ) == NULL
			|| strcmp( "offline", getenv( "DMD_TESTER_MODE" )) != 0
			&& strcmp( "online", getenv( "DMD_TESTER_MODE" )) != 0
			&& strcmp( "simulation", getenv( "DMD_TESTER_MODE" )) != 0 )
		{
			cout << "DMD_TESTER_MODE not set" << endl;
			cout << "It must be 'online', 'offline', or 'simulation'" << endl;
			status = FAIL;
			return( status );
		}

		sprintf( temp, "rm -f %s", CTRL_FILE );
		system( temp );
		sprintf( temp, "rm -f %s", TEST_RESULTS );
		system( temp );

		//
		// create initial state table files
		//
		if( status == PASS )
		{
			ofstream	ctrl_file_start( CTRL_FILE );
			ctrl_file_start << ctrl_start << endl;
			ctrl_file_start.close();

			ofstream	test_results_file_start( TEST_RESULTS);
			i = 0;
			while( test_results_start[ i ] != NULL )
			{
				test_results_file_start << test_results_start[ i ];
				i++;
			}
			test_results_file_start.close();
		}

		// 
		// check constructor
		//
		if( status == PASS )
		{
			cout << "testing the constructor ";
#if DEBUG_FLAVOR == d
			itt = new( IT_ExecutionInterface )( "${DMD}/../distribution/qa_tools/interfaceTestTool/execution/files/ut_e_d.job" );
#else
			itt = new( IT_ExecutionInterface )( "${DMD}/../distribution/qa_tools/interfaceTestTool/execution/files/ut_e.job" );
#endif
		}
		if( itt == NULL )
		{
			cout << "fails" << endl;
			status = FAIL;
		}
		else
		{
			cout << "passes" << endl;
		}
		//
		// check that the state files are deleted by the constructor
		//
		if( status == PASS )
		{
			cout << "testing the state table ctrl initialization file existence ";
			ifstream	ctrl_file_init( CTRL_FILE );
			if( ctrl_file_init.is_open() == false )
			{
				cout << "fails" << endl;
				status = FAIL;
			}
			else
			{
				cout << "passes" << endl;

				cout << "testing ctrl file contents ";
				ctrl_file_init.getline( temp, 100 );

				if( strcmp( temp, ctrl_init ) != 0 )
				{
					cout << "fails" << endl;
					status = FAIL;
					cout << "should be '" << ctrl_init << "' but was '" << temp << "'" << endl;
				}
				else
				{
					cout << "passes with '" << temp << "'" << endl;
				}
				ctrl_file_init.close();
			}
		}

		if( status == PASS )
		{
			cout << "testing the state table test results file existence ";
			ifstream	test_results_file_init( TEST_RESULTS );
			if( test_results_file_init.is_open() == false )
			{
				cout << "fails" << endl;
				status = FAIL;
			}
			else
			{
				cout << "passes" << endl;

				cout << "testing test results file contents ";
				test_results_file_init.getline( temp, 100 );

				if( strcmp( temp, test_results_init[ 0 ]) != 0 )
				{
					cout << "fails" << endl;
					status = FAIL;
					cout << "should be '" << test_results_init[ 0 ] << "' but was '" << temp << "'" << endl;
				}
				else
				{
					cout << "passes with " << temp << endl;
				}
				test_results_file_init.close();
			}
		}

		//
		// check that error messages are correct
		//
		i = 0;
		cout << "checking expect() fail messages" << endl;
		while( status == PASS && fail_messages[ i ] != NULL && itt->GetFailMessage( i ) != NULL )
		{
			if( strcmp( fail_messages[ i ], itt->GetFailMessage( i )) != 0 )
			{
				cout << "fail, expected '" << fail_messages[ i ] << "' got '";
			        cout << itt->GetFailMessage( i ) << "'" << endl;
				status = FAIL;
			}
			else
			{
				cout << "pass, found '" << fail_messages[ i ] << "'" << endl;
			}
			i++;
		}
		if( status == PASS )
		{
			if( fail_messages[ i ] != NULL )
			{
				cout << "fail, missing '" << fail_messages[ i ] << "'" << endl;
				status = FAIL;
			}
			else if( itt->GetFailMessage( i ) != NULL )
			{
				cout << "fail, extra '" << itt->GetFailMessage( i ) << "'" << endl;
				status = FAIL;
			}
		}
		
		//
		// check pattern compile
		// divert cout buffer and read message from dsc
		//
		if( status == PASS )
		{
			sprintf( temp, "rm -rf %s/%s", file_path, pattern_name );
			cout << "removing " << temp << endl;
			system( temp );

			sprintf( temp, "rm -rf %s", EXPECT_RESULTS );
			cout << "removing " << temp << endl;
			system( temp );

			cout << "executing RunTest()" << endl;
			//
			// divert cout so we can catch the Linking text
			//
			itt->RunTest();
		}

		//
		// check that pattern file exists
		//
		if( status == PASS )
		{
			sprintf( temp, "%s/%s", file_path, pattern_name );
			cout << "checking for the compiled pattern " << temp << " ";
			ifstream	pattern( temp );
			if( pattern.is_open() == false )
			{
				cout << "fails" << endl;
				status = FAIL;
			}
			else
			{
				cout << "passes" << endl;
				pattern.close();
			}
		}
		
		//
		// check expect results for error message about 
		// unlinked or out of date link
		//
		if( status == PASS )
		{
			cout << "checking that RunTest() executed by finding the expect() results file " << EXPECT_RESULTS << " ";
			ifstream	expect_results( EXPECT_RESULTS );
			if( expect_results.is_open() == false )
			{
				cout << "fails" << endl;
				status = FAIL;
			}
			else
			{
				cout << "passes" << endl;
				expect_results.close();
			}
		}
		//
		// check for some key barfing phrases 
		//
		if( status == PASS )
		{
			cout << "checking to insure RunTest() didn't prematurely end" << endl;
			i = 0;
			while( fail_messages[ i ] != NULL && status == PASS )
			{
				cout << "checking for '" << fail_messages[ i ] << "', expect() key word for premature end ";
				sprintf( temp, "awk -f %s/search_for.awk token=\"%s\" %s", SCRIPT_DIR, fail_messages[ i ], EXPECT_RESULTS );

				if( system( temp ) == 0 )
				{
					cout << "fails" << endl;
					status = FAIL;
				}
				else
				{
					cout << "passes" << endl;
				}
				i++;
			}
		}
		
		//
		// check expect results for load
		//
		if( status == PASS )
		{
			cout << "checking for successful load ";
			sprintf( temp, "awk -f %s/search_for.awk token=\"it has to be after load\" %s", SCRIPT_DIR, EXPECT_RESULTS );
			if( system( temp ) == 0 )
			{
				cout << "fails" << endl;
				status = FAIL;
			}
			else
			{
				cout << "passes" << endl;
			}
		}

		//
		// check expect results for 'hello world'
		// indicating the program ran
		//
		if( status == PASS )
		{
			cout << "checking for successful run ";
			sprintf( temp, "awk -f %s/search_for.awk token=\"Hello World\" %s", SCRIPT_DIR, EXPECT_RESULTS );
			if( system( temp ) == 0 )
			{
				cout << "passes" << endl;
			}
			else
			{
				cout << "fails" << endl;
				status = FAIL;
			}
		}
		if( itt != NULL )
		{
			delete( itt );
			itt = NULL;
		}

		//
		// set up seg fault, run test
		//
		if( status == PASS )
		{
			cout << "testing the constructor ";
#if DEBUG_FLAVOR == d
			itt = new( IT_ExecutionInterface )( "${DMD}/../distribution/qa_tools/interfaceTestTool/execution/files/ut_e_seg_d.job" );
#else
			itt = new( IT_ExecutionInterface )( "${DMD}/../distribution/qa_tools/interfaceTestTool/execution/files/ut_e_seg.job" );
#endif
		}
		if( itt == NULL )
		{
			cout << "fails" << endl;
			status = FAIL;
		}
		else
		{
			cout << "passes" << endl;
		}
		if( status == PASS )
		{
			sprintf( temp, "rm -f %s", CTRL_FILE );
			system( temp );
			sprintf( temp, "rm -f %s", TEST_RESULTS );
			system( temp );
			sprintf( temp, "rm -f %s", REPORT_FILE );
			system( temp );

			cout << "checking segmentation fault detection ";
			itt->RunTest();
			
			ifstream	report( REPORT_FILE );
			if( report.is_open() == false )
			{
				cout << "fails" << endl;
				status = FAIL;
			}
			else
			{
				report.close();
				sprintf( temp, "awk -f %s/search_for.awk token=\"Hello World\" %s", SCRIPT_DIR, EXPECT_RESULTS );
				if( system( temp ) == 0 )
				{
					cout << "passes" << endl;
				}
				else
				{
					cout << "fails" << endl;
					status = FAIL;
				}
			}
		}
		
		//
		// clean up
		//
		if( itt != NULL )
		{
			delete( itt );
		}
	}
	catch( ... )
	{
		cout << "Exception caught in main" << endl;
		status = FAIL;
	}

	cout << endl;
	if( status == 0 )
	{
		cout << "==> UT_ExecutionController Passes <==" << endl;
	}
	else
	{
		cout << "==> UT_ExecutionController Fails <==" << endl;
	}

	return( status );
}

