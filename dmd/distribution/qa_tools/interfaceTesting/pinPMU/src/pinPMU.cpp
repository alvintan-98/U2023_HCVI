#include <unistd.h>
#include "CscDmd.h"

#define PINPMU_DELTA .01

using namespace std;

char* resName = "DIG01";

//*******************************************
// 
// Simple Pin PMU test
//
// results are assumed to fail with the 
// DUT pins floating, purpose is for set/get
// and seg faults
//
//*******************************************

int user_main( void ) 
{
 cout << "PINPMU_START_TEST\n";
 bool offline = false;
 
 //
 // open the test log
 //
 time_t systime; 
 systime= time ( 0 );
 ofstream testLog( "pinPMU.log" );
 testLog << "PinPMU Test Log\n";
 testLog << "===============\n";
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
	 cout << "Online Mode \n";
 }
 
 CSCControlFlags result   = FAIL;

 double ForceCurrentValue = -200.0e-6; // Iforce to -200.0uA
 double PPmuCmpHiValue    = -0.3;
 double PPmuCmpLoValue    = -1.0;
 double PPmuCmpRange      =  8.0;

 // 
 // Disable drivers
 //
 testLog << "Creating DCLevels\n";
 CSCDCLevelsInterface *myLevels = cscTester->createDCLevels( "hcLevels" );
 if( myLevels == NULL )
 {
	 testLog << "DCLevels() returned NULL pointer\n";
	 testLog << "Test failed\n";
	 cout << "PINPMU_FAIL_TEST\n";
	 testLog.close();
	 cscTester->removeDCLevels( "hcLevels" );
	 return( 1 );
 }
 testLog << "Done\n";
 testLog << "Adding signal ALL_PINs\n";
 myLevels->addSignal( "ALL_PINs" );
 vector<string> signalNames;
 myLevels->getSignalNames( signalNames );
 if( signalNames.size() != 1 )
 {
	 testLog << "Read back size " << signalNames.size() << " should be 1\n";
	 testLog << "Test failed\n";
	 cout << "PINPMU_FAIL_TEST\n";
	 testLog.close();
	 cscTester->removeDCLevels( "hcLevels" );
	 return( 1 );
 }
 if( strcmp (( signalNames[ 0 ]).data(), "ALL_PINs" ) != 0 )
 {
	 testLog << "Read back signal name " << ( signalNames[ 0 ]).size() << " should be ALL_PINs\n";
	 testLog << "Test failed\n";
	 cout << "PINPMU_FAIL_TEST\n";
	 testLog.close();
	 cscTester->removeDCLevels( "hcLevels" );
	 return( 1 );
 }
 testLog << "Correct\n";
 testLog << "Associating pins to dc levels\n";
 CSCDCLevelsPerSignalInterface *mySignal = myLevels->Signal( "ALL_PINs" );
 if( mySignal == NULL )
 {
	 testLog << "Levels Signal() returned NULL pointer\n";
	 testLog << "Test failed\n";
	 cout << "PINPMU_FAIL_TEST\n";
	 testLog.close();
	 cscTester->removeDCLevels( "hcLevels" );
	 return( 1 );
 }
 testLog << "Done\n";
 testLog << "Disabling the Driver\n";
 mySignal->disableDriver();
 testLog << "Done\n";

 //
 // set up 'ALL_PINs' with PMU
 //
 testLog << "Setting up 'All_Pins' for PMU\n";
 CSCPinPMUInterface* hcPpmu = cscTester->PinPMU();
 if( hcPpmu == NULL )
 {
	 testLog << "PinPMU() returned NULL pointer\n";
	 testLog << "Test failed\n";
	 cout << "PINPMU_FAIL_TEST\n";
	 testLog.close();
	 cscTester->removeDCLevels( "hcLevels" );
	 return( 1 );
 }
 CSCPinPMUPerSignalInterface* hcPpmuPins = hcPpmu->Signal( "ALL_PINs" );
 if( hcPpmuPins == NULL )
 {
	 testLog << "PMU Signal() returned NULL pointer\n";
	 testLog << "Test failed\n";
	 cout << "PINPMU_FAIL_TEST\n";
	 testLog.close();
	 cscTester->removeDCLevels( "hcLevels" );
	 return( 1 );
 }
 testLog << "Done\n";

 // 
 // set up pmu
 //
 testLog << "Setting Force Mode\n";
 hcPpmuPins->setForceMode( IFVM );
 CSCForceMode myForceMode = hcPpmuPins->getForceMode();
 if( offline == false )
 {	
	 if( myForceMode != IFVM )
	 {
		 testLog << "Force mode set = IFVM\n";
		 testLog << "Force mode get = " << myForceMode << "\n";
		 testLog << "Test failed\n";
		 testLog.close();
	 	 cscTester->removeDCLevels( "hcLevels" );
		 return( 1 );
	 }
	 testLog << "Correct\n";
 }
 else
 {
	 testLog << "Set/get results ignored in offline mode\n";
 }

 testLog << "Setting force current value\n";
 double iSetValue = 512.0e-6;
 hcPpmuPins->setIForce( ForceCurrentValue, iSetValue );
 double iDelta = fabs( PINPMU_DELTA * iSetValue );
 double iGetValue = hcPpmuPins->getIForce();
 if( offline == false )
 {	
	 if( iGetValue < ForceCurrentValue - iDelta || iGetValue > ForceCurrentValue + iDelta )
	 {
		 testLog << "Force current set = " << ForceCurrentValue << "\n";
		 testLog << "Force current get = " << iGetValue << "\n";
		 testLog << "Delta = " << iDelta << "\n";
		 testLog << "Test failed\n";
		 testLog.close();
	 	 cscTester->removeDCLevels( "hcLevels" );
		 return( 1 );
	 }
	 testLog << "Correct\n";
 }
 else
 {
	 testLog << "Set/get results ignored in offline mode\n";
 }
 
 testLog << "Setting V Limit High\n";
 hcPpmuPins->setVLimitHi( PPmuCmpHiValue, PPmuCmpRange );
 double vHiDelta = fabs( PINPMU_DELTA * PPmuCmpHiValue );
 double vGetHiValue = hcPpmuPins->getVLimitHi();
 if( offline == false )
 {	
	 if( vGetHiValue < PPmuCmpHiValue - vHiDelta || vGetHiValue > PPmuCmpHiValue + vHiDelta )
	 {
		 testLog << "V Limit Hi set = " << PPmuCmpHiValue << "\n";
		 testLog << "V Limit Hi get = " << vGetHiValue << "\n";
		 testLog << "Delta = " << vHiDelta << "\n";
		 testLog << "Test failed\n";
		 testLog.close();
	 	 cscTester->removeDCLevels( "hcLevels" );
		 return( 1 );
	 }
	 testLog << "Correct\n";
 }
 else
 {
	 testLog << "Set/get results ignored in offline mode\n";
 }
 
 testLog << "Setting V Limit Low\n";
 hcPpmuPins->setVLimitLo( PPmuCmpLoValue, PPmuCmpRange );
 double vLoDelta = fabs( PINPMU_DELTA * PPmuCmpLoValue );
 double vGetLoValue = hcPpmuPins->getVLimitLo();
 if( offline == false )
 {	
	 if( vGetLoValue < PPmuCmpLoValue - vLoDelta || vGetLoValue > PPmuCmpLoValue + vLoDelta )
	 {
		 testLog << "V Limit Lo set = " << PPmuCmpLoValue << "\n";
		 testLog << "V Limit Lo get = " << vGetLoValue << "\n";
		 testLog << "Delta = " << vLoDelta << "\n";
		 testLog << "Test failed\n";
		 testLog.close();
	 	 cscTester->removeDCLevels( "hcLevels" );
		 return( 1 );
	 }
	 testLog << "Correct\n";
 }
 else
 {
	 testLog << "Set/get results ignored in offline mode\n";
 }
 
 //
 // measure
 //
 testLog << "Connecting PMU\n";
 hcPpmuPins->connect();
 usleep( 1000 );
 testLog << "Done\n";

 testLog << "Turning PMU on\n";
 hcPpmuPins->turnOn();
 usleep( 10000 );
 testLog << "Done\n";

 testLog << "Acquiring Fail Data\n";
 hcPpmu->acquireFailData();
 testLog << "Done\n";

 testLog << "Turning PMU off\n";
 hcPpmuPins->turnOff();
 testLog << "Done\n";

 testLog << "Disconnecting PMU\n";
 hcPpmuPins->disconnect();
 testLog << "Done\n";

 //
 // This is **NOT** hooked up to anything, expect failure
 //
 result = hcPpmuPins->getFailStatus();
 if( offline == false )
 {
	 if( result != PASS )
	 {
		 testLog << "getFailStatus() returns " << result << "\n";
		 testLog << "expected result is PASS (0x2085)\n";
		 testLog << "Test failed\n";
		 cout << "PINPMU_FAIL_TEST\n";
		 testLog.close();
	 	 cscTester->removeDCLevels( "hcLevels" );
		 return( 1);
	 }
	 testLog << "Correct\n";
 }
 else
 {
	 testLog << "Fail results ignored in offline mode\n";
 }
 
 testLog << "\nTest Passed\n";
 testLog.close();
 cscTester->removeDCLevels( "hcLevels" );

 
 cout << "PINPMU_PASS_TEST\n";

 return( 0 );
}

