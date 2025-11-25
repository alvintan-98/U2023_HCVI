//
// main
//
#include <iostream>
#include <fstream>
#include <string.h>
#include <time.h>
#include "IT_LogInterface.h"

#define PASS 0
#define FAIL 1

using namespace std;

int
main( int argc, char*argv[])
{
	int 	status	= PASS;
	char	*logFile	= "test.log";
	char	temp[ 100 ];
	char	weekday[ 10 ];
	char	month[ 10 ];
	int	day;
	char	junk1[ 20 ];
	char	junk2[ 20 ];
	char	date[ 100 ];
	IT_LogInterface		*log = NULL;
	IT_StateTableInterface 	*sti = NULL;
	time_t	systime;
	struct tm	tmtime;
	int	num_tests = 0;

	try
	{
		//
		// state table interface
		//
		if( status == PASS )
		{
			cout << "state table interface ";
			sti = new( IT_StateTableInterface );
			cout << "constructor ";
		}
		if( sti == NULL )
		{
			cout << "fails" << endl;
			status = FAIL;
		}
		else
		{
			cout << "passes" << endl;
		}

		//
		// log interface
		//
		if( status == PASS )
		{
			cout << "log interface ";
			log = new( IT_LogInterface )( sti );
			cout << "constructor ";
			if( log == NULL )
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
		// test verbose mode
		//
		if( status == PASS )
		{
			cout << "testing verbose mode ";
			log->SetVerboseMode( true );
			if( log->GetVerboseMode() != true )
			{
				status = FAIL;
			}
			else
			{
				log->SetVerboseMode( false );
				if( log->GetVerboseMode() != false )
				{
					status = FAIL;
				}
			}
			if( status == PASS )
			{
				cout << "passes" << endl;
			}
			else
			{
				cout << "fails" << endl;
			}
		}
		
		if( status == PASS )
		{
			//
			// write log
			//
			cout << "writing log file ";
			log->WriteLog( logFile );
	
			//
			// open log and check data
			//
			ifstream	test_file( logFile );
			if( test_file.is_open() == true )
			{
				cout << "passes" << endl;
			}
			else
			{
				cout << "fails" << endl;
				status = FAIL;
			}
			
			if( status == PASS )
			{
				//
				// build date
				//
				systime = time( NULL );
				tmtime = *localtime( &systime );

				sscanf( asctime( &tmtime ), "%s %s %d %s %s", weekday, month, &day, junk1, junk2 );
				sprintf( date, "Date: %s %s %d", weekday, month, day );

				//
				// test name
				// 
				cout << "reading back test name ";
				test_file.getline( temp, 100 );
				if( strcmp( "Interface Test Tool", temp ) == 0 )
				{
					cout << "passes" << endl;
				}
				else
				{
					cout << "fails" << endl;
					status = FAIL;
				}

				//
				// date
				//
				if( status == PASS )
				{
					cout << "testing date ";
					test_file.getline( temp, 100 );
					if( strcmp( date, temp ) == 0 )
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
					cout << "testing number of tests ";
					test_file.getline( temp, 100 );
					if( strcmp( "Number of Tests: 1", temp ) == 0 )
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
				// throw away blank line
				//
				// "TEST# NAME RESULTS"
				//
				if( status == PASS )
				{
					cout << "throwing away blank line" << endl;
					test_file.getline( temp, 100 );

					cout << "checking header ";
					test_file.getline( temp, 100 );
					if( strcmp( "TEST#\tNAME\tRESULTS", temp ) == 0 )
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
				// "=================="
				//
				if( status == PASS )
				{
					cout << "checking for header dividing line ";
					test_file.getline( temp, 100 );
					if( strcmp( "=========================", temp ) == 0 )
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
				// data line
				//
				if( status == PASS )
				{
					cout << "checking log file data ";
					test_file.getline( temp, 100 );
					if( strcmp( "1\tmyTest\tIT_PASS", temp ) == 0 )
					{
						cout << "passes" << endl;
					}
					else
					{
						cout << "fails" << endl;
						status = FAIL;
					}

				test_file.close();
				}
			}
		}
		if( sti != NULL )
		{
			delete( sti );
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
		cout << "==> UT_Log Passes <==" << endl;
	}
	else
	{
		cout << "==> UT_Log Fails <==" << endl;
	}

	return( status );
}

