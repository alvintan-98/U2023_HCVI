//
// main
//
#include <iostream>
#include <fstream>
#include <sstream>
#include <string.h>
#include <time.h>
#include "IT_ExecutionInterface.h"
#include "IT_ProgramInterface.h"

#define PASS 0
#define FAIL 1

using namespace std;

int
main( int argc, char*argv[])
{
	int 	status	= PASS;
	int	i = 0;
	char	temp[ 1000 ];
	char	date[ 100 ];
	time_t  systime;
	struct tm       tmtime;
	char    month[ 10 ];
	char    weekday[ 10 ];
	char    junk1[ 20 ];
	char    junk2[ 20 ];
	int	day;

	char    *FT_Indy_names[] =
	{
		"FT_Indy_1",
		"FT_Indy_2",
		"FT_Indy_3",
		"FT_Indy_4",
		NULL
	};

	char    *test_tokens[] =
	{
		"TEST_1",
		"TEST_2",
		"TEST_3",
		"TEST_4",
		"TEST_5",
		NULL
	};

	char    *FT_Indy_check[] =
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

		//
		// build date
		//
		systime = time( NULL );
		tmtime = *localtime( &systime );
		sscanf( asctime( &tmtime ), "%s %s %d %s %s", weekday, month, &day, junk1, junk2 );
		sprintf( date, "Date: %s %s %d", weekday, month, day );

		FT_Indy_check[ 1 ] = date;

		//
		// write the profile we will use
		//
		ofstream        FT_Indy_Prf( "FT_Indy.prf" );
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
		
		//
		// run it here
		//
#if DEBUG_FLAVOR == d
		IT_ExecutionInterface itt( "${DMD}/../distribution/qa_tools/interfaceTestTool/execution/files/ft_no_seg_d.job" );
#else
		IT_ExecutionInterface itt( "${DMD}/../distribution/qa_tools/interfaceTestTool/execution/files/ft_no_seg.job" );
#endif
		//
		// run the test
		//
		itt.RunTest();
		
		//
		// check the log
		//
		ifstream        FT_Indy_log( "FT_Indy.log" );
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
	}
	catch( ... )
	{
		cout << "Exception caught in main" << endl;
		status = FAIL;
	}

	cout << endl;
	if( status == 0 )
	{
		cout << "==> FT_No_Seg Passes <==" << endl;
	}
	else
	{
		cout << "==> FT_No_Seg  Fails <==" << endl;
	}

	return( status );
}

