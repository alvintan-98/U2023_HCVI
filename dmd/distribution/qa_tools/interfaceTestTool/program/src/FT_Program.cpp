//
// main
//
#include <iostream>
#include <fstream>
#include <string.h>
#include "IT_ProgramInterface.h"
#include "IT_StateTableController.h"	// for state table #defines

//
// start DEBUG
//
#include "IT_APITests.h"
#include "IT_CommonDefs.h"
#include "IT_ExecutionTable.h"
#include "IT_ExecutionTableController.h"
#include "IT_ExecutionTableInterface.h"
#include "IT_LogController.h"
#include "IT_LogInterface.h"
#include "IT_ProfileReaderController.h"
#include "IT_ProfileReaderInterface.h"
#include "IT_ProgramController.h"
#include "IT_StateTableInterface.h"
//
// end DEBUG
//

#define PASS 0
#define FAIL 1

using namespace std;

int
main( int argc, char*argv[])
{
	int 	status	= PASS;
	int	i;
	char	temp[ 100 ];
	time_t	systime;
	struct tm	tmtime;
	int	day;
	char	month[ 10 ];
	char	weekday[ 10 ];
	char	junk1[ 20 ];
	char	junk2[ 20 ];
	char	date[ 100 ];

	IT_ProgramInterface		*program 	= NULL;
	IT_ProfileReaderInterface	*pri 		= NULL;
	IT_ExecutionTableInterface	*eti 		= NULL;
	IT_LogInterface			*li 		= NULL;
	IT_StateTableInterface		*sti 		= NULL;

	char	*test_tokens[] = 
	{
		"TEST_1",
		"TEST_2",
		"TEST_3",
		"TEST_4",
		"TEST_5",
		NULL
	};

	//
	// Test Indy
	//
	char	*FT_Indy_names[] =
	{
		"FT_Indy_1",
		"FT_Indy_2",
		"FT_Indy_3",
		"FT_Indy_4",
		NULL
	};
	
	char	*FT_Indy_check[] =
	{
		"Interface Test Tool",
		NULL,
		"Number of Tests: 4",
		"",
		"TEST#\tNAME\tRESULTS",
		"=========================",
		"1\tFT_Indy_1\tIT_PASS",
		"2\tFT_Indy_2\tIT_FAIL",
		"3\tFT_Indy_3\tIT_FAIL",
		"4\tFT_Indy_4\tIT_PASS",
		NULL
	};

	char	*FT_Indy_ctrl_check = "FT_Indy_4\tfalse\tfalse";	// current test name, recovery flag, verbose flag
	
	char	*FT_Indy_results_check[] =
	{
		"1\tFT_Indy_1\tIT_PASS",
		"2\tFT_Indy_2\tIT_FAIL",
		"3\tFT_Indy_3\tIT_FAIL",
		"4\tFT_Indy_4\tIT_PASS",
		NULL
	};

	//
	// Test Inter1
	//
	char	*FT_Inter1_names[] =
	{
		"FT_Inter1_1",
		"FT_Inter1_2",
		"FT_Inter1_3",
		"FT_Inter1_4",
		"FT_Inter1_5",
		NULL
	};

	char	*FT_Inter1_check[] =
	{
		"Interface Test Tool",
		NULL,
		"Number of Tests: 4",
		"",
		"TEST#\tNAME\tRESULTS",
		"=========================",
		"1\tFT_Inter1_1\tIT_PASS",
		"2\tFT_Inter1_2\tIT_PASS",
		"3\tFT_Inter1_3\tIT_FAIL",
		"4\tFT_Inter1_4\tIT_PASS",
		NULL
	};
		
	char	*FT_Inter1_ctrl_check = "FT_Inter1_4\tfalse\tfalse";	// current test name, recovery flag, verbose flag
	
	char	*FT_Inter1_results_check[] =
	{
		"1\tFT_Inter1_1\tIT_PASS",
		"2\tFT_Inter1_2\tIT_PASS",
		"3\tFT_Inter1_3\tIT_FAIL",
		"4\tFT_Inter1_4\tIT_PASS",
		NULL
	};
	
	//
	// test FT_SF_NoStr
	// recover from seg_fault, no tests to recover
	//
	char	*FT_SF_NoStr_names[] =
	{
		"FT_SF_NoStr_1",
		"FT_SF_NoStr_2",
		"FT_SF_NoStr_3",
		NULL
	};

	char	*FT_SF_NoStr_check[] =
	{
		"Interface Test Tool",
		NULL,
		"Number of Tests: 3",
		"",
		"TEST#\tNAME\tRESULTS",
		"=========================",
		"1\tFT_SF_NoStr_1\tIT_PASS",
		"2\tFT_SF_NoStr_2\tIT_SEG_FAULT",
		"3\tFT_SF_NoStr_3\tIT_PASS",
		NULL
	};
		
	char	*FT_SF_NoStr_ctrl_init = "FT_SF_NoStr_2\tfalse\tfalse";	// initial test name, recovery flag, verbose flag
	char	*FT_SF_NoStr_ctrl_check = "FT_SF_NoStr_3\tfalse\tfalse";// current test name, recovery flag, verbose flag
	
	char	*FT_SF_NoStr_results_init[] =
	{
		"1\tFT_SF_NoStr_1\tIT_PASS",
		NULL
	};
	
	char	*FT_SF_NoStr_results_check[] =
	{
		"1\tFT_SF_NoStr_1\tIT_PASS",
		"2\tFT_SF_NoStr_2\tIT_SEG_FAULT",
		"3\tFT_SF_NoStr_3\tIT_PASS",
		NULL
	};
	
	//
	// test FT_SF_1Str
	// recover from seg_fault, no tests to recover
	//
	char	*FT_SF_1Str_names[] =
	{
		"FT_SF_1Str_1",
		"FT_SF_1Str_2",
		"FT_SF_1Str_3",
		"FT_SF_1Str_4",
		NULL
	};

	char	*FT_SF_1Str_check[] =
	{
		"Interface Test Tool",
		NULL,
		"Number of Tests: 6",
		"",
		"TEST#\tNAME\tRESULTS",
		"=========================",
		"1\tFT_SF_1Str_1\tIT_PASS",
		"2\tFT_SF_1Str_2\tIT_PASS",
		"3\tFT_SF_1Str_3\tIT_SEG_FAULT",
		"4\tFT_SF_1Str_1\tIT_PASS",
		"5\tFT_SF_1Str_2\tIT_PASS",
		"6\tFT_SF_1Str_4\tIT_PASS",
		NULL
	};
		
	char	*FT_SF_1Str_ctrl_init = "FT_SF_1Str_3\tfalse\tfalse";	// initial test name, recovery flag, verbose flag
	char	*FT_SF_1Str_ctrl_check = "FT_SF_1Str_4\tfalse\tfalse";// current test name, recovery flag, verbose flag
	
	char	*FT_SF_1Str_results_init[] =
	{
		"1\tFT_SF_1Str_1\tIT_PASS",
		"2\tFT_SF_1Str_2\tIT_PASS",
		NULL
	};
	
	char	*FT_SF_1Str_results_check[] =
	{
		"1\tFT_SF_1Str_1\tIT_PASS",
		"2\tFT_SF_1Str_2\tIT_PASS",
		"3\tFT_SF_1Str_3\tIT_SEG_FAULT",
		"4\tFT_SF_1Str_1\tIT_PASS",
		"5\tFT_SF_1Str_2\tIT_PASS",
		"6\tFT_SF_1Str_4\tIT_PASS",
		NULL
	};
	
	try
	{
		//
		// check environmental variable DMD_TESTER_MODE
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
		// build date
		//
		systime = time( NULL );
		tmtime = *localtime( &systime );
		sscanf( asctime( &tmtime ), "%s %s %d %s %s", weekday, month, &day, junk1, junk2 );
		sprintf( date, "Date: %s %s %d", weekday, month, day );
		
		FT_Indy_check[ 1 ] = date;
		FT_Inter1_check[ 1 ] = date;
		FT_SF_NoStr_check[ 1 ] = date;
		FT_SF_1Str_check[ 1 ] = date;

		//
		// write files we will need
		//
		ofstream	FT_Indy_Prf( "FT_Indy.prf" );
		FT_Indy_Prf << "NUM_TESTS\t\t" << "4" << endl;
		FT_Indy_Prf << "LOGFILE_NAME\t\tFT_Indy.log" << endl;
		FT_Indy_Prf << "VERBOSE_MODE\t\tfalse" << endl;
		i = 0;
		while( FT_Indy_names[ i ] != NULL )
		{
			FT_Indy_Prf << test_tokens[ i ] << "\t\t" << FT_Indy_names[ i ] << endl;
			i++;
		}
		FT_Indy_Prf.close();
		
		ofstream	FT_Inter1_Prf( "FT_Inter1.prf" );
		FT_Inter1_Prf << "NUM_TESTS\t\t" << "4" << endl;
		FT_Inter1_Prf << "LOGFILE_NAME\t\tFT_Inter1.log" << endl;
		FT_Inter1_Prf << "VERBOSE_MODE\t\tfalse" << endl;
		i = 0;
		while( FT_Inter1_names[ i ] != NULL )
		{
			FT_Inter1_Prf << test_tokens[ i ] << "\t\t" << FT_Inter1_names[ i ] << endl;
			i++;
		}
		FT_Inter1_Prf.close();
		
		ofstream	FT_SF_NoStr_Prf( "FT_SF_NoStr.prf" );
	        FT_SF_NoStr_Prf << "NUM_TESTS\t\t" << "3" << endl;
		FT_SF_NoStr_Prf << "LOGFILE_NAME\t\tFT_SF_NoStr.log" << endl;
		FT_SF_NoStr_Prf << "VERBOSE_MODE\t\tfalse" << endl;
		i = 0;
		while( FT_SF_NoStr_names[ i ] != NULL )
		{
			FT_SF_NoStr_Prf << test_tokens[ i ] << "\t\t" << FT_SF_NoStr_names[ i ] << endl;
			i++;
		}
		FT_SF_NoStr_Prf.close();
		
		ofstream	FT_SF_1Str_Prf( "FT_SF_1Str.prf" );
	        FT_SF_1Str_Prf << "NUM_TESTS\t\t" << "4" << endl;
		FT_SF_1Str_Prf << "LOGFILE_NAME\t\tFT_SF_1Str.log" << endl;
		FT_SF_1Str_Prf << "VERBOSE_MODE\t\tfalse" << endl;
		i = 0;
		while( FT_SF_1Str_names[ i ] != NULL )
		{
			FT_SF_1Str_Prf << test_tokens[ i ] << "\t\t" << FT_SF_1Str_names[ i ] << endl;
			i++;
		}
		FT_SF_1Str_Prf.close();
		
		//
		// clean out any untoward state tables
		//
		sprintf( temp, "rm -f %s", CTRL_FILE );
	        system( temp );
	        sprintf( temp, "rm -f %s", TEST_RESULTS );
	        system( temp );

		//
		// now start testing by allocating
		// the program interface
		//
		// profile reader interface
		//
		if( status == PASS )
		{
			cout << "starting profile reader ";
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
		
		//
		// execution table interface
		//
		if( status == PASS )
		{
			cout << "starting execution table ";
			eti = new( IT_ExecutionTableInterface );
			cout << "constructor ";
			if( eti == NULL )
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
		// state table interface
		//
		if( status == PASS )
		{
			cout << "starting state table ";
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
		
		//
		// log interface
		//
		if( status == PASS )
		{
			cout << "starting log ";
			li = new( IT_LogInterface )( sti );
			cout << "constructor ";
			if( li == NULL )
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
		// program interface
		//
		if( status == PASS )
		{
			program = new( IT_ProgramInterface )( pri, eti, li, sti );
			cout << "constructor ";
			if( program == NULL )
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
		// series of independent tests that
		// pass and fail
		// API names FT_Indy_1() etc.
		//
		if( status == PASS )
		{
			sprintf( temp, "rm -f %s", CTRL_FILE );
		        system( temp );
		        sprintf( temp, "rm -f %s", TEST_RESULTS );
		        system( temp );

			cout << "starting FT_Indy ";
			string myString( "FT_Indy.prf" );
			if( program->Start( myString ) == true )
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
				// readback output file
				// and check
				//
				ifstream	FT_Indy_log( "FT_Indy.log" );
				cout << "opening FT_Indy.log " << endl;
				if( FT_Indy_log.is_open() == false )
				{
					cout << "fails" << endl;
					status = FAIL;
				}
				else
				{
					cout << "passes" << endl;
					i = 0;
					while( !FT_Indy_log.eof() 
							&& FT_Indy_check[ i ] != NULL 
							&& status == PASS )
					{
						cout << "checking line " << i << " of FT_Indy.log ";
						FT_Indy_log.getline( temp, 100 );
						if( strcmp( FT_Indy_check[ i ], temp ) == 0 )
						{
							cout << "passes with '" << FT_Indy_check[ i ] << "'" << endl;
						}
						else
						{
							cout << "fails" << endl;
							cout << "'" << temp << "' should be '" << FT_Indy_check[ i ] << endl;
							status = FAIL;
						}
						i++;
					}
					
					FT_Indy_log.close();
				}
				//
				// readback state table ctrl file
				//
				if( status == PASS )
				{
					ifstream	FT_Indy_Ctrl( CTRL_FILE );
					cout << "opening " << CTRL_FILE << " ";
					if( FT_Indy_Ctrl.is_open() == false )
					{
						cout << "fails" << endl;
						status = FAIL;
					}
					else
					{
						cout << "passes" << endl;
						if( status == PASS )
						{
							cout << "checking ctrl file contents ";
							FT_Indy_Ctrl.getline( temp, 100 );
							if( strcmp( FT_Indy_ctrl_check, temp ) == 0 )
							{
								cout << "passes with '" << FT_Indy_ctrl_check << "'" << endl;
							}
							else
							{
								cout << "fails" << endl;
								cout << "'" << temp << "' should be '";
								cout << FT_Indy_ctrl_check << "'" << endl;
								status = FAIL;
							}
						}
						FT_Indy_Ctrl.close();
					}
				}
				//
				// read back state table results file
				//
				if( status == PASS )
				{
					ifstream	FT_Indy_Results( TEST_RESULTS );
					cout << "opening " << TEST_RESULTS << " ";
					if( FT_Indy_Results.is_open() == false )
					{
						cout << "fails" << endl;
						status = FAIL;
					}
					else
					{
						cout << "passes" << endl;
						i=0;
						while( !FT_Indy_Results.eof() 
								&& FT_Indy_results_check[ i ] != NULL 
								&& status == PASS )
						{
							cout << "checking line " << i << " of " << TEST_RESULTS << " ";
							FT_Indy_Results.getline( temp, 100 );
							if( strcmp( FT_Indy_results_check[ i ], temp ) == 0 )
							{
								cout << "passes with '" <<  FT_Indy_results_check[ i ] << "'" << endl;
							}
							else
							{
								cout << "fails" << endl;
								cout << "'" << temp << "' should be '";
								cout << FT_Indy_results_check[ i ] << "'" << endl;
								status = FAIL;
							}
							i++;
						}
						FT_Indy_Results.close();
					}
				}
			}

			//
			// series of interrelated tests that pass
			// to a fail point, have one test further
			// to see proper stop
			// API names FT_Inter1_1() etc.
			//
			if( status == PASS )
			{
				sprintf( temp, "rm -f %s", CTRL_FILE );
			        system( temp );
		        	sprintf( temp, "rm -f %s", TEST_RESULTS );
			        system( temp );
	
				cout << "starting FT_Inter1 ";
				string myString1( "FT_Inter1.prf" );
				if( program->Start( myString1 ) == true )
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
					// readback output file
					// and check
					//
					ifstream	FT_Inter1_log( "FT_Inter1.log" );
					cout << "opening FT_Inter1.log " << endl;
					if( FT_Inter1_log.is_open() == false )
					{
						cout << "fails" << endl;
						status = FAIL;
					}
					else
					{
						cout << "passes" << endl;
						i = 0;
						while( !FT_Inter1_log.eof() 
								&& FT_Inter1_check[ i ] != NULL
								&& status == PASS )
						{
							cout << "checking line " << i << " of FT_Inter1.log ";
							FT_Inter1_log.getline( temp, 100 );
							if( strcmp( FT_Inter1_check[ i ], temp ) == 0 )
							{
								cout << "passes with '" << FT_Inter1_check[ i ] << "'" << endl;
							}
							else
							{
								cout << "fails" << endl;
								cout << "'" << temp << "' should be '";
								cout << FT_Inter1_check[ i ] << endl;
								status = FAIL;
							}
							i++;
						}
						
						FT_Inter1_log.close();
					}
					//
					// readback state table ctrl file
					//
					if( status == PASS )
					{
						ifstream	FT_Inter1_Ctrl( CTRL_FILE );
						cout << "opening " << CTRL_FILE << " ";
						if( FT_Inter1_Ctrl.is_open() == false )
						{
							cout << "fails" << endl;
							status = FAIL;
						}
						else
						{
							cout << "passes" << endl;
							if( status == PASS )
							{
								cout << "checking ctrl file contents ";
								FT_Inter1_Ctrl.getline( temp, 100 );
								if( strcmp( FT_Inter1_ctrl_check, temp ) == 0 )
								{
									cout << "passes with '" << FT_Inter1_ctrl_check << "'" << endl;
								}
								else
								{
									cout << "fails" << endl;
									cout << "'" << temp << "' should be '";
									cout << FT_Inter1_ctrl_check << "'" << endl;
									status = FAIL;
								}
							}
							FT_Inter1_Ctrl.close();
						}
					}
					//
					// read back state table results file
					//
					if( status == PASS )
					{
						ifstream	FT_Inter1_Results( TEST_RESULTS );
						cout << "opening " << TEST_RESULTS << " ";
						if( FT_Inter1_Results.is_open() == false )
						{
							cout << "fails" << endl;
							status = FAIL;
						}
						else
						{
							cout << "passes" << endl;
							i = 0;
							while( !FT_Inter1_Results.eof()
									&& FT_Inter1_results_check[ i ] != NULL
									&& status == PASS )
							{
								cout << "checking line " << i << " of " << TEST_RESULTS;
								FT_Inter1_Results.getline( temp, 100 );
								if( strcmp( FT_Inter1_results_check[ i ], temp ) == 0 )
								{
									cout << "passes with '" << FT_Inter1_results_check[ i ] << "'" << endl;
								}
								else
								{
									cout << "fails" << endl;
									cout << "'" << temp << "' should be '";
									cout << FT_Inter1_results_check[ i ] << "'" << endl;
									status = FAIL;
								}
								i++;
							}
							FT_Inter1_Results.close();
						}
					}
				}
			}
		delete( program );
		}
		//
		// recover from a seg fault, 
		// no tests to be recovered
		// API names FT_SF_NoStr_1() etc.
		//
		if( status == PASS )
		{
			sprintf( temp, "rm -f %s", CTRL_FILE );
		        system( temp );
	        	sprintf( temp, "rm -f %s", TEST_RESULTS );
		        system( temp );
		
			//
			// write state table files
			//
			ofstream	FT_SF_NoStr_Ctrl( CTRL_FILE );
			FT_SF_NoStr_Ctrl << FT_SF_NoStr_ctrl_init << endl;
			FT_SF_NoStr_Ctrl.close();

			ofstream	FT_SF_NoStr_Results( TEST_RESULTS );
			int i = 0;
			while( FT_SF_NoStr_results_init[ i ] != NULL )
			{
				FT_SF_NoStr_Results << FT_SF_NoStr_results_init[ i ] << endl;
				i++;
			}
			FT_SF_NoStr_Results.close();

			if( status == PASS )
			{
				program = new( IT_ProgramInterface )( pri, eti, li, sti );
				cout << "constructor ";
			}
			if( program == NULL )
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
				string myString2( "FT_SF_NoStr.prf" );
				cout << "starting FT_SF_NoStr ";
				if( program->Start( myString2 ) == true )
				{
					cout << "passes" << endl;
				}
				else
				{
					cout << "fails" << endl;
					status = FAIL;
				}

				//
				// readback output file
				// and check
				//
				ifstream	FT_SF_NoStr_log( "FT_SF_NoStr.log" );
				cout << "opening FT_SF_NoStr.log " << endl;
				if( FT_SF_NoStr_log.is_open() == false )
				{
					cout << "fails" << endl;
					status = FAIL;
				}
				else
				{
					cout << "passes" << endl;
					i = 0;
					while( !FT_SF_NoStr_log.eof() 
							&& FT_SF_NoStr_check[ i ] != NULL
							&& status == PASS )
					{
						cout << "checking line " << i << " of FT_SF_NoStr.log ";
						FT_SF_NoStr_log.getline( temp, 100 );
						if( strcmp( FT_SF_NoStr_check[ i ], temp ) == 0 )
						{
							cout << "passes with '" << FT_SF_NoStr_check[ i ] << "'" << endl;
						}
						else
						{
							cout << "fails" << endl;
							cout << "'" << temp << "' should be '";
							cout << FT_SF_NoStr_check[ i ] << endl;
							status = FAIL;
						}
						i++;
					}
					
					FT_SF_NoStr_log.close();
				}
				//
				// readback state table ctrl file
				//
				if( status == PASS )
				{
					ifstream	FT_SF_NoStr_Ctrl( CTRL_FILE );
					cout << "opening " << CTRL_FILE << " ";
					if( FT_SF_NoStr_Ctrl.is_open() == false )
					{
						cout << "fails" << endl;
						status = FAIL;
					}
					else
					{
						cout << "passes" << endl;
						if( status == PASS )
						{
							cout << "checking ctrl file contents ";
							FT_SF_NoStr_Ctrl.getline( temp, 100 );
							if( strcmp( FT_SF_NoStr_ctrl_check, temp ) == 0 )
							{
								cout << "passes with '"  << FT_SF_NoStr_ctrl_check << "'" << endl;
							}
							else
							{
								cout << "fails" << endl;
								cout << "'" << temp << "' should be '";
								cout << FT_SF_NoStr_ctrl_check << "'" << endl;
								status = FAIL;
							}
						}
						FT_SF_NoStr_Ctrl.close();
					}
				}
				//
				// read back state table results file
				//
				if( status == PASS )
				{
					ifstream	FT_SF_NoStr_Results( TEST_RESULTS );
					cout << "opening " << TEST_RESULTS << " ";
					if( FT_SF_NoStr_Results.is_open() == false )
					{
						cout << "fails" << endl;
						status = FAIL;
					}
					else
					{
						cout << "passes" << endl;
						i = 0;
						while( !FT_SF_NoStr_Results.eof()
								&& FT_SF_NoStr_results_check[ i ] != NULL
								&& status == PASS )
						{
							cout << "checking line " << i << " of " << TEST_RESULTS;
							FT_SF_NoStr_Results.getline( temp, 100 );
							if( strcmp( FT_SF_NoStr_results_check[ i ], temp ) == 0 )
							{
								cout << "passes with '" << FT_SF_NoStr_results_check[ i ] << "'" << endl;
							}
							else
							{
								cout << "fails" << endl;
								cout << "'" << temp << "' should be '";
								cout << FT_SF_NoStr_results_check[ i ] << "'" << endl;
								status = FAIL;
							}
							i++;
						}
						FT_SF_NoStr_Results.close();
					}
				}
			}
			delete( program );
		}

		//
		// recover from seg fault
		// one test string to recover
		// API names FT_SF_1Str_1() etc.
		//
		if( status == PASS )
		{
			sprintf( temp, "rm -f %s", CTRL_FILE );
		        system( temp );
	        	sprintf( temp, "rm -f %s", TEST_RESULTS );
		        system( temp );
		
			//
			// write state table files
			//
			ofstream	FT_SF_1Str_Ctrl( CTRL_FILE );
			FT_SF_1Str_Ctrl << FT_SF_1Str_ctrl_init << endl;
			FT_SF_1Str_Ctrl.close();

			ofstream	FT_SF_1Str_Results( TEST_RESULTS );
			int i = 0;
			while( FT_SF_1Str_results_init[ i ] != NULL )
			{
				FT_SF_1Str_Results << FT_SF_1Str_results_init[ i ] << endl;
				i++;
			}
			FT_SF_1Str_Results.close();

			if( status == PASS )
			{
				program = new( IT_ProgramInterface )( pri, eti, li, sti );
				cout << "constructor ";
			}
			if( program == NULL )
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
				string myString3( "FT_SF_1Str.prf" );
				cout << "starting FT_SF_1Str ";
				if( program->Start( myString3 ) == true )
				{
					cout << "passes" << endl;
				}
				else
				{
					cout << "fails" << endl;
					status = FAIL;
				}
				//
				// readback output file
				// and check
				//
				ifstream	FT_SF_1Str_log( "FT_SF_1Str.log" );
				cout << "opening FT_SF_1Str.log " << endl;
				if( FT_SF_1Str_log.is_open() == false )
				{
					cout << "fails" << endl;
					status = FAIL;
				}
				else
				{
					cout << "passes" << endl;
					i = 0;
					while( !FT_SF_1Str_log.eof() 
							&& FT_SF_1Str_check[ i ] != NULL
							&& status == PASS )
					{
						cout << "checking line " << i << " of FT_SF_1Str.log ";
						FT_SF_1Str_log.getline( temp, 100 );
						if( strcmp( FT_SF_1Str_check[ i ], temp ) == 0 )
						{
							cout << "passes with '" << FT_SF_1Str_check[ i ] << "'" << endl;
						}
						else
						{
							cout << "fails" << endl;
							cout << "'" << temp << "' should be '";
							cout << FT_SF_1Str_check[ i ] << endl;
							status = FAIL;
						}
						i++;
					}
					
					FT_SF_1Str_log.close();
				}
				//
				// readback state table ctrl file
				//
				if( status == PASS )
				{
					ifstream	FT_SF_1Str_Ctrl( CTRL_FILE );
					cout << "opening " << CTRL_FILE << " ";
					if( FT_SF_1Str_Ctrl.is_open() == false )
					{
						cout << "fails" << endl;
						status = FAIL;
					}
					else
					{
						cout << "passes" << endl;
						if( status == PASS )
						{
							cout << "checking ctrl file contents ";
							FT_SF_1Str_Ctrl.getline( temp, 100 );
							if( strcmp( FT_SF_1Str_ctrl_check, temp ) == 0 )
							{
								cout << "passes with '" << FT_SF_1Str_ctrl_check << "'" << endl;
							}
							else
							{
								cout << "fails" << endl;
								cout << "'" << temp << "' should be '";
								cout << FT_SF_1Str_ctrl_check << "'" << endl;
								status = FAIL;
							}
						}
						FT_SF_1Str_Ctrl.close();
					}
				}
				//
				// read back state table results file
				//
				if( status == PASS )
				{
					ifstream	FT_SF_1Str_Results( TEST_RESULTS );
					cout << "opening " << TEST_RESULTS << " ";
					if( FT_SF_1Str_Results.is_open() == false )
					{
						cout << "fails" << endl;
						status = FAIL;
					}
					else
					{
						cout << "passes" << endl;
						i = 0;
						while( !FT_SF_1Str_Results.eof()
								&& FT_SF_1Str_results_check[ i ] != NULL
								&& status == PASS )
						{
							cout << "checking line " << i << " of " << TEST_RESULTS;
							FT_SF_1Str_Results.getline( temp, 100 );
							if( strcmp( FT_SF_1Str_results_check[ i ], temp ) == 0 )
							{
								cout << "passes with '" << FT_SF_1Str_results_check[ i ] << "'" << endl;
							}
							else
							{
								cout << "fails" << endl;
								cout << "'" << temp << "' should be '";
								cout << FT_SF_1Str_results_check[ i ] << "'" << endl;
								status = FAIL;
							}
							i++;
						}
						FT_SF_1Str_Results.close();
					}
				}
			}
			delete( program );
		}
		if( pri != NULL )
		{
			delete( pri );
		}
		if( eti != NULL )
		{
			delete( eti );
		}
		if( li != NULL )
		{
			delete( li );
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
		cout << "==> FT_Program Passes <==" << endl;
	}
	else
	{
		cout << "==> FT_Program Fails <==" << endl;
	}

	return( status );
}

