#include <unistd.h>
#include <time.h>
#include "CscDmd.h"

using namespace std;

//******************************************
//
// User Main Program
//
// A simple rewrite of Kaz's Accordian program
//
// Since system initialization requires outside
// support and pattern loading doesn't currently work, I'm
// striiping out the sequencer run and using only the sets
// with gets added as a simple, far from complete interface
// test.  dh 10/15/03
//
//*******************************************
int user_main( void )
{
 int i;
 time_t systime;
 systime = time( 0 );
 double vDelta = .01;
 double vGot = 0;
 bool offline = false;

 cout << "SQUEEZEBOX_START_TEST\n";

 //
 // open the test log
 // 
 ofstream testLog( "squeezeBox.log" );
 testLog << "SqueezeBox Test Log\n";
 testLog << "===================\n";
 testLog << "Date and Time: " << ctime( &systime ) << "\n";

 //
 // get mode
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
 // Define DCLevels
 //
 double dcRange = 8.0;
 testLog << "Setting 'dcRange' to " << dcRange << "V\n";

 //
 // Create DC object
 //
 testLog << "Creating DC object\n";
 CSCDCLevelsInterface* myDCs = cscTester->createDCLevels( "myDCs" );
 testLog << "DC object pointer read back\n";
 if( myDCs == NULL )
 {
	 testLog << "Null pointer detected\n";
	 testLog << "Test failed\n";
	 cout << "SQUEEZEBOX_FAIL_TEST\n";
	 testLog.close();
	 return( 1 );
 }
 testLog << "Correct\n";

 //
 // read back object name
 //
 testLog << "Reading back number of DC object names\n";
 vector<string> dcNames;
 cscTester->getDCLevelsNames( dcNames );
 if( dcNames.size() != 1 )
 {
	 testLog << "Read back " << dcNames.size() << " should be 1\n";
	 testLog << "Test failed\n";
	 cout << "SQUEEZEBOX_FAIL_TEST\n";
	 testLog.close();
	 return( 1 );
 }
 testLog << "Correct\n";
 testLog << "Reading back DC object names\n";
 if( strcmp(( dcNames[ 0 ]).data(), "myDCs" ) != 0 )
 {
	 testLog << "Read back " << ( dcNames[ 0 ]).data() << " should be myDCs\n";
	 testLog << "Test failed\n";
	 cout << "SQUEEZEBOX_FAIL_TEST\n";
	 testLog.close();
	 return( 1 );
 }
 testLog << "Correct\n";

 //
 // Associate signals to DC object
 //
 testLog << "Associating signals to DC object\n";
 myDCs->addSignal( "ALL_PINs" );
 myDCs->addSignal( "ALL_INs" );
 myDCs->addSignal( "ALL_OUTs" );
 testLog << "Reading back number of signal names\n";
 vector<string> signalNames;
 myDCs->getSignalNames( signalNames );
 if( signalNames.size() != 3 )
 {
	 testLog << "Read back " << signalNames.size() << " should be 3\n";
	 testLog << "Test failed\n";
	 cout << "SQUEEZEBOX_FAIL_TEST\n";
	 testLog.close();
	 return( 1 );
 }
 testLog << "Correct\n";
 testLog << "Reading back signal names\n";
 bool found = false;
 for( i=0 ; i<3 ; i++ )
 {
	 if( strcmp(( signalNames[ i ]).data(), "ALL_PINs" ) == 0 )
	 {
		 found = true;
	 }
 }
 if( found == false )
 {
	testLog << "Signal name ALL_PINs not found\n";
	testLog << "Test failed\n";
	cout << "SQUEEZEBOX_FAIL_TEST\n";
	testLog.close();
	return( 1 );
 }
 found = false;
 for( i=0 ; i<3 && found==false ; i++ )
 {
	 if( strcmp(( signalNames[ i ]).data(), "ALL_INs" ) == 0 )
	 {
		 found = true;
	 }
 }
 if( found == false )
 {
	testLog << "Signal name ALL_INs not found\n";
	testLog << "Test failed\n";
	cout << "SQUEEZEBOX_FAIL_TEST\n";
	testLog.close();
	return( 1 );
 }
 found = false;
 for( i=0 ; i<3 && found==false ; i++ )
 {
	 if( strcmp(( signalNames[ i ]).data(), "ALL_OUTs" ) == 0 )
	 {
		 found = true;
	 }
 }
 if( found == false )
 {
	testLog << "Signal name ALL_OUTs not found\n";
	testLog << "Test failed\n";
	cout << "SQUEEZEBOX_FAIL_TEST\n";
	testLog.close();
	return( 1 );
 }
 testLog << "Correct\n";

 //
 // Set references to 3.0V
 //
 testLog << "Checking set/get voltage\n";
 CSCDCLevelsPerSignalInterface* all_pins = myDCs->Signal( "ALL_PINs" );
 if( all_pins == NULL )
 {
	testLog << "NULL pointer detected\n";
	testLog << "Test failed\n";
	cout << "SQUEEZEBOX_FAIL_TEST\n";
	testLog.close();
	return( 1 );
 }
 all_pins->disableDriver();
 cscTester->DCLevels( "myDCs" )->Signal( "ALL_INs" ) ->disableDriver();
 cscTester->DCLevels( "myDCs" )->Signal( "ALL_OUTs" )->disableDriver();
 all_pins->setVIL( 0.0, dcRange );
 vGot = all_pins->getVIL();
 if( offline == false )
 {
 	if(( vGot < -vDelta ) || ( vGot > vDelta ))
 	{
		testLog << "Set VIL to 0.0\n";
        	testLog << "Get " << vGot << "\n";
		testLog << "Delta " << vDelta << "\n";	
		testLog << "Test failed\n";
		cout << "SQUEEZEBOX_FAIL_TEST\n";
		testLog.close();
		return( 1 );
 	}
 }
 all_pins->setVIH( 3.0, dcRange );
 vGot = all_pins->getVIH();
 if( offline == false )
 {
 	if(( vGot < 3.0-vDelta ) || ( vGot > 3.0+vDelta ))
 	{
		testLog << "Set VIH to 3.0\n";
        	testLog << "Get " << vGot << "\n";
		testLog << "Delta " << vDelta << "\n";	
		testLog << "Test failed\n";
		cout << "SQUEEZEBOX_FAIL_TEST\n";
		testLog.close();
		return( 1 );
 	}
 }
 all_pins->setVOH( 3.0, dcRange );
 vGot = all_pins->getVOH();
 if( offline == false )
 {
 	if(( vGot < 3.0-vDelta ) || ( vGot > 3.0+vDelta ))
 	{
		testLog << "Set VOH to 3.0\n";
        	testLog << "Get " << vGot << "\n";
		testLog << "Delta " << vDelta << "\n";	
		testLog << "Test failed\n";
		cout << "SQUEEZEBOX_FAIL_TEST\n";
		testLog.close();
		return( 1 );
	}
 }
 all_pins->setVOL( 3.0, dcRange );
 vGot = all_pins->getVOL();
 if( offline == false )
 {
 	if(( vGot < 3.0-vDelta ) || ( vGot > 3.0+vDelta ))
 	{
		testLog << "Set VOL to 3.0\n";
        	testLog << "Get " << vGot << "\n";
		testLog << "Delta " << vDelta << "\n";	
		testLog << "Test failed\n";
		cout << "SQUEEZEBOX_FAIL_TEST\n";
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
 // diddle with enable/diable of drivers
 //
 testLog << "Enabling/disabling drivers\n";
 all_pins->enableDriver();
 all_pins->disableDriver();
 cscTester->DCLevels( "myDCs" )->Signal( "ALL_INs" ) ->enableDriver();
 cscTester->DCLevels( "myDCs" )->Signal( "ALL_INs" ) ->disableDriver();
 cscTester->DCLevels( "myDCs" )->Signal( "ALL_OUTs" )->enableDriver();
 cscTester->DCLevels( "myDCs" )->Signal( "ALL_OUTs" )->disableDriver();

 //
 // Create Timing object
 //
 testLog << "Create Timing Group\n";
 CSCTimingInterface *myTiming = cscTester->createTiming( "myTiming" );
 testLog << "Check timing pointer\n";
 if( myTiming == NULL )
 {
	testLog << "NULL pointer detected\n";
	testLog << "Test failed\n";
	cout << "SQUEEZEBOX_FAIL_TEST\n";
	testLog.close();
	return( 1 );
 }
 testLog << "Correct\n";
 testLog << "Checking number of timing names\n";
 vector<string> timingNames;
 cscTester->getTimingNames( timingNames );
 if( timingNames.size() != 1 )
 {
	testLog << "Read back " << timingNames.size() << " should be 1\n";
	testLog << "Test failed\n";
	cout << "SQUEEZEBOX_FAIL_TEST\n";
	testLog.close();
	return( 1 );
 }
 testLog << "Correct\n";
 testLog << "Checking timing names\n";
 if( strcmp(( timingNames[ 0 ]).data(), "myTiming" ) != 0 )
 {
	testLog << "Read back " << ( timingNames[ 0 ]).data() << " should be myTiming\n";
	testLog << "Test failed\n";
	cout << "SQUEEZEBOX_FAIL_TEST\n";
	testLog.close();
	return( 1 );
 }
 testLog << "Correct\n";

 //
 // waveform table
 //
 testLog << "Creating waveform table\n";
 CSCWaveformTableInterface* myWft = myTiming->createWft( "wft1" );
 testLog << "Checking waveform table pointer\n";
 if( myWft == NULL )
 {
	testLog << "NULL pointer detected\n";
	testLog << "Test failed\n";
	cout << "SQUEEZEBOX_FAIL_TEST\n";
	testLog.close();
	return( 1 );
 }
 testLog << "Correct\n";
 testLog << "Checking number of waveform table names\n";
 vector<string> wftNames;
 myTiming->getWftNames( wftNames );
 if( wftNames.size() != 1 )
 {
	testLog << "Read back " << wftNames.size() << " should be 1\n";
	testLog << "Test failed\n";
	cout << "SQUEEZEBOX_FAIL_TEST\n";
	testLog.close();
	return( 1 );
 }
 testLog << "Correct\n";
 testLog << "Checking waveform table names\n";
 if( strcmp(( wftNames[ 0 ]).data(), "wft1" ) != 0 )
 {
	testLog << "Read back " << ( wftNames[ 0 ]).data() << " should be wft1\n";
	testLog << "Test failed\n";
	cout << "SQUEEZEBOX_FAIL_TEST\n";
	testLog.close();
	return( 1 );
 }
 testLog << "Correct\n";
	 
 // 
 // Associate signal to Timing object
 //
 testLog << "Associating signal to waveform table\n";
 myWft->addSignal( "ALL_PINs" );
 testLog << "Checking number of waveform signal names\n";
 vector<string> wftSignalNames;
 myWft->getSignalNames( wftSignalNames );
 if( wftSignalNames.size() != 1 )
 {
	testLog << "Read back " << wftSignalNames.size() << " should be 1\n";
	testLog << "Test failed\n";
	cout << "SQUEEZEBOX_FAIL_TEST\n";
	testLog.close();
	return( 1 );
 }
 testLog << "Correct\n";
 testLog << "Checking waveform signal names\n";
 if( strcmp(( wftSignalNames[ 0 ]).data(), "ALL_PINs" ) != 0 )
 {
	testLog << "Read back " << ( wftNames[ 0 ]).data() << " should be ALL_PINs\n";
	testLog << "Test failed\n";
	cout << "SQUEEZEBOX_FAIL_TEST\n";
	testLog.close();
	return( 1 );
 }
 testLog << "Correct\n";

 //
 // Associate Timing channel to signal
 //
 testLog << "Checking set/get timing channel\n";
 myWft->Signal( "ALL_PINs" )->setTimingChannel( 0 );
 unsigned long tc = myWft->Signal( "ALL_PINs" )->getTimingChannel();
 if( offline == false )
 {
 	if( tc != 0 )
 	{
		testLog << "Read back " << tc << " should be 0\n";
		testLog << "Test failed\n";
		cout << "SQUEEZEBOX_FAIL_TEST\n";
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
 // Setting Period value
 //
 testLog << "Checking set/get period\n";
 double period = 100.0e-9;
 myWft->setPeriod( period );
 double rP = myWft->getPeriod();
 double pDelta = .01 * period;
 if( offline == false )
 {
 	if( rP < period-pDelta || rP > period+pDelta )
 	{
		testLog << "Set period " << period << "\n";
		testLog << "Get period " << rP << "\n";
		testLog << "Delta " << pDelta << "\n";
		testLog << "Test failed\n";
		cout << "SQUEEZEBOX_FAIL_TEST\n";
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
 // Setting Format in DPIN128 way
 //
 testLog << "Checking DPIN128()\n";
 CSCDPIN128TimingInterface* dpin128Timing = myWft->Signal( "ALL_PINs" )->DPIN128();
 if( dpin128Timing == NULL )
 {
	testLog << "NULL pointer detected\n";
	testLog << "Test failed\n";
	cout << "SQUEEZEBOX_FAIL_TEST\n";
	testLog.close();
	return( 1 );
 }
 testLog << "Correct\n";
 testLog << "Checking set/get format\n";
 CSCDPIN128TimingFormat setFormat = RZ;
 dpin128Timing->setFormat( setFormat );
 CSCDPIN128TimingFormat gotFormat = dpin128Timing->getFormat();
 if( offline == false )
 {
 	if( setFormat != gotFormat )
 	{
		testLog << "Read back " << gotFormat << " should be " << setFormat << "\n";
		testLog << "Test failed\n";
		cout << "SQUEEZEBOX_FAIL_TEST\n";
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
 // test set/get drive time
 //
 testLog << "Checking set/get drive time\n";
 double t;
 double tDelta = 10.0e-9;
 double tGot;
 for( i=0 ; i<10 ; i++ )
 {
 	dpin128Timing->setDriveTime( 1, period );
 	tGot = dpin128Timing->getDriveTime( 1 );
 	if( offline == false )
 	{
 		if( tGot < period - tDelta || tGot > period + tDelta )
 		{
			testLog << "Read back Trailing edge " << tGot << " should be " << period << "\n";
        		testLog << "Delta " << tDelta << "\n";	
			testLog << "Test failed\n";
			cout << "SQUEEZEBOX_FAIL_TEST\n";
			testLog.close();
			return( 1 );
		}
 	}
	t = i * 1.0e-9;
	dpin128Timing->setDriveTime( 0, t );
	tGot = dpin128Timing->getDriveTime( 0 );
 	if( offline == false )
 	{
 		if( tGot < t - tDelta || tGot > t + tDelta )
 		{
			testLog << "Read back leading edge " << tGot << " should be " << t << "\n";
        		testLog << "Delta " << tDelta << "\n";	
			testLog << "Test failed\n";
			cout << "SQUEEZEBOX_FAIL_TEST\n";
			testLog.close();
			return( 1 );
		}
 	}
 }
 for( i=1 ; i<=10 ; i++ )
 {
 	dpin128Timing->setDriveTime( 1, period );
 	tGot = dpin128Timing->getDriveTime( 1 );
 	if( offline == false )
 	{
 		if( tGot < period - tDelta || tGot > period + tDelta )
 		{
			testLog << "Read back Trailing edge " << tGot << " should be " << period << "\n";
        		testLog << "Delta " << tDelta << "\n";	
			testLog << "Test failed\n";
			cout << "SQUEEZEBOX_FAIL_TEST\n";
			testLog.close();
			return( 1 );
		}
 	}
	t = i * 1.0e-9;
	dpin128Timing->setDriveTime( 0, t );
	tGot = dpin128Timing->getDriveTime( 0 );
 	if( offline == false )
 	{
 		if( tGot < t - tDelta || tGot > t + tDelta )
 		{
			testLog << "Read back leading edge " << tGot << " should be " << t << "\n";
        		testLog << "Delta " << tDelta << "\n";	
			testLog << "Test failed\n";
			cout << "SQUEEZEBOX_FAIL_TEST\n";
			testLog.close();
			return( 1 );
		}
 	}
 }
 for( i=1 ; i<=10 ; i++ )
 {
 	dpin128Timing->setDriveTime( 0, 0 );
 	tGot = dpin128Timing->getDriveTime( 0 );
 	if( offline == false )
 	{
 		if( tGot < 0 - tDelta || tGot > 0 + tDelta )
 		{
			testLog << "Read back leading edge " << tGot << " should be " << 0 << "\n";
        		testLog << "Delta " << tDelta << "\n";	
			testLog << "Test failed\n";
			cout << "SQUEEZEBOX_FAIL_TEST\n";
			testLog.close();
			return( 1 );
		}
 	}
	t = period - ( i * 1.0e-9 );
	dpin128Timing->setDriveTime( 1, t );
	tGot = dpin128Timing->getDriveTime( 1 );
 	if( offline == false )
 	{
 		if( tGot < t - tDelta || tGot > t + tDelta )
 		{
			testLog << "Read back trailing edge " << tGot << " should be " << t << "\n";
        		testLog << "Delta " << tDelta << "\n";	
			testLog << "Test failed\n";
			cout << "SQUEEZEBOX_FAIL_TEST\n";
			testLog.close();
			return( 1 );
		}
 	}
 }
 if( offline == false )
 {
 	testLog << "Correct\n";
 }
 else
 {
	 testLog << "Set/get results ignored in offline\n";
 }

 //
 // diddle with sites
 //
 testLog << "Testing multi-Site\n";
 unsigned long numSites = 4;
 unsigned long site;
 //
 // test sites pointer
 //
 testLog << "Checking Sites Pointer\n";
 CSCSiteCtrlInterface *mySites = cscExec->Sites();
 if( mySites == NULL )
 {
	testLog << "NULL pointer detected\n";
	testLog << "Test failed\n";
	cout << "SQUEEZEBOX_FAIL_TEST\n";
	testLog.close();
	return( 1 );
 }
 testLog << "Correct\n";
 //
 // check number of sites, should be 4 as set
 // in squeezeBox.sig
 //
 if( offline == false )
 {
 	testLog << "Checking number of sites\n";
 	for( site=0 ; site<numSites ; site++ )
 	{
	 	if( mySites->getStatus( site ) == INVALID )
	 	{
			testLog << "Site " << site << " returned status 'INVALID'\n";
			testLog << "Test failed\n";
			cout << "SQUEEZEBOX_FAIL_TEST\n";
			testLog.close();
			return( 1 );
	 	}
 	}
 	if( mySites->getStatus( numSites ) != INVALID )
 	{
		testLog << "Site " << site << " did not return status 'INVALID'\n";
		testLog << "Test failed\n";
		cout << "SQUEEZEBOX_FAIL_TEST\n";
		testLog.close();
		return( 1 );
 	}
 	testLog << "Correct\n";
 }
 
 //
 // test enable/disable
 //
 // set everything disabled check immediately with
 // get status
 //
 testLog << "Checking enable/disable\n";
 for( site=0 ; site<numSites ; site++ )
 {
	 mySites->setDisable( site );
	 if( mySites->getStatus( site ) != DISABLED )
	 {
		testLog << "Site " << site << " did not return status 'DISABLED'\n";
		testLog << "Test failed\n";
		cout << "SQUEEZEBOX_FAIL_TEST\n";
		testLog.close();
		return( 1 );
	 }
 }
 //
 // check with vector
 //
 vector<unsigned long> dSites;
 mySites->getDisable( dSites );
 if( dSites.size() != numSites )
 {
	testLog << "Disabled sites vector size " << dSites.size() << " should be " << numSites << "\n";
	testLog << "Test failed\n";
	cout << "SQUEEZEBOX_FAIL_TEST\n";
	testLog.close();
	return( 1 );
 }
 for( site=0 ; site<numSites ; site++ )
 {
	 if( dSites[ site ] != site )
	 {
		testLog << "Disabled site read back " << dSites[ site ] << " should be " << site << "\n";
		testLog << "Test failed\n";
		cout << "SQUEEZEBOX_FAIL_TEST\n";
		testLog.close();
		return( 1 );
	 }
 }
 //
 // make sure nothing enabled
 //
 vector<unsigned long> noESites;
 mySites->getEnable( noESites );
 if( offline == false )
 {
 	if( noESites.size() != 0 )
 	{
		testLog << "Enabled sites vector size " << noESites.size() << " should be 0\n";
		testLog << "Test failed\n";
		cout << "SQUEEZEBOX_FAIL_TEST\n";
		testLog.close();
		return( 1 );
	}
 }
 //
 // enable all sites, do not if state returned is ACTIVE or INACTIVE so
 // cannot check with getStatus()
 //
 for( site=0 ; site<numSites ; site++ )
 {
	 mySites->setEnable( site );
 }
 //
 // check with vector
 //
 vector<unsigned long> eSites;
 mySites->getEnable( eSites );
 if( offline == false )
 {
 	if( eSites.size() != numSites )
 	{
		testLog << "Enabled sites vector size " << eSites.size() << " should be " << numSites << "\n";
		testLog << "Test failed\n";
		cout << "SQUEEZEBOX_FAIL_TEST\n";
		testLog.close();
		return( 1 );
 	}
 	for( site=0 ; site<numSites ; site++ )
 	{
	 	if( eSites[ site ] != site )
	 	{
			testLog << "Enabled site read back " << eSites[ site ] << " should be " << site << "\n";
			testLog << "Test failed\n";
			cout << "SQUEEZEBOX_FAIL_TEST\n";
			testLog.close();
			return( 1 );
		}
	 }
 }
 //
 // make sure nothing disabled
 //
 vector<unsigned long> noDSites;
 mySites->getDisable( noDSites );
 if( offline == false )
 {
 	if( noDSites.size() != 0 )
 	{
		testLog << "Disabled sites vector size " << noDSites.size() << " should be 0\n";
		testLog << "Test failed\n";
		cout << "SQUEEZEBOX_FAIL_TEST\n";
		testLog.close();
		return( 1 );
	}
 }
 if( offline == false )
 {
 	testLog << "Correct\n";
 }
 else
 {
	 testLog << "Set/get results ignored in offline\n";
 }
 
 testLog << "All tests passed.\n";
 testLog.close();

 cout << "SQUEEZEBOX_PASS_TEST\n";

 return( 0 );
}
