//
// main
//
#include <iostream>
#include <fstream>
#include <string.h>
#include "IT_ExecutionTableInterface.h"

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
	int	status = PASS;
	int	i = 0;
	IT_ExecutionTableInterface	*et = NULL;
	const char	*char_ptr = NULL;
	const int	tableSize = 4;
	const int	totalTests = 20;

	char	*names[ tableSize ] = 
	{
		"pass",
		"fail",
		"seg_fault",
		"verbose",
	};

	char	*precursors[ tableSize ] =
	{
		NULL,
		"pass",
		"pass",
		"pass",
	};

	char	*apis[ tableSize ] =
	{
		NULL,
		"api1",			
		"",	
		"api6 api7 api8"
	};

	IT_TEST_RESULTS	results[ tableSize ] =
	{
		IT_PASS,
		IT_FAIL,
		IT_SEG_FAULT,
		IT_PASS
	};

	cout << "Starting UT_ExecutionTable" << endl;

	try
	{
		//
		// first, check 'DMD_TESTER_MODE'
		//
		if( getenv( "DMD_TESTER_MODE" ) == NULL 
		    || strcmp( "offline", getenv( "DMD_TESTER_MODE" )) != 0 
		       && strcmp( "online", getenv( "DMD_TESTER_MODE" )) != 0
		       && strcmp( "simulation", getenv( "DMD_TESTER_MODE" )) != 0 )
		{
			cout << "DMD_TESTER_MODE not set" << endl;
			cout << "It must be 'online', 'offline', or 'simulation'" << endl;
			status = FAIL;
		}
		//
		// test constructor with new()
		//
		if( status == PASS )
		{
			et = new( IT_ExecutionTableInterface );
			cout << "constructor ";
			if( et == NULL )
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
		// test table size
		// 
		if( status == PASS )
		{
			//
			// do test
			//
			cout << "GetTableSize() ";
			if( et->GetTableSize() == totalTests )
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
		// test test names
		//
		// do test
		//
		for( i=0 ; i<tableSize && status==PASS ; i++ )
		{
			cout << "GetTestName() for test name '" << names[ i ] << "' ";
			char_ptr = et->GetTestName( i );
			if( char_ptr != NULL && strcmp( names[ i ], char_ptr ) == 0 )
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
			cout << "testing over value ";
			if( et->GetTestName( 1000 ) == NULL )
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
			cout << "testing under value ";
			if( et->GetTestName( -1000 ) == NULL )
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
		// test precursors
		//
		for( i=0 ; i<tableSize && status==PASS ; i++ )
		{
			//
			// do test
			//
			cout << "GetPrecursor() by index for '" << names[ i ] << "' ";
			char_ptr = et->GetPrecursor( i );
			if( char_ptr == NULL && precursors[ i ] == NULL 
			    || char_ptr != NULL && strcmp( precursors[ i ], char_ptr ) == 0 )
			{
				cout << "passes" << endl;
			}
			else
			{
				cout << "fails" << endl;
				status = FAIL;
			}
		}
		for( i=0 ; i<tableSize && status==PASS ; i++ )
		{
			//
			// do test
			//
			cout << "GetPrecursor() by name for '" << names[ i ] << "' ";
			char_ptr = et->GetPrecursor( names[ i ]);
			if( char_ptr == NULL && precursors[ i ] == NULL 
			    || char_ptr != NULL && strcmp( precursors[ i ], char_ptr ) == 0 )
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
			cout << "testing over value ";
			if( et->GetPrecursor( 1000 ) == NULL )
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
			cout << "testing under value ";
			if( et->GetPrecursor( -1000 ) == NULL )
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
			cout << "testing bad string ";
			if( et->GetPrecursor( "junk" ) == NULL )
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
		// test api list
		//
		for( i=0 ; i<tableSize && status==PASS ; i++ )
		{
			//
			// do test
			//
			cout << "GetAPIList() by index for " << names[ i ] << " ";
			char_ptr = et->GetAPIList( i );
			if( char_ptr == NULL && apis[ i ] == NULL 
			    || char_ptr != NULL && strcmp( apis[ i ], char_ptr ) == 0 )
			{
				cout << "passes" << endl;
			}
			else
			{
				cout << "fails" << endl;
				status = FAIL;
			}

		}
		for( i=0 ; i<tableSize && status==PASS ; i++ )
		{
			//
			// do test
			//
			cout << "GetAPIList() by name for '" << names[ i ] << "' ";
			char_ptr = et->GetAPIList( names[ i ]);
			if( char_ptr == NULL && apis[ i ] == NULL
			    || char_ptr != NULL && strcmp( apis[ i ], char_ptr ) == 0 )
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
			cout << "testing over value ";
			if( et->GetAPIList( 1000 ) == NULL )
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
			cout << "testing under value ";
			if( et->GetAPIList( -1000 ) == NULL )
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
			cout << "testing bad string ";
			if( et->GetAPIList( "junk" ) == NULL )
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
		// find test
		//
		for( i=0 ; i<tableSize && status==PASS ; i++ )
		{
			//
			// do test
			//
			cout << "FindTest() for '" << names[ i ] << "' ";
			if( i == et->FindTest( names[ i ]))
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
			cout << "testing bad string ";
			if( et->FindTest( "junk" ) < 0 )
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
		// test execution
		//
		for( i=0 ; i<tableSize && status==PASS ; i++ )
		{
			//
			// do test
			//
			cout << "ExecuteTest() by index for '" << names [ i ] << "' ";
			if( results[ i ] == et->ExecuteTest( i ))
			{
				cout << "passes" << endl;
			}
			else
			{
				cout << "fails" << endl;
				status = FAIL;
			}

		}
		for( i=0 ; i<tableSize && status==PASS ; i++ )
		{
			//
			// do test
			//
			cout << "ExecuteTest() by index for '" << names [ i ] << "' ";
			if( results[ i ] == et->ExecuteTest( names[ i ]))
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
			cout << "testing over value ";
			if( et->ExecuteTest( 1000 ) == IT_ACCESS_VIOLATION )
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
			cout << "testing under value ";
			if( et->ExecuteTest( -1000 ) == IT_ACCESS_VIOLATION )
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
			cout << "testing bad string ";
			if( et->ExecuteTest( "junk" ) == IT_ACCESS_VIOLATION )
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
		// test verbose mode and offline mode
		//
		if( status == PASS )
		{
			//
			// do test
			//
			cout << "verbose mode false ";
			et->SetVerboseMode( false );
			et->ExecuteTest( "verbose" );

			ifstream file( "verbose_mode.txt" );
			char	verbose[ 100 ];
			if( file.is_open() == true )
			{
				file >> verbose;
				if( strcmp( "false", verbose ) == 0 )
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
			file.close();
		}
		if( status == PASS )
		{
			//
			// do test
			//
			cout << "verbose mode true ";
			et->SetVerboseMode( true );
			et->ExecuteTest( "verbose" );

			ifstream file( "verbose_mode.txt" );
			char	verbose[ 100 ];
			if( file.is_open() == true )
			{
				file >> verbose;
				if( strcmp( "true", verbose ) == 0 )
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
			file.close();
		}

		//
		// test destructor with delete()
		//
		delete( et );
	}
	catch( ... )
	{
		cout << "Exception caught in main" << endl;
		status = FAIL;
	}

	cout << endl;
	if( status == PASS )
	{
		cout << "==> UT_ExecutionTable Passes <==" << endl;
	}
	else
	{
		cout << "==> UT_ExecutionTable Fails <==" << endl;
	}

	return( status );
}
