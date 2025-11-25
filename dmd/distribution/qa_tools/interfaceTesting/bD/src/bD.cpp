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
#include "XW_Interface.h"

#ifdef CSC_BENCHMARK_EN
#include "CSCTracer.h"
CSCTracer bDTracer( "bD_tracer" );
#endif

#ifdef CSC_BENCHMARK_EN
#define NUM_LOOPS 1  // Leave at 1 for CSCTracer, there is no averaging
#define TEXT_SIZE 100
#else
#define NUM_LOOPS 1 //100
#endif

#define V_HIGH 32 //32
#define SLEEP_TIME 10000
#define VOLTAGE_DELTA .1

using namespace std;

static bool setVoltage( CSCDCLevelsPerSignalInterface* dcPins, double voltage, double dcRange );
static ofstream testLog;

//****************************************a
//
// User Main Program
//
//*******************************************
int user_main( void )
{
#ifdef CSC_BENCHMARK_EN
 bDTracer.specify( "M:" );
 //
 // set output for clock ticks
 //
 bDTracer.SetClockSel( CSCTracer::keClkSel_TSC );
 cout << "TRACER_CLOCK_TICKS\n";
 char text[ TEXT_SIZE ];
#endif

 int i;
 time_t systime;
 systime = time( 0 );
 char hostName[ MAXHOSTNAMELEN + 1 ];
 gethostname( hostName, MAXHOSTNAMELEN );

 cout << "BD_START_TEST\n";

 //
 // open the test log
 //
#ifdef CSC_BENCHMARK_EN
 cout << "TRACER_PRINT:BD Test Log\n";
 cout << "TRACER_PRINT:===========\n";
 cout << "TRACER_PRINT:Date and Time: " << ctime( &systime );
 cout << "TRACER_PRINT:Host: " << hostName << "\n\n";
#else
 testLog.open( "bD.log" );

 testLog << "BD Test Log\n";
 testLog << "===========\n";
 testLog << "Date and Time: " << ctime( &systime );
 testLog << "Host: " << hostName << "\n\n";
#endif

 //
 // getting mode
 //
 if( strcmp( getenv( "DMD_TESTER_MODE" ), "offline" ) == 0 )
 {
#ifdef CSC_BENCHMARK_EN
 	cout << "TRACER_PRINT:\n";
	cout << "TRACER_PRINT:Offline Mode\n";
#else
 	testLog << "\nOffline Mode\n";
#endif
 }
 else
 {
#ifdef CSC_BENCHMARK_EN
 	cout << "TRACER_PRINT:\n";
	cout << "TRACER_PRINT:Online Mode\n";
#else
 	testLog << "\nOnline Mode\n";
#endif
 }

 double voltage = 0;
 int volts = 0;
#ifndef CSC_BENCHMARK_EN
 struct timeval startGTD;
 struct timeval endGTD;
 double gtd_time = 0;
 double ave_gtd_time = 0;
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

 //myDCs->addSignal( "ALL_PINs" );
 //myDCs->addSignal( "ALL_INs" );
 //myDCs->addSignal( "ALL_OUTs" );
    
 CSCDCLevelsPerSignalInterface* all_pins = myDCs->Signal( "ALL_PINs" );
 all_pins->disableDriver();
 if( setVoltage( all_pins, 0.0, dcRange ) == false )
 {
#ifdef CSC_BENCHMARK_EN
	 cout << "TRACER_PRINT:Test Fails\n";
#else
	 testLog << "Test Fails\n";
	 testLog.close();
#endif
	 cout << "BD_FAIL_TEST\n";
	 return( 1 );
 }

 cscTester->DCLevels( "myDCs" )->Signal( "ALL_INs" ) ->enableDriver();
 cscTester->DCLevels( "myDCs" )->Signal( "ALL_OUTs" )->enableDriver();
 int site = 0;
 cscExec->Sites()->setEnable( site );

 //
 // Disclaimer
 //
#ifndef CSC_BENCHMARK_EN
 testLog << "\nDisclaimer\n";
 testLog << "==========\n";
 testLog << "The preferred function, getrusage(), for measuring user\n";
 testLog << "has a known race condition in linux which causes unpredictable\n";
 testLog << "results occasionally, thus it is not reliable for our test\n";
 testLog << "measurements.  Ftime() is deprecated but available, and\n";
 testLog << "clock_gettime() is not yet available.\n";
 testLog << "Therefore we must resort to gettimeofday(),\n";
 testLog << "which is straight all processes time.\n";
#endif
 //
 // Swing voltages
 //
#ifdef CSC_BENCHMARK_EN
 cout << "TRACER_PRINT:\n";
 cout << "TRACER_PRINT:Measure Voltage Set Time\n";
 cout << "TRACER_PRINT:========================\n";
 cout << "TRACER_PRINT:Number Loops = " << NUM_LOOPS << "\n\n";
 cout << "TRACER_PRINT:Vil\tsetVIL\twriteVIL\n";
 cout << "TRACER_PRINT:Volts\tClk Tks\tClk Tks\n";
 cout << "TRACER_PRINT:========================\n";
#else
 testLog << "\nMeasure Voltage Set Time\n";
 testLog << "========================\n";
 testLog << "Number Loops = " << NUM_LOOPS << "\n\n";
 testLog << "\t\t\tAve\n";
 testLog << "\t\t\tGTD\n";
 testLog << "Force\tVIH\tVIL\tTime\n";
 testLog << "===================================\n";
#endif
 //
 // Controlling VIL
 //
 all_pins ->setForceLo();
 all_pins->setVIH( 1.5, dcRange );
 for( volts=0 ; volts<=V_HIGH ; ++volts ) 
 {
	voltage = volts * VOLTAGE_DELTA;
#ifndef CSC_BENCHMARK_EN
	gtd_time = 0;
#endif
		
 	for( int i=0 ; i<NUM_LOOPS ; ++i ) 
 	{
		//
		// initialize VIL
		//
		all_pins->setVIL( 0, dcRange );
		//
		// START TIMER
		//
#ifdef CSC_BENCHMARK_EN
		sprintf( text, "set:_%.1fv\t", voltage );
		bDTracer.TimeStart( "TRACER_BD_LOG", "IGNORE" );
#else
		gettimeofday( &startGTD, 0 );
#endif
		//
		// run function
		//
		all_pins->setVIL( voltage, dcRange );
		//
		// STOP TIMER
		//
#ifdef CSC_BENCHMARK_EN
		bDTracer.TimeEnd( "TRACER_BD_LOG", text );
		//cout << bDTracer;
#else
		gettimeofday( &endGTD, 0 );
#endif
		
		//
		// running totals
		//
#ifdef CSC_BENCHMARK_EN
#else
		gtd_time += ( double )( endGTD.tv_sec - startGTD.tv_sec ) + ( double )( endGTD.tv_usec - startGTD.tv_usec )/( double )( 1000000 );
		
		usleep( SLEEP_TIME ); // wait some in here...
#endif
	}
	//
	// caculate averages
	//
#ifdef CSC_BENCHMARK_EN
#else
	//
	// log results
	//
	ave_gtd_time = gtd_time/NUM_LOOPS;
	testLog << "ForceLo\t" << "1.5\t" << voltage << "\t";
        testLog << ave_gtd_time << "\n";
#endif
 }
	char benchString[ 1000 ];
	char pathString[ 1000 ];
	char appString[ 1000 ];
	char *xml_filename = "bD_benchmark";
	XW_Interface *con = new XW_Interface ( "UNUSED 1", "UNUSED 2" );
	sprintf( appString, "bD benchmark_%s", getenv( "DMD_TESTER_MODE" ));
	con->SetAppName( appString );
	con->DataSetName( "bD Benchmark" );
	sprintf( benchString, "%f", ave_gtd_time );
	con->BenchmarkValue( benchString );
	con->ExitCondition( "0" );
	sprintf( pathString, "%s/%s_%s.xml", getenv( "DMD" ), xml_filename, getenv( "DMD_TESTER_MODE" ));
	con->Write( pathString );
	delete( con );


 if( setVoltage( all_pins, 0.0, dcRange ) == false )
 {
#ifdef CSC_BENCHMARK_EN
	 cout << "TRACER_PRINT:Test Fails\n";
#else
	 testLog << "Test Fails\n";
	 testLog.close();
#endif
	 cout << "BD_FAIL_TEST\n";
	 return( 1 );
 }

#ifndef CSC_BENCHMARK_EN
 testLog << "\nMeasure Voltage Set\\Get Time\n";
 testLog << "==============================\n";
 testLog << "Number Loops = " << NUM_LOOPS << "\n";
 testLog << "\t\t\tAve\n";
 testLog << "\t\t\tGTD\n";
 testLog << "Force\tVIH\tVIL\tTime\n";
 testLog << "===================================\n";

 //
 // Controlling VIL
 //
 all_pins ->setForceLo();
 all_pins->setVIH( 1.5, dcRange );
 for( volts=0 ; volts<=V_HIGH ; ++volts ) 
 {
	voltage = volts * VOLTAGE_DELTA;
	gtd_time = 0;
		
 	for( int i=0 ; i<NUM_LOOPS ; ++i ) 
 	{
		//
		// initialize VIL
		//
		all_pins->setVIL( 0, dcRange );
		//
		// START TIMER
		//
		gettimeofday( &startGTD, 0 );
		//
		// run function
		//
		all_pins->setVIL( voltage, dcRange );
		all_pins->getVIL();
		//
		// STOP TIMER
		//
		gettimeofday( &endGTD, 0 );
		//
		// running totals
		//
		gtd_time += ( double )( endGTD.tv_sec - startGTD.tv_sec ) + ( double )( endGTD.tv_usec - startGTD.tv_usec )/( double )( 1000000 );
		usleep( SLEEP_TIME ); // wait some in here...
	}
	//
	// caculate averages
	//
	ave_gtd_time = gtd_time/NUM_LOOPS;
	//
	// log results
	//
	testLog << "ForceLo\t" << "1.5\t" << voltage << "\t";
        testLog << ave_gtd_time << "\n";
 }
#endif

 if( setVoltage( all_pins, 0.0, dcRange ) == false )
 {
#ifdef CSC_BENCHMARK_EN
	 cout << "TRACER_PRINT:Test Fails\n";
#else
	 testLog << "Test Fails\n";
	 testLog.close();
#endif
	 cout << "BD_FAIL_TEST\n";
	 return( 1 );
 } 
 
 all_pins->disableDriver();

#ifndef CSC_BENCHMARK_EN
 testLog.close();
#endif
 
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
#ifdef CSC_BENCHMARK_EN
	 	cout << "TRACER_PRINT:VIL Readback fails\n";
	 	cout << "TRACER_PRINT:Set " << voltage << "\n";
	 	cout << "TRACER_PRINT:Readback " << vilReadback << "\n";
	 	cout << "TRACER_PRINT:Delta " << delta << "\n";
#else
	 	testLog << "VIL Readback fails\n";
	 	testLog << "Set " << voltage << "\n";
	 	testLog << "Readback " << vilReadback << "\n";
	 	testLog << "Delta " << delta << "\n";
#endif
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
#ifdef CSC_BENCHMARK_EN
	 	cout << "TRACER_PRINT:VIH Readback fails\n";
	 	cout << "TRACER_PRINT:Set " << voltage << "\n";
	 	cout << "TRACER_PRINT:Readback " << vihReadback << "\n";
	 	cout << "TRACER_PRINT:Delta " << delta << "\n";
#else
	 	testLog << "VIH Readback fails\n";
	 	testLog << "Set " << voltage << "\n";
	 	testLog << "Readback " << vihReadback << "\n";
	 	testLog << "Delta " << delta << "\n";
#endif
	 	return( false );
	}
 }

 return( true );
}
