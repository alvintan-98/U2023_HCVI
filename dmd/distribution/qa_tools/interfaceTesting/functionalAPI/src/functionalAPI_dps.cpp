//*********************************
//
// over all test suite
//
// contains:
//	timing
//	dc levels
//	dps
//	ppmu
//	sequencer
//
//*******************************
#include <iostream>
#include <fstream>
#include <time.h>

#ifdef WIN32
#include "csc_stubs.h"
#else
#include <unistd.h>
#include "CscDmd.h"
#endif

#define BUF_SIZE 10000

extern int timingTest( char * );
extern int dcTest( char * );
extern int dpsTest( char * );
extern int ppmuTest( char * );
extern int seqTest( char * );
extern int vfmTest( char * );
extern int header( int, char *, int );
extern void printTestingMode();

using namespace std;

int user_main( void )
{
	//
	// DEBUG
	//
#ifdef QA_DEBUG
	cout << "sleeping" << endl;
	sleep( 30 );
	cout << "awake" << endl;
#endif

	char buf[ BUF_SIZE ];
	int status = 0; // pass

	time_t systime;
	systime = time( 0 );

	//
	// open the test log
	// 
	ofstream testLog( "functionalAPI.log" );
	testLog << "functionalAPI Test Log\n";
	testLog << "===================\n";
	testLog << "Date and Time: " << ctime( &systime ) << "\n";

	printTestingMode();

	strcpy( buf, "" );
	status = header( timingTest( buf ), "Timing", status );
	testLog << buf;

	strcpy( buf, "" );
	status = header( dcTest( buf ), "DC Levels", status );
	testLog << buf;

	strcpy( buf, "" );
	status = header( dpsTest( buf ), "DPS Levels", status );
	testLog << buf;

	strcpy( buf, "" );
	status = header( ppmuTest( buf ), "PPMU", status );
	testLog << buf;

	strcpy( buf, "" );
	status = header( seqTest( buf ), "Sequencer", status );
	testLog << buf;

	strcpy( buf, "" );
	status = header( vfmTest( buf ), "VFM", status );
	testLog << buf;

	testLog.close();

	if( status == 0 )
	{
		cout << "FAPI_PASS" << endl;
	}
	else
	{
		cout << "FAPI_FAIL"  << endl;
	}

	return( status );
}


