//******************************************
//
// User Main Program for testing timing API
//
// Description;
// 	Simple set/get type program for integrity of
// 	Timing interface
//
//	Based on Kaz's Pandemonium program
//
// Revision History:
// 	9/24/03		dh	initial
//
//*******************************************
#include "timingAPITest.h"
#include "CscDmd.h"

using namespace std;

int user_main( void )
{
	bool result = true;
	
    	cout << "\nStart Timing API Test\n";
	cout << "\n=====================\n";

	TP_timingAPITest	apiTest;

	//
	// test remove timing without creation
	//
	apiTest.removeTimingGroups( "Test Remove Timing Without Creation" );
#if 0
	apiTest.removeWFT( "Test Remove WFT Without Creation" );
#endif

	//
	// create the timing groups
	//
	if( apiTest.createTimingGroups( "Test Timing Creation" ) == false )
	{
		apiTest.removeAll( "Test Failed, Cleaning Up" );
		cout << "Timing API Test Fail\n\n";
		return( 1 );
	}
	
	//
	// read back timing group names
	//
	if( apiTest.checkTimingGroupNames( "Test Timing Name Readback" ) == false )
	{
		apiTest.removeAll( "Test Failed, Cleaning Up" );
		cout << "Timing API Test Fail\n\n";
		return( 1 );
	}
	//
	// create waveform tables
	//
	if( apiTest.createWFT( "Test WFT Creation" ) == false )
	{
		apiTest.removeAll( "Test Failed, Cleaning Up" );
		cout << "Timing API Test Fail\n\n";
		return( 1 );
	}

	//
	// read back wft names
	//
	if( apiTest.checkWFTNames( "Test WFT Name Readback" ) == false )
	{
		apiTest.removeAll( "Test Failed, Cleaning Up" );
		cout << "Timing API Test Fail\n\n";
		return( 1 );
	}

	//
	// clean up
	//
	apiTest.removeAll( "Test Complete, Cleaning Up" );

#if 0
    //// cscTester->Timing->Wft (Green Layer) ////////////////////////////////////
    // Test 'setPeriod() / getPeriod()
    double per_set = 100e-9;
    cout << "About to invoke setPeriod( " << per_set << " );" << endl;
    myWft->setPeriod( per_set );
    //cscTester->Timing( "myTiming" )->Wft( "myWft" )->setPeriod( per_set );
    double per_get = cscTester->Timing( "myTiming" )->Wft( "myWft" )->getPeriod();
    cout << "myTiming->myWft->Period: set="
     << per_set
     << "  get="
     << per_get << endl;


    // Test 'addSignal()/releaseSignal()'
    cout << "Associating two signal to a WFT construct." << endl;
    myWft->addSignal( "ALL_PINs" );
    myWft->addSignal( "ALL_INs" );

    // Test getSignalNames()
    cout << "Should see two signal names." << endl;
    vector<string> signalNames;
    myWft->getSignalNames( signalNames );
    for (i=0; i<signalNames.size(); ++i) {
        cout << signalNames[i] << endl;
    }

    // Test 'addSignal()/releaseSignal()'
    cout << "Dessociating one signal ont from the WFT construct." << endl;
    myWft->releaseSignal( "ALL_INs" );

    // Test getSignalNames()
    cout << "Should see only one signal name." << endl;
    myWft->getSignalNames( signalNames );
    for (i=0; i<signalNames.size(); ++i) {
        cout << signalNames[i] << endl;
    }


    // Test 'Signal()'
    CSCTimingPerSignalInterface* myTps = myWft->Signal( "ALL_PINs" );


    //// cscTester->Timing->Wft->Signal (Yellow Layer) ////////////////////////////
    // Test DPIN128()
    CSCDPIN128TimingInterface* all_pins = myTps->DPIN128();

    // Test set/getTimingChannel()
    cout << "Setting Timing channel association" << endl;
    unsigned long tc_set = 0;
    myTps->setTimingChannel( tc_set );
    unsigned long tc_get = myTps->getTimingChannel();
    cout << "myTps->TimingChannel: set="
        << tc_set
        << "  get="
        << tc_get << endl;
#endif
#if 0
    // Test set/getFormat();
    cout << "Setting DPIN128 format" << endl;
    CSCDPIN128TimingFormat format_set = RZ;
    all_pins->setFormat( format_set );
    CSCDPIN128TimingFormat format_get = all_pins->getFormat();
    cout << "all_pins->Format: set="
        << format_set
        << "  get="
        << format_get << endl;
#endif

    // Test set/getDriveTime()
#if 0
    cout << "Setting DPIN128 drive time" << endl;
    double leading_set  = per_set/4;
    double trailing_set = per_set/4*3;
    all_pins->setDriveTime( 0, leading_set );
    all_pins->setDriveTime( 1, trailing_set );
    double leading_get  = all_pins->getDriveTime( 0 );
    double trailing_get = all_pins->getDriveTime( 1 );
    cout << "all_pins->DriveTime: set="
        << leading_set << "," << trailing_set
        << "  get="
        << leading_get << "," << trailing_get << endl;

    // Test set/getEdgeeTime()
    cout << "Setting DPIN128 edge time" << endl;
    double edge_set  = per_set/2;
    all_pins->setCompareTime( edge_set );
    double edge_get  = all_pins->getCompareTime( );
    cout << "all_pins->CompareTime: set="
        << edge_set
        << "  get="
        << edge_get << endl;


    ///////////////////////////////////////////////////////////////////////////////
    cout << "Pandemonium test ... Finished" << endl;
#endif
    	cout << "Timing API Test Pass\n\n";
	
 	return( 0 );
}
