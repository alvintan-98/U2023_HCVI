//*********************************
//
// benchmark for DC stuff, based on Kaz's DCOnly
// program.
//
//************************************************
#include <unistd.h>
#include <stdio.h>
#include <sys/time.h>
#include <sys/times.h>
#include <time.h>
#include <sys/resource.h>
#include <sys/timeb.h>
#include <sys/param.h>
#include "CscDmd.h"
#include "CSCTracer.h"

#define V_HIGH 32 //32
#define SLEEP_TIME 10000
#define VOLTAGE_DELTA .1
//const uint64_t  CPU_SPEED = 1977587000	// dhoskin-lnx
//const uint64_t  CPU_SPEED = 2395902000		// curacao-lnx
const uint64_t CPU_SPEED = 2396087000; 	// bonaire-lnx

using namespace std;

static bool setVoltage( CSCDCLevelsPerSignalInterface* dcPins, double voltage, double dcRange );

//****************************************a
//
// User Main Program
//
//*******************************************
int user_main( void )
{
 int i;
 time_t systime;
 systime = time( 0 );
 double voltage = 0;
 int volts = 0;
 struct timeval startGTD;
 struct timeval endGTD;
 double gtd_time = 0;
 double ave_gtd_time = 0;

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
 setVoltage( all_pins, 0.0, dcRange );

 cscTester->DCLevels( "myDCs" )->Signal( "ALL_INs" ) ->enableDriver();
 cscTester->DCLevels( "myDCs" )->Signal( "ALL_OUTs" )->enableDriver();
 int site = 0;
 cscExec->Sites()->setEnable( site );
 //
 // Controlling VIL
 //
 all_pins ->setForceLo();
 all_pins->setVIH( 1.5, dcRange );

 cout << endl;
 cout << "Testing with CSCTracer" << endl;
 cout << "======================" << endl;

 CSC_BENCHMARK_CREATE( test_ordinal, "test_ordinal", CPU_SPEED );

 for( volts=0 ; volts<=V_HIGH ; ++volts ) 
 {
	voltage = volts * VOLTAGE_DELTA;
 	//
 	// initialize VIL
 	//
 	all_pins->setVIL( 0, dcRange );
		
	cout << "vil =  " << voltage << "\tTime interval (secs) = ";
	usleep( 1 );
	//
	// START TIMER
	//
	CSC_BENCHMARK_START_ORD( test_ordinal, 0 );
	//
	// run function
	//
	all_pins->setVIL( voltage, dcRange );
	//
	// STOP TIMER
	//
	CSC_BENCHMARK_END_ORD( test_ordinal, 0, false );
	
	usleep( SLEEP_TIME ); // wait some in here...
 }

 cout << endl;
 cout << "Testing with gettimeofday()" << endl;
 cout << "===========================" << endl;

 for( volts=0 ; volts<=V_HIGH ; ++volts ) 
 {
	voltage = volts * VOLTAGE_DELTA;
	gtd_time = 0;
 	//
 	// initialize VIL
 	//
 	all_pins->setVIL( 0, dcRange );
	usleep( 1 );

	//
	// START TIMER
	//
	gettimeofday( &startGTD, 0 );
	//
	// run function
	//
	all_pins->setVIL( voltage, dcRange );
	//
	// STOP TIMER
	//
	gettimeofday( &endGTD, 0 );
	
	//
	// running totals
	//
	gtd_time = ( double )( endGTD.tv_sec - startGTD.tv_sec ) + ( double )( endGTD.tv_usec - startGTD.tv_usec )/( double )( 1000000 );
	cout << "vil =  " << voltage << "\tTime interval (secs) = " << gtd_time << endl;
		
	usleep( SLEEP_TIME ); // wait some in here...
 }

 all_pins->disableDriver();

 return( 0 );
}


bool setVoltage( CSCDCLevelsPerSignalInterface* dcPins, double voltage, double dcRange )
{
 bool offline = false;
 double delta = .1;
                                             
 dcPins->setVIL( voltage, dcRange );
 dcPins->setVIH( 0.0, dcRange );

 return( true );
}
