#include <unistd.h>
#include <time.h>
#include "CscDmd.h"

#define PANDA_DELTA .01

using namespace std;

//******************************************
//
// User Main Program
// 
// A simple rewriting of Kaz's Pandemonium program
//
// Details are streamed into the test log, but not to the screen
// This is to keep the io stream clean for fail/pass
// messages needed by Expect and Awk for automated 
// runs.
//
//*******************************************
int user_main( void )
{
 int i;
 time_t systime;
 systime = time( 0 );
 bool offline = false;

 cout << "PANDA_START_TEST\n";

 //
 // open the test log
 //
 ofstream testLog( "panda.log" );
 testLog << "Panda Test Log\n";
 testLog << "==============\n";
 testLog << "Date and Time: " << ctime( &systime ) << "\n";

 //
 // getting mode
 //
 if( strcmp( getenv( "DMD_TESTER_MODE" ), "offline" ) == 0 )
 {
	 offline = true;
	 testLog << "Offline Mode\n";
 }
 else
 {
	 offline = false;
	 cout << "Online Mode\n";
 }
 
 //
 // create timing
 //
 testLog << "Timing Group Tests\n";
 testLog << "Create Timing\n";
 cscTester->createTiming( "myTiming1" );
 cscTester->createTiming( "myTiming2" );
 cscTester->createTiming( "myTiming3" );

 // 
 // test timing size and names
 //
 testLog << "Read back number of Timing Names\n";
 vector<string> timingNames;
 cscTester->getTimingNames( timingNames );
 if( timingNames.size() != 3 )
 {
	testLog << "Read back " << timingNames.size() << " should be 3\n";
	testLog << "Test failed\n";
  	cout << "PANDA_FAIL_TEST\n";
	testLog.close();
	return( 1 );
 }
 testLog << "Correct\n";

 testLog << "Read back timing name myTiming1\n";
 if( strcmp(( timingNames[ 0 ]).data(), "myTiming1" ) != 0 )
 {
	testLog << "Read back " << ( timingNames[ 0 ]).data() << " should be myTiming1\n";
	testLog << "Test failed\n";
  	cout << "PANDA_FAIL_TEST\n";
	testLog.close();
	return( 1 );
 }

 testLog << "Read back timing name myTiming2\n";
 if( strcmp(( timingNames[ 1 ]).data(), "myTiming2" ) != 0 )
 {
	testLog << "Read back " << ( timingNames[ 1 ]).data() << " should be myTiming2\n";
	testLog << "Test failed\n";
  	cout << "PANDA_FAIL_TEST\n";
	testLog.close();
	return( 1 );
 }

 testLog << "Read back timing name myTiming3\n";
 if( strcmp(( timingNames[ 2 ]).data(), "myTiming3" ) != 0 )
 {
	testLog << "Read back " << ( timingNames[ 2 ]).data() << " should be myTiming3\n";
	testLog << "Test failed\n";
  	cout << "PANDA_FAIL_TEST\n";
	testLog.close();
	return( 1 );
 }
 testLog << "Correct\n";

 // 
 // destroy timing
 //
 testLog << "Remove Timing\n";
 cscTester->removeTiming( "myTiming1" );
 cscTester->removeTiming( "myTiming2" );
 cscTester->removeTiming( "myTiming3" );

 //
 // create myTiming and check pointer
 //
 testLog << "\nWaveform Table Tests\n";
 testLog << "Creating myTiming and checking pointer return\n";
 CSCTimingInterface* myTiming = cscTester->createTiming( "myTiming" );
 if( myTiming == NULL )
 {
	testLog << "Null pointer detected\n";
	testLog << "Test failed\n";
  	cout << "PANDA_FAIL_TEST\n";
	testLog.close();
	return( 1 );
 }
 testLog << "Correct\n";

 //
 // create waveform tables
 //
 testLog << "Waveform Table Creation\n";
 cscTester->Timing( "myTiming" )->createWft( "myWft1" );
 cscTester->Timing( "myTiming" )->createWft( "myWft2" );
 cscTester->Timing( "myTiming" )->createWft( "myWft3" );

 //
 // readback waveform table names
 //
 testLog << "Reading back number of waveform table names\n";
 vector<string> wftNames;
 cscTester->Timing( "myTiming" )->getWftNames( wftNames );
 if( wftNames.size() != 3 )
 {
	testLog << "Read back " << wftNames.size() << " should be 3\n";
	testLog << "Test failed\n";
	cout << "PANDA_FAIL_TEST\n";
	testLog.close();
	return( 1 );
 }
 testLog << "Correct\n";
 testLog << "Read back waveform table names\n";
 if( strcmp(( wftNames[ 0 ]).data(), "myWft1" ) != 0 )
 {
	testLog << "Read back " << ( wftNames[ 0 ]).data() << " should be myWft1\n";
	testLog << "Test Failed\n";
	cout << "PANDA_FAIL_TEST\n";
	testLog.close();
	return( 1 );
 }	
 if( strcmp(( wftNames[ 1 ]).data(), "myWft2" ) != 0 )
 {
	testLog << "Read back " << ( wftNames[ 1 ]).data() << " should be myWft2\n";
	testLog << "Test Failed\n";
	cout << "PANDA_FAIL_TEST\n";
	testLog.close();
	return( 1 );
 }	
 if( strcmp(( wftNames[ 2 ]).data(), "myWft3" ) != 0 )
 {
	testLog << "Read back " << ( wftNames[ 2 ]).data() << " should be myWft3\n";
	testLog << "Test Failed\n";
	cout << "PANDA_FAIL_TEST\n";
	testLog.close();
	return( 1 );
 }	
 testLog << "Correct\n";

 //
 // remove waveform tables
 // 
 cscTester->Timing( "myTiming" )->removeWft( "myWft1" );
 cscTester->Timing( "myTiming" )->removeWft( "myWft2" );
 cscTester->Timing( "myTiming" )->removeWft( "myWft3" );

 //
 // waveform table functionality
 // 
 testLog << "\nWaveform table functionality tests\n";

 //
 // check pointer return to waveform table creation
 //
 testLog << "Creating waveform table creation and checking pointer return\n";
 CSCWaveformTableInterface* myWft = myTiming->createWft( "myWft" );
 if( myWft == NULL )
 {
	testLog << "Null pointer detected\n";
	testLog << "Test failed\n";
  	cout << "PANDA_FAIL_TEST\n";
	testLog.close();
	return( 1 );
 }
 testLog << "Correct\n";

 //
 // check setPeriod/getPeriod
 //
 testLog << "Checking setPeriod/getPeriod\n";
 double periodSet = 100e-9;
 myWft->setPeriod( periodSet );
 double periodGet = cscTester->Timing( "myTiming" )->Wft( "myWft" )->getPeriod();
 double periodDelta = fabs( PANDA_DELTA * periodSet );
 if( offline == false )
 {
 	if( periodGet < ( periodSet - periodDelta ) || periodGet > ( periodSet + periodDelta ))
	{
	 	testLog << "Period set = " << periodSet << "\n";
	 	testLog << "Period get = " << periodGet << "\n";
	 	testLog << "Period delta = " << periodDelta << "\n";
	 	testLog << "Test failed\n";
	 	cout << "PANDA_FAIL_TEST\n";
	 	testLog.close();
	 	return( 1 );
	}
 testLog << "Correct\n";
 }
 else
 {
	 testLog << "Set/get results ignored in offline\n";
 }

 
 //
 // testing signal add and removal
 //
 testLog << "Associating two signals to a waveform table\n";
 myWft->addSignal( "ALL_PINs" );
 myWft->addSignal( "ALL_INs" );

 //
 // check number of signal names
 //
 testLog << "Checking for two signal names\n";
 vector<string> signalNames;
 myWft->getSignalNames( signalNames );
 if( signalNames.size() != 2 )
 {
	testLog << "Read back " << signalNames.size() << " should be 2\n";
	testLog << "Test failed\n";
	cout << "PANDA_FAIL_TEST\n";
	testLog.close();
	return( 1 );
 }
 testLog << "Correct\n";
 testLog << "Read back signal names\n";
 if( strcmp(( signalNames[ 0 ]).data(), "ALL_INs" ) != 0 )
 {
	testLog << "Read back " << ( signalNames[ 0 ]).data() << " should be ALL_INs\n";
	testLog << "Test Failed\n";
	cout << "PANDA_FAIL_TEST\n";
	testLog.close();
	return( 1 );
 }	
 if( strcmp(( signalNames[ 1 ]).data(), "ALL_PINs" ) != 0 )
 {
	testLog << "Read back " << ( signalNames[ 1 ]).data() << " should be ALL_PINs\n";
	testLog << "Test Failed\n";
	cout << "PANDA_FAIL_TEST\n";
	testLog.close();
	return( 1 );
 }	
 testLog << "Correct\n";
 testLog << "Disassociating a signal from the waveform table\n";
 myWft->releaseSignal( "ALL_INs" );
 testLog << "Checking remaining size and name\n";
 vector<string> signal2Names;
 myWft->getSignalNames( signal2Names );
 if( signal2Names.size() != 1 )
 {
	testLog << "Read back " << signal2Names.size() << " should be 1\n";
	testLog << "Test failed\n";
	cout << "PANDA_FAIL_TEST\n";
	testLog.close();
	return( 1 );
 }
 testLog << "Correct\n";
 testLog << "Read back signal name \n";
 if( strcmp(( signal2Names[ 0 ]).data(), "ALL_PINs" ) != 0 )
 {
	testLog << "Read back " << ( signal2Names[ 0 ]).data() << " should be ALL_PINs\n";
	testLog << "Test Failed\n";
	cout << "PANDA_FAIL_TEST\n";
	testLog.close();
	return( 1 );
 }	
 testLog << "Correct\n";
 
 //
 // test signal
 //
 testLog << "\nSignal Tests\n";

 //
 // create signal and test pointer
 //
 testLog << "Creating signal and checking pointer return\n";
 CSCTimingPerSignalInterface* myTps = myWft->Signal( "ALL_PINs" );
 if( myTps == NULL )
 {
	testLog << "Null pointer detected\n";
	testLog << "Test failed\n";
  	cout << "PANDA_FAIL_TEST\n";
	testLog.close();
	return( 1 );
 }
 testLog << "Correct\n";
    
 //
 // create and test DPIN128 interface
 //
 testLog << "Creating DPIN128 interface and checking pointer return\n";
 CSCDPIN128TimingInterface* all_pins = myTps->DPIN128();
 if( all_pins == NULL )
 {
	testLog << "Null pointer detected\n";
	testLog << "Test failed\n";
  	cout << "PANDA_FAIL_TEST\n";
	testLog.close();
	return( 1 );
 }
 testLog << "Correct\n";

 //
 // Test set/getTimingChannel()
 // 
 testLog << "Test set/get timing channel\n";
 unsigned long tc_set = 0;
 myTps->setTimingChannel( tc_set );
 unsigned long tc_get = myTps->getTimingChannel();
 if( offline == false )
 {
 	if( tc_set != tc_get )
 	{
		testLog << "Set = " << tc_set << " get = " << tc_get << "\n";
		testLog << "Test failed\n";
  		cout << "PANDA_FAIL_TEST\n";
		testLog.close();
		return( 1 );
 	}
 	testLog << "Correct\n";
 }
 else
 {
	 testLog << "Set/get results ignored in offline\n";
 }

 //
 // Test set/getFormat();
 //
 testLog << "Test set/get format\n";
 CSCDPIN128TimingFormat format_set = RZ;
 all_pins->setFormat( format_set );
 CSCDPIN128TimingFormat format_get = all_pins->getFormat();
 if( offline == false )
 {
 	if( format_set != format_get )
 	{
		testLog << "Set = " << format_set << " get = " << format_get << "\n";
		testLog << "Test failed\n";
  		cout << "PANDA_FAIL_TEST\n";
		testLog.close();
		return( 1 );
 	}
 	testLog << "Correct\n";
 }
 else
 {
	 testLog << "Set/get results ignored in offline\n";
 }

 //
 // Test set/getDriveTime()
 //
 testLog << "Test set/get drive time\n";
 testLog << "Leading set\n";
 double leading_set  = periodSet/4;
 all_pins->setDriveTime( 0, leading_set );
 double leading_get  = all_pins->getDriveTime( 0 );
 double leadDelta = 1e-9;
 if( offline == false )
 {
	if( leading_get < leading_set - leadDelta || leading_get > leading_set + leadDelta )
 	{
		testLog << "Set = " << leading_set << " Get = " << leading_get << "\n";
		testLog << "Delta = " << leadDelta << "\n";
		testLog << "Test failed\n";
  		cout << "PANDA_FAIL_TEST\n";
		testLog.close();
		return( 1 );
 	}
 	testLog << "Correct\n";
 }
 else
 {
	 testLog << "Set/get results ignored in offline\n";
 }

 testLog << "Trailing set\n";
 double trailing_set = periodSet/4*3;
 double trailDelta = fabs( PANDA_DELTA * trailing_set );
 all_pins->setDriveTime( 1, trailing_set );
 double trailing_get = all_pins->getDriveTime( 1 );
 if( offline == false )
 {
	if( trailing_get < trailing_set - trailDelta || trailing_get > trailing_set + trailDelta )
 	{
		testLog << "Set = " << trailing_set << " get = " << trailing_get << "\n";
		testLog << "Delta = " << trailDelta << "\n";
		testLog << "Test failed\n";
  		cout << "PANDA_FAIL_TEST\n";
		testLog.close();
		return( 1 );
 	}
 	testLog << "Correct\n";
 }
 else
 {
	 testLog << "Set/get results ignored in offline\n";
 }

 //
 // Test set/getEdgeeTime()
 //
 testLog << "Test set/get edge timing\n";
 double edge_set  = periodSet/2;
 double edgeDelta = fabs( PANDA_DELTA * edge_set );
 all_pins->setCompareTime( edge_set );
 double edge_get  = all_pins->getCompareTime();
 if( offline == false )
 {
	if( edge_get < edge_set - edgeDelta || edge_get > edge_set + edgeDelta )
 	{
		testLog << "Set = " << edge_set << " get = " << edge_get << "\n";
		testLog << "Delta = " << edgeDelta << "\n";
		testLog << "Test failed\n";
  		cout << "PANDA_FAIL_TEST\n";
		testLog.close();
		return( 1 );
 	}
 	testLog << "Correct\n";
 }
 else
 {
	 testLog << "Set/get results ignored in offline\n";
 }

 testLog << "\nTest Passed\n";  
 testLog.close();

 cout << "PANDA_PASS_TEST\n";

 return( 0 );
}
