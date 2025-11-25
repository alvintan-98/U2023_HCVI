//
// main
//
#include <iostream>
#include <fstream>
#include <string.h>
#include "IT_StateTableInterface.h"
#include "IT_StateTableController.h"	// to get the #defines

#define PASS 0
#define FAIL 1

using namespace std;

int
main( int argc, char*argv[])
{
	//
	// status return 0 = pass
	// status return 1 = fail
	//
	int	status = PASS;
	int	i = 0;
	IT_StateTableInterface	*sti = NULL;
	char	temp[ 100 ];
	char	temp1[ 100 ];
	char	temp2[ 100 ];
	char	temp3[ 100 ];
	const int	num_tests = 4;

	char	*test_names[ num_tests + 1 ] =
	{
		"TEST",
		"pass",
		"fail",
		"seg_fault",
		"verbose"
	};

	char	*test_results_c[ num_tests + 1 ] =
	{
		"RESULTS",
		"IT_PASS",
		"IT_FAIL",
		"IT_SEG_FAULT",
		"IT_PASS"
	};
	
	IT_TEST_RESULTS	test_results[ num_tests ] =
	{
		IT_PASS,
		IT_FAIL,
		IT_SEG_FAULT,
		IT_PASS
	};

	cout << "Starting UT_StateTable" << endl;

	sprintf( temp, "rm -f %s", CTRL_FILE );
	system( temp );
	sprintf( temp, "rm -f %s", TEST_RESULTS );
	system( temp );

	try
	{
		//
		// constructor
		//
		if( status == PASS )
		{
			sti = new( IT_StateTableInterface );
			cout << "constructor ";
			if( sti == NULL )
			{
				cout << "fails" << endl;
				status = FAIL;
			}
			else
			{
				cout << "passes" << endl;
			}
		}

		if( status == PASS )
		{
			cout << endl;
			cout << "Writing State Table Flag" << endl;
			cout << "========================" << endl;
			//
			// set recovery flag
			//
			cout << "setting recovery flag " << endl;
			sti->SetRecoveryFlag( true );

			//
			// set verbose mode
			//
			cout << "setting verbose mode " << endl;
			sti->SetVerboseMode( false );

			//
			// set test results
			//
			cout << "setting tests " << endl;
			for( i=0 ; i<num_tests ; i++ )
			{
				sti->SetCurrentTestName( test_names[ i+1 ]);
				sti->SetTestResult( test_results[ i ]);
			}
			
			//
			// check ctrl file
			//
			cout << "reading back the state table files" << endl;
			cout << "opening the control file " << endl;
			ifstream	fctrl( CTRL_FILE );
			if( fctrl == NULL || fctrl.is_open() == false )
			{
				cout << "fail" << endl;
				status = FAIL;
			}
			else
			{
				fctrl >> temp;
				if( strcmp( "verbose", temp ) != 0 )
				{
					cout << "fail" << endl;
					status = FAIL;
				}
				if( status == PASS )
				{
					fctrl >> temp;
					if( strcmp( "true", temp ) != 0 )
					{
						cout << "fail" << endl;
						status = FAIL;
					}
				}
				if( status == PASS )
				{
					fctrl >> temp;
					if( strcmp( "false", temp ) != 0 )
					{
						cout << "fail" << endl;
						status = FAIL;
					}
				}
				if( status == PASS )
				{
					cout << "passes" << endl;
				}
				fctrl.close();
			}

			//
			// check test results file
			//
			if( status == PASS )
			{
				cout << "opening the test results file " << endl;
				ifstream	ftst( TEST_RESULTS );
				if( ftst == NULL || ftst.is_open() == false )
				{
					cout << "fail";
					status = FAIL;
				}
				else
				{
					for( i=0 ; i<=num_tests && status==PASS ; i++ )
					{
						sprintf( temp, "%d", i );
						ftst >> temp1;
						if( strcmp( temp, temp1 ) != 0 )
						{
							cout << "fails" << endl;
							status = FAIL;
						}
						if( status == PASS )
						{
							ftst >> temp2;
							if( strcmp( test_names[ i ], temp2 ) != 0 )
							{
								cout << "fails" << endl;
								status = FAIL;
							}
						}
						if( status == PASS )
						{
							ftst >> temp3;
							if( strcmp( test_results_c[ i ], temp3 ) != 0 )
							{
								cout << "fails" << endl;
								status = FAIL;
							}
						}
					}
					if( status == PASS )
					{
						cout << "passes" << endl;
					}
					ftst.close();
				}
			}
		}
		//
		// get recovery flag
		// reset recovery flag and get
		// set current test name out of sync with last test
		// and get recovery flag
		//
		if( status == PASS )
		{
			cout << "testing GetRecoveryState() and GetRecoveryFlag() " << endl;
			if( sti->GetRecoveryState() != true )
			{
				status = FAIL;
			}
			else
			{
				sti->SetRecoveryFlag( false );
				if( sti->GetRecoveryState() != false 
					|| sti->GetRecoveryFlag() != false )
				{
					status = FAIL;
				}
				else
				{
					sti->SetCurrentTestName( "junk" );
					if( sti->GetRecoveryState() != true )
					{
						status = FAIL;
					}
				}
			}
			if( status == PASS )
			{
				cout << "pass" << endl;
			}
			else
			{
				cout << "fail" << endl;
			}
		}

		//
		// get verbose mode
		//
		if( status == PASS )
		{
			cout << "testing GetVerbose() " << endl;
			if( sti->GetVerboseMode() == false )
			{
				cout << "pass" << endl;
			}
			else
			{
				cout << "fail" << endl;
				status = FAIL;
			}
		}

		//
		// get number of tests
		//
		if( status == PASS )
		{
			cout << "testing GetNumberTests() " << endl;
			if( sti->GetNumberTests() == num_tests )
			{
				cout << "pass" << endl;
			}
			else
			{
				cout << "fail" << endl;
				status = FAIL;
			}
		}

		//
		// get current test name
		//
		if( status == PASS )
		{
			cout << "testing GetCurrentTestName() " << endl;
			if( sti->GetCurrentTestName( temp ) == true )
			{
				if( strcmp( "junk", temp ) == 0 )
				{
					cout << "pass" << endl;
				}
				else
				{
					cout << "fail" << endl;
					status = FAIL;
				}
			}
			else
			{
				cout << "fail" << endl;
				status = FAIL;
			}
		}

		//
		// get test results
		// index and char *
		// also non-existent name, index too large and negative
		//
		if( status == PASS )
		{
			cout << "testing GetTestResult() " << endl;
			for( i=0 ; i<num_tests && status==PASS ; i++ )
			{
				if( sti->GetTestResult( i+1 ) != test_results[ i ])
				{
					status = FAIL;
				}
			}
			if( status == PASS )
			{
				cout << "pass" << endl;
			}
			else
			{
				cout << "fail" << endl;
			}
		}
		if( status == PASS )
		{
			cout << "testing GetTestResult() with index 1000 " << endl;
			if( sti->GetTestResult( 1000 ) == IT_ACCESS_VIOLATION )
			{
				cout << "pass" << endl;
			}
			else
			{
				cout << "fail" << endl;
				status = FAIL;
			}
		}
		if( status == PASS )
		{
			cout << "testing GetTestResult() with index -1000 " << endl;
			if( sti->GetTestResult( -1000 ) == IT_ACCESS_VIOLATION )
			{
				cout << "pass" << endl;
			}
			else
			{
				cout << "fail" << endl;
				status = FAIL;
			}
		}
		if( status == PASS )
		{
			cout << "testing GetTestResult() with 'junk_junk' " << endl;
			if( sti->GetTestResult( "junk_junk" ) == IT_ACCESS_VIOLATION )
			{
				cout << "pass" << endl;
			}
			else
			{
				cout << "fail" << endl;
				status = FAIL;
			}
		}

		//
		// get last test name
		//
		if( status == PASS )
		{
			cout << "testing GetLastTestName() " << endl;
			if( sti->GetLastTestName( temp ) == true )
			{
				if( strcmp( test_names[ num_tests ], temp ) == 0 )
				{
					cout << "pass" << endl;
				}
				else
				{
					cout << "fail" << endl;
					status = FAIL;
				}
			}
			else
			{
				cout << "fail" << endl;
				status = FAIL;
			}
		}

		//
		// get last test results
		//
		if( status == PASS )
		{
			cout << "testing GetLastTestResult() " << endl;
			if( sti->GetLastTestResult() == test_results[ num_tests-1 ])
			{
				cout << "pass" << endl;
			}
			else
			{
				cout << "fail" << endl;
				status = FAIL;
			}
		}
		//
		// HasTestRun
		//
		if( status == PASS )
		{
			cout << "testing HasTestRun() ";
			if( sti->HasTestRun( "verbose" ) == false )
			{
				cout << "fail" << endl;
				status = FAIL;
			}
			else
			{	if( sti->HasTestRun( "pass" ) == true )
				{
					cout << "fail" << endl;
					status = FAIL;
				}
				else
				{
					if( sti->HasTestRun( "junk" ) == false )
					{
						cout << "pass" << endl;
					}
					else
					{
						cout << "fail" << endl;
						status = FAIL;
					}
				}
			}
		}
		// 
		// GetTestName
		//
		if( status == PASS )
		{
			cout << "testing GetTestName() ";
			if( sti->GetTestName( 4, temp ) == true )
			{
				if( strcmp( "verbose", temp ) == 0 )
				{
					if( sti->GetTestName( 5, temp ) == false )
					{
						if( sti->GetTestName( 0, temp ) == false )
						{
							if( sti->GetTestName( 4, NULL ) == false )
							{
								cout << "passes" << endl;
							}
							else
							{
								cout << "fails" << endl;
								status = FAIL;
							}
						}
						else
						{
							cout << "fails" << endl;
							status = FAIL;
						}
					}
					else
					{
						cout << "fails" << endl;
						status = FAIL;
					}
				}
			}
			else
			{
				cout << "fails" << endl;
				status = FAIL;
			}
		}
		//
		// destructor
		//
		delete( sti );
		sti = NULL;

		if( status == PASS )
		{
			//
			// now check for recovery
			//
			sti = new( IT_StateTableInterface );
			cout << "recovery constructor ";
			if( sti == NULL )
			{
				cout << "fails" << endl;
				status = FAIL;
			}
			else
			{
				if( sti->GetRecoveryState() == true )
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
		delete( sti );
	}
	catch( ... )
	{
		cout << "Exception caught in main" << endl;
		status = FAIL;
	}

	cout << endl;
	if( status == 0 )
	{
		cout << "==> UT_StateTable Passes <==" << endl;
	}
	else
	{
		cout << "==> UT_StateTable Fails <==" << endl;
	}

	return( status );
}

