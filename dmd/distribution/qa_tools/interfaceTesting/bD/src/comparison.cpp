//*********************************
//
// benchmark for DC stuff, based on Kaz's DCOnly
// program.
//
// This program presents a comparison of the different 
// kernel calls available for benchmark timing experiments.
// Tested:
// 	clock(): Macro defines 1000000 clock ticks/sec
// 		however clock itself returns resolution in
// 		increments of 10000 clock ticks, resolution
// 		is 10mSec.  No differentiation between user
// 		and system time. ANSI Standard.
// 	times(): Sysconf() returns only 100 ticks per second
// 		but times() returns in increments of 10 ticks,
// 		so the resolution is 10mSec. Tms buffer 
// 		differentiates between user, user_child, sys, 
// 		and sys_child.  Unix call.
// 	getrusage(): Resolution in uSec.  Differentiates 
// 		between user and sys, or with a second call
// 		between user_child and sys_child.  Has other
// 		information, such as number of swaps available
// 		also.  Unix call.
// 	gettimeofday(): Resolution in uSec.  No differentiation
// 		between user and sys times.  Unix call.
// 	ftime(); Resolution in uSec.  No differentiation
// 		between user and sys times.  ANSI standard.
//
// Order of preference and reasons:
// 	getrusage() 
// 		Pros: resolution, user vs sys, extra information
// 		Cons: Unix only
// 	ftime()
// 		Pros: resolution, portability
// 		Cons: No user/sys differentiation
//	gettimeofday()
//		Pros: resolution
// 		Cons: No user/sys differentiation, Unix only
// 	times()
// 		Pros: User/sys differentiation
// 		Cons: resolution, Unix only
// 	clock()
// 		Pros: Portability
// 		Cons: resolutiob, user/sys differentiation
//
//************************************************
#include <unistd.h>
#include <stdio.h>
#include <sys/time.h>
#include <sys/times.h>
#include <time.h>
#include <sys/resource.h>
#include <sys/timeb.h>
#include "CscDmd.h"

#define NUM_LOOPS 2 //100
#define V_HIGH 5 //32
#define SLEEP_TIME 10000
#define VOLTAGE_DELTA .1

//
// METHOD:
// 	0 = clock()
// 	1 = times() return
// 	2 = times() tms buffer
// 	3 = getrusage()
// 	4 = gettimeofday()
// 	5 = ftime()
#define METHOD 4

using namespace std;

static bool setVoltage( CSCDCLevelsPerSignalInterface* dcPins, double voltage, double dcRange );
static ofstream testLog;

//******************************************
//
// User Main Program
//
//*******************************************
int user_main( void )
{
 int i;
 time_t systime;
 systime = time( 0 );

 cout << "BD_START_TEST\n";

 //
 // open the test log
 //
 testLog.open( "bD.log" );
 testLog << "BD Test Log\n";
 testLog << "===========\n";
 testLog << "Date and Time: " << ctime( &systime ) << "\n";

#if METHOD == 0
 testLog << "CLOCKS_PER_SEC = " << CLOCKS_PER_SEC << "\n";
#endif
 //
 // getting mode
 //
 if( strcmp( getenv( "DMD_TESTER_MODE" ), "offline" ) == 0 )
 {
 	testLog << "\nOffline Mode\n";
 }
 else
 {
 	testLog << "\nOnline Mode\n";
 }

 //
 // set up measurement timer
 //
#if METHOD == 0
 clock_t start_ticks = 0;
 clock_t end_ticks = 0;
 double total_time = 0;
#elif METHOD == 1
 struct tms startBuf;
 struct tms endBuf;
 clock_t start_ticks = 0;
 clock_t end_ticks = 0;
 double total_time = 0;
 int ticksPerSecond = sysconf( _SC_CLK_TCK );
 testLog << "ticksPerSecond = " << ticksPerSecond << "\n";
 if( ticksPerSecond <= 0 )
 {
	 testLog << "ticksPerSecond = " << ticksPerSecond << "\n";
	 testLog << "Test Fails\n" ;
	 testLog.close();
	 cout << "BD_FAIL_TEST\n";
 }
#elif METHOD == 2
 struct tms startBuf;
 struct tms endBuf;
 clock_t start_ticks = 0;
 clock_t end_ticks = 0;
 double total_time = 0;
 int ticksPerSecond = sysconf( _SC_CLK_TCK );
 testLog << "ticksPerSecond = " << ticksPerSecond << "\n";
 if( ticksPerSecond <= 0 )
 {
	 testLog << "ticksPerSecond = " << ticksPerSecond << "\n";
	 testLog << "Test Fails\n" ;
	 testLog.close();
	 cout << "BD_FAIL_TEST\n";
 }
#elif METHOD == 3
 double total_time = 0;
 struct rusage startBuf;
 struct rusage endBuf;
#elif METHOD == 4
 struct timeval startBuf;
 struct timeval endBuf;
 double total_time = 0;
 struct timezone junk;
#elif METHOD == 5
 double total_time = 0;
 struct timeb startBuf;
 struct timeb endBuf;
#endif

 //
 // Enable sites ... This should go away, once system init/SOT function is done
 //
 cscExec->Sites()->setEnable( 0 );

 //
 // Define DCLevels
 //
 double dcRange = 8.0;
 CSCDCLevelsInterface* myDCs = cscTester->createDCLevels( "myDCs" );

 myDCs->addSignal( "ALL_PINs" );
 myDCs->addSignal( "ALL_INs" );
 myDCs->addSignal( "ALL_OUTs" );
    
 CSCDCLevelsPerSignalInterface* all_pins = myDCs->Signal( "ALL_PINs" );
 all_pins->disableDriver();
 if( setVoltage( all_pins, 0.0, dcRange ) == false )
 {
	 testLog << "Test Fails\n";
	 testLog.close();
	 cout << "BD_FAIL_TEST\n";
	 return( 1 );
 }

 cscTester->DCLevels( "myDCs" )->Signal( "ALL_INs" ) ->enableDriver();
 cscTester->DCLevels( "myDCs" )->Signal( "ALL_OUTs" )->enableDriver();

 //
 // Swing voltages
 //
 testLog << "\n";
 testLog << "Loop\tForce\tVIH\tVIL\tTotal System Time\n";
 testLog << "=======================================================================\n";

 for( int i=0 ; i<NUM_LOOPS ; ++i ) 
 {
	int site = 0;
 	cscExec->Sites()->setEnable( site );

	//
	// Controlling VIL
	//
	all_pins ->setForceLo();
	all_pins->setVIH( 1.5, dcRange );
	for( int volts=0 ; volts<=V_HIGH ; ++volts ) 
	{
		int status = 0;
		double voltage = volts*0.1;
		
		//
		// START TIMER
		//
#if METHOD == 0
		start_ticks = clock(); //times( &startBuf );
		testLog << "start_ticks = " << start_ticks << "\n";
#elif METHOD == 1
		start_ticks = times( &startBuf );
		testLog << "start_ticks = " << start_ticks << "\n";
#elif METHOD == 2
		times( &startBuf );
		start_ticks = startBuf.tms_utime + startBuf.tms_stime;
		testLog << "start_ticks = " << start_ticks << "\n";
#elif METHOD == 3
		getrusage( RUSAGE_SELF, &startBuf );
#elif METHOD == 4
		gettimeofday( &startBuf, &junk );
#elif METHOD == 5
		ftime( &startBuf );
#endif
		int j, k;
		for( j=0 ; j<100000000 ; j++ )
		{
			k = 0;
		}
		all_pins->setVIL( voltage, dcRange );
		//
		// STOP TIMER
		//
#if METHOD == 0
		end_ticks = clock(); //times( &endBuf );
		testLog << "end_ticks = " << end_ticks << "\n";
#elif METHOD == 1
		end_ticks = times( &endBuf );
		testLog << "end_ticks = " << end_ticks << "\n";
#elif METHOD == 2
		times( &endBuf );
		end_ticks = endBuf.tms_utime + endBuf.tms_stime;
		testLog << "end_ticks = " << end_ticks << "\n";
#elif METHOD == 3
		getrusage( RUSAGE_SELF, &endBuf );
#elif METHOD == 4
		gettimeofday( &endBuf, &junk );
#elif METHOD == 5
		ftime( &endBuf );
#endif
		
		//
		// log result
		//
#if METHOD == 0
		total_time = (( double )( end_ticks - start_ticks ))/(( double )CLOCKS_PER_SEC ); //ticksPerSecond);
#elif METHOD == 1
		total_time = (( double )( end_ticks - start_ticks ))/(( double )ticksPerSecond );
#elif METHOD == 2
		total_time = (( double )( end_ticks - start_ticks ))/(( double )ticksPerSecond );
#elif METHOD == 3
		total_time = ( double )( endBuf.ru_utime.tv_sec + endBuf.ru_stime.tv_sec - startBuf.ru_utime.tv_sec - startBuf.ru_stime.tv_sec ) + (( double )( endBuf.ru_utime.tv_usec + endBuf.ru_stime.tv_usec - startBuf.ru_utime.tv_usec - startBuf.ru_stime.tv_usec ))/( double )( 1000000 );
#elif METHOD == 4
		total_time = ( double )( endBuf.tv_sec - startBuf.tv_sec ) + (( double )( endBuf.tv_usec - startBuf.tv_usec ))/( double )( 1000000 );
#elif METHOD == 5
		total_time = ( double )( endBuf.time - startBuf.time ) + (( double )( endBuf.millitm - startBuf.millitm ))/ ( double )( 1000 );
#endif
		testLog << i << "\tForceLo\t" << "1.5\t" << voltage << "\t" << total_time << "\n";

		usleep( SLEEP_TIME ); // wait some in here...
	}

	//
 	// Controlling VIH
	//
 	all_pins ->setForceHi();
 	all_pins->setVIL( 1.5, dcRange );
 	for( int volts=V_HIGH ; volts>=0 ; --volts) 
 	{
		double voltage = volts * VOLTAGE_DELTA;
		//
		// START TIMER
		//
#if METHOD == 0
		start_ticks = clock(); //times( &startBuf );
		testLog << "start_ticks = " << start_ticks << "\n";
#elif METHOD == 1
		start_ticks = times( &startBuf );
		testLog << "start_ticks = " << start_ticks << "\n";
#elif METHOD == 2
		times( &startBuf );
		start_ticks = startBuf.tms_utime + startBuf.tms_stime;
		testLog << "start_ticks = " << start_ticks << "\n";
#elif METHOD == 3
		getrusage( RUSAGE_SELF, &startBuf );
#elif METHOD == 4
		gettimeofday( &startBuf, &junk );
#elif METHOD == 5
		ftime( &startBuf );
#endif
		int j, k;
		for( j=0 ; j<100000000 ; j++ )
		{
			k = 0;
		}
		all_pins->setVIH( voltage, dcRange );
		//
		// STOP TIMER
		//
#if METHOD == 0
		end_ticks = clock(); //times( &endBuf );
		testLog << "end_ticks = " << end_ticks << "\n";
#elif METHOD == 1
		end_ticks = times( &endBuf );
		testLog << "end_ticks = " << end_ticks << "\n";
#elif METHOD == 2
		times( &endBuf );
		end_ticks = endBuf.tms_utime + endBuf.tms_stime;
		testLog << "end_ticks = " << end_ticks << "\n";
#elif METHOD == 3
		getrusage( RUSAGE_SELF, &endBuf );
#elif METHOD == 4
		gettimeofday( &endBuf, &junk );
#elif METHOD == 5
		ftime( &endBuf );
#endif
		
		//
		// log result
		//
#if METHOD == 0
		total_time = (( double )( end_ticks - start_ticks ))/(( double )CLOCKS_PER_SEC ); //ticksPerSecond);
#elif METHOD == 1
		total_time = (( double )( end_ticks - start_ticks ))/(( double )ticksPerSecond );
#elif METHOD == 2
		total_time = (( double )( end_ticks - start_ticks ))/(( double )ticksPerSecond );
#elif METHOD == 3
		total_time = ( double )( endBuf.ru_utime.tv_sec + endBuf.ru_stime.tv_sec - startBuf.ru_utime.tv_sec - startBuf.ru_stime.tv_sec ) + (( double )( endBuf.ru_utime.tv_usec + endBuf.ru_stime.tv_usec - startBuf.ru_utime.tv_usec - startBuf.ru_stime.tv_usec ))/( double )( 1000000 );
#elif METHOD == 4
		total_time = ( double )( endBuf.tv_sec - startBuf.tv_sec ) + (( double )( endBuf.tv_usec - startBuf.tv_usec ))/( double )( 1000000 );
#elif METHOD == 5
		total_time = ( double )( endBuf.time - startBuf.time ) + (( double )( endBuf.millitm - startBuf.millitm ))/ ( double )( 1000 );
#endif
		testLog << i << "\tForceHi\t" << voltage << "\t1.5\t" << total_time << "\n";
		
		usleep( SLEEP_TIME ); // wait some in here...
 	}
 }

 if( setVoltage( all_pins, 0.0, dcRange ) == false )
 {
	 testLog << "Test Fails\n";
	 testLog.close();
	 cout << "BD_FAIL_TEST\n";
	 return( 1 );
 }
 all_pins->disableDriver();

 testLog.close();
 
 cout << "BD_PASS_TEST\n";

 return( 0 );
}


bool setVoltage( CSCDCLevelsPerSignalInterface* dcPins, double voltage, double dcRange )
{
 bool offline = false;
 double delta = .1;
 //
 // getting mode
 //
 if( strcmp( getenv( "DMD_TESTER_MODE" ), "offline" ) == 0 )
 {
 	offline = true;
 }
 else
 {
 	offline = false;
 }
                                             
 dcPins->setVIL( voltage, dcRange );
 //
 // if in offline, don't check
 //
 if( offline == false )
 {
 	double vilReadback = dcPins->getVIL();
 	if(( vilReadback < voltage - delta ) || vilReadback > voltage + delta )
 	{
	 	testLog << "VIL Readback fails\n";
	 	testLog << "Set " << voltage << "\n";
	 	testLog << "Readback " << vilReadback << "\n";
	 	testLog << "Delta " << delta << "\n";
	 	return( false );
	}
 }

 dcPins->setVIH( 0.0, dcRange );
 //
 // if in offline, don't check
 //
 if( offline == false )
 {
 	double vihReadback = dcPins->getVIH();
 	if(( vihReadback < voltage - delta ) || vihReadback > voltage + delta )
 	{
	 	testLog << "VIH Readback fails\n";
	 	testLog << "Set " << voltage << "\n";
	 	testLog << "Readback " << vihReadback << "\n";
	 	testLog << "Delta " << delta << "\n";
	 	return( false );
	}
 }

 return( true );
}
