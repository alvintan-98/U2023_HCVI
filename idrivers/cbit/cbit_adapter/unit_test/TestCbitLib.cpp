//-----------------------------------------------------------------------------
// TestCbitLib.cpp
//-----------------------------------------------------------------------------

#include <Unison.h>
#include <dev/PinSupport.h>
#include <unit_test/LtxUtso.h>
#include "UnisonDriver.h"
#include "UTLErrorHandler.hxx"
#include <mtplib/mtp_client.hxx>
#include "dev/UTLDriverManager.h"
#include "dev/UTLDriver.h"
#include <time.h> // for nanosleep

#ifdef	TEST_GDT
extern void EV_BreakPoint(const char *);
#else
#define	EV_BreakPoint( str )		
#endif

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------

// TODO: change this to a BIF once it becomes available
// using nanosleep for now to provide a delay
void msecDelay(int msecs){
    struct timespec ndelay;
    ndelay.tv_sec=msecs/1000;
    ndelay.tv_nsec=(msecs % 1000) *1000 *1000;
    nanosleep(&ndelay, NULL);
}

bool isSimulating() {
    UTL_DRIVER_MANAGER* UTLDriverManager = UTL_DRIVER_MANAGER::GetDriverManager();
    return UTLDriverManager->GetDriver("cbit")->GetPropertyManager()->GetSimulation();
}

void initMask(UnsignedM &mask, const unsigned site1Mask, const unsigned site2Mask) {
    mask = 0;
    mask[SITE_1] = site1Mask;
    mask[SITE_2] = site2Mask;
}

//-----------------------------------------------------------------------------
// TESTS 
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
    PinML pin="pinGroup1";
    cout << "The pin group is " << pin << endl;

    cout << endl << "-- test that pins are valid --" << endl;
    CHECK(pin.Valid());

    // close and test
    // have to close before open, because of cache
    initMask(mask, 3, 3); // set to 1 for each pin
    cout << endl << "-- test Close() --" << endl;
    cout << "The mask is: " << mask << endl;
    CBIT.Close(pin);
    maskStatus = CBIT.GetUnsignedStatus(pin);
    cout << "The returned status bitmask is " << maskStatus << endl;
    CHECK(mask == maskStatus);

	EV_BreakPoint( "Closed" );

    // open and test
    initMask(mask, 0, 0); // all open
    cout << endl << "-- test Open() --" << endl;
    CBIT.Open(pin);
    maskStatus = CBIT.GetUnsignedStatus(pin);
    cout << "The returned status bitmask is " << maskStatus << endl;
    CHECK(mask == maskStatus);
    cout << endl << "=== End OpenClose cbit test ===" << endl;

	EV_BreakPoint( "Opened" );

}

// Test the status routines
TEST(StatusCheck) 
{
    if( isSimulating() ) {
        cout << endl << "=== Running StatusCheck cbit test ===" << endl;
        PinML pin="pinGroup1";
        
        UnsignedML pinsToClose;
        pinsToClose[SITE_1] += 0;   // close pin 0 at site 1
        pinsToClose[SITE_2] += 1;   // close pin 1 at site 2
        cout << "The pins to close on site 1 are: " << pinsToClose[SITE_1] << endl;
        cout << "The pins to close on site 2 are: " << pinsToClose[SITE_2] << endl;
        CBIT.Set(pin, pinsToClose); // close the pins
        
        BoolM1D boolCheck(2);
        boolCheck = false;
        boolCheck[SITE_1][0] = true;
        boolCheck[SITE_2][1] = true;
        
        cout << endl << "-- test GetBooleanStatus()  --" << endl;
        // get the boolean status
        BoolM1D BoolStatus = CBIT.GetBooleanStatus(pin);
        cout << "The returned boolean status is " << BoolStatus << endl;
        CHECK(boolCheck == BoolStatus);
        
        cout << endl << "-- test GetUnsignedStatus()  --" << endl;
        UnsignedM maskStatus = CBIT.GetUnsignedStatus(pin);
        cout << "The returned bitmask status is " << maskStatus << endl;
        UnsignedM maskCheck;
        initMask(maskCheck, 2, 1);
        CHECK(maskCheck == maskStatus);
        
        cout << endl << "=== End StatusCheck cbit test ===" << endl;

		EV_BreakPoint( "Set & Status" );

    }
}

// Test the single pin status routines
TEST(SinglePinStatusCheck) 
{
    if( isSimulating() ) {
        cout << endl << "=== Running SinglePinStatusCheck cbit test ===" << endl;
        PinM pin="pin1";
        
        UnsignedML pinsToClose;
        pinsToClose[SITE_1] += 0;   // close pin 0 at site 1
        cout << "The pins to close on site 1 are: " << pinsToClose[SITE_1] << endl;
        cout << "The pins to close on site 2 are: " << pinsToClose[SITE_2] << endl;
        CBIT.Set(pin, pinsToClose); // close the pins
        
        BoolM boolCheck(2);
        boolCheck = false;
        boolCheck[SITE_1] = true;
        
        cout << endl << "-- test GetBooleanStatus()  --" << endl;
        // get the boolean status
        BoolM BoolStatus = CBIT.GetBooleanStatus(pin);
        cout << "The returned boolean status is " << BoolStatus << endl;
        CHECK(boolCheck == BoolStatus);
        
        cout << endl << "=== End SinglePinStatusCheck cbit test ===" << endl;

		EV_BreakPoint( "Set & Status One Pin" );

    }
}

// Test the set routines
TEST(SetCheck) 
{
    if( isSimulating() ) {
        cout << endl << "=== Running SetCheck cbit test ===" << endl;
        UnsignedM  mask;
        UnsignedM maskStatus;
        PinML pin="pinGroup1";
        
        cout << endl << "-- test Set() with index --" << endl;
        cout << "Note: pin1 is index 0 and pin2 is index 1." << endl;
        UnsignedML pinsToClose; // close 1 pin per site
        pinsToClose[SITE_2] += 1; // close pin 1 at site 2
        cout << "The pins to close on site 1 are: " << pinsToClose[SITE_1] << endl;
        cout << "The pins to close on site 2 are: " << pinsToClose[SITE_2] << endl;
        CBIT.Set(pin, pinsToClose);
        
        initMask(mask, 0, 1); // set to 1 for each pin
        maskStatus = CBIT.GetUnsignedStatus(pin);
        cout << "The returned status bitmask is " << maskStatus << endl;
        CHECK(mask == maskStatus);
        
		EV_BreakPoint( "Set & Check 1" );

        cout << endl << "-- test Set() with reference pins --" << endl;
        PinML RefPins = "pin1";
        cout << "The pins to close are " << RefPins << endl;
        CBIT.Set(pin, RefPins);
        
        initMask(mask, 2, 2); // set to 1 for each pin
        maskStatus = CBIT.GetUnsignedStatus(pin);
        cout << "The returned status bitmask is " << maskStatus << endl;
        CHECK(mask == maskStatus);
        
		EV_BreakPoint( "Set & Check 2" );

        cout << endl << "-- test Set() with mask --" << endl;     // THIS LOOKS LIKE ITS NOT WORKING
        UnsignedM maskInput = 0x3;
        maskInput[SITE_2] = 0;
        cout << "The input mask is " <<maskInput << endl;
        CBIT.Set(pin, maskInput);
        
        maskStatus = CBIT.GetUnsignedStatus(pin);
        cout << "The returned status bitmask is " << maskStatus << endl;
        CHECK(maskInput == maskStatus);
        
        cout << endl << "=== End SetCheck cbit test ===" << endl;

		EV_BreakPoint( "Set & Check 3" );

    }
}

// Test that errors are generated properly
TEST(GenerateErrors) 
{
    if( isSimulating() ) {
        {
            cout << endl << "=== Running GenerateErrors cbit test ===" << endl;
            PinML pin="pinGroup1";
            // index of pins to close
            UnsignedML pinsToClose;
            cout << endl << "-- generate out of bounds index error --" << endl;
            pinsToClose[SITE_1] += 3;   // set an out of bounds index
            pinsToClose[SITE_2] += 4;   // set an out of bounds index
            pinsToClose[SITE_2] += 7;   // set an out of bounds index
            cout << "The pins to close on site 1 are: " << pinsToClose[SITE_1] << endl;
            cout << "The pins to close on site 2 are: " << pinsToClose[SITE_2] << endl;
            CBIT.Set(pin, pinsToClose); // this should generate an error
        }
        
#if 0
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
#endif
        //
        // Should I have a test for invalid pins??? Probably not - that is a property manager function.
        //
        
        cout << endl << "=== End GenerateErrors cbit test ===" << endl << endl;
    }
}


//-----------------------------------------------------------------------------
// Test all syntax together
//-----------------------------------------------------------------------------

// Test the open and close routines
TEST( Hardware ) 
{
    PinML cbitPin = "pin1";
    cbitPin += "pin2";
	PinML oviPin = "pin3";
    oviPin += "pin4";
    //VI.SetDebugTrace(1);
    
    cout << setprecision(5) << fixed;
    cout << "--- Validate Pins ---" << endl;
    CHECK(oviPin.Valid());
    CHECK(cbitPin.Valid());
    
#if 0

    cout << "--- Start Test All ---" << endl;

    UnsignedM	maskStatus;
    UnsignedM	maskCheck;
    BoolM1D		boolStatus( cbitPin.GetNumPins() );
    BoolM1D		boolCheck ( cbitPin.GetNumPins() );

	maskCheck = 3;
	boolCheck = true;

    CBIT.Close( cbitPin );
    maskStatus = CBIT.GetUnsignedStatus( cbitPin );
    boolStatus = CBIT.GetBooleanStatus( cbitPin );
	cout << "Mask Status = " << maskStatus << endl;
	cout << "Bool Status = " << boolStatus << endl;
	CHECK_EQUAL( maskCheck, maskStatus );
	CHECK_EQUAL( boolCheck, boolStatus );

	maskCheck = 1;
	boolCheck[ SITE_1 ][ 0 ] = false;
	boolCheck[ SITE_2 ][ 0 ] = false;

    CBIT.Open( cbitPin[ 0 ] );
    maskStatus = CBIT.GetUnsignedStatus( cbitPin );
    boolStatus = CBIT.GetBooleanStatus( cbitPin );
	cout << "Mask Status = " << maskStatus << endl;
	cout << "Bool Status = " << boolStatus << endl;
	CHECK_EQUAL( maskCheck, maskStatus );
	CHECK_EQUAL( boolCheck, boolStatus );

	maskCheck = 2;
	boolCheck[ SITE_1 ][ 0 ] = true;
	boolCheck[ SITE_2 ][ 0 ] = true;
	boolCheck[ SITE_1 ][ 1 ] = false;
	boolCheck[ SITE_2 ][ 1 ] = false;

    CBIT.Close( cbitPin[ 0 ] );
    CBIT.Open ( cbitPin[ 1 ] );
    maskStatus = CBIT.GetUnsignedStatus( cbitPin );
    boolStatus = CBIT.GetBooleanStatus( cbitPin );
	cout << "Mask Status = " << maskStatus << endl;
	cout << "Bool Status = " << boolStatus << endl;
	CHECK_EQUAL( maskCheck, maskStatus );
	CHECK_EQUAL( boolCheck, boolStatus );

	maskCheck = 0;
	boolCheck = false;

    CBIT.Open( cbitPin );
    maskStatus = CBIT.GetUnsignedStatus( cbitPin );
    boolStatus = CBIT.GetBooleanStatus( cbitPin );
	cout << "Mask Status = " << maskStatus << endl;
	cout << "Bool Status = " << boolStatus << endl;
	CHECK_EQUAL( maskCheck, maskStatus );
	CHECK_EQUAL( boolCheck, boolStatus );

#else

    cout << "--- Start Hardware Test ---" << endl;
    // init the VI board
    VI.Connect(oviPin, VI_TO_DUT, VI_MODE_LOCAL);
    // VI.Connect(oviPin, VI_TO_DUT, VI_MODE_VM); // voltmeter mode
    VI.SetClampsI(oviPin, 10 mA);
    VI.ForceV(oviPin, 5.0 V);
    VI.InitializeMeasure(oviPin);
    VI.SetMeasureIRange(oviPin, 10 mA);
    
    for(int i = 0; i < oviPin.GetNumPins(); i++) 
	{
        FloatM currentOpen;
        FloatM currentClose;
        FloatM voltageOpen;
        FloatM voltageClose;
        // turn on the vi board
        VI.Gate(oviPin[i], VI_GATE_ON);
        
        CBIT.Open(cbitPin[i]);
        msecDelay(100);

        VI.ClearMeasurements( oviPin[i] );

        // measure the current and voltage
		//
        	VI.MeasureIAverage(oviPin[i], currentOpen, FloatM(1.2 mA));
        // VI.StartMeasure( oviPin[i], VI_MEASURE_I, VI_MEASURE_AVERAGE );
        // VI.ReadMeasureAverage( oviPin[i], currentOpen, FloatM(1.2 mA));
        VI.MeasureVAverage(oviPin[i], voltageOpen, FloatM(5.0 V));
        
        CBIT.Close(cbitPin[i]);
        msecDelay(100);

        // measure the current and voltage
		//
        	VI.MeasureIAverage(oviPin[i], currentClose, FloatM(1.8 mA));
        // VI.StartMeasure( oviPin[i], VI_MEASURE_I, VI_MEASURE_AVERAGE );
        // VI.ReadMeasureAverage( oviPin[i], currentClose, FloatM(1.8 mA));
        VI.MeasureVAverage(oviPin[i], voltageClose,  FloatM(5.0 V));
        
        cout << "currentOpen = " << currentOpen * 1000  << " (in mA)" << endl;
        cout << "currentClose = " << currentClose * 1000 << " (in mA)" << endl;
        cout << "voltageOpen = " << voltageOpen << endl;
        cout << "voltageClose = " << voltageClose << endl;
        
        // the open current should be about 1.2 mA
        // the closed current should be about 1.8 mA
        CHECK(currentOpen  > 0.8 mA && currentOpen  < 1.5 mA );
        CHECK(currentClose > 1.5 mA && currentClose < 2.0 mA );
        
        // turn everything off
        VI.ForceV(oviPin[i], 0.0 V);
        CBIT.Open(cbitPin[i]);
        VI.Gate(oviPin[i], VI_GATE_OFF_LOZ);
    }
    cout << "--- End Hardware Test ---" << endl;
    //VI.SetDebugTrace(0);

#endif

}


