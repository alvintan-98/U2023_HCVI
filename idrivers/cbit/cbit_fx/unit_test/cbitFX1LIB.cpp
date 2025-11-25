//
//-----------------------------------------------------------------------------
// TestCbitLib.cpp
//-----------------------------------------------------------------------------

#include "Chicklet.h"
#include "UnisonDriver.h"
#include "UTLErrorHandler.hxx"
#include <mtplib/mtp_client.hxx>
#include <unit_test/LtxUtso.h>
#include <time.h> // for nanosleep
#include <iomanip>

#ifdef	TEST_GDT
extern void EV_BreakPoint(const char *);
#else
#define	EV_BreakPoint( str )		
#endif


//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------

#if 0
// TODO: change this to a BIF once it becomes available
// using nanosleep for now to provide a delay
void msecDelay(int msecs){
    struct timespec ndelay;
    ndelay.tv_sec=msecs/1000;
    ndelay.tv_nsec=(msecs % 1000) *1000 *1000;
    nanosleep(&ndelay, NULL);
}
#endif

bool isSimulating() {
    UTL_DRIVER_MANAGER* UTLDriverManager = UTL_DRIVER_MANAGER::GetDriverManager();
    return UTLDriverManager->GetDriver("cbit")->GetPropertyManager()->GetSimulation();
}

void initMask(UnsignedM &mask, const unsigned site1Mask, const unsigned site2Mask) {
    mask = 0;
    mask[SITE_1] = site1Mask;
    mask[SITE_2] = site2Mask;
}

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(974,  296, 0, 100) +  // UILB
                                             UT_LoadBoard(974, 1164, 0, 100))); // UILB2
}

//-----------------------------------------------------------------------------
// TESTS - run in simulation only
//-----------------------------------------------------------------------------

// Test the open and close routines
// Note: 
// This doubles as a hardware test (non-automated).
// Have to probe manually to see that CBITS open or closed.
TEST(OpenClose) 
{
    cout << endl << "=== Running OpenClose cbit test ===" << endl;
    UnsignedM  mask;
    UnsignedM maskStatus;

    PinML myPin="CBitPinGroup";
    cout << "The pin group is " << myPin << endl;

    cout << endl << "-- test that pins are valid --" << endl;
    CHECK(myPin.Valid());

    // close and test
    // have to close before open, because of cache
    initMask(mask, 3, 3); // set to 1 for each pin
    cout << endl << "-- test Close() --" << endl;
    cout << "The mask is: " << mask << endl;
    CBIT.Close(myPin);
    maskStatus = CBIT.GetUnsignedStatus(myPin);
    cout << "The returned status bitmask is " << maskStatus << endl;
    CHECK(mask == maskStatus);

	EV_BreakPoint( "Closed" );

    // open and test
    initMask(mask, 0, 0); // all open
    cout << endl << "-- test Open() --" << endl;
    CBIT.Open(myPin);
    maskStatus = CBIT.GetUnsignedStatus(myPin);
    cout << "The returned status bitmask is " << maskStatus << endl;
    CHECK(mask == maskStatus);
    cout << endl << "=== End OpenClose cbit test ===" << endl;

	EV_BreakPoint( "Opened" );

}

// Test the status routines
TEST(StatusCheck) 
{
	cout << endl << "=== Running StatusCheck cbit test ===" << endl;
	PinML myPin="CBitPinGroup";
        
	UnsignedML pinsToClose;
	pinsToClose[SITE_1] += 0;   // close cbit 0 at site 1
	pinsToClose[SITE_2] += 1;   // close cbit 1 at site 2
	cout << "The pins to close on site 1 are: " << pinsToClose[SITE_1] << endl;
	cout << "The pins to close on site 2 are: " << pinsToClose[SITE_2] << endl;
	CBIT.Set( myPin, pinsToClose); // close the pins
        
	BoolM1D boolCheck(2);
	boolCheck = false;
	boolCheck[SITE_1][0] = true;
	boolCheck[SITE_2][1] = true;
        
	// get the boolean status
	//
	cout << endl << "-- test GetBooleanStatus()  --" << endl;
	BoolM1D BoolStatus = CBIT.GetBooleanStatus( myPin);
	cout << "The returned boolean status is " << BoolStatus << endl;
	CHECK(boolCheck == BoolStatus);
	
	cout << endl << "-- test GetUnsignedStatus()  --" << endl;
	UnsignedM maskStatus = CBIT.GetUnsignedStatus( myPin);
	cout << "The returned bitmask status is " << maskStatus << endl;
	UnsignedM maskCheck;
	initMask(maskCheck, 2, 1);
	CHECK(maskCheck == maskStatus);
	
	cout << endl << "=== End StatusCheck cbit test ===" << endl;
	CBIT.Open( myPin); // leave all pins open for start of next test

	EV_BreakPoint( "Set & Status" );
}

// Test the single pin status routines
TEST(SinglePinStatusCheck) 
{
	cout << endl << "=== Running SinglePinStatusCheck cbit test ===" << endl;
	PinM  myPin="cbit1";
        
	UnsignedML pinsToClose;
	pinsToClose[SITE_1] += 0;   // close cbit 0 at site 1
	cout << "The pins to close on site 1 are: " << pinsToClose[SITE_1] << endl;
	cout << "The pins to close on site 2 are: " << pinsToClose[SITE_2] << endl;
	CBIT.Set( myPin, pinsToClose); // close the pins
        
	BoolM boolCheck(2);
	boolCheck = false;
	boolCheck[SITE_1] = true;
        
	// get the boolean status
	//
	cout << endl << "-- test GetBooleanStatus()  --" << endl;
	BoolM BoolStatus = CBIT.GetBooleanStatus( myPin);
	cout << "The returned boolean status is " << BoolStatus << endl;
	CHECK(boolCheck == BoolStatus);
	
	cout << endl << "=== End SinglePinStatusCheck cbit test ===" << endl;
	CBIT.Open( myPin); // leave all pins open for start of next test

	EV_BreakPoint( "Set & Status One Pin" );
}

// Test the set routines
TEST(SetCheck) 
{
	cout << endl << "=== Running SetCheck cbit test ===" << endl;
	UnsignedM  mask;
	UnsignedM maskStatus;
	PinML  myPin="CBitPinGroup";
        
	cout << endl << "-- test Set() with index --" << endl;
	cout << "Note: pin1 is index 0 and pin2 is index 1." << endl;
	UnsignedML pinsToClose; // close 1 pin per site
	pinsToClose[SITE_2] += 1; // close pin 1 at site 2
	cout << "The pins to close on site 1 are: " << pinsToClose[SITE_1] << endl;
	cout << "The pins to close on site 2 are: " << pinsToClose[SITE_2] << endl;
	CBIT.Set( myPin, pinsToClose);
        
	initMask(mask, 0, 1); // set to 1 for each pin
	maskStatus = CBIT.GetUnsignedStatus( myPin);
	cout << "The returned status bitmask is " << maskStatus << endl;
	CHECK(mask == maskStatus);
        
	EV_BreakPoint( "Set & Check 1" );

	cout << endl << "-- test Set() with reference pins --" << endl;
	PinML RefPins = "cbit1";
	cout << "The pins to close are " << RefPins << endl;
	CBIT.Set( myPin, RefPins);
        
	initMask(mask, 2, 2); // set to 1 for each pin
	maskStatus = CBIT.GetUnsignedStatus( myPin);
	cout << "The returned status bitmask is " << maskStatus << endl;
	CHECK(mask == maskStatus);
        
	EV_BreakPoint( "Set & Check 2" );

	cout << endl << "-- test Set() with mask --" << endl;     // THIS LOOKS LIKE ITS NOT WORKING
	UnsignedM maskInput = 0x3;
	maskInput[SITE_2] = 0;
	cout << "The input mask is " <<maskInput << endl;
	CBIT.Set( myPin, maskInput);
        
	maskStatus = CBIT.GetUnsignedStatus( myPin);
	cout << "The returned status bitmask is " << maskStatus << endl;
	CHECK(maskInput == maskStatus);
        
	cout << endl << "=== End SetCheck cbit test ===" << endl;
	CBIT.Open( myPin); // leave all pins open for start of next test

	EV_BreakPoint( "Set & Check 3" );
}

// Test that errors are generated properly
#if 0
TEST(GenerateErrors) 
{
    if( isSimulating() ) 
	{
        {
            cout << endl << "=== Running GenerateErrors cbit test ===" << endl;
            PinML  myPin="CBitPinGroup";
            // index of pins to close
            UnsignedML pinsToClose;
            cout << endl << "-- generate out of bounds index error --" << endl;
            pinsToClose[SITE_1] += 3;   // set an out of bounds index
            pinsToClose[SITE_2] += 4;   // set an out of bounds index
            pinsToClose[SITE_2] += 7;   // set an out of bounds index
            cout << "The pins to close on site 1 are: " << pinsToClose[SITE_1] << endl;
            cout << "The pins to close on site 2 are: " << pinsToClose[SITE_2] << endl;
            CBIT.Set( myPin, pinsToClose); // this should generate an error
        }
        
        {
            cout << endl << "-- generate mask too large error --" << endl;
            UnsignedM maskInput = 0x3;
            
            // test with a large pin group - 33 pins or greater
            PinML bigPinGroup="pinGroup2";
            cout << "Test with " << bigPinGroup.GetNumPins() << " pins - should get error" << endl;
            CBIT.Set(bigPinGroup, maskInput);
        }
        
        {
            cout <<  endl << "-- generate mask too large error for status --" << endl;
            UnsignedM maskStatus = 0;
            
            // test with a large pin group - 33 pins or greater
            PinML bigPinGroup="pinGroup2";
            cout << "Test with " << bigPinGroup.GetNumPins() << " pins - should get error" << endl;
            maskStatus = CBIT.GetUnsignedStatus(bigPinGroup);
        }
        //
        // Should I have a test for invalid pins??? Probably not - that is a property manager function.
        //
        
        cout << endl << "=== End GenerateErrors cbit test ===" << endl << endl;
    }
}
#endif

//-----------------------------------------------------------------------------
// Test all syntax together
//-----------------------------------------------------------------------------

// Test the open and close routines
TEST( Hardware ) 
{
	cout << "\n=== Start Hardware Test ===" << endl;

    PinML fxCbitPin("BigCBitPinGroup");
	PinM  oviPin = "pin1";

    cout << setprecision(5) << fixed;
    cout << "--- Validate Pins ---" << endl;
    CHECK( fxCbitPin.Valid() );
    CHECK( oviPin.Valid() );

    VI.Gate 	 ( oviPin, VI_GATE_OFF_LOZ );
    VI.Disconnect( oviPin );

    VI.ConnectDZ( oviPin, VI_MODE_LOCAL );

	// Initialize chicklets
	//
    Chicklet*  pchick;  
    for (int crate = 0; crate < 4; crate++)
	{
    	for (int crate_slot = 1; crate_slot <= 21; crate_slot++)
    	{	
            pchick = new Chicklet(crate * 32 + crate_slot); 
            pchick->WritePort (0xFF); 
            delete pchick;
    	}
	}

	// Set up test chicklet
	//

    // Get and dereference IPinMLIter within statement for proper lifetime of parent IPinML.
    pchick = new Chicklet((*UTL_GetInternalPinML( fxCbitPin ).Begin()).GetBoardSlot() );
    pchick->WritePort ( 0xFE & 0x77 );  //This should turn on LED, K3 and K4 ...
#if 0
	unsigned char  portValue;
	pchick->ReadPort( &portValue );
	printf( "   ReadPort = %0#4X\n", portValue );
#endif
    delete pchick;

    // init the VI board
	//
    VI.Connect  ( oviPin, VI_TO_DUT, VI_MODE_REMOTE );
	TIME.Wait	( 10 msec );

    VI.SetClampsI( oviPin, 200 mA );

    VI.InitializeMeasure( oviPin );
    VI.SetMeasureIRange ( oviPin, 200 mA );
    
	// turn on the vi board
	//
    VI.Gate  ( oviPin, VI_GATE_OFF_LOZ );
	TIME.Wait( 10 msec );

    VI.ForceV( oviPin, 5.0 V );
	VI.Gate  ( oviPin, VI_GATE_ON );

	FloatM currentOpen;
	FloatM currentClose;
	FloatM voltageOpen;
	FloatM voltageClose;
	FloatM currOffset( 0 );

	BoolM1D	boolStatus( fxCbitPin.GetNumPins(), false );
	UnsignedM maskStatus;

	IO.Print( IO.Stdout, "\n" );

    Sites	saved_sites = ActiveSites; 
    for( int idx = 0; idx < fxCbitPin.GetNumPins(); idx++ ) 
	{
		CBIT.Open( fxCbitPin );
		TIME.Wait( 100 msec );

       	for( SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter ) 	
        {
			RunTime.SetActiveSites( *siter );			

			VI.ClearMeasurements( oviPin );

			// measure the current and voltage			
			//	
			//	VI.MeasureIAverage( oviPin, currentOpen,  FloatM( 0.0 mA ) );
			VI.StartMeasure       ( oviPin, VI_MEASURE_I, VI_MEASURE_AVERAGE );
			VI.ReadMeasureAverage ( oviPin, currentOpen,  FloatM( 0.0 mA ) );
			VI.MeasureVAverage    ( oviPin, voltageOpen,  FloatM( 5.0 V ) );
			
			if ( 0 == idx )
			{
				currOffset = currentOpen;
			}
			CBIT.Close( fxCbitPin[ idx ] );
			TIME.Wait( 100 msec );

			// measure the current and voltage
			//			
			//	VI.MeasureIAverage(oviPin, currentClose, FloatM( 5.0 mA ) );
			VI.StartMeasure      ( oviPin, VI_MEASURE_I, VI_MEASURE_AVERAGE );
			VI.ReadMeasureAverage( oviPin, currentClose, FloatM( 5.0 mA ) );
			VI.MeasureVAverage   ( oviPin, voltageClose, FloatM( 5.0 V ) );
			
			boolStatus = CBIT.GetBooleanStatus( fxCbitPin );
			IO.Print( IO.Stdout, "  #### Pin %2d : site ", (IntS)idx );
			cout << siter << " :: " << boolStatus;

			currentOpen  -= currOffset;
			currentClose -= currOffset;

			IO.Print( IO.Stdout, " ::   Opened %8.3fV %8.4fA",	 voltageOpen,  currentOpen );
			IO.Print( IO.Stdout, " ::   Closed %8.3fV %8.4fA\n", voltageClose, currentClose );
			
			// the open current should be about 0.0 mA
			// the closed current should be about 5.0 mA
			//
			CHECK_CLOSE( 0.0 mA, currentOpen,  2.3 mA );
			CHECK_CLOSE( 5.0 mA, currentClose, 2.3 mA );		//	5 mA per branch
        
			CBIT.Open( fxCbitPin[ idx ] );
			TIME.Wait( 100 msec );

		}
    }
    RunTime.SetActiveSites( saved_sites );    
	IO.Print( IO.Stdout, "\n" );
			
	CBIT.Open( fxCbitPin );
	TIME.Wait( 100 msec );

    for( int idx = 0, numOn = 1; idx < fxCbitPin.GetNumPins(); idx++ ) 
	{
       	for( SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter, numOn++ ) 	
        {
			RunTime.SetActiveSites( *siter );

			VI.ClearMeasurements( oviPin );

			// measure the current and voltage						
			//	
			//	VI.MeasureIAverage( oviPin, currentOpen,  FloatM( 0.0 mA ) );
			VI.StartMeasure       ( oviPin, VI_MEASURE_I, VI_MEASURE_AVERAGE );
			VI.ReadMeasureAverage ( oviPin, currentOpen,  FloatM( 0.0 mA ) );
			VI.MeasureVAverage    ( oviPin, voltageOpen,  FloatM( 5.0 V ) );			
			
			CBIT.Close( fxCbitPin[ idx ] );

			TIME.Wait( 100 msec );			

			// measure the current and voltage
			//
			//	VI.MeasureIAverage(oviPin, currentClose, FloatM( 5.0 mA * numOn ) );
			VI.StartMeasure      ( oviPin, VI_MEASURE_I, VI_MEASURE_AVERAGE );
			VI.ReadMeasureAverage( oviPin, currentClose, FloatM( 5.0 mA * numOn ) );
			VI.MeasureVAverage   ( oviPin, voltageClose, FloatM( 5.0 V ) );
			
			boolStatus = CBIT.GetBooleanStatus( fxCbitPin );
			IO.Print( IO.Stdout, "  #### Pin %2d : site ", (IntS)idx );
			cout << siter << " :: " << boolStatus;						

			currentOpen  -= currOffset;
			currentClose -= currOffset;

			IO.Print( IO.Stdout, " ::   Closed %8.3fV %8.4fA\n", voltageClose, currentClose );
			
			// the open current should be about 0.0 mA
			// the closed current should be about 5.0 mA
			//			
			CHECK_CLOSE( 5.0 mA * numOn, currentClose, 2.0 mA + 0.2 mA * numOn );
        
		}			
    }
    RunTime.SetActiveSites( saved_sites );    
	cout << endl;			
			
	CBIT.Open( fxCbitPin );
	TIME.Wait( 1 msec );

	// measure the current and voltage			
	//
#if 1
	VI.MeasureIAverage(oviPin, currentOpen, FloatM( 0.0 mA ) );
#else
	VI.StartMeasure      ( oviPin, VI_MEASURE_I, VI_MEASURE_AVERAGE );
	VI.ReadMeasureAverage( oviPin, currentOpen, FloatM( 0.0 mA ) );
#endif
	VI.MeasureVAverage   ( oviPin, voltageOpen, FloatM( 5.0 V ) );
			
	boolStatus = CBIT.GetBooleanStatus( fxCbitPin );
	cout << "  #### " << boolStatus;

	currentOpen  -= currOffset;
	currentClose -= currOffset;

	IO.Print( IO.Stdout, "  %8.3fV %8.4fA\n", voltageOpen, currentOpen );
	CHECK_CLOSE( 5.0 V,  voltageOpen,  250 mV );
	CHECK_CLOSE( 0.0 mA, currentOpen,  2.3 mA );
			
	CBIT.Close( fxCbitPin );

	// measure the current and voltage
	//
#if 1
	VI.MeasureIAverage(oviPin, currentClose, FloatM( 80.0 mA ) );
#else
	VI.StartMeasure      ( oviPin, VI_MEASURE_I, VI_MEASURE_AVERAGE );
	VI.ReadMeasureAverage( oviPin, currentClose, FloatM( 80.0 mA ) );
#endif
	VI.MeasureVAverage   ( oviPin, voltageClose, FloatM( 5.0 V ) );
			
	boolStatus = CBIT.GetBooleanStatus( fxCbitPin );
	cout << "  #### " << boolStatus;
	IO.Print( IO.Stdout, "  %8.3fV %8.4fA\n", voltageClose, currentClose );
	CHECK_CLOSE( 80.0 mA, currentClose,  10 mA );			//	5 mA per branch * 16 branches
			
	RunTime.SetActiveSites( SITE_1 );
	CBIT.Open( fxCbitPin );
    RunTime.SetActiveSites( saved_sites );    

	// measure the current and voltage
	//
#if 1
	VI.MeasureIAverage(oviPin, currentClose, FloatM( 40.0 mA ) );
#else
	VI.StartMeasure      ( oviPin, VI_MEASURE_I, VI_MEASURE_AVERAGE );
	VI.ReadMeasureAverage( oviPin, currentClose, FloatM( 40.0 mA ) );
#endif
	VI.MeasureVAverage   ( oviPin, voltageClose, FloatM( 5.0 V ) );
			
	boolStatus = CBIT.GetBooleanStatus( fxCbitPin );
	cout << "  #### " << boolStatus;

	currentOpen  -= currOffset;
	currentClose -= currOffset;

	IO.Print( IO.Stdout, "  %8.3fV %8.4fA\n", voltageClose, currentClose );
	CHECK_CLOSE( 40.0 mA, currentClose,  5 mA );			//	5 mA per branch * 8 branches
			
	RunTime.SetActiveSites( SITE_1 );
	CBIT.Close( fxCbitPin );

	RunTime.SetActiveSites( SITE_2 );
	CBIT.Open ( fxCbitPin );
    RunTime.SetActiveSites( saved_sites );    

	// measure the current and voltage
	//
#if 1
	VI.MeasureIAverage(oviPin, currentClose, FloatM( 40.0 mA ) );
#else
	VI.StartMeasure      ( oviPin, VI_MEASURE_I, VI_MEASURE_AVERAGE );
	VI.ReadMeasureAverage( oviPin, currentClose, FloatM( 40.0 mA ) );
#endif
	VI.MeasureVAverage   ( oviPin, voltageClose, FloatM( 5.0 V ) );
			
	boolStatus = CBIT.GetBooleanStatus( fxCbitPin );
	cout << "  #### " << boolStatus;

	currentOpen  -= currOffset;
	currentClose -= currOffset;

	IO.Print( IO.Stdout, "  %8.3fV %8.4fA\n", voltageClose, currentClose );
	CHECK_CLOSE( 40.0 mA, currentClose,  5 mA );			//	5 mA per branch * 8 branches
			
    RunTime.SetActiveSites( saved_sites );    
	CBIT.Open( fxCbitPin );
	TIME.Wait( 1 msec );

	// measure the current and voltage
	//
#if 1
	VI.MeasureIAverage(oviPin, currentOpen, FloatM( 0.0 mA ) );
#else
	VI.StartMeasure      ( oviPin, VI_MEASURE_I, VI_MEASURE_AVERAGE );
	VI.ReadMeasureAverage( oviPin, currentOpen, FloatM( 0.0 mA ) );
#endif
	VI.MeasureVAverage   ( oviPin, voltageOpen, FloatM( 5.0 V ) );
			
	boolStatus = CBIT.GetBooleanStatus( fxCbitPin );
	cout << "  #### " << boolStatus;

	currentOpen  -= currOffset;
	currentClose -= currOffset;

	IO.Print( IO.Stdout, "  %8.3fV %8.4fA\n", voltageOpen, currentOpen );
	CHECK_CLOSE( 5.0 V,  voltageOpen,  250 mV );
	CHECK_CLOSE( 0.0 mA, currentOpen,  2.3 mA );
			
    VI.ForceV	 ( oviPin, 0.0 V );
    VI.Gate      ( oviPin, VI_GATE_OFF_LOZ );
    VI.Disconnect( oviPin );

    // Get and dereference IPinMLIter within statement for proper lifetime of parent IPinML.
    pchick = new Chicklet((*UTL_GetInternalPinML( fxCbitPin ).Begin()).GetBoardSlot() );
    pchick->WritePort ( 0xFF );  //This should turn off LED, K3 and K4 ...
    delete pchick;

    cout << "\n=== End Hardware Test ===\n" << endl;

}

