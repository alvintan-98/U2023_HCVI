//-----------------------------------------------------------------------------
// TestHcoviEUTLIB.cpp
//-----------------------------------------------------------------------------
// This unit tests all the functionality of the Hcovi drivers.
// Requires a tester with at least 2 Hcovi boards, in order to pass.
// The TestHcovi.uno file must be adjusted to match the hcovi boards in the particular tester.
// 
// This is a 2 site program.
// 
// pinb1c12 are channels 1 and 2 of first board, connects with analog 1 and 3 respectively.
// pinb1c34 are channels 3 and 4 of first board, do not have connections to analog bus.
// pinb2c12 are channels 1 and 2 of second board, connects with analog 1 and 3 respectively.
// pinb12c1 are channels 1 on both boards, connect together with analog 1-2.
// pinb12c2 are channels 2 on both boards, connect together with analog 3-4.
// pinsb12c12 are channels 1 and 2 on both boards.
// 
// AdapterBoard my_lb {
// 	Pin { Name = pinb1c12; XCoord = (480,0); Shape = 16; PinType = my_pt;
//         Connection[0] { TesterCh[1] = HCOVI1; TesterCh[2] = HCOVI2; }
//     }
// 	Pin { Name = pinb1c34; XCoord = (480,0); Shape = 16; PinType = my_pt;
//         Connection[0] { TesterCh[1] = HCOVI3; TesterCh[2] = HCOVI4; }
//     }
//  Pin { Name = pinb12c1; XCoord = (480,0); Shape = 16; PinType = my_pt;
//         Connection[0] { TesterCh[1] = HCOVI1; TesterCh[2] = HCOVI33; }
//     }
// 	Pin { Name = pinb12c2; XCoord = (480,0); Shape = 16; PinType = my_pt;
//         Connection[0] { TesterCh[1] = HCOVI2; TesterCh[2] = HCOVI34; }
//     }
// 	Pin { Name = pinb2c12; XCoord = (480,0); Shape = 16; PinType = my_pt;
//         Connection[0] { TesterCh[1] = HCOVI33; TesterCh[2] = HCOVI34; }
//     }
//     MaxSite = 2;
// }
// PinGroup pinsb12c12
// {
//         Group = Expr { String = "pinb1c12+pinb2c12"; }
// }
// 
// 
// 2008-02-02 kps
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------


//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
// INCLUDES
//-------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------
#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif

//
#include <Unison.h>
#include <PinSupport.h>
#include <unit_test/LtxUtso.h>
#include "UnisonDriver.h"

//#include "/vobs/idrivers/vi/apps/VI.h"
//#include "UTLErrorHandler.hxx"
//#include "UTLDelayManager.h"
//#include "UTLDriverManager.h"
//#include "UTLDriver.h"

//StiDrivers
#include "Hcovi/Hcovi.h"
#include "Hcovi/HcoviIDriver.h"


#include <EVO_SyncReference.hxx>

namespace {

    bool PrepSyncTable(const char *Name)
    {
        bool ret = false;
#if 1
        BaseSymbol *symb = TR_FindSymbol(Name);
	if (symb != NULL) 
	{
            ret = ((EVO_SyncReference *) symb) -> Execute();
	}
#endif
	return ret;
    }
}



//-----------------------------------------------------------------------------
// DEFINITIONS/DECLARATIONS
//-----------------------------------------------------------------------------
#define VOLTAGE_EPSILON 0.5 // uncalibrated - 
#define TRACE_MODE 0

//-----------------------------------------------------------------------------
// Support
//-----------------------------------------------------------------------------
bool UsingTester ()
{
    UTL_DRIVER_MANAGER* UTLDriverManager = UTL_DRIVER_MANAGER::GetDriverManager();
    return ! UTLDriverManager->GetDriver("vi")->GetPropertyManager()->GetSimulation();
}


UnsignedM1D GetNumParallelChannels(PinML hcoviPin)
{
    // invokes legacy driver call to return number of 
    // parallel channels for given master channel pin

    UnsignedM1D numChannels(hcoviPin.GetNumPins());
    for (utl_IPinMLIter iter = utl_PinML::GetInternal(hcoviPin)->GetInternalPinML().Begin(); 
	 !iter.End(); 
	 iter++)
    {
        UINT slot    = (*iter).GetBoardSlot();
	UINT channel = (*iter).GetBoardChannel();
	UINT pinIdx  = (*iter).GetPinIndex();
	SITE site    = (*iter).GetSite();
	    
	UINT num_channels = HcoviParallelChannels(slot, channel);            // legacy driver call

	numChannels[site][pinIdx] = num_channels;
    }
    
    return numChannels;
}



//-----------------------------------------------------------------------------
// TESTS
//-----------------------------------------------------------------------------
TEST(Initialize)
{ 
    printf ("##### Initialize()           ####################################\n");

    PinML pinb1c12   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    CHECK(pinb1c12.Valid());

    int   numPins    = pinb1c12.GetNumPins();

    // initialize
    VI.Initialize (pinb1c12);

     // check Initialization values
    FloatM1D        voltage = VI.GetConfigV (pinb1c12);
    FloatM1D        current = VI.GetConfigI (pinb1c12);

    // mode should be VI_CONFIG_CONTINUOUS; only supported mode for HCOVI
    VIConfigModeM1D mode    = VI.GetConfigMode (pinb1c12);
    CHECK(mode == VIConfigModeM1D(numPins, VI_CONFIG_CONTINUOUS));

    // accuracy should be VI_ACCURACY_HIGH; only supported mode for HCOVI
    VIAccuracyM1D accuracy = VI.GetAccuracy (pinb1c12);
    CHECK(accuracy == VIAccuracyM1D(numPins, VI_ACCURACY_HIGH));

    FloatS timeout = VI.GetTimeout ();
    CHECK(timeout == FloatS(1.0));

    MeasureMethodS method = VI.GetMeasureMethod();
    CHECK(method == MeasureMethodS(MEASURE_PARALLEL));

    FloatM1D invalidValue = VI.GetInvalidMeasureValue(pinb1c12);
    CHECK_CLOSE(invalidValue, FloatM1D(numPins, 2e33), 0.00000001);

    VIFilterTypeM1D filterType = VI.GetMeasureFilterType(pinb1c12);
    CHECK(filterType == VIFilterTypeM1D(numPins, VI_FILTER_BYPASS));
    
    FloatM1D delay = VI.GetMeasureDelay(pinb1c12);
    CHECK_CLOSE(delay, FloatM1D(numPins, 5.04e-6), 0.00000001);
    
    UnsignedM1D samples = VI.GetMeasureSamples(pinb1c12);
    CHECK(samples == UnsignedM1D(numPins, 1));
 
    VISwitchModeM1D switchMode = VI.GetSwitchMode(pinb1c12);
    CHECK(switchMode == VISwitchModeM1D(numPins, VI_SWITCH_AUTO));

    VIConnectPathM1D path = VI.GetConnectPath(pinb1c12);
    CHECK(path == VIConnectPathM1D(numPins, VI_DISCONNECTED));

    VIGateStateM1D gateState = VI.GetGateState(pinb1c12);
    CHECK(gateState == VIGateStateM1D(numPins, VI_GATE_OFF_LOZ));

    ConnectStateM1D connectState = VI.GetMeasureTriggerConnectState(pinb1c12, VI_TRIGGER_START);
    CHECK(connectState == ConnectStateM1D(numPins, CONNECT_OFF));

    connectState = VI.GetMeasureTriggerConnectState(pinb1c12, VI_TRIGGER_STEP);
    CHECK(connectState == ConnectStateM1D(numPins, CONNECT_OFF));

    VICompensationTypeM1D compType = VI.GetCompensationVType(pinb1c12);
    CHECK(compType == VICompensationTypeM1D(numPins, VI_COMP_MIN_OVERSHOOT));
    
    FloatM1D compValue = VI.GetCompensationVCload(pinb1c12);
    CHECK_CLOSE(compValue, FloatM1D(numPins, 0.0), 0.0000001);

    VIConnectModeM1D dzConnectMode = VI.GetConnectDZMode(pinb1c12);
    CHECK(dzConnectMode == VIConnectModeM1D(numPins, VI_MODE_REMOTE));

    CHECK_CLOSE(FloatM1D(numPins, -1.0), VI.GetClampImin(pinb1c12), 1e-9);
    CHECK_CLOSE(FloatM1D(numPins,  1.0), VI.GetClampImax(pinb1c12), 1e-9);
    CHECK_CLOSE(FloatM1D(numPins, -8.0), VI.GetClampVmin(pinb1c12), 1e-9);
    CHECK_CLOSE(FloatM1D(numPins,  8.0), VI.GetClampVmax(pinb1c12), 1e-9);
}


TEST(Config)
{ 
    printf ("##### Config                 ####################################\n");

    PinML hcoviPinML   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    CHECK(hcoviPinML.Valid());

    FloatM1D        maxV(hcoviPinML.GetNumPins(), 0.0);
    FloatM1D        maxI(hcoviPinML.GetNumPins(), 0.0);
    VIConfigModeM1D mode(hcoviPinML.GetNumPins(), VI_CONFIG_PULSED);

    // set config (4 parameters)
    VI.SetConfig(hcoviPinML, 5.0, 0.5, VI_CONFIG_CONTINUOUS);

    // check Cache against new values
    maxV = VI.GetConfigV(hcoviPinML);
    CHECK_CLOSE(FloatM1D(hcoviPinML.GetNumPins(), 5.0), maxV, 1e-6);
    maxI = VI.GetConfigI(hcoviPinML);
    CHECK_CLOSE(FloatM1D(hcoviPinML.GetNumPins(), 0.5), maxI, 1e-6);
    mode = VI.GetConfigMode(hcoviPinML);
    CHECK(mode == VIConfigModeM1D(hcoviPinML.GetNumPins(), VI_CONFIG_CONTINUOUS));

    // set config (3 parameters)
    VI.SetConfig(hcoviPinML, 4.0, 0.4);

    // check Cache against new values
    maxV = VI.GetConfigV(hcoviPinML);
    CHECK_CLOSE(FloatM1D(hcoviPinML.GetNumPins(), 4.0), maxV, 1e-6);
    maxI = VI.GetConfigI(hcoviPinML);
    CHECK_CLOSE(FloatM1D(hcoviPinML.GetNumPins(), 0.4), maxI, 1e-6);
    mode = VI.GetConfigMode(hcoviPinML);
    CHECK(mode == VIConfigModeM1D(hcoviPinML.GetNumPins(), VI_CONFIG_CONTINUOUS));

    // set config (4 parameters)
    VI.SetConfig(hcoviPinML, 6.0, 0.6, VI_CONFIG_PULSED);

    // check Cache against new values
    CHECK_CLOSE(FloatM1D(hcoviPinML.GetNumPins(), 6.0), VI.GetConfigV(hcoviPinML), 1e-6);
    CHECK_CLOSE(FloatM1D(hcoviPinML.GetNumPins(), 0.6), VI.GetConfigI(hcoviPinML), 1e-6);
    mode = VI.GetConfigMode(hcoviPinML);
    CHECK(mode == VIConfigModeM1D(hcoviPinML.GetNumPins(), VI_CONFIG_CONTINUOUS));
}


TEST(ConfigII)
{ 
    printf ("##### Config II              ####################################\n");


    PinML hcoviPinML;

    ////////////////////////////////////////////////////////////////////////
    // SetConfig(pin, v, i) should fail if a pin is ganged from Package Tool
    ////////////////////////////////////////////////////////////////////////

    printf("----- SetConfig() ganged channel - should cause fault\n");
    hcoviPinML = "hcoviGang2";      
    CHECK(hcoviPinML.Valid());
    VI.SetConfig(hcoviPinML, 5.0, 5.0);

    printf("----- SetConfig() ganged channel - should cause fault\n");
    hcoviPinML = "hcoviGang3A";      
    CHECK(hcoviPinML.Valid());
    VI.SetConfig(hcoviPinML, 5.0, 5.0);

    printf("----- SetConfig() ganged channel - should cause fault\n");
    hcoviPinML = "hcoviGang4A";      
    CHECK(hcoviPinML.Valid());
    VI.SetConfig(hcoviPinML, 5.0, 5.0);

    printf("----- SetConfig() ganged channel - should cause fault\n");
    hcoviPinML = "hcoviGang5";      
    CHECK(hcoviPinML.Valid());
    VI.SetConfig(hcoviPinML, 5.0, 5.0);

    printf("----- SetConfig() ganged channel - should cause fault\n");
    hcoviPinML = "hcoviGang6";      
    CHECK(hcoviPinML.Valid());
    VI.SetConfig(hcoviPinML, 5.0, 5.0);

    printf("----- SetConfig() ganged channel - should cause fault\n");
    hcoviPinML = "hcoviGang7";      
    CHECK(hcoviPinML.Valid());
    VI.SetConfig(hcoviPinML, 5.0, 5.0);

    printf("----- SetConfig() ganged channel - should cause fault\n");
    hcoviPinML = "hcoviGang8";      
    CHECK(hcoviPinML.Valid());
    VI.SetConfig(hcoviPinML, 5.0, 5.0);
    
    ////////////////////////////////////////////////////////////////////////
    // Gang single pinTypes using SetConfig(pin, v, i)
    ////////////////////////////////////////////////////////////////////////
    FloatS1D min, max;

    hcoviPinML = "hcoviChan1";
    CHECK(hcoviPinML.Valid());

    // ganging two channels together
    VI.SetConfig(hcoviPinML, 5.0, 2.0);
    VI.GetConstraints(hcoviPinML, VI_CONSTR_IMEASURE, max,  min);
    CHECK_EQUAL(UnsignedM1D(hcoviPinML.GetNumPins(), 2),  GetNumParallelChannels(hcoviPinML));
    CHECK_CLOSE(FloatS1D(hcoviPinML.GetNumPins(), -2.0),  min, 0.001);
    CHECK_CLOSE(FloatS1D(hcoviPinML.GetNumPins(),  2.0),  max, 0.001);
    
    // separate ganged channels
    VI.SetConfigIndependent(hcoviPinML);
    CHECK_EQUAL(UnsignedM1D(hcoviPinML.GetNumPins(), 1),  GetNumParallelChannels(hcoviPinML));
    VI.GetConstraints(hcoviPinML, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(FloatS1D(hcoviPinML.GetNumPins(), -1.0),  min, 0.001);
    CHECK_CLOSE(FloatS1D(hcoviPinML.GetNumPins(),  1.0),  max, 0.001);

    ////////////////////////////////////////////////////////
    // Attempt to gang slave channel as master channel
    ///////////////////////////////////////////////////////
    hcoviPinML = "hcoviChan2";
    CHECK(hcoviPinML.Valid());

    printf("----- SetConfig() attempting to gang channels using slave pin should cause fault\n");
    VI.SetConfig(hcoviPinML, 5.0, 2.0);

    ////////////////////////////////////////////////////////
    // Attempt to gang channels beyond their capacity
    ///////////////////////////////////////////////////////
    hcoviPinML = "hcoviChan3";
    CHECK(hcoviPinML.Valid());

    printf("----- SetConfig() attempting to gang channels over the limit should cause fault\n");
    VI.SetConfig(hcoviPinML, 5.0, 3.0);
    

    ////////////////////////////////////////////////////////
    // Attempt to gang channels which are ganged already
    ///////////////////////////////////////////////////////
    PinML hcoviPin5ML = "hcoviChan5";
    CHECK(hcoviPin5ML.Valid());
    PinML hcoviPin7ML = "hcoviChan7";
    CHECK(hcoviPin7ML.Valid());
    VI.SetConfig(hcoviPin7ML, 5.0, 2.0);    // gang channels 7 & 8

    CHECK_EQUAL(UnsignedM1D(hcoviPin7ML.GetNumPins(), 2),  GetNumParallelChannels(hcoviPin7ML));
    VI.GetConstraints(hcoviPin7ML, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(FloatS1D(hcoviPin7ML.GetNumPins(), -2.0),  min, 0.001);
    CHECK_CLOSE(FloatS1D(hcoviPin7ML.GetNumPins(),  2.0),  max, 0.001);

    printf("---- SetConfig() attempting to gang unavailable channels should cause fault\n");
    VI.SetConfig(hcoviPin5ML, 5.0, 3.0);   // attempt to gang 5, 6 & 7

    VI.SetConfigIndependent(hcoviPin7ML);

}

TEST(Connect)
{
    printf ("##### Connect                ####################################\n");

    PinML hcoviPinML = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    CHECK(hcoviPinML.Valid());

    int   numPins = hcoviPinML.GetNumPins();

    VI.SetSwitchMode(hcoviPinML, VI_SWITCH_HOT);
    CHECK( VI.GetSwitchMode(hcoviPinML) == VISwitchModeM1D(numPins, VI_SWITCH_HOT) );

    VI.SetSwitchMode(hcoviPinML, VI_SWITCH_AUTO);
    CHECK( VI.GetSwitchMode(hcoviPinML) == VISwitchModeM1D(numPins, VI_SWITCH_AUTO) );

    VI.Gate(hcoviPinML, VI_GATE_ON);
    CHECK( VI.GetGateState(hcoviPinML) == VIGateStateM1D(numPins, VI_GATE_ON) );

    VI.Gate(hcoviPinML, VI_GATE_OFF_LOZ);
    CHECK( VI.GetGateState(hcoviPinML) == VIGateStateM1D(numPins, VI_GATE_OFF_LOZ) );

    VI.Gate(hcoviPinML, VI_GATE_OFF_HIZ);
    CHECK( VI.GetGateState(hcoviPinML) == VIGateStateM1D(numPins, VI_GATE_OFF_HIZ) );


    VI.Connect(hcoviPinML, VI_TO_DUT, VI_MODE_LOCAL);

    CHECK( VI.GetConnectPath(hcoviPinML) == VIConnectPathM1D(numPins, VI_TO_DUT) );
    CHECK( VI.GetConnectMode(hcoviPinML) == VIConnectModeM1D(numPins, VI_MODE_LOCAL) );

    VI.Connect(hcoviPinML, VI_TO_DUT, VI_MODE_REMOTE);

    CHECK( VI.GetConnectPath(hcoviPinML) == VIConnectPathM1D(numPins, VI_TO_DUT) );
    CHECK( VI.GetConnectMode(hcoviPinML) == VIConnectModeM1D(numPins, VI_MODE_REMOTE) );

#if 0  // this may be a bug in the legacy driver
    VI.Connect(hcoviPinML, VI_TO_DUT, VI_MODE_REMOTE_HIZ);

    CHECK( VI.GetConnectPath(hcoviPinML) == VIConnectPathM1D(numPins, VI_TO_DUT) );
    CHECK( VI.GetConnectMode(hcoviPinML) == VIConnectModeM1D(numPins, VI_MODE_REMOTE_HIZ) );
#endif

    VI.Connect(hcoviPinML, VI_TO_DUT, VI_MODE_VM);

    CHECK( VI.GetConnectPath(hcoviPinML) == VIConnectPathM1D(numPins, VI_TO_DUT) );
    CHECK( VI.GetConnectMode(hcoviPinML) == VIConnectModeM1D(numPins, VI_MODE_VM) );

    VI.Disconnect(hcoviPinML);
    CHECK( VI.GetConnectPath(hcoviPinML) == VIConnectPathM1D(numPins, VI_DISCONNECTED) );

    VI.ConnectDZ(hcoviPinML, VI_MODE_LOCAL);
    CHECK( VI.GetConnectDZMode(hcoviPinML) == VIConnectModeM1D(numPins, VI_MODE_LOCAL) );
    
    VI.ConnectDZ(hcoviPinML, VI_MODE_REMOTE);
    CHECK( VI.GetConnectDZMode(hcoviPinML) == VIConnectModeM1D(numPins, VI_MODE_REMOTE) );
}


TEST(ConnectMeasureTrigger)
{
    printf ("##### ConnectMeasureTrigger  ####################################\n");

    CHECK(PrepSyncTable("MySyncTable"));

    PinML hcoviPinML = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    CHECK(hcoviPinML.Valid());

    int   numPins = hcoviPinML.GetNumPins();

    // connect VI_TRIGGER_START to syncRef
    VI.ConnectMeasureTrigger(hcoviPinML, VI_TRIGGER_START, "MySyncRef1");

    // verify that VI_TRIGGER_START is connected
    CHECK( VI.GetMeasureTriggerConnectState(hcoviPinML, VI_TRIGGER_START) 
	   == ConnectStateM1D(numPins, CONNECT_ON) );
    CHECK( VI.GetMeasureTriggerSyncRef(hcoviPinML, VI_TRIGGER_START)
	   == StringS1D(numPins, "MySyncRef1") );

    // verify that VI_TRIGGER_STEP is NOT connected
    CHECK( VI.GetMeasureTriggerConnectState(hcoviPinML, VI_TRIGGER_STEP) 
	   == ConnectStateM1D(numPins, CONNECT_OFF) );
    CHECK( VI.GetMeasureTriggerSyncRef(hcoviPinML, VI_TRIGGER_STEP)
	   == StringS1D(numPins, "") );

    // disconnect VI_TRIGGER_START
    VI.DisconnectMeasureTrigger(hcoviPinML, VI_TRIGGER_START);

    // verify that VI_TRIGGER_START is disconnected
    CHECK( VI.GetMeasureTriggerConnectState(hcoviPinML, VI_TRIGGER_START) 
	   == ConnectStateM1D(numPins, CONNECT_OFF) );
    CHECK( VI.GetMeasureTriggerSyncRef(hcoviPinML, VI_TRIGGER_START)
	   == StringS1D(numPins, "") );

    // verify that VI_TRIGGER_STEP is still NOT connected
    CHECK( VI.GetMeasureTriggerConnectState(hcoviPinML, VI_TRIGGER_STEP) 
	   == ConnectStateM1D(numPins, CONNECT_OFF) );
    CHECK( VI.GetMeasureTriggerSyncRef(hcoviPinML, VI_TRIGGER_STEP)
	   == StringS1D(numPins, "") );

    // connect  VI_TRIGGER_STEP to syncref
    VI.ConnectMeasureTrigger(hcoviPinML, VI_TRIGGER_STEP, "MySyncRef1");

    // verify that VI_TRIGGER_STEP is connected
    CHECK( VI.GetMeasureTriggerConnectState(hcoviPinML, VI_TRIGGER_STEP) 
	   == ConnectStateM1D(numPins, CONNECT_ON) );
    CHECK( VI.GetMeasureTriggerSyncRef(hcoviPinML, VI_TRIGGER_STEP)
	   == StringS1D(numPins, "MySyncRef1") );

    // verify that VI_TRIGGER_START is NOT connected
    CHECK( VI.GetMeasureTriggerConnectState(hcoviPinML, VI_TRIGGER_START) 
	   == ConnectStateM1D(numPins, CONNECT_OFF) );
    CHECK( VI.GetMeasureTriggerSyncRef(hcoviPinML, VI_TRIGGER_START)
	   == StringS1D(numPins, "") );

    // disconnect VI_TRIGGER_STEP
    VI.DisconnectMeasureTrigger(hcoviPinML, VI_TRIGGER_STEP);

    // verify that VI_TRIGGER_STEP is disconnected
    CHECK( VI.GetMeasureTriggerConnectState(hcoviPinML, VI_TRIGGER_STEP) 
	   == ConnectStateM1D(numPins, CONNECT_OFF) );
    CHECK( VI.GetMeasureTriggerSyncRef(hcoviPinML, VI_TRIGGER_STEP)
	   == StringS1D(numPins, "") );

    // verify that VI_TRIGGER_START is still NOT connected
    CHECK( VI.GetMeasureTriggerConnectState(hcoviPinML, VI_TRIGGER_START) 
	   == ConnectStateM1D(numPins, CONNECT_OFF) );
    CHECK( VI.GetMeasureTriggerSyncRef(hcoviPinML, VI_TRIGGER_START)
	   == StringS1D(numPins, "") );

}

TEST (Clamps)
{
    printf ("##### Clamps                 ####################################\n"); 

    PinML hcoviPinML   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    CHECK(hcoviPinML.Valid());

    int   numPins = hcoviPinML.GetNumPins();

    // NOTE 1:    current clamps are independent of measure current range
    // NOTE 2:    current clamps are only enabled in force voltage mode only

    // set clamps I
    VI.SetClampsI(hcoviPinML, FloatM1D(numPins, 1.0));
    CHECK_CLOSE ( FloatM1D(numPins,  1.0), VI.GetClampImax(hcoviPinML), 1e-9 );
    CHECK_CLOSE ( FloatM1D(numPins, -1.0), VI.GetClampImin(hcoviPinML), 1e-9 );

    // set clamps I
    VI.SetClampsI(hcoviPinML, FloatM1D(numPins, 0.9), FloatM1D(numPins, -0.8));
    CHECK_CLOSE ( FloatM1D(numPins,  0.9), VI.GetClampImax(hcoviPinML), 1e-9 );
    CHECK_CLOSE ( FloatM1D(numPins, -0.8), VI.GetClampImin(hcoviPinML), 1e-9 );
    
    // TODO: need to add test for SetClampsI() when in FI mode; should fault
}

TEST (Compensation)
{
    printf ("##### Compensation           ####################################\n"); 

    PinML hcoviPinML   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    CHECK(hcoviPinML.Valid());

    int                    numPins = hcoviPinML.GetNumPins();
    FloatM1D               load (numPins, 0.0);
    VICompensationTypeM1D  mode (numPins, VI_COMP_MIN_RISE_TIME);

    // set default
    VI.SetDefaultBandwidth(hcoviPinML);
    CHECK(VI.GetCompensationVType(hcoviPinML) == VICompensationTypeM1D(numPins, VI_COMP_MIN_OVERSHOOT));  // should be _OVERSHOOT; RISE_TIME not supported in hcove
    CHECK_CLOSE(VI.GetCompensationVCload(hcoviPinML), FloatM1D(numPins, 0.0), 1e-9);

    // set compensation
    VI.SetBandwidthV(hcoviPinML, VICompensationTypeM1D(numPins, VI_COMP_MIN_OVERSHOOT), FloatM1D(numPins,500e-6));

    // Check Cache for new values
    mode = VI.GetCompensationVType(hcoviPinML);
    CHECK(mode == VICompensationTypeM1D(numPins, VI_COMP_MIN_OVERSHOOT));
    load = VI.GetCompensationVCload(hcoviPinML);
    CHECK_CLOSE(FloatM1D(numPins, 500e-6), load, 1e-9);

    // set compensation
    VI.SetBandwidthV(hcoviPinML, VICompensationTypeM1D(numPins, VI_COMP_MIN_RISE_TIME), FloatM1D(numPins,400e-6));
    
    // Check Cache for new values
    mode = VI.GetCompensationVType(hcoviPinML);
    CHECK(mode == VICompensationTypeM1D(numPins, VI_COMP_MIN_OVERSHOOT));  // should be _OVERSHOOT; RISE_TIME not supported in hcove
    load = VI.GetCompensationVCload(hcoviPinML);
    CHECK_CLOSE(FloatM1D(numPins, 400e-6), load, 1e-9);

    FloatM1D   t1   (numPins, 0.0);
    FloatM1D   t2   (numPins, 0.0);
    FloatM1D   gain (numPins, 0.0);

    // set compensation
    VI.SetBandwidthFactors(hcoviPinML, t1, FloatM1D(numPins, 3.76e-6), FloatM1D(numPins, 5120));

    // Check Cache for new values
    VI.GetBandwidthFactors(hcoviPinML, t1, t2, gain);
    CHECK_CLOSE(FloatM1D(numPins, 0.0),     t1,   1e-12);  // not used in hcovi
    CHECK_CLOSE(FloatM1D(numPins, 3.76e-6), t2,   1e-12);
    CHECK_CLOSE(FloatM1D(numPins, 5120),    gain, 1e-12);
    
    // set compensation
    VI.SetBandwidthFactors(hcoviPinML, t1, FloatM1D(numPins, 3.77e-6), FloatM1D(numPins, 5121));

    // Check Cache for new values
    VI.GetBandwidthFactors(hcoviPinML, t1, t2, gain);
    CHECK_CLOSE(FloatM1D(numPins, 0.0),     t1,   1e-12);  // not used in hcovi
    CHECK_CLOSE(FloatM1D(numPins, 3.77e-6), t2,   1e-12);
    CHECK_CLOSE(FloatM1D(numPins, 5121),    gain, 1e-12);

    // set it back to default
    VI.SetDefaultBandwidth(hcoviPinML);
    CHECK(VI.GetCompensationVType(hcoviPinML) == VICompensationTypeM1D(numPins, VI_COMP_MIN_OVERSHOOT));  // should be _OVERSHOOT; RISE_TIME not supported in hcove
    CHECK_CLOSE(FloatM1D(numPins, 0.0), VI.GetCompensationVCload(hcoviPinML), 1e-9);


}


TEST (ForceV)
{
    printf ("##### ForceV                 ####################################\n"); 
    
    PinML hcoviPinML   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    CHECK(hcoviPinML.Valid());

    int      numPins  = hcoviPinML.GetNumPins();

    // just set force voltage and driver should auto range
    VI.ForceV(hcoviPinML, 1.0);
    CHECK_CLOSE( FloatM1D(numPins, 1.0), VI.GetForceV(hcoviPinML),      1e-9 );
    CHECK_CLOSE( FloatM1D(numPins, 4.0), VI.GetForceVRange(hcoviPinML), 1e-9 );
    CHECK      ( VIForceTypeM1D(numPins, VI_FORCE_V) == VI.GetForceType(hcoviPinML) );

    VI.ForceV(hcoviPinML, 2.0);
    CHECK_CLOSE( FloatM1D(numPins, 2.0), VI.GetForceV(hcoviPinML),      1e-9 );
    CHECK_CLOSE( FloatM1D(numPins, 4.0), VI.GetForceVRange(hcoviPinML), 1e-9 );
    CHECK      ( VIForceTypeM1D(numPins, VI_FORCE_V) == VI.GetForceType(hcoviPinML) );

    VI.ForceV(hcoviPinML, 4.0);
    CHECK_CLOSE( FloatM1D(numPins, 4.0), VI.GetForceV(hcoviPinML),      1e-9 );
    CHECK_CLOSE( FloatM1D(numPins, 4.0), VI.GetForceVRange(hcoviPinML), 1e-9 );
    CHECK      ( VIForceTypeM1D(numPins, VI_FORCE_V) == VI.GetForceType(hcoviPinML) );

    VI.ForceV(hcoviPinML, 8.0);
    CHECK_CLOSE( FloatM1D(numPins, 8.0), VI.GetForceV(hcoviPinML),      1e-9 );
    CHECK_CLOSE( FloatM1D(numPins, 8.0), VI.GetForceVRange(hcoviPinML), 1e-9 );
    CHECK      ( VIForceTypeM1D(numPins, VI_FORCE_V) == VI.GetForceType(hcoviPinML) );


    // specify force voltage and voltage range
    VI.ForceV(hcoviPinML, 1.0, 8.0);
    CHECK_CLOSE( FloatM1D(numPins, 1.0), VI.GetForceV(hcoviPinML),      1e-9 );
    CHECK_CLOSE( FloatM1D(numPins, 8.0), VI.GetForceVRange(hcoviPinML), 1e-9 );
    CHECK      ( VIForceTypeM1D(numPins, VI_FORCE_V) == VI.GetForceType(hcoviPinML) );

    VI.ForceV(hcoviPinML, 2.0, 8.0);
    CHECK_CLOSE( FloatM1D(numPins, 2.0), VI.GetForceV(hcoviPinML),      1e-9 );
    CHECK_CLOSE( FloatM1D(numPins, 8.0), VI.GetForceVRange(hcoviPinML), 1e-9 );
    CHECK      ( VIForceTypeM1D(numPins, VI_FORCE_V) == VI.GetForceType(hcoviPinML) );

    VI.ForceV(hcoviPinML, 4.0, 8.0);
    CHECK_CLOSE( FloatM1D(numPins, 4.0), VI.GetForceV(hcoviPinML),      1e-9 );
    CHECK_CLOSE( FloatM1D(numPins, 8.0), VI.GetForceVRange(hcoviPinML), 1e-9 );
    CHECK      ( VIForceTypeM1D(numPins, VI_FORCE_V) == VI.GetForceType(hcoviPinML) );

    VI.ForceV(hcoviPinML, 8.0, 8.0);
    CHECK_CLOSE( FloatM1D(numPins, 8.0), VI.GetForceV(hcoviPinML),      1e-9 );
    CHECK_CLOSE( FloatM1D(numPins, 8.0), VI.GetForceVRange(hcoviPinML), 1e-9 );
    CHECK      ( VIForceTypeM1D(numPins, VI_FORCE_V) == VI.GetForceType(hcoviPinML) );

    // force(pins,       type,       forceV,  forceRange, clamps)
    VI.Force(hcoviPinML, VI_FORCE_V, 1.0,     8.0,        1.0);
    CHECK_CLOSE( FloatM1D(numPins,  1.0), VI.GetForceV(hcoviPinML),      1e-9 );
    CHECK_CLOSE( FloatM1D(numPins,  8.0), VI.GetForceVRange(hcoviPinML), 1e-9 );
    CHECK_CLOSE( FloatM1D(numPins,  1.0), VI.GetClampImax(hcoviPinML),   1e-9 );
    CHECK_CLOSE( FloatM1D(numPins, -1.0), VI.GetClampImin(hcoviPinML),   1e-9 );
    CHECK      ( VIForceTypeM1D(numPins, VI_FORCE_V) == VI.GetForceType(hcoviPinML) );

    // force(pins,       type,       forceValue, forceRange, clampMax, clampMin)
    VI.Force(hcoviPinML, VI_FORCE_V, 0.9,        3.0,        0.8,      -0.7);
    CHECK_CLOSE( FloatM1D(numPins,  0.9), VI.GetForceV(hcoviPinML),      1e-9 );
    CHECK_CLOSE( FloatM1D(numPins,  4.0), VI.GetForceVRange(hcoviPinML), 1e-9 );
    CHECK_CLOSE( FloatM1D(numPins,  0.8), VI.GetClampImax(hcoviPinML),   1e-9 );
    CHECK_CLOSE( FloatM1D(numPins, -0.7), VI.GetClampImin(hcoviPinML),   1e-9 );
    CHECK      ( VIForceTypeM1D(numPins, VI_FORCE_V) == VI.GetForceType(hcoviPinML) );
    

    // force(pins,       type,       forceValue  forceRange, msrRange,  clampMax, clampMin, forceControl)
    VI.Force(hcoviPinML, VI_FORCE_V, 1.0,        8.0,        1.0,       0.9,      -0.8,     VI_FORCE_APPLY);
    CHECK_CLOSE( FloatM1D(numPins,  1.0), VI.GetForceV(hcoviPinML),        1e-9 );
    CHECK_CLOSE( FloatM1D(numPins,  8.0), VI.GetForceVRange(hcoviPinML),   1e-9 );
    CHECK_CLOSE( FloatM1D(numPins,  1.0), VI.GetMeasureIRange(hcoviPinML), 1e-9 );
    CHECK_CLOSE( FloatM1D(numPins,  0.9), VI.GetClampImax(hcoviPinML),     1e-9 );
    CHECK_CLOSE( FloatM1D(numPins, -0.8), VI.GetClampImin(hcoviPinML),     1e-9 );
    CHECK      ( VIForceTypeM1D(numPins, VI_FORCE_V) == VI.GetForceType(hcoviPinML) );

}


TEST (ForceI)
{
    printf ("##### ForceI                 ####################################\n"); 
    
    PinML hcoviPinML   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    CHECK(hcoviPinML.Valid());

    int numPins  = hcoviPinML.GetNumPins();

    VI.SetConfig(hcoviPinML, 1.0, 1.0);

    VI.ForceI(hcoviPinML, 1.0);
    CHECK_CLOSE( FloatM1D(numPins, 1.0), VI.GetForceI(hcoviPinML),      1e-9 );
    CHECK_CLOSE( FloatM1D(numPins, 1.0), VI.GetForceIRange(hcoviPinML), 1e-9 );
    CHECK      ( VIForceTypeM1D(numPins, VI_FORCE_I) == VI.GetForceType(hcoviPinML) );

    VI.ForceI(hcoviPinML, 50e-3);
    CHECK_CLOSE( FloatM1D(numPins, 50e-3), VI.GetForceI(hcoviPinML),      1e-9 );
    CHECK_CLOSE( FloatM1D(numPins, 50e-3), VI.GetForceIRange(hcoviPinML), 1e-9 );
    CHECK      ( VIForceTypeM1D(numPins, VI_FORCE_I) == VI.GetForceType(hcoviPinML) );

    VI.ForceI(hcoviPinML, 5e-3);
    CHECK_CLOSE( FloatM1D(numPins, 5e-3), VI.GetForceI(hcoviPinML),      1e-9 );
    CHECK_CLOSE( FloatM1D(numPins, 5e-3), VI.GetForceIRange(hcoviPinML), 1e-9 );
    CHECK      ( VIForceTypeM1D(numPins, VI_FORCE_I) == VI.GetForceType(hcoviPinML) );

    VI.ForceI(hcoviPinML, 500e-6);
    CHECK_CLOSE( FloatM1D(numPins, 500e-6), VI.GetForceI(hcoviPinML),      1e-9 );
    CHECK_CLOSE( FloatM1D(numPins, 500e-6), VI.GetForceIRange(hcoviPinML), 1e-9 );
    CHECK      ( VIForceTypeM1D(numPins, VI_FORCE_I) == VI.GetForceType(hcoviPinML) );

    VI.ForceI(hcoviPinML, 50e-6);
    CHECK_CLOSE( FloatM1D(numPins, 50e-6), VI.GetForceI(hcoviPinML),      1e-9 );
    CHECK_CLOSE( FloatM1D(numPins, 50e-6), VI.GetForceIRange(hcoviPinML), 1e-9 );
    CHECK      ( VIForceTypeM1D(numPins, VI_FORCE_I) == VI.GetForceType(hcoviPinML) );

    VI.ForceI(hcoviPinML, 5e-6);
    CHECK_CLOSE( FloatM1D(numPins, 5e-6), VI.GetForceI(hcoviPinML),      1e-9 );
    CHECK_CLOSE( FloatM1D(numPins, 5e-6), VI.GetForceIRange(hcoviPinML), 1e-9 );
    CHECK      ( VIForceTypeM1D(numPins, VI_FORCE_I) == VI.GetForceType(hcoviPinML) );

    // just set force voltage and driver should auto range
    VI.ForceI(hcoviPinML, 1.0, 1.0);
    CHECK_CLOSE( FloatM1D(numPins, 1.0),    VI.GetForceI(hcoviPinML),      1e-9 );
    CHECK_CLOSE( FloatM1D(numPins, 1.0),    VI.GetForceIRange(hcoviPinML), 1e-9 );
    CHECK      ( VIForceTypeM1D(numPins, VI_FORCE_I) == VI.GetForceType(hcoviPinML) );

    VI.ForceI(hcoviPinML, 50e-3, 1.0);
    CHECK_CLOSE( FloatM1D(numPins, 50e-3),  VI.GetForceI(hcoviPinML),      1e-9 );
    CHECK_CLOSE( FloatM1D(numPins, 1.0),    VI.GetForceIRange(hcoviPinML), 1e-9 );
    CHECK      ( VIForceTypeM1D(numPins, VI_FORCE_I) == VI.GetForceType(hcoviPinML) );

    VI.ForceI(hcoviPinML, 5e-3, 50e-3);
    CHECK_CLOSE( FloatM1D(numPins, 5e-3),   VI.GetForceI(hcoviPinML),      1e-9 );
    CHECK_CLOSE( FloatM1D(numPins, 50e-3),  VI.GetForceIRange(hcoviPinML), 1e-9 );
    CHECK      ( VIForceTypeM1D(numPins, VI_FORCE_I) == VI.GetForceType(hcoviPinML) );

    VI.ForceI(hcoviPinML, 500e-6, 5e-3);
    CHECK_CLOSE( FloatM1D(numPins, 500e-6), VI.GetForceI(hcoviPinML),      1e-9 );
    CHECK_CLOSE( FloatM1D(numPins, 5e-3),   VI.GetForceIRange(hcoviPinML), 1e-9 );
    CHECK      ( VIForceTypeM1D(numPins, VI_FORCE_I) == VI.GetForceType(hcoviPinML) );

    VI.ForceI(hcoviPinML, 50e-6, 500e-6);
    CHECK_CLOSE( FloatM1D(numPins, 50e-6),  VI.GetForceI(hcoviPinML),      1e-9 );
    CHECK_CLOSE( FloatM1D(numPins, 500e-6), VI.GetForceIRange(hcoviPinML), 1e-9 );
    CHECK      ( VIForceTypeM1D(numPins, VI_FORCE_I) == VI.GetForceType(hcoviPinML) );

    VI.ForceI(hcoviPinML, 5e-6, 50e-6);
    CHECK_CLOSE( FloatM1D(numPins, 5e-6),   VI.GetForceI(hcoviPinML),      1e-9 );
    CHECK_CLOSE( FloatM1D(numPins, 50e-6),  VI.GetForceIRange(hcoviPinML), 1e-9 );
    CHECK      ( VIForceTypeM1D(numPins, VI_FORCE_I) == VI.GetForceType(hcoviPinML) );

    // force(pins,       type,       forceI,  forceRange, clamps)
    VI.Force(hcoviPinML, VI_FORCE_I, 1.0,     1.0,        0.77);
    CHECK_CLOSE( FloatM1D(numPins,  1.0 ), VI.GetForceI(hcoviPinML),      1e-9 );
    CHECK_CLOSE( FloatM1D(numPins,  1.0 ), VI.GetForceIRange(hcoviPinML), 1e-9 );
    CHECK_CLOSE( FloatM1D(numPins,  0.77), VI.GetClampVmax(hcoviPinML),   1e-9 );
    CHECK_CLOSE( FloatM1D(numPins, -0.77), VI.GetClampVmin(hcoviPinML),   1e-9 );
    CHECK      ( VIForceTypeM1D(numPins, VI_FORCE_I) == VI.GetForceType(hcoviPinML) );

    // force(pins,       type,       forceValue, forceRange, clampMax, clampMin)
    VI.Force(hcoviPinML, VI_FORCE_I, 0.4,        500e-3,     0.88,     -0.66);
    CHECK_CLOSE( FloatM1D(numPins,  0.4   ), VI.GetForceI(hcoviPinML),      1e-9 );
    CHECK_CLOSE( FloatM1D(numPins,  1), VI.GetForceIRange(hcoviPinML), 1e-9 );
    CHECK_CLOSE( FloatM1D(numPins,  0.88  ), VI.GetClampVmax(hcoviPinML),   1e-9 );
    CHECK_CLOSE( FloatM1D(numPins, -0.66  ), VI.GetClampVmin(hcoviPinML),   1e-9 );
    CHECK      ( VIForceTypeM1D(numPins, VI_FORCE_I) == VI.GetForceType(hcoviPinML) );

    // force(pins,       type,       forceValue  forceRange, msrRange,  clampMax, clampMin, forceControl)
    VI.Force(hcoviPinML, VI_FORCE_I, 5e-3,        50e-3,     1.0,   0.77,     -0.55,     VI_FORCE_APPLY);
    CHECK_CLOSE( FloatM1D(numPins,  5e-3  ), VI.GetForceI(hcoviPinML),        1e-9 );
    CHECK_CLOSE( FloatM1D(numPins,  50e-3 ), VI.GetForceIRange(hcoviPinML),   1e-9 );
    CHECK_CLOSE( FloatM1D(numPins,  1.0   ), VI.GetMeasureVRange(hcoviPinML), 1e-9 );
    CHECK_CLOSE( FloatM1D(numPins,  0.77  ), VI.GetClampVmax(hcoviPinML),     1e-9 );
    CHECK_CLOSE( FloatM1D(numPins, -0.55  ), VI.GetClampVmin(hcoviPinML),     1e-9 );
    CHECK      ( VIForceTypeM1D(numPins, VI_FORCE_I) == VI.GetForceType(hcoviPinML) );
}


TEST (Measure)
{
    printf ("##### Measure                ####################################\n"); 
    
    PinML hcoviPinML   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    CHECK(hcoviPinML.Valid());

    PinML refPinML     = "pinb1c34";
    CHECK(refPinML.Valid());

    int numPins  = hcoviPinML.GetNumPins();

    VI.SetInvalidMeasureValue(hcoviPinML, 2e33);
    CHECK_CLOSE( FloatM1D(numPins, 2e33       ),  VI.GetInvalidMeasureValue(hcoviPinML), 1e-9 );
    VI.SetInvalidMeasureValue(hcoviPinML, 123456789.0);
    CHECK_CLOSE( FloatM1D(numPins, 123456789.0),  VI.GetInvalidMeasureValue(hcoviPinML), 1e-9 );

    float vRange[]        = { 0.5, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0};
    float rangeSelected[] = { 1.0, 1.0, 2.0, 4.0, 4.0, 8.0, 8.0, 8.0, 8.0};
    int   numRanges       = sizeof(vRange)/sizeof(float);

    for (int idx = 0; idx < numRanges; idx++)
    {
	VI.SetMeasureVRange(hcoviPinML, vRange[idx]);
	CHECK_CLOSE( FloatM1D(numPins, rangeSelected[idx]), VI.GetMeasureVRange(hcoviPinML), 1e-9 );
	
    if (vRange[idx] > 2) continue;  
	VI.SetMeasureVRange(hcoviPinML, -vRange[idx]);
	CHECK_CLOSE( FloatM1D(numPins, rangeSelected[idx]), VI.GetMeasureVRange(hcoviPinML), 1e-9 );
    }
    
#if 0  // kjin - revisit after ganging - should just set to available range without fault
    float iRange[]         = { 5e-9, 5e-6, 50e-6, 500e-6, 5e-3, 50e-3, 1, 2};
    float iRangeSelected[] = { 5e-6, 5e-6, 50e-6, 500e-6, 5e-3, 50e-3, 1, 1};
#endif
    
    float iRange[]         = { 50e-6, 500e-6, 5e-3, 50e-3};
    float iRangeSelected[] = { 50e-6, 500e-6, 5e-3, 50e-3};

    numRanges       = sizeof(iRange)/sizeof(float);
    
    for (int idx = 0; idx < numRanges; idx++)
    {
	VI.SetMeasureIRange(hcoviPinML, iRange[idx]);
	CHECK_CLOSE( FloatM1D(numPins, iRangeSelected[idx]), VI.GetMeasureIRange(hcoviPinML), 1e-9 );
    }

    VI.SetMeasureSamples(hcoviPinML, 1);
    CHECK(FloatM1D(numPins, 1)   == VI.GetMeasureSamples(hcoviPinML));
    VI.SetMeasureSamples(hcoviPinML, 100);
    CHECK(FloatM1D(numPins, 100) == VI.GetMeasureSamples(hcoviPinML));

    VI.SetMeasureDelay(hcoviPinML, 5.04e-6);
    CHECK_CLOSE(FloatM1D(numPins,  5.04e-6), VI.GetMeasureDelay(hcoviPinML), 1e-9);
    VI.SetMeasureDelay(hcoviPinML, 5e-3);
    CHECK_CLOSE(FloatM1D(numPins,  5e-3), 	VI.GetMeasureDelay(hcoviPinML), 1e-9);

    VI.SetMeasureFilter(hcoviPinML, VI_FILTER_BYPASS, 50e6);
    CHECK(VIFilterTypeM1D(numPins, VI_FILTER_BYPASS) == VI.GetMeasureFilterType(hcoviPinML));
    CHECK_CLOSE(FloatM1D(numPins, 100e6), VI.GetMeasureFilterFrequency(hcoviPinML), 1e-9);

    VI.SetMeasureMethod(MEASURE_PARALLEL);
    CHECK(MeasureMethodS(MEASURE_PARALLEL) == VI.GetMeasureMethod());
    VI.SetMeasureMethod(MEASURE_SERIAL);
    CHECK(MeasureMethodS(MEASURE_SERIAL)   == VI.GetMeasureMethod());

    VI.InitializeMeasure(hcoviPinML);
    CHECK(FloatM1D       (numPins, 1)                == VI.GetMeasureSamples(hcoviPinML));
    CHECK(MeasureMethodS (MEASURE_PARALLEL)          == VI.GetMeasureMethod());
    CHECK(VIFilterTypeM1D(numPins, VI_FILTER_BYPASS) == VI.GetMeasureFilterType(hcoviPinML));
    CHECK_CLOSE( FloatM1D(numPins,  5.04e-6), VI.GetMeasureDelay(hcoviPinML),        1e-9);
    CHECK_CLOSE( FloatM1D(numPins,  1.0), 	  VI.GetMeasureIRange(hcoviPinML),       1e-9 );
    CHECK_CLOSE( FloatM1D(numPins,  8.0), 	  VI.GetMeasureVRange(hcoviPinML),       1e-9 );
    CHECK_CLOSE( FloatM1D(numPins, 2e33), 	  VI.GetInvalidMeasureValue(hcoviPinML), 1e-9 );

    ////////////////////////////////////////////////
    // following APIs need additional tests in HUT 
    ////////////////////////////////////////////////
    FloatM1D dataM1D(numPins, 1);
    FloatM1D simDataM1D(numPins, 3.1415926);
    VI.MeasureVAverage(hcoviPinML, dataM1D, simDataM1D);

    FloatM2D dataM2D;
    FloatM2D simDataM2D;
    VI.MeasureVSamples(hcoviPinML, dataM2D, simDataM2D);
    
    VI.MeasureVdiffAverage(hcoviPinML, refPinML, dataM1D, simDataM1D);
    VI.MeasureVdiffSamples(hcoviPinML, refPinML, dataM2D, simDataM2D);

    VI.MeasureIAverage(hcoviPinML, dataM1D, simDataM1D);
    VI.MeasureISamples(hcoviPinML, dataM2D, simDataM2D);

    VI.ClearMeasurements(hcoviPinML);

    VI.StartMeasure(hcoviPinML, VI_MEASURE_V, VI_MEASURE_SAMPLES);
    VI.StartMeasure(hcoviPinML, VI_MEASURE_I, VI_MEASURE_AVERAGE);
}

TEST (Timeout)
{
    printf ("##### Timeout                ####################################\n"); 

    PinML hcoviPinML = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    CHECK(hcoviPinML.Valid());

    int numPins = hcoviPinML.GetNumPins();

    VI.SetTimeout(0.0);
    CHECK_CLOSE( FloatS(0.0),  VI.GetTimeout(), 1e-9);

    VI.SetTimeout(10.0);
    CHECK_CLOSE( FloatS(10.0), VI.GetTimeout(), 1e-9);

    VI.SetTimeout(0.0);
    CHECK_CLOSE( FloatS(0.0),  VI.GetTimeout(), 1e-9);

    // WaitForCharge always returns 'false'
    CHECK( BoolM1D(numPins, false) ==  VI.WaitForCharge(hcoviPinML) );

    BoolM1D result = VI.Wait(hcoviPinML);   // needs testing in HUT
}


TEST (Alarms)
{
    printf ("##### Alarms                 ####################################\n"); 

    PinML hcoviPinML = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    CHECK(hcoviPinML.Valid());

    int numPins = hcoviPinML.GetNumPins();

    IntM1D alarms = VI.ReadAlarms(hcoviPinML);   // needs testing in HUT
}

TEST (Misc)
{
    printf ("##### Misc                   ####################################\n"); 

    PinML hcoviPinML = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    CHECK(hcoviPinML.Valid());

    int numPins = hcoviPinML.GetNumPins();

    // ReadDutyCycleCredit() always returns 1.0 for hcovi
    CHECK_CLOSE(FloatM1D(numPins, 1.0), VI.ReadDutyCycleCredit(hcoviPinML), 1e-9);

    // SetRailsV() is Not Supported, but shoudl not fault
    // GetRailVmax() and GetRailVmin always return fixed value; rails are not configurable
    VI.SetRailsV(hcoviPinML, 0.77, 0.11);
    CHECK_CLOSE(FloatM1D(numPins,  20.0), VI.GetRailVmax(hcoviPinML), 1e-9);
    CHECK_CLOSE(FloatM1D(numPins, -20.0), VI.GetRailVmin(hcoviPinML), 1e-9);

    // SamplesAverageCount is always 1 for hcovi
    CHECK_EQUAL(UnsignedM1D(numPins, 1), VI.GetSamplesAverageCount(hcoviPinML));
    VI.SetSamplesAverageCount(hcoviPinML, UnsignedM1D(numPins, 10));
    CHECK_EQUAL(UnsignedM1D(numPins, 1), VI.GetSamplesAverageCount(hcoviPinML));
}



TEST (NoFaultStatements)
{
    printf ("##### NoFault Statements     ####################################\n"); 

    PinML pinb1c12   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    CHECK(pinb1c12.Valid());

    int numPins  = pinb1c12.GetNumPins();

    // VI_ACCURACY_LOW doesn't fault 
    VI.SetAccuracy(pinb1c12, VI_ACCURACY_LOW);
    VIAccuracyM1D accuracy = VI.GetAccuracy (pinb1c12);
    CHECK(accuracy == VIAccuracyM1D(numPins, VI_ACCURACY_HIGH));

    VI.SetAccuracy(pinb1c12, VI_ACCURACY_HIGH);
    accuracy = VI.GetAccuracy (pinb1c12);
    CHECK(accuracy == VIAccuracyM1D(numPins, VI_ACCURACY_HIGH));

    // VI_CONFIG_PULSED doesn't fault
    VI.SetConfig(pinb1c12, 0.5, 0.5, VI_CONFIG_PULSED);
    VIConfigModeM1D mode    = VI.GetConfigMode (pinb1c12);
    CHECK(mode == VIConfigModeM1D(numPins, VI_CONFIG_CONTINUOUS));

    VI.SetConfig(pinb1c12, 0.5, 0.5, VI_CONFIG_CONTINUOUS);
    mode = VI.GetConfigMode (pinb1c12);
    CHECK(mode == VIConfigModeM1D(numPins, VI_CONFIG_CONTINUOUS));


    // SetMeasureFilterType() with VI_FILTER_LOW_PASS
    VI.SetMeasureFilter(pinb1c12, VI_FILTER_LOW_PASS, 50e6);
    CHECK(VIFilterTypeM1D(numPins, VI_FILTER_BYPASS) == VI.GetMeasureFilterType(pinb1c12));
    CHECK_CLOSE(FloatM1D(numPins, 100e6), VI.GetMeasureFilterFrequency(pinb1c12), 1e-9);
}


TEST(Validation)
{
    printf ("##### Validation             ####################################\n");

    PinML hcoviPinML   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    CHECK(hcoviPinML.Valid());

    VI.Initialize(hcoviPinML);

    FloatM1D        maxV(hcoviPinML.GetNumPins(), 0.0);
    FloatM1D        maxI(hcoviPinML.GetNumPins(), 0.0);
    VIConfigModeM1D mode(hcoviPinML.GetNumPins(), VI_CONFIG_PULSED);

    maxV = VI.GetConfigV(hcoviPinML);
    maxI = VI.GetConfigI(hcoviPinML);
    mode = VI.GetConfigMode(hcoviPinML);

    printf("----- SetConfig() maxV out of range - should cause fault\n");
    VI.SetConfig(hcoviPinML, 8.1, 0.81, VI_CONFIG_CONTINUOUS);
    
    // check Cache didn't change
    CHECK_CLOSE(maxV, VI.GetConfigV(hcoviPinML), 1e-6);
    CHECK_CLOSE(maxI, VI.GetConfigI(hcoviPinML), 1e-6);
    CHECK(mode == VI.GetConfigMode(hcoviPinML));


    VIConnectPathM1D connectPath = VI.GetConnectPath(hcoviPinML);
    VIConnectModeM1D connectMode = VI.GetConnectMode(hcoviPinML);

    printf("----- Connect() invalid mode VI_MODE_THROUGH - should cause fault\n");
    VI.Connect(hcoviPinML, VI_TO_DUT, VI_MODE_THROUGH);

    // verify 'invalid' Connect() did not change the cache
    CHECK( VI.GetConnectPath(hcoviPinML) == connectPath );
    CHECK( VI.GetConnectMode(hcoviPinML) == connectMode );


    printf("----- Connect() invalid path VI_LOOPBACK - should cause fault\n");
    VI.Connect(hcoviPinML, VI_LOOPBACK, VI_MODE_THROUGH);

    // verify 'invalid' Connect() did not change the cache
    CHECK( VI.GetConnectPath(hcoviPinML) == connectPath );
    CHECK( VI.GetConnectMode(hcoviPinML) == connectMode );

    VIConnectModeM1D dzConnectMode = VI.GetConnectDZMode(hcoviPinML);

    printf("----- ConnectDZ() invalid mode VI_MODE_REMOTE_HIZ - should cause fault\n");
    VI.ConnectDZ(hcoviPinML, VI_MODE_REMOTE_HIZ);

    printf("----- ConnectDZ() invalid mode VI_MODE_VM - should cause fault\n");
    VI.ConnectDZ(hcoviPinML, VI_MODE_VM);
    CHECK( VI.GetConnectDZMode(hcoviPinML) == dzConnectMode );

    printf("----- ConnectMeasureTrigger() non existing syncref specified - should cause fault\n");
    VI.ConnectMeasureTrigger(hcoviPinML, VI_TRIGGER_START, "NonExisting");

    printf("----- ConnectMeasureTrigger() non existing syncref specified - should cause fault\n");
    VI.ConnectMeasureTrigger(hcoviPinML, VI_TRIGGER_START, "NonExisting");

    printf("----- SetClampsI() clamps out of range - should cause fault\n");
    VI.SetClampsI(hcoviPinML, 1.1);

    printf("----- SetClampsI() Imax out of range - should cause fault\n");
    VI.SetClampsI(hcoviPinML, 1.1, -1.0);

    printf("----- SetClampsI() Imin out of range - should cause fault\n");
    VI.SetClampsI(hcoviPinML, 1.0, -1.1);
    
    printf("----- ForceV() force value greater than HCOVI_MAX_VOLTAGE - should cause fault\n");
    VI.ForceV(hcoviPinML,  8.1);

    printf("----- ForceV() force value less than HCOVI_MIN_VOLTAGE - should cause fault\n");
    VI.ForceV(hcoviPinML, -2.1);

    printf("----- ForceV() force value greater than the range - should cause fault\n");
    VI.ForceV(hcoviPinML,  2.0, 1.0);

    printf("----- ForceI() force value greater than HCOVI_MAX_CURRENT - should cause fault\n");
    VI.ForceI(hcoviPinML,  1.1);

    printf("----- ForceI() force value less than HCOVI_MIN_CURRENT - should cause fault\n");
    VI.ForceI(hcoviPinML,  -1.1);

    printf("----- ForceI() force value greater than the range - should cause fault\n");
    VI.ForceI(hcoviPinML,  0.9, 500e-3);

    printf("----- SetMeasureDelay() delay value greater than 5mS - should cause fault\n");
    VI.SetMeasureDelay(hcoviPinML, 5.1e-3);

    printf("----- StartMeasure() invalid measure mode VI_MEASURE_RAIL_MAX should cause fault\n");
    VI.StartMeasure(hcoviPinML, VI_MEASURE_RAIL_MAX, VI_MEASURE_SAMPLES);

    printf("----- StartMeasure() invalid measure mode VI_MEASURE_RAIL_MIN should cause fault\n");
    VI.StartMeasure(hcoviPinML, VI_MEASURE_RAIL_MIN, VI_MEASURE_SAMPLES);

    printf("----- StartMeasure() invalid measure mode VI_MEASURE_MS_HS should cause fault\n");
    VI.StartMeasure(hcoviPinML, VI_MEASURE_MS_HS, VI_MEASURE_SAMPLES);

    printf("----- StartMeasure() invalid measure mode VI_MEASURE_MS_LS should cause fault\n");
    VI.StartMeasure(hcoviPinML, VI_MEASURE_MS_LS, VI_MEASURE_SAMPLES);

    printf("----- StartMeasure() invalid measure mode VI_MEASURE_VCHARGE should cause fault\n");
    VI.StartMeasure(hcoviPinML, VI_MEASURE_VCHARGE, VI_MEASURE_SAMPLES);

    printf("----- Done testing Validation\n");
}

TEST (NotSupportedSyntax)
{
    printf ("##### Unsupported syntaxes   ####################################\n");

    PinML hcoviPinML = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 

    printf("----- ConnectMS()    fault should occur\n");
    VI.ConnectMS(hcoviPinML);

    printf("----- DisconnectMS()    fault should occur\n");
    VI.DisconnectMS(hcoviPinML);

    printf("----- GetMSState()    fault should occur\n");
    VI.GetMSState(hcoviPinML);

    printf("----- SetGateMode()    fault should occur\n");
    VI.SetGateMode(hcoviPinML, VI_GATE_NO_AUTO_OFF );

    printf("----- GetGateMode()    fault should occur\n");
    VI.GetGateMode(hcoviPinML);

    printf("----- SetGateTime()    fault should occur\n");
    VI.SetGateTime(hcoviPinML, 1e-3);

    printf("----- GetGateTime()    fault should occur\n");
    VI.GetGateTime(hcoviPinML);

    printf("----- ConnectSourceTrigger()    fault should occur\n");
    VI.ConnectSourceTrigger(hcoviPinML, VI_TRIGGER_START, "SyncRef");

    printf("----- DisconnectSourceTrigger()    fault should occur\n");
    VI.DisconnectSourceTrigger(hcoviPinML, VI_TRIGGER_START);

    printf("----- GetSourceTriggerConnectState()    fault should occur\n");
    VI.GetSourceTriggerConnectState(hcoviPinML, VI_TRIGGER_START);

    printf("----- GetSourceTriggerSyncRef()    fault should occur\n");
    VI.GetSourceTriggerSyncRef(hcoviPinML, VI_TRIGGER_START);
        
    printf("----- ConnectRipple()   fault should occur\n");
    VI.ConnectRipple(hcoviPinML, VI_RIPPLE_TO_DUT, VI_RIPPLE_INVERTED);

    printf("----- DisonnectRipple()   fault should occur\n");
    VI.DisconnectRipple(hcoviPinML);

    printf("----- GetRippleConnectPath()   fault should occur\n");
    VI.GetRippleConnectPath(hcoviPinML);

    printf("----- GetRippleMode()   fault should occur\n");
    VI.GetRippleMode(hcoviPinML);

    printf("----- SetRippleGain()   fault should occur\n");
    VI.SetRippleGain(hcoviPinML, FloatM1D(hcoviPinML.GetNumPins(), 1.0));

    printf("----- GetRippleGain()   fault should occur\n");
    VI.GetRippleGain(hcoviPinML);

#if 0  // need to difine waveforms (of each type)
    printf("----- DefineWaveform()   fault should occur\n");
    VI.DefineWaveform(StringS("wave1"), hcoviPinML);

    printf("----- DefineSineWaveform() fault should occur\n");
    VI.DefineSineWaveform(StringS("wave1"), hcoviPinML, FloatM(1.0), FloatM(0.0), FloatM(10e6), FloatM(0.0), UnsignedM(1000));

    printf("----- DefineRampWaveform() fault should occur\n");
    VI.DefineRampWaveform(StringS("wave1"), hcoviPinML, FloatM(1.0), FloatM(0.0), UnsignedM(1000));

    printf("----- DefineRampWaveform() fault should occur\n");
    VI.DefineRampWaveform(StringS("wave1"), hcoviPinML, FloatM(-1.0), FloatM(1.0), UnsignedM(1000));
    
    printf("----- DefineTriangleWaveform() fault should occur\n");
    VI.DefineTriangleWaveform(StringS("wave1"), hcoviPinML, FloatM(-1.0), FloatM(1.0), UnsignedM(1000));

    printf("----- GetWaveformType() fault should occur\n");
    VI.GetWaveformType(StringS("wave1"));

    printf("----- GetWaveformForceType() fault should occur\n");
    VI.GetWaveformForceType(StringS("wave1"));

    printf("----- SetWaveformSampleRate() fault should occur\n");
    VI.SetWaveformSampleRate(StringS("wave1"), FloatM(10e6));

    printf("----- GetWaveformSampleRate() fault should occur\n");
    VI.GetWaveformSampleRate(StringS("wave1"), hcoviPinML);

    printf("----- SetWaveformRange() fault should occur\n");
    VI.SetWaveformRange(StringS("wave1"), FloatM(1.0));

    printf("----- GetWaveformRange() fault should occur\n");
    VI.GetWaveformRange(StringS("wave1"), hcoviPinML);

    printf("----- SetWaveformLoopCount() fault should occur\n");
    VI.SetWaveformLoopCount(StringS("wave1"), FloatM(0));

    printf("----- GetWaveformLoopCount() fault should occur\n");
    VI.GetWaveformLoopCount(StringS("wave1"));

    printf("----- GetSineWaveformAmplitude() fault should occur\n");
    VI.GetSineWaveformAmplitude(StringS("wave1"));

    printf("----- GetSineWaveformOffset() fault should occur\n");
    VI.GetSineWaveformOffset(StringS("wave1"));

    printf("----- GetSineWaveformPhase() fault should occur\n");
    VI.GetSineWaveformPhase(StringS("wave1"));

    printf("----- GetSineWaveformFrequency() fault should occur\n");
    VI.GetSineWaveformFrequency(StringS("wave1"));

    printf("----- GetRampWaveformStartLevel() fault should occur\n");
    VI.GetRampWaveformStartLevel(StringS("wave1"));

    printf("----- GetRampWaveformStopLevel() fault should occur\n");
    VI.GetRampWaveformStopLevel(StringS("wave1"));

    printf("----- GetTriangleWaveformStartLevel() fault should occur\n");
    VI.GetTriangleWaveformStartLevel(StringS("wave1"));

    printf("----- GetTriangleWaveformPeakLevel() fault should occur\n");
    VI.GetTriangleWaveformPeakLevel(StringS("wave1"));

    printf("----- LoadWaveform() fault should occur\n");
    VI.LoadWaveform(StringS("wave1"));

    printf("----- StartWaveform() fault should occur\n");
    VI.StartWaveform(StringS("wave1", hcoviPinML));

    printf("----- StopWaveform() fault should occur\n");
    VI.StopWaveform(StringS(hcoviPinML));

    printf("----- DeleteWaveform() fault should occur\n");
    VI.DeleteWaveform(StringS("wave1"));

    printf("----- DeleteAllWaveforms() fault should occur\n");
    VI.DeleteAllWaveforms();

    printf("----- GetWaveformNames() fault should occur\n");
    VI.GetWaveformNames(hcoviPinML);
#endif
    
    printf("----- SetBandwidth() fault should occur\n");
    VI.SetBandwidth(hcoviPinML, FloatM1D(hcoviPinML.GetNumPins(), 10e6));

    printf("----- GetBandwidth() fault should occur\n");
    VI.GetBandwidth(hcoviPinML);
    
    printf("----- SetAmmeterCompensation() fault should occur\n");
    VI.SetAmmeterCompensation(hcoviPinML, BoolS(true));

    printf("----- GetAmmeterCompensationState() fault should occur\n");
    VI.GetAmmeterCompensationState(hcoviPinML);

    printf("----- EnableAutomaticRails() fault should occur\n");
    VI.EnableAutomaticRails(hcoviPinML);

    printf("----- SetSource() fault should occur\n");
    VI.SetSource(hcoviPinML, VI_SOURCE_PAS);

    printf("----- GetSource() fault should occur\n");
    VI.GetSource(hcoviPinML);

    printf("----- Done testing Unsupported Syntaxes\n");
}


bool TestSetConfigIndependent(PinML hcoviPin, UINT numChannel)
{
    bool passed = true;
    
    for (UINT idx = 1; idx < numChannel; idx++)
    {
        for (utl_IPinMLIter iter = utl_PinML::GetInternal(hcoviPin)->GetInternalPinML().Begin(); 
	     !iter.End(); 
	     iter++)
	{
	    UINT slot    = (*iter).GetBoardSlot();
	    UINT channel = (*iter).GetBoardChannel();
	    
	    UINT slaveChan[] = {channel+1, channel+2, channel+3, channel+4, 
				channel+5, channel+6, channel+7, channel+8};

            ///////////////////////////////////////////////////////
	    // calling legacy driver directly to set up ganging
	    ///////////////////////////////////////////////////////
	    HcoviSetIParallel(slot, channel, slaveChan, idx, TRUE);              // legacy driver call
	    UINT num_channels = HcoviParallelChannels(slot, channel);            // legacy driver call

	    if (num_channels != (idx+1))   // should have returned total channels including the master channel
	    {
	        printf("----- failed HcoviSetIParallel(slot:%d chan:%d num_chan:%d)\n", slot, channel, num_channels);
		passed = false;
	    }
	}
    
	VI.SetConfigIndependent(hcoviPin);

        for (utl_IPinMLIter iter = utl_PinML::GetInternal(hcoviPin)->GetInternalPinML().Begin(); 
	     !iter.End(); 
	     iter++)
	{
	    UINT slot    = (*iter).GetBoardSlot();
	    UINT channel = (*iter).GetBoardChannel();
	    
	    UINT num_channels = HcoviParallelChannels(slot, channel);            // legacy driver call
	    if (num_channels != 1)   // should have returned 1
	    {
		printf("----- failed SetConfifIndependent(slot:%d, channel:%d)\n", slot, channel);
		passed = false;
	    }
	}
    }
    
    return passed;
}


TEST (ParallelChannels_I)
{
    printf ("##### Parallel Channels I    ####################################\n");

    printf ("----- SetConfigIndependent() with master channels\n");

    PinML hcoviPin1 = "hcoviChan1";
    CHECK(hcoviPin1.Valid());
    PinML hcoviPin3 = "hcoviChan3";
    CHECK(hcoviPin3.Valid());
    PinML hcoviPin5 = "hcoviChan5";
    CHECK(hcoviPin5.Valid());
    PinML hcoviPin7 = "hcoviChan7";
    CHECK(hcoviPin7.Valid());

    CHECK(TestSetConfigIndependent(hcoviPin1, 8));
    CHECK(TestSetConfigIndependent(hcoviPin3, 2));
    CHECK(TestSetConfigIndependent(hcoviPin5, 4));
    CHECK(TestSetConfigIndependent(hcoviPin7, 2));

    PinML hcoviPin2 = "hcoviChan2";
    CHECK(hcoviPin2.Valid());
    PinML hcoviPin4 = "hcoviChan4";
    CHECK(hcoviPin4.Valid());
    PinML hcoviPin6 = "hcoviChan6";
    CHECK(hcoviPin6.Valid());
    PinML hcoviPin8 = "hcoviChan8";
    CHECK(hcoviPin8.Valid());

    printf ("----- SetConfigIndependent(chan2) with slave channels -- should cause fault\n");
    VI.SetConfigIndependent(hcoviPin2);
    printf ("----- SetConfigIndependent(chan4) with slave channels -- should cause fault\n");
    VI.SetConfigIndependent(hcoviPin4);
    printf ("----- SetConfigIndependent(chan6) with slave channels -- should cause fault\n");
    VI.SetConfigIndependent(hcoviPin6);
    printf ("----- SetConfigIndependent(chan8) with slave channels -- should cause fault\n");
    VI.SetConfigIndependent(hcoviPin8);
}


TEST (ParallelChannels_IIA)
{
    printf ("##### Parallel Channels IIA (using .uno)   ######################\n");

    // 2 channels ganged
    PinML hcoviGang2Pin = "hcoviGang2";
    CHECK(hcoviGang2Pin.Valid());

    // 3 channels ganged (master chan 1)
    PinML hcoviGang3APin = "hcoviGang3A";
    CHECK(hcoviGang3APin.Valid());

    // 3 channels ganged (master chan 5)
    PinML hcoviGang3BPin = "hcoviGang3B";
    CHECK(hcoviGang3BPin.Valid());

    // 4 channels ganged (master chan 1)
    PinML hcoviGang4APin = "hcoviGang4A";
    CHECK(hcoviGang4APin.Valid());

    // 4 channels ganged (master chan 5)
    PinML hcoviGang4BPin = "hcoviGang4B";
    CHECK(hcoviGang4BPin.Valid());

    // 5 channels ganged (master chan 1)
    PinML hcoviGang5Pin = "hcoviGang5";
    CHECK(hcoviGang5Pin.Valid());

    // 6 channels ganged (master chan 1)
    PinML hcoviGang6Pin = "hcoviGang6";
    CHECK(hcoviGang6Pin.Valid());

    // 7 channels ganged (master chan 1)
    PinML hcoviGang7Pin = "hcoviGang7";
    CHECK(hcoviGang7Pin.Valid());

    // 8 channels ganged (master chan 1)
    PinML hcoviGang8Pin = "hcoviGang8";
    CHECK(hcoviGang8Pin.Valid());


    FloatS1D min, max;

    VI.GetConstraints(hcoviGang2Pin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(FloatS1D(hcoviGang2Pin.GetNumPins(), -2.0),  min, 0.001);
    CHECK_CLOSE(FloatS1D(hcoviGang2Pin.GetNumPins(),  2.0),  max, 0.001);

    VI.ForceI(hcoviGang2Pin, 1.5);

    FloatM1D result  (hcoviGang2Pin.GetNumPins(), 0.00);
    FloatM1D simValue(hcoviGang2Pin.GetNumPins(), 1.48);
    VI.MeasureIAverage(hcoviGang2Pin, result, simValue);

    VI.GetConstraints(hcoviGang3APin, VI_CONSTR_IMEASURE, max, min);
    CHECK_CLOSE(FloatS1D(hcoviGang3APin.GetNumPins(),  3.0), max, 0.001);
    CHECK_CLOSE(FloatS1D(hcoviGang3APin.GetNumPins(), -3.0), min, 0.001);

    VI.ForceI(hcoviGang3APin, 2.5);

    VI.GetConstraints(hcoviGang3BPin, VI_CONSTR_IMEASURE, max, min);
    CHECK_CLOSE(FloatS1D(hcoviGang3BPin.GetNumPins(),  3.0), max, 0.001);
    CHECK_CLOSE(FloatS1D(hcoviGang3BPin.GetNumPins(), -3.0), min, 0.001);

    VI.GetConstraints(hcoviGang4APin, VI_CONSTR_IMEASURE, max, min);
    CHECK_CLOSE(FloatS1D(hcoviGang4APin.GetNumPins(),  4.0), max, 0.001);
    CHECK_CLOSE(FloatS1D(hcoviGang4APin.GetNumPins(), -4.0), min, 0.001);

    VI.ForceI(hcoviGang4APin, 3.5);

    VI.GetConstraints(hcoviGang4BPin, VI_CONSTR_IMEASURE, max, min);
    CHECK_CLOSE(FloatS1D(hcoviGang4BPin.GetNumPins(),  4.0), max, 0.001);
    CHECK_CLOSE(FloatS1D(hcoviGang4BPin.GetNumPins(), -4.0), min, 0.001);

    VI.GetConstraints(hcoviGang5Pin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(FloatS1D(hcoviGang5Pin.GetNumPins(),  5.0),  max, 0.001);
    CHECK_CLOSE(FloatS1D(hcoviGang5Pin.GetNumPins(), -5.0),  min, 0.001);

    VI.ForceI(hcoviGang5Pin, 4.5);

    VI.GetConstraints(hcoviGang6Pin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(FloatS1D(hcoviGang6Pin.GetNumPins(),  6.0),  max, 0.001);
    CHECK_CLOSE(FloatS1D(hcoviGang6Pin.GetNumPins(), -6.0),  min, 0.001);

    VI.ForceI(hcoviGang6Pin, 5.5);

    VI.GetConstraints(hcoviGang7Pin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(FloatS1D(hcoviGang7Pin.GetNumPins(),  7.0),  max, 0.001);
    CHECK_CLOSE(FloatS1D(hcoviGang7Pin.GetNumPins(), -7.0),  min, 0.001);

    VI.ForceI(hcoviGang7Pin, 6.5);

    VI.GetConstraints(hcoviGang8Pin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(FloatS1D(hcoviGang8Pin.GetNumPins(),  8.0),  max, 0.001);
    CHECK_CLOSE(FloatS1D(hcoviGang8Pin.GetNumPins(), -8.0),  min, 0.001);

    VI.ForceI(hcoviGang8Pin, 7.5);
}

TEST (ParallelChannels_IIB)
{
    printf ("##### Parallel Channels IIB (using .uno)   ######################\n");

    FloatS1D min, max;

    // 2 channels ganged
    PinML hcoviGang2Pin = "hcoviGang2";
    CHECK(hcoviGang2Pin.Valid());
    CHECK(GetNumParallelChannels(hcoviGang2Pin) == UnsignedM1D(hcoviGang2Pin.GetNumPins(), 2));
    VI.GetConstraints(hcoviGang2Pin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(FloatS1D(hcoviGang2Pin.GetNumPins(), -2.0),  min, 0.001);
    CHECK_CLOSE(FloatS1D(hcoviGang2Pin.GetNumPins(),  2.0),  max, 0.001);
    VI.SetConfigIndependent(hcoviGang2Pin);
    CHECK(GetNumParallelChannels(hcoviGang2Pin) == UnsignedM1D(hcoviGang2Pin.GetNumPins(), 1));
    VI.GetConstraints(hcoviGang2Pin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(FloatS1D(hcoviGang2Pin.GetNumPins(), -1.0),  min, 0.001);
    CHECK_CLOSE(FloatS1D(hcoviGang2Pin.GetNumPins(),  1.0),  max, 0.001);


    // 3 channels ganged (master chan 1)
    PinML hcoviGang3APin = "hcoviGang3A";
    CHECK(hcoviGang3APin.Valid());
    VI.GetConstraints(hcoviGang3APin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(FloatS1D(hcoviGang3APin.GetNumPins(), -3.0),  min, 0.001);
    CHECK_CLOSE(FloatS1D(hcoviGang3APin.GetNumPins(),  3.0),  max, 0.001);
    CHECK(GetNumParallelChannels(hcoviGang3APin) == UnsignedM1D(hcoviGang2Pin.GetNumPins(), 3));
    VI.SetConfigIndependent(hcoviGang3APin);
    CHECK(GetNumParallelChannels(hcoviGang3APin) == UnsignedM1D(hcoviGang2Pin.GetNumPins(), 1));
    VI.GetConstraints(hcoviGang3APin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(FloatS1D(hcoviGang3APin.GetNumPins(), -1.0),  min, 0.001);
    CHECK_CLOSE(FloatS1D(hcoviGang3APin.GetNumPins(),  1.0),  max, 0.001);

    // 3 channels ganged (master chan 5)
    PinML hcoviGang3BPin = "hcoviGang3B";
    CHECK(hcoviGang3BPin.Valid());
    VI.GetConstraints(hcoviGang3BPin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(FloatS1D(hcoviGang3BPin.GetNumPins(), -3.0),  min, 0.001);
    CHECK_CLOSE(FloatS1D(hcoviGang3BPin.GetNumPins(),  3.0),  max, 0.001);
    CHECK(GetNumParallelChannels(hcoviGang3BPin) == UnsignedM1D(hcoviGang2Pin.GetNumPins(), 3));
    VI.SetConfigIndependent(hcoviGang3BPin);
    CHECK(GetNumParallelChannels(hcoviGang3BPin) == UnsignedM1D(hcoviGang2Pin.GetNumPins(), 1));
    VI.GetConstraints(hcoviGang3BPin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(FloatS1D(hcoviGang3BPin.GetNumPins(), -1.0),  min, 0.001);
    CHECK_CLOSE(FloatS1D(hcoviGang3BPin.GetNumPins(),  1.0),  max, 0.001);

    // 4 channels ganged (master chan 1)
    PinML hcoviGang4APin = "hcoviGang4A";
    CHECK(hcoviGang4APin.Valid());
    VI.GetConstraints(hcoviGang4APin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(FloatS1D(hcoviGang4APin.GetNumPins(), -4.0),  min, 0.001);
    CHECK_CLOSE(FloatS1D(hcoviGang4APin.GetNumPins(),  4.0),  max, 0.001);
    CHECK(GetNumParallelChannels(hcoviGang4APin) == UnsignedM1D(hcoviGang4APin.GetNumPins(), 4));
    VI.SetConfigIndependent(hcoviGang4APin);
    CHECK(GetNumParallelChannels(hcoviGang4APin) == UnsignedM1D(hcoviGang4APin.GetNumPins(), 1));
    VI.GetConstraints(hcoviGang4APin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(FloatS1D(hcoviGang4APin.GetNumPins(), -1.0),  min, 0.001);
    CHECK_CLOSE(FloatS1D(hcoviGang4APin.GetNumPins(),  1.0),  max, 0.001);

    // 4 channels ganged (master chan 5)
    PinML hcoviGang4BPin = "hcoviGang4B";
    CHECK(hcoviGang4BPin.Valid());
    VI.GetConstraints(hcoviGang4BPin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(FloatS1D(hcoviGang4BPin.GetNumPins(), -4.0),  min, 0.001);
    CHECK_CLOSE(FloatS1D(hcoviGang4BPin.GetNumPins(),  4.0),  max, 0.001);
    CHECK(GetNumParallelChannels(hcoviGang4BPin) == UnsignedM1D(hcoviGang4BPin.GetNumPins(), 4));
    VI.SetConfigIndependent(hcoviGang4BPin);
    CHECK(GetNumParallelChannels(hcoviGang4BPin) == UnsignedM1D(hcoviGang4BPin.GetNumPins(), 1));
    VI.GetConstraints(hcoviGang4BPin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(FloatS1D(hcoviGang4BPin.GetNumPins(), -1.0),  min, 0.001);
    CHECK_CLOSE(FloatS1D(hcoviGang4BPin.GetNumPins(),  1.0),  max, 0.001);

    // 5 channels ganged (master chan 1)
    PinML hcoviGang5Pin = "hcoviGang5";
    CHECK(hcoviGang5Pin.Valid());
    VI.GetConstraints(hcoviGang5Pin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(FloatS1D(hcoviGang5Pin.GetNumPins(), -5.0),  min, 0.001);
    CHECK_CLOSE(FloatS1D(hcoviGang5Pin.GetNumPins(),  5.0),  max, 0.001);
    CHECK(GetNumParallelChannels(hcoviGang5Pin) == UnsignedM1D(hcoviGang5Pin.GetNumPins(), 5));
    VI.SetConfigIndependent(hcoviGang5Pin);
    CHECK(GetNumParallelChannels(hcoviGang5Pin) == UnsignedM1D(hcoviGang5Pin.GetNumPins(), 1));
    VI.GetConstraints(hcoviGang5Pin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(FloatS1D(hcoviGang5Pin.GetNumPins(), -1.0),  min, 0.001);
    CHECK_CLOSE(FloatS1D(hcoviGang5Pin.GetNumPins(),  1.0),  max, 0.001);

    // 6 channels ganged (master chan 1)
    PinML hcoviGang6Pin = "hcoviGang6";
    CHECK(hcoviGang6Pin.Valid());
    VI.GetConstraints(hcoviGang6Pin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(FloatS1D(hcoviGang6Pin.GetNumPins(), -6.0),  min, 0.001);
    CHECK_CLOSE(FloatS1D(hcoviGang6Pin.GetNumPins(),  6.0),  max, 0.001);
    CHECK(GetNumParallelChannels(hcoviGang6Pin) == UnsignedM1D(hcoviGang6Pin.GetNumPins(), 6));
    VI.SetConfigIndependent(hcoviGang6Pin);
    CHECK(GetNumParallelChannels(hcoviGang6Pin) == UnsignedM1D(hcoviGang6Pin.GetNumPins(), 1));
    VI.GetConstraints(hcoviGang6Pin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(FloatS1D(hcoviGang6Pin.GetNumPins(), -1.0),  min, 0.001);
    CHECK_CLOSE(FloatS1D(hcoviGang6Pin.GetNumPins(),  1.0),  max, 0.001);

    // 7 channels ganged (master chan 1)
    PinML hcoviGang7Pin = "hcoviGang7";
    CHECK(hcoviGang7Pin.Valid());
    VI.GetConstraints(hcoviGang7Pin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(FloatS1D(hcoviGang7Pin.GetNumPins(), -7.0),  min, 0.001);
    CHECK_CLOSE(FloatS1D(hcoviGang7Pin.GetNumPins(),  7.0),  max, 0.001);
    CHECK(GetNumParallelChannels(hcoviGang7Pin) == UnsignedM1D(hcoviGang7Pin.GetNumPins(), 7));
    VI.SetConfigIndependent(hcoviGang7Pin);
    CHECK(GetNumParallelChannels(hcoviGang7Pin) == UnsignedM1D(hcoviGang7Pin.GetNumPins(), 1));
    VI.GetConstraints(hcoviGang7Pin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(FloatS1D(hcoviGang7Pin.GetNumPins(), -1.0),  min, 0.001);
    CHECK_CLOSE(FloatS1D(hcoviGang7Pin.GetNumPins(),  1.0),  max, 0.001);

    // 8 channels ganged (master chan 1)
    PinML hcoviGang8Pin = "hcoviGang8";
    CHECK(hcoviGang8Pin.Valid());
    VI.GetConstraints(hcoviGang8Pin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(FloatS1D(hcoviGang8Pin.GetNumPins(), -8.0),  min, 0.001);
    CHECK_CLOSE(FloatS1D(hcoviGang8Pin.GetNumPins(),  8.0),  max, 0.001);
    CHECK(GetNumParallelChannels(hcoviGang8Pin) == UnsignedM1D(hcoviGang8Pin.GetNumPins(), 8));
    VI.SetConfigIndependent(hcoviGang8Pin);
    CHECK(GetNumParallelChannels(hcoviGang8Pin) == UnsignedM1D(hcoviGang8Pin.GetNumPins(), 1));
    VI.GetConstraints(hcoviGang8Pin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(FloatS1D(hcoviGang8Pin.GetNumPins(), -1.0),  min, 0.001);
    CHECK_CLOSE(FloatS1D(hcoviGang8Pin.GetNumPins(),  1.0),  max, 0.001);

}


#ifdef ORIGINAL_UNIT_TEST_FROM_droth_xxxxx_view

TEST(ConnectDisconnectSetGetM)
{   // Legal and illegal analog bus connections, et al.
    PinM pinb1c12 = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
#ifdef DO_BOARD_2_TESTS
    PinM pinb12c1 = "pinb12c1";      // channels 1 on both boards, connect together with analog 1-2.
#endif // DO_BOARD_2_TESTS
    VI.SetDebugTrace (TRACE_MODE);
    if (TRACE_MODE)
        printf ("\n--- ConnectDisconnectSetGetM ---\n\n");

    // Connect Execute
    VI.Connect         (pinb1c12, VI_TO_DUT, VI_MODE_REMOTE);
    VI.SetSwitchMode   (pinb1c12, VI_SWITCH_AUTO);
    VI.ConnectTrigger  (pinb1c12, "syncRef1");
    // Connect Get
    VIConnectPathM path   = VI.GetConnectPath   (pinb1c12);
    VIConnectModeM hsMode = VI.GetConnectHSMode (pinb1c12);
    VIConnectModeM lsMode = VI.GetConnectLSMode (pinb1c12);
    VISwitchModeM  sMode  = VI.GetSwitchMode    (pinb1c12);
    StringS ref01         = VI.GetTriggerSyncRef   (pinb1c12);
    VI.ConnectTrigger  (pinb1c12, "syncRef2");
    StringS ref02         = VI.GetTriggerSyncRef   (pinb1c12);

    CHECK(path   == VI_TO_DUT);
    CHECK(hsMode == VI_MODE_REMOTE);
    CHECK(lsMode == VI_MODE_REMOTE);
    CHECK(sMode  == VI_SWITCH_AUTO);
    CHECK(ref01  == "syncRef1");
    CHECK(ref02  == "syncRef2");
    // One board different channels.
    VI.Disconnect (pinb1c12);
    VI.Connect    (pinb1c12, VI_TO_ABUS, VI_MODE_LOCAL, VI_MODE_LOCAL);
    path   = VI.GetConnectPath   (pinb1c12);
    hsMode = VI.GetConnectHSMode (pinb1c12);
    lsMode = VI.GetConnectLSMode (pinb1c12);
//    CHECK(path   == VI_TO_ABUS1);  // Sites are different
    CHECK(hsMode == VI_MODE_LOCAL);
    CHECK(lsMode == VI_MODE_LOCAL);

#ifdef DO_BOARD_2_TESTS
    // Two boards, same channel.
    VI.Disconnect (pinb1c12);
    VI.Connect    (pinb12c1, VI_TO_ABUS, VI_MODE_LOCAL, VI_MODE_LOCAL);
    path   = VI.GetConnectPath   (pinb12c1);
    hsMode = VI.GetConnectHSMode (pinb12c1);
    lsMode = VI.GetConnectLSMode (pinb12c1);
    CHECK(path   == VI_TO_ABUS1);
    CHECK(hsMode == VI_MODE_LOCAL);
    CHECK(lsMode == VI_MODE_LOCAL);
#endif // DO_BOARD_2_TESTS

    VI.DisconnectTrigger (pinb1c12);
    VI.Disconnect      (pinb1c12);
    path   = VI.GetConnectPath   (pinb1c12);
    hsMode = VI.GetConnectHSMode (pinb1c12);
    lsMode = VI.GetConnectLSMode (pinb1c12);
    sMode  = VI.GetSwitchMode    (pinb1c12);
    ref01  = VI.GetTriggerSyncRef(pinb1c12);
    CHECK(path   == VI_DISCONNECTED);
    CHECK(hsMode == VI_MODE_LOCAL); // Random choice on disconnect.
    CHECK(lsMode == VI_MODE_REMOTE);
    CHECK(ref01  == "");

    VI.SetDebugTrace (0);
}

TEST(ConnectDisconnectSetGetML)
{   // Legal and illegal analog bus connections, et al.
    PinML pinb1c12 = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
#ifdef DO_BOARD_2_TESTS
    PinML pinb12c1 = "pinb12c1";      // channels 1 on both boards, connect together with analog 1-2.
#endif // DO_BOARD_2_TESTS
    VI.SetDebugTrace (TRACE_MODE);
    if (TRACE_MODE)
        printf ("\n--- ConnectDisconnectSetGetML ---\n\n");

    // Connect Execute
    VI.Connect         (pinb1c12, VI_TO_DUT, VI_MODE_REMOTE);
    VI.SetSwitchMode   (pinb1c12, VI_SWITCH_AUTO);
    VI.ConnectTrigger  (pinb1c12, "syncRef1");
    // Connect Get
    VIConnectPathM1D path   = VI.GetConnectPath   (pinb1c12);
    VIConnectModeM1D hsMode = VI.GetConnectHSMode (pinb1c12);
    VIConnectModeM1D lsMode = VI.GetConnectLSMode (pinb1c12);
    VISwitchModeM1D  sMode  = VI.GetSwitchMode    (pinb1c12);
    StringS ref01        = VI.GetTriggerSyncRef   (pinb1c12[0]);
    VI.ConnectTrigger  (pinb1c12, "syncRef2");
    StringS ref02        = VI.GetTriggerSyncRef   (pinb1c12[0]);

    CHECK(path   == VI_TO_DUT);
    CHECK(hsMode == VI_MODE_REMOTE);
    CHECK(lsMode == VI_MODE_REMOTE);
    CHECK(sMode  == VI_SWITCH_AUTO);
    CHECK(ref01  == "syncRef1");
    CHECK(ref02  == "syncRef2");
    // One board different channels.
    VI.Disconnect (pinb1c12);
    VI.Connect    (pinb1c12, VI_TO_ABUS, VI_MODE_LOCAL, VI_MODE_LOCAL);
    path   = VI.GetConnectPath   (pinb1c12);
    hsMode = VI.GetConnectHSMode (pinb1c12);
    lsMode = VI.GetConnectLSMode (pinb1c12);
//    CHECK(path   == VI_TO_ABUS1);  // Sites are different
    CHECK(hsMode == VI_MODE_LOCAL);
    CHECK(lsMode == VI_MODE_LOCAL);

#ifdef DO_BOARD_2_TESTS
    // Two boards, same channel.
    VI.Disconnect (pinb1c12);
    VI.Connect    (pinb12c1, VI_TO_ABUS, VI_MODE_LOCAL, VI_MODE_LOCAL);
    path   = VI.GetConnectPath   (pinb12c1);
    hsMode = VI.GetConnectHSMode (pinb12c1);
    lsMode = VI.GetConnectLSMode (pinb12c1);
    CHECK(path   == VI_TO_ABUS1);
    CHECK(hsMode == VI_MODE_LOCAL);
    CHECK(lsMode == VI_MODE_LOCAL);
#endif // DO_BOARD_2_TESTS

    VI.DisconnectTrigger (pinb1c12);
    VI.Disconnect      (pinb1c12);
    path   = VI.GetConnectPath   (pinb1c12);
    hsMode = VI.GetConnectHSMode (pinb1c12);
    lsMode = VI.GetConnectLSMode (pinb1c12);
    sMode  = VI.GetSwitchMode    (pinb1c12);
    ref01  = VI.GetTriggerSyncRef(pinb1c12[0]);
    CHECK(path   == VI_DISCONNECTED);
    CHECK(hsMode == VI_MODE_LOCAL); // Random choice on disconnect.
    CHECK(lsMode == VI_MODE_REMOTE);
    CHECK(ref01  == "");

    VI.SetDebugTrace (0);
}

TEST(MeasureSenseSetGetM)
{   // Measure sense sets and gets.
    PinM pinb1c12   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    VI.SetDebugTrace (TRACE_MODE);
    if (TRACE_MODE)
        printf ("\n--- MeasureSenseSetGetM ---\n\n");

//    VI.ConnectMS    (pinb1c12);
//    ConnectStateM connected    = VI.GetMSState (pinb1c12);
//    VI.DisconnectMS (pinb1c12);
//    ConnectStateM disconnected = VI.GetMSState (pinb1c12);
// 
    VI.SetDebugTrace (0);
}

TEST(MeasureSenseSetGetML)
{   // Measure sense sets and gets.
    PinML pinb1c12   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    VI.SetDebugTrace (TRACE_MODE);
    if (TRACE_MODE)
        printf ("\n--- MeasureSenseSetGetML ---\n\n");

//    VI.ConnectMS    (pinb1c12);
//    ConnectStateM1D connected    = VI.GetMSState (pinb1c12);
//    VI.DisconnectMS (pinb1c12);
//    ConnectStateM1D disconnected = VI.GetMSState (pinb1c12);
// 
    VI.SetDebugTrace (0);
}

TEST(GateOnOffSetGetM)
{   // Hot switch and gate switch.
    PinM pinb1c12   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    VI.SetDebugTrace (TRACE_MODE);
    if (TRACE_MODE)
        printf ("\n--- GateOnOffSetGetM ---\n\n");

    VI.Gate            (pinb1c12, VI_GATE_ON);
    VIGateStateM   gateState = VI.GetGateState       (pinb1c12);
    CHECK(gateState == VI_GATE_ON);
    VI.Gate            (pinb1c12, VI_GATE_OFF_LOZ);
    gateState = VI.GetGateState       (pinb1c12);
    CHECK(gateState == VI_GATE_OFF_LOZ);
    VI.SetDebugTrace (0);
}

TEST(GateOnOffSetGetML)
{   // Hot switch and gate switch.
    PinML pinb1c12   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    VI.SetDebugTrace (TRACE_MODE);
    if (TRACE_MODE)
        printf ("\n--- GateOnOffSetGetML ---\n\n");

    VI.Gate            (pinb1c12, VI_GATE_ON);
    VIGateStateM1D   gateState = VI.GetGateState       (pinb1c12);
    CHECK(gateState == VI_GATE_ON);
    VI.Gate            (pinb1c12, VI_GATE_OFF_LOZ);
    gateState = VI.GetGateState       (pinb1c12);
    CHECK(gateState == VI_GATE_OFF_LOZ);
    VI.SetDebugTrace (0);
}

TEST(GateControlSetGetM)
{   // Hot switch and gate switch.
    PinM pinb1c12   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    VI.SetDebugTrace (TRACE_MODE);
    if (TRACE_MODE)
        printf ("\n--- GateControlSetGetM ---\n\n");

    VI.Gate            (pinb1c12, VI_GATE_ON);
//    VI.SetGateMode     (pinb1c12, VI_GATE_TRIGGERED);
//    VI.SetGateTime     (pinb1c12, 0.0010);
    VI.Gate            (pinb1c12, VI_GATE_OFF_LOZ);
    VI.SetDebugTrace (0);
}

TEST(GateControlSetGetML)
{   // Hot switch and gate switch.
    PinML pinb1c12   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    VI.SetDebugTrace (TRACE_MODE);
    if (TRACE_MODE)
        printf ("\n--- GateControlSetGetML ---\n\n");

    VI.Gate            (pinb1c12, VI_GATE_ON);
//    VI.SetGateMode     (pinb1c12, VI_GATE_TRIGGERED);
//    VI.SetGateTime     (pinb1c12, 0.0010);
    VI.Gate            (pinb1c12, VI_GATE_OFF_LOZ);
    VI.SetDebugTrace (0);
}

FloatM1D TestM2DToM1D ()
{
    FloatM2D test1 (1, 2, 15.0);
    double x11M = test1[SITE_1][0][0];
    double x21M = test1[SITE_2][0][1];
    double x12M = test1[SITE_1][0][0];
    double x22M = test1[SITE_2][0][1];
    return test1[0];
}

//TEST(M2DToM1DConversion)
//{
//    FloatM2D test1 (1, 2, 18.0);
//    double x11M = test1[SITE_1][0][0];
//    double x21M = test1[SITE_2][0][1];
//    double x12M = test1[SITE_1][0][0];
//    double x22M = test1[SITE_2][0][1];
//    FloatM1D test2 = test1[0];
//    double xx11M = test2[SITE_1][0];
//    double xx12M = test2[SITE_2][0];
//    double xx21M = test2[SITE_1][1];
//    double xx22M = test2[SITE_2][1];
//    FloatM1D test3 = TestM2DToM1D();
//    double xxx11M = test3[SITE_1][0];
//    double xxx12M = test3[SITE_2][0];
//    double xxx21M = test3[SITE_1][1];
//    double xxx22M = test3[SITE_2][1];
//}

TEST(ConnectForceMeasureOnePin)
{
    UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
    UTL_DELAY_MANAGER& myDM = *UTLDelayManager;

    PinM  pinb1c12M  = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    PinML pinb1c12ML= "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    VI.SetDebugTrace (TRACE_MODE);
    if (TRACE_MODE)
        printf ("\n--- ConnectForceMeasureOnePin ---\n\n");

    VI.Connect(pinb1c12ML, VI_TO_DUT, VI_MODE_REMOTE);
    myDM.Wait(0.1);
    VI.Gate (pinb1c12ML, VI_GATE_ON);
    VI.ForceV (pinb1c12ML, 5.0, 5.0);
    myDM.Wait(0.1);
    VI.SetMeasureSamples (pinb1c12ML, 2);
    VI.SetMeasureDelay   (pinb1c12ML, 0.0006);
    FloatM   measuredVoltageAverageM = VI.MeasureVAverage (pinb1c12M, 5.0);
    VI.ForceV (pinb1c12ML, 6.0, 10.0);
    myDM.Wait(0.1);
    FloatM1D measuredVoltageSamplesM = VI.MeasureVSamples (pinb1c12M, FloatM1D (2, 6.0));
    double xxx11M = measuredVoltageSamplesM[SITE_1][0];
    double xxx12M = measuredVoltageSamplesM[SITE_2][0];
    double xxx21M = measuredVoltageSamplesM[SITE_1][1];
    double xxx22M = measuredVoltageSamplesM[SITE_2][1];
    VI.ForceV (pinb1c12ML, 7.0, 10.0);
    myDM.Wait(0.1);
    FloatM1D measuredVoltageAverageML = VI.MeasureVAverage (pinb1c12ML, FloatM1D (pinb1c12ML.GetNumPins(), 7.0));
    VI.ForceV (pinb1c12ML, 8.0, 10.0);
    myDM.Wait(0.1);
    FloatM2D measuredVoltageSamplesML = VI.MeasureVSamples (pinb1c12ML, FloatM2D (pinb1c12ML.GetNumPins(), 2, 8.0));
    VI.Gate (pinb1c12ML, VI_GATE_OFF_LOZ);
    VI.Disconnect (pinb1c12ML);
    VI.SetDebugTrace (0);

    myDM.Wait(0.1);
    CHECK(measuredVoltageAverageM  > (5.0 - VOLTAGE_EPSILON) && measuredVoltageAverageM  < 5.0 + VOLTAGE_EPSILON);
    CHECK(measuredVoltageSamplesM  > (6.0 - VOLTAGE_EPSILON) && measuredVoltageSamplesM  < 6.0 + VOLTAGE_EPSILON);
    CHECK(measuredVoltageAverageML > (7.0 - VOLTAGE_EPSILON) && measuredVoltageAverageML < 7.0 + VOLTAGE_EPSILON);
    CHECK(measuredVoltageSamplesML > (8.0 - VOLTAGE_EPSILON) && measuredVoltageSamplesML < 8.0 + VOLTAGE_EPSILON);
}

#ifdef DO_BOARD_2_TESTS
TEST(ConnectForceMeasureAcrossAnalogBus)
{   // Force from board 1 and measure on board 2 through the analog bus.
    UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
    UTL_DELAY_MANAGER& myDM = *UTLDelayManager;

    PinML pinb1c12   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    PinML pinb12c1   = "pinb12c1";      // channels 1 and 2 of second board, connects with analog 1 and 3 respectively.
    PinML pinb12c2   = "pinb12c2";      // channels 1 on both boards, connect together with analog 1-2.                
    PinML pinb2c12   = "pinb2c12";      // channels 2 on both boards, connect together with analog 3-4.                

    VI.SetDebugTrace (TRACE_MODE);
    if (TRACE_MODE)
        printf ("\n--- ConnectForceMeasureAcrossAnalogBus ---\n\n");

    VI.Connect(pinb12c1, VI_TO_ABUS1, VI_MODE_REMOTE, VI_MODE_LOCAL);
    VI.Connect(pinb12c2, VI_TO_ABUS3, VI_MODE_REMOTE, VI_MODE_LOCAL);
//    VI.Connect(pin1, VI_TO_ABUS1, VI_MODE_REMOTE);
//    VI.Connect(pin2, VI_TO_ABUS1, VI_MODE_REMOTE);
    myDM.Wait(0.1);
    VI.Gate (pinb1c12, VI_GATE_ON);
    VI.Gate (pinb2c12, VI_GATE_ON);
    VI.ForceV (pinb1c12, 3.5);
    VI.SetClampsV (pinb2c12, 4.0, -1.0);
    VI.ForceI (pinb2c12, 0.0, 0.0005);
    myDM.Wait(0.1);
    VI.SetMeasureSamples (pinb2c12, 2);
    VI.SetMeasureDelay   (pinb2c12, 0.0006);
    FloatM1D voltageForceSide   = VI.MeasureVAverage (pinb1c12, FloatM1D (pinb1c12.GetNumPins(), 3.5));
    FloatM1D voltageMeasureSide = VI.MeasureVAverage (pinb2c12, FloatM1D (pinb1c12.GetNumPins(), 3.5));
    VI.Gate (pinb1c12, VI_GATE_OFF_LOZ);
    VI.Gate (pinb2c12, VI_GATE_OFF_LOZ);
    VI.Disconnect (pinb1c12);
    VI.Disconnect (pinb2c12);
    VI.SetDebugTrace (0);

    myDM.Wait(0.1);
    CHECK(voltageMeasureSide > (3.5 - VOLTAGE_EPSILON) && voltageMeasureSide < 3.5 + VOLTAGE_EPSILON);
}
#endif // ifdef DO_BOARD_2_TESTS

TEST(MeasureSetGetM)
{   // Measure sets and gets to verify properties.
    // No hardware required.
    PinM pinb1c12 = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    VI.SetDebugTrace (TRACE_MODE);
    if (TRACE_MODE)
        printf ("\n--- MeasureSetGetM ---\n\n");

    VI.InitializeMeasure    (pinb1c12);
    VI.SetInvalidMeasureValue (pinb1c12, 123456789.0);
    VI.SetMeasureVRange     (pinb1c12, 10.0);
    VI.SetMeasureIRange     (pinb1c12, 1.0);
    VI.SetMeasureSamples    (pinb1c12, 4);
    VI.SetMeasureDelay      (pinb1c12, 0.0007);
    VI.SetMeasureTriggerMode(pinb1c12, VI_TRIGGER_START);
    VI.SetMeasureFilterMode (pinb1c12, VI_MEASURE_FILTER_OFF);
//    VI.SetMeasureMode       (pinb1c12, VI_MEASURE_AVERAGE);
    VI.ClearMeasurements    (pinb1c12);
    // Measure Get
    FloatM    invalid = VI.GetInvalidMeasureValue (pinb1c12);
    FloatM    vRange  = VI.GetMeasureVRange    (pinb1c12);
    FloatM    iRange  = VI.GetMeasureIRange    (pinb1c12);
    UnsignedM samples = VI.GetMeasureSamples   (pinb1c12);
    FloatM    delay   = VI.GetMeasureDelay     (pinb1c12);
    VITriggerModeM tMode = VI.GetMeasureTriggerMode (pinb1c12);
    VIMeasureFilterModeM fMode = VI.GetMeasureFilterMode (pinb1c12);
    VIMeasureTypeM mType = VI.GetMeasureType (pinb1c12);
    VIMeasureModeM mMode = VI.GetMeasureMode (pinb1c12);
//    PinML       x27 = VI.GetMeasureRefPins   ();
    VI.ClearMeasurements (pinb1c12);
    CHECK(invalid == 123456789.0);
    CHECK(vRange  == 10.0);     // Should this be rounded ?
    CHECK(iRange  == 1.0);
    CHECK(samples == 4);
    CHECK(delay   == 0.0007);
    CHECK(tMode   == VI_TRIGGER_START);
    CHECK(fMode   == VI_MEASURE_FILTER_OFF);
    CHECK(mType   == VI_MEASURE_V);
    CHECK(mMode   == VI_MEASURE_AVERAGE);
    // After measurement
    VI.SetClampsI   (pinb1c12, 0.004);  // This actually sets the measure range ?
    VI.ForceV       (pinb1c12, 3.5);
    VI.StartMeasure (pinb1c12, VI_MEASURE_I, 0.0004, VI_MEASURE_AVERAGE, 2, 0.0005, VI_TRIGGER_NOW);
    // Measure Get
    invalid = VI.GetInvalidMeasureValue (pinb1c12);
    vRange  = VI.GetMeasureVRange    (pinb1c12);
    iRange  = VI.GetMeasureIRange    (pinb1c12);
    samples = VI.GetMeasureSamples   (pinb1c12);
    delay   = VI.GetMeasureDelay     (pinb1c12);
    tMode   = VI.GetMeasureTriggerMode (pinb1c12);
    fMode   = VI.GetMeasureFilterMode (pinb1c12);
    mType   = VI.GetMeasureType (pinb1c12);
    mMode   = VI.GetMeasureMode (pinb1c12);
    CHECK(invalid == 123456789.0);
    CHECK(vRange  == 16.0);     // Rounded by execute ?
    CHECK(iRange  == 0.005);
    CHECK(samples == 2);
    CHECK(delay   == 0.0005);
    CHECK(tMode   == VI_TRIGGER_NOW);
    CHECK(fMode   == VI_MEASURE_FILTER_OFF);
    CHECK(mType   == VI_MEASURE_I);
    CHECK(mMode   == VI_MEASURE_AVERAGE);
    VI.SetDebugTrace (0);
}

TEST(MeasureSetGetML)
{   // Measure sets and gets to verify properties.
    // No hardware required.
    PinML pinb1c12   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    VI.SetDebugTrace (TRACE_MODE);
    if (TRACE_MODE)
        printf ("\n--- MeasureSetGetML ---\n\n");

    VI.InitializeMeasure    (pinb1c12);
    VI.SetInvalidMeasureValue (pinb1c12, 123456789.0);
    VI.SetMeasureVRange     (pinb1c12, 10.0);
    VI.SetMeasureIRange     (pinb1c12, 1.0);
    VI.SetMeasureSamples    (pinb1c12, 4);
    VI.SetMeasureDelay      (pinb1c12, 0.0007);
    VI.SetMeasureTriggerMode(pinb1c12, VI_TRIGGER_START);
    VI.SetMeasureFilterMode (pinb1c12, VI_MEASURE_FILTER_OFF);
//    VI.SetMeasureMode       (pinb1c12, VI_MEASURE_AVERAGE);
    VI.ClearMeasurements    (pinb1c12);
    // Measure Get
    FloatM1D    invalid = VI.GetInvalidMeasureValue (pinb1c12);
    FloatM1D    vRange  = VI.GetMeasureVRange    (pinb1c12);
    FloatM1D    iRange  = VI.GetMeasureIRange    (pinb1c12);
    UnsignedM1D samples = VI.GetMeasureSamples   (pinb1c12);
    FloatM1D    delay   = VI.GetMeasureDelay     (pinb1c12);
    VITriggerModeM1D tMode = VI.GetMeasureTriggerMode (pinb1c12);
    VIMeasureFilterModeM1D fMode = VI.GetMeasureFilterMode (pinb1c12);
    VIMeasureTypeM1D mType = VI.GetMeasureType (pinb1c12);
    VIMeasureModeM1D mMode = VI.GetMeasureMode (pinb1c12);
//    PinML       x27 = VI.GetMeasureRefPins   ();
    VI.ClearMeasurements (pinb1c12);
    CHECK(invalid == 123456789.0);
    CHECK(vRange  == 10.0);     // Should this be rounded ?
    CHECK(iRange  == 1.0);
    CHECK(samples == 4);
    CHECK(delay   == 0.0007);
    CHECK(tMode   == VI_TRIGGER_START);
    CHECK(fMode   == VI_MEASURE_FILTER_OFF);
    CHECK(mType   == VI_MEASURE_I); // Not set by initalize, left over from last test.
    CHECK(mMode   == VI_MEASURE_AVERAGE);
    // After measurement
    VI.SetClampsI   (pinb1c12, 0.004);  // This actually sets the measure range ?
    VI.ForceV       (pinb1c12, 3.5);
    VI.StartMeasure (pinb1c12, VI_MEASURE_I, 0.0004, VI_MEASURE_AVERAGE, 2, 0.0005, VI_TRIGGER_NOW);
    // Measure Get
    invalid = VI.GetInvalidMeasureValue (pinb1c12);
    vRange  = VI.GetMeasureVRange    (pinb1c12);
    iRange  = VI.GetMeasureIRange    (pinb1c12);
    samples = VI.GetMeasureSamples   (pinb1c12);
    delay   = VI.GetMeasureDelay     (pinb1c12);
    tMode   = VI.GetMeasureTriggerMode (pinb1c12);
    fMode   = VI.GetMeasureFilterMode (pinb1c12);
    mType   = VI.GetMeasureType (pinb1c12);
    mMode   = VI.GetMeasureMode (pinb1c12);
    CHECK(invalid == 123456789.0);
    CHECK(vRange  == 16.0);     // Rounded by execute ?
    CHECK(iRange  == 0.005);
    CHECK(samples == 2);
    CHECK(delay   == 0.0005);
    CHECK(tMode   == VI_TRIGGER_NOW);
    CHECK(fMode   == VI_MEASURE_FILTER_OFF);
    CHECK(mType   == VI_MEASURE_I);
    CHECK(mMode   == VI_MEASURE_AVERAGE);
    VI.SetDebugTrace (0);
}

TEST(ForceClampsSetGetM)
{   // Measure sets and gets to verify properties.
    // No hardware required.
    PinM pinb1c12 = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    VI.SetDebugTrace (TRACE_MODE);
    if (TRACE_MODE)
        printf ("\n--- ForceSetGetM ---\n\n");

    BoolM r1 = VI.SetClampsI  (pinb1c12, 0.004);
    BoolM r2 = VI.SetClampsI  (pinb1c12, 0.04, -0.04);
    BoolM r3 = VI.SetClampsV  (pinb1c12, 2.0, -2.0);
    VIForceTypeM forceType = VI.GetForceType(pinb1c12);
    FloatM forceV  = VI.GetForceV       (pinb1c12);
    FloatM forceVR = VI.GetForceVRange  (pinb1c12);
    FloatM forceI  = VI.GetForceI       (pinb1c12);
    FloatM forceIR = VI.GetForceIRange  (pinb1c12);
    FloatM clampIMax = VI.GetClampIMax    (pinb1c12);
    FloatM clampIMin = VI.GetClampIMin    (pinb1c12);
    FloatM clampVMax = VI.GetClampVMax    (pinb1c12);
    FloatM clampVMin = VI.GetClampVMin    (pinb1c12);
    CHECK (forceType == VI_FORCE_V);// From previouse test ?
    CHECK (forceV  == 3.5);         // From previouse test ?
    CHECK (forceVR == 16.0);        // From previouse test ?
    CHECK (forceI  == 0.0);         // Initial values
    CHECK (forceIR == 0.0005);      // Initial values
    CHECK (clampIMax == 0.04);
    CHECK (clampIMin == -0.04);
    CHECK (clampVMax == 2.0);
    CHECK (clampVMin == -2.0);

    VI.ForceI   (pinb1c12, 0.44, 0.50);
    forceType = VI.GetForceType(pinb1c12);
    forceV  = VI.GetForceV       (pinb1c12);
    forceVR = VI.GetForceVRange  (pinb1c12);
    forceI  = VI.GetForceI       (pinb1c12);
    forceIR = VI.GetForceIRange  (pinb1c12);
    clampIMax = VI.GetClampIMax    (pinb1c12);
    clampIMin = VI.GetClampIMin    (pinb1c12);
    clampVMax = VI.GetClampVMax    (pinb1c12);
    clampVMin = VI.GetClampVMin    (pinb1c12);
    CHECK (forceType == VI_FORCE_I);
    CHECK (forceV  == 3.5);     // From previouse test ?
    CHECK (forceVR == 16.0);
    CHECK (forceI  == 0.44);
    CHECK (forceIR == 1.0);
    CHECK (clampIMax == 0.04);
    CHECK (clampIMin == -0.04);
    CHECK (clampVMax == 2.0);
    CHECK (clampVMin == -2.0);

    // Force Execute
    VI.Force    (pinb1c12, VI_FORCE_V, 5.5,  12.0, 0.0004);
    forceType = VI.GetForceType(pinb1c12);
    forceV  = VI.GetForceV       (pinb1c12);
    forceVR = VI.GetForceVRange  (pinb1c12);
    forceI  = VI.GetForceI       (pinb1c12);
    forceIR = VI.GetForceIRange  (pinb1c12);
    clampIMax = VI.GetClampIMax    (pinb1c12);
    clampIMin = VI.GetClampIMin    (pinb1c12);
    clampVMax = VI.GetClampVMax    (pinb1c12);
    clampVMin = VI.GetClampVMin    (pinb1c12);
    CHECK (forceType == VI_FORCE_V);
    CHECK (forceV  == 5.5);
    CHECK (forceVR == 16.0);
    CHECK (forceI  == 0.44);     // From previouse test ?
    CHECK (forceIR == 1.0);
    CHECK (clampIMax == 0.0004);
    CHECK (clampIMin == -0.0004);
    CHECK (clampVMax == 2.0);
    CHECK (clampVMin == -2.0);

    VI.Force    (pinb1c12, VI_FORCE_I, 0.023, 0.05, 4, -4);
    forceType = VI.GetForceType(pinb1c12);
    forceV  = VI.GetForceV       (pinb1c12);
    forceVR = VI.GetForceVRange  (pinb1c12);
    forceI  = VI.GetForceI       (pinb1c12);
    forceIR = VI.GetForceIRange  (pinb1c12);
    clampIMax = VI.GetClampIMax    (pinb1c12);
    clampIMin = VI.GetClampIMin    (pinb1c12);
    clampVMax = VI.GetClampVMax    (pinb1c12);
    clampVMin = VI.GetClampVMin    (pinb1c12);
    CHECK (forceType == VI_FORCE_I);
    CHECK (forceV  == 5.5);     // From previouse test ?
    CHECK (forceVR == 16.0);
    CHECK (forceI  == 0.023);
    CHECK (forceIR == 0.05);
    CHECK (clampIMax == 0.0004);
    CHECK (clampIMin == -0.0004);
    CHECK (clampVMax == 4.0);
    CHECK (clampVMin == -4.0);

    VI.ForceV   (pinb1c12, 6.6,  13.0);
    forceType = VI.GetForceType(pinb1c12);
    forceV  = VI.GetForceV       (pinb1c12);
    forceVR = VI.GetForceVRange  (pinb1c12);
    forceI  = VI.GetForceI       (pinb1c12);
    forceIR = VI.GetForceIRange  (pinb1c12);
    clampIMax = VI.GetClampIMax    (pinb1c12);
    clampIMin = VI.GetClampIMin    (pinb1c12);
    clampVMax = VI.GetClampVMax    (pinb1c12);
    clampVMin = VI.GetClampVMin    (pinb1c12);
    CHECK (forceType == VI_FORCE_V);
    CHECK (forceV  == 6.6);     // From previouse test ?
    CHECK (forceVR == 16.0);
    CHECK (forceI  == 0.023);
    CHECK (forceIR == 0.05);
    CHECK (clampIMax == 0.0004);
    CHECK (clampIMin == -0.0004);
    CHECK (clampVMax == 4.0);
    CHECK (clampVMin == -4.0);

    VI.ForceI   (pinb1c12, 0.44, 0.44);
    forceType = VI.GetForceType(pinb1c12);
    forceV  = VI.GetForceV       (pinb1c12);
    forceVR = VI.GetForceVRange  (pinb1c12);
    forceI  = VI.GetForceI       (pinb1c12);
    forceIR = VI.GetForceIRange  (pinb1c12);
    clampIMax = VI.GetClampIMax    (pinb1c12);
    clampIMin = VI.GetClampIMin    (pinb1c12);
    clampVMax = VI.GetClampVMax    (pinb1c12);
    clampVMin = VI.GetClampVMin    (pinb1c12);
    CHECK (forceType == VI_FORCE_I);
    CHECK (forceV  == 6.6);     // From previouse test ?
    CHECK (forceVR == 16.0);
    CHECK (forceI  == 0.44);
    CHECK (forceIR == 1.0);
    CHECK (clampIMax == 0.0004);
    CHECK (clampIMin == -0.0004);
    CHECK (clampVMax == 4.0);
    CHECK (clampVMin == -4.0);

    VI.ForceV   (pinb1c12, 6.8);
    forceType = VI.GetForceType(pinb1c12);
    forceV  = VI.GetForceV       (pinb1c12);
    forceVR = VI.GetForceVRange  (pinb1c12);
    forceI  = VI.GetForceI       (pinb1c12);
    forceIR = VI.GetForceIRange  (pinb1c12);
    clampIMax = VI.GetClampIMax    (pinb1c12);
    clampIMin = VI.GetClampIMin    (pinb1c12);
    clampVMax = VI.GetClampVMax    (pinb1c12);
    clampVMin = VI.GetClampVMin    (pinb1c12);
    CHECK (forceType == VI_FORCE_V);
    CHECK (forceV  == 6.8);     // From previouse test ?
    CHECK (forceVR == 16.0);
    CHECK (forceI  == 0.44);
    CHECK (forceIR == 1.0);
    CHECK (clampIMax == 0.0004);
    CHECK (clampIMin == -0.0004);
    CHECK (clampVMax == 4.0);
    CHECK (clampVMin == -4.0);

    VI.ForceI   (pinb1c12, 0.42);
    forceType = VI.GetForceType(pinb1c12);
    forceV  = VI.GetForceV       (pinb1c12);
    forceVR = VI.GetForceVRange  (pinb1c12);
    forceI  = VI.GetForceI       (pinb1c12);
    forceIR = VI.GetForceIRange  (pinb1c12);
    clampIMax = VI.GetClampIMax    (pinb1c12);
    clampIMin = VI.GetClampIMin    (pinb1c12);
    clampVMax = VI.GetClampVMax    (pinb1c12);
    clampVMin = VI.GetClampVMin    (pinb1c12);
    CHECK (forceType == VI_FORCE_I);
    CHECK (forceV  == 6.8);     // From previouse test ?
    CHECK (forceVR == 16.0);
    CHECK (forceI  == 0.42);
    CHECK (forceIR == 1.0);
    CHECK (clampIMax == 0.0004);
    CHECK (clampIMin == -0.0004);
    CHECK (clampVMax == 4.0);
    CHECK (clampVMin == -4.0);

    VI.SetDebugTrace (0);
}

TEST(ForceClampsSetGetML)
{   // Measure sets and gets to verify properties.
    // No hardware required.
    PinML pinb1c12   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    VI.SetDebugTrace (TRACE_MODE);
    if (TRACE_MODE)
        printf ("\n--- ForceSetGetML ---\n\n");

    BoolM1D x50 = VI.SetClampsI  (pinb1c12, 0.004);
    BoolM1D x51 = VI.SetClampsI  (pinb1c12, 0.04, -0.04);
    BoolM1D x52 = VI.SetClampsV  (pinb1c12, 2.0, -2.0);
    VIForceTypeM1D forceType = VI.GetForceType(pinb1c12);
    FloatM1D forceV  = VI.GetForceV       (pinb1c12);
    FloatM1D forceVR = VI.GetForceVRange  (pinb1c12);
    FloatM1D forceI  = VI.GetForceI       (pinb1c12);
    FloatM1D forceIR = VI.GetForceIRange  (pinb1c12);
    FloatM1D clampIMax = VI.GetClampIMax    (pinb1c12);
    FloatM1D clampIMin = VI.GetClampIMin    (pinb1c12);
    FloatM1D clampVMax = VI.GetClampVMax    (pinb1c12);
    FloatM1D clampVMin = VI.GetClampVMin    (pinb1c12);
    CHECK (forceType == VI_FORCE_I);// From previouse test ?
    CHECK (forceV  == 6.8);         // From previouse test ?
    CHECK (forceVR == 16.0);        // From previouse test ?
    CHECK (forceI  == 0.42);        // From previouse test ?
    CHECK (forceIR == 1.0);         // From previouse test ?
    CHECK (clampIMax == 0.04);
    CHECK (clampIMin == -0.04);
    CHECK (clampVMax == 2.0);
    CHECK (clampVMin == -2.0);

    VI.ForceI   (pinb1c12, 0.44, 0.50);
    forceType = VI.GetForceType(pinb1c12);
    forceV  = VI.GetForceV       (pinb1c12);
    forceVR = VI.GetForceVRange  (pinb1c12);
    forceI  = VI.GetForceI       (pinb1c12);
    forceIR = VI.GetForceIRange  (pinb1c12);
    clampIMax = VI.GetClampIMax    (pinb1c12);
    clampIMin = VI.GetClampIMin    (pinb1c12);
    clampVMax = VI.GetClampVMax    (pinb1c12);
    clampVMin = VI.GetClampVMin    (pinb1c12);
    CHECK (forceType == VI_FORCE_I);
    CHECK (forceV  == 6.8);     // From previouse test ?
    CHECK (forceVR == 16.0);
    CHECK (forceI  == 0.44);
    CHECK (forceIR == 1.0);
    CHECK (clampIMax == 0.04);
    CHECK (clampIMin == -0.04);
    CHECK (clampVMax == 2.0);
    CHECK (clampVMin == -2.0);

    // Force Execute
    VI.Force    (pinb1c12, VI_FORCE_V, 5.5,  12.0, 0.0004);
    forceType = VI.GetForceType(pinb1c12);
    forceV  = VI.GetForceV       (pinb1c12);
    forceVR = VI.GetForceVRange  (pinb1c12);
    forceI  = VI.GetForceI       (pinb1c12);
    forceIR = VI.GetForceIRange  (pinb1c12);
    clampIMax = VI.GetClampIMax    (pinb1c12);
    clampIMin = VI.GetClampIMin    (pinb1c12);
    clampVMax = VI.GetClampVMax    (pinb1c12);
    clampVMin = VI.GetClampVMin    (pinb1c12);
    CHECK (forceType == VI_FORCE_V);
    CHECK (forceV  == 5.5);
    CHECK (forceVR == 16.0);
    CHECK (forceI  == 0.44);     // From previouse test ?
    CHECK (forceIR == 1.0);
    CHECK (clampIMax == 0.0004);
    CHECK (clampIMin == -0.0004);
    CHECK (clampVMax == 2.0);
    CHECK (clampVMin == -2.0);

    VI.Force    (pinb1c12, VI_FORCE_I, 0.023, 0.05, 4, -4);
    forceType = VI.GetForceType(pinb1c12);
    forceV  = VI.GetForceV       (pinb1c12);
    forceVR = VI.GetForceVRange  (pinb1c12);
    forceI  = VI.GetForceI       (pinb1c12);
    forceIR = VI.GetForceIRange  (pinb1c12);
    clampIMax = VI.GetClampIMax    (pinb1c12);
    clampIMin = VI.GetClampIMin    (pinb1c12);
    clampVMax = VI.GetClampVMax    (pinb1c12);
    clampVMin = VI.GetClampVMin    (pinb1c12);
    CHECK (forceType == VI_FORCE_I);
    CHECK (forceV  == 5.5);     // From previouse test ?
    CHECK (forceVR == 16.0);
    CHECK (forceI  == 0.023);
    CHECK (forceIR == 0.05);
    CHECK (clampIMax == 0.0004);
    CHECK (clampIMin == -0.0004);
    CHECK (clampVMax == 4.0);
    CHECK (clampVMin == -4.0);

    VI.ForceV   (pinb1c12, 6.6,  13.0);
    forceType = VI.GetForceType(pinb1c12);
    forceV  = VI.GetForceV       (pinb1c12);
    forceVR = VI.GetForceVRange  (pinb1c12);
    forceI  = VI.GetForceI       (pinb1c12);
    forceIR = VI.GetForceIRange  (pinb1c12);
    clampIMax = VI.GetClampIMax    (pinb1c12);
    clampIMin = VI.GetClampIMin    (pinb1c12);
    clampVMax = VI.GetClampVMax    (pinb1c12);
    clampVMin = VI.GetClampVMin    (pinb1c12);
    CHECK (forceType == VI_FORCE_V);
    CHECK (forceV  == 6.6);     // From previouse test ?
    CHECK (forceVR == 16.0);
    CHECK (forceI  == 0.023);
    CHECK (forceIR == 0.05);
    CHECK (clampIMax == 0.0004);
    CHECK (clampIMin == -0.0004);
    CHECK (clampVMax == 4.0);
    CHECK (clampVMin == -4.0);

    VI.ForceI   (pinb1c12, 0.44, 0.44);
    forceType = VI.GetForceType(pinb1c12);
    forceV  = VI.GetForceV       (pinb1c12);
    forceVR = VI.GetForceVRange  (pinb1c12);
    forceI  = VI.GetForceI       (pinb1c12);
    forceIR = VI.GetForceIRange  (pinb1c12);
    clampIMax = VI.GetClampIMax    (pinb1c12);
    clampIMin = VI.GetClampIMin    (pinb1c12);
    clampVMax = VI.GetClampVMax    (pinb1c12);
    clampVMin = VI.GetClampVMin    (pinb1c12);
    CHECK (forceType == VI_FORCE_I);
    CHECK (forceV  == 6.6);     // From previouse test ?
    CHECK (forceVR == 16.0);
    CHECK (forceI  == 0.44);
    CHECK (forceIR == 1.0);
    CHECK (clampIMax == 0.0004);
    CHECK (clampIMin == -0.0004);
    CHECK (clampVMax == 4.0);
    CHECK (clampVMin == -4.0);

    VI.ForceV   (pinb1c12, 6.8);
    forceType = VI.GetForceType(pinb1c12);
    forceV  = VI.GetForceV       (pinb1c12);
    forceVR = VI.GetForceVRange  (pinb1c12);
    forceI  = VI.GetForceI       (pinb1c12);
    forceIR = VI.GetForceIRange  (pinb1c12);
    clampIMax = VI.GetClampIMax    (pinb1c12);
    clampIMin = VI.GetClampIMin    (pinb1c12);
    clampVMax = VI.GetClampVMax    (pinb1c12);
    clampVMin = VI.GetClampVMin    (pinb1c12);
    CHECK (forceType == VI_FORCE_V);
    CHECK (forceV  == 6.8);     // From previouse test ?
    CHECK (forceVR == 16.0);
    CHECK (forceI  == 0.44);
    CHECK (forceIR == 1.0);
    CHECK (clampIMax == 0.0004);
    CHECK (clampIMin == -0.0004);
    CHECK (clampVMax == 4.0);
    CHECK (clampVMin == -4.0);

    VI.ForceI   (pinb1c12, 0.42);
    forceType = VI.GetForceType(pinb1c12);
    forceV  = VI.GetForceV       (pinb1c12);
    forceVR = VI.GetForceVRange  (pinb1c12);
    forceI  = VI.GetForceI       (pinb1c12);
    forceIR = VI.GetForceIRange  (pinb1c12);
    clampIMax = VI.GetClampIMax    (pinb1c12);
    clampIMin = VI.GetClampIMin    (pinb1c12);
    clampVMax = VI.GetClampVMax    (pinb1c12);
    clampVMin = VI.GetClampVMin    (pinb1c12);
    CHECK (forceType == VI_FORCE_I);
    CHECK (forceV  == 6.8);     // From previouse test ?
    CHECK (forceVR == 16.0);
    CHECK (forceI  == 0.42);
    CHECK (forceIR == 1.0);
    CHECK (clampIMax == 0.0004);
    CHECK (clampIMin == -0.0004);
    CHECK (clampVMax == 4.0);
    CHECK (clampVMin == -4.0);

    VI.SetDebugTrace (0);
}
#ifdef DO_BOARD_2_TESTS
TEST(MeasureParallelAndSerial)
{   // Measure on the same board, and then on 2 different board.
    UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
    UTL_DELAY_MANAGER& myDM = *UTLDelayManager;
    UTL_DELAY_ELEMENT measurer;
    double measuredDelayParallel;
    double measuredDelaySerial;
     
    PinML pinb1c12   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    PinML pinb12c2   = "pinb12c2";      // channels 1 on both boards, connect together with analog 1-2.                

    VI.SetDebugTrace (TRACE_MODE);
    if (TRACE_MODE)
        printf ("\n--- MeasureParallelAndSerial ---\n\n");

    VI.Gate     (pinb1c12, VI_GATE_ON);
    VI.Force    (pinb1c12, VI_FORCE_V, 5.5,  12.0, 0.0004);
    VI.SetMeasureSamples   (pinb1c12, 2000);
    VI.SetMeasureDelay     (pinb1c12, 0.005);
    measurer.GetNow();
    FloatM1D voltageSerial = VI.MeasureVAverage (pinb1c12, FloatM1D (pinb1c12.GetNumPins(), 5.5));
    measuredDelaySerial = measurer.TimeFrom();
    if (TRACE_MODE)
        printf ("Wait time same board = %lf\n", measuredDelaySerial);
    VI.Gate     (pinb1c12, VI_GATE_OFF_LOZ);

    VI.Gate     (pinb12c2, VI_GATE_ON);
    VI.Force    (pinb12c2, VI_FORCE_V, 1.5,  12.0, 0.0004);
    VI.SetMeasureSamples   (pinb12c2, 2000);
    VI.SetMeasureDelay     (pinb12c2, 0.005);
    measurer.GetNow();
    FloatM1D voltageParallel = VI.MeasureVAverage (pinb12c2, FloatM1D (pinb1c12.GetNumPins(), 1.5));
    measuredDelayParallel = measurer.TimeFrom();
    if (TRACE_MODE)
        printf ("Wait time different boards = %lf\n", measuredDelayParallel);
    VI.Gate     (pinb12c2, VI_GATE_OFF_LOZ);
    VI.SetDebugTrace (0);

    myDM.Wait(0.1);
    if (UsingTester())
    {
        CHECK(measuredDelaySerial   > (20.0 - 0.05) && measuredDelaySerial   < 20.0 + 0.05);
        CHECK(measuredDelayParallel > (10.0 - 0.05) && measuredDelayParallel < 10.0 + 0.05);
    }
}
#endif // ifdef DO_BOARD_2_TESTS

TEST(MeasureDifferential)
{   // Measure differental voltage.
    UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
    UTL_DELAY_MANAGER& myDM = *UTLDelayManager;
    PinML pinb1c12   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    PinML pinb1c34   = "pinb1c34";      // channels 3 and 4 of first board, do not have connections to analog bus.     
    VI.SetDebugTrace (TRACE_MODE);
    if (TRACE_MODE)
        printf ("\n--- MeasureDifferential ---\n\n");

    VI.ForceV (pinb1c12, 5.0);
    VI.ForceV (pinb1c34, 8.0);
    VI.Gate (pinb1c12, VI_GATE_ON);
    VI.Gate (pinb1c34, VI_GATE_ON);

    VI.SetMeasureDelay (pinb1c12, 0.00005);
    VI.SetMeasureSamples (pinb1c12, 2000);
    myDM.Wait(0.2);

    VI.ClearMeasurements (pinb1c12);
    FloatM1D diffVA = VI.MeasureVdiffAverage (pinb1c12, pinb1c34, FloatM1D (pinb1c12.GetNumPins(), -3.0));
    FloatM2D diffVS = VI.MeasureVdiffSamples (pinb1c34, pinb1c12, FloatM2D (pinb1c34.GetNumPins(), 2000, 3.0));
    CHECK(diffVA > (-3.0 - VOLTAGE_EPSILON) && diffVA < -3.0 + VOLTAGE_EPSILON);
    CHECK(diffVS > ( 3.0 - VOLTAGE_EPSILON) && diffVS <  3.0 + VOLTAGE_EPSILON);

    VI.StartMeasureDiff (pinb1c12, pinb1c34, VI_MEASURE_VDIFF, 0.0005, VI_MEASURE_AVERAGE, 2, 0.0005, VI_TRIGGER_NOW);
    diffVA = VI.ReadMeasureAverage  (pinb1c12, FloatM1D (pinb1c12.GetNumPins(), -3.0));
    VI.StartMeasureDiff (pinb1c34, pinb1c12, VI_MEASURE_VDIFF, 0.0005, VI_MEASURE_AVERAGE, 2, 0.0005, VI_TRIGGER_NOW);
    diffVS = VI.ReadMeasureSamples  (pinb1c12, FloatM2D (pinb1c34.GetNumPins(), 2, 3.0));
    VI.StartMeasureDiff (pinb1c34, pinb1c12, VI_MEASURE_VDIFF, 0.0005, VI_MEASURE_AVERAGE, 2, 0.0005, VI_TRIGGER_NOW);
    myDM.Wait(0.1);
    UnsignedM1D measCount = VI.ReadMeasureCount    (pinb1c34, UnsignedM1D (pinb1c34.GetNumPins(), 4));
    CHECK(diffVA > (-3.0 - VOLTAGE_EPSILON) && diffVA < -3.0 + VOLTAGE_EPSILON);
    CHECK(diffVS > ( 3.0 - VOLTAGE_EPSILON) && diffVS <  3.0 + VOLTAGE_EPSILON);
    CHECK(measCount == 4);
    VI.ClearMeasurements (pinb1c12);
    measCount = VI.ReadMeasureCount    (pinb1c12, UnsignedM1D (pinb1c34.GetNumPins(), 4));
    CHECK(measCount == 4);

    VI.Gate (pinb1c12, VI_GATE_OFF_LOZ);
    VI.Gate (pinb1c34, VI_GATE_OFF_LOZ);

    VI.SetDebugTrace (0);
}

TEST(MeasureTimeout)
{   // Measure differental voltage.
    UTL_DELAY_ELEMENT measurer;
    double measuredDelayStart, measuredDelayDelay;
    PinML pinb1c12   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    VI.SetDebugTrace (TRACE_MODE);
    if (TRACE_MODE)
        printf ("\n--- MeasureTimeout ---\n\n");

    VI.SetTimeout      (2.0);   // Timeout must be less than single site time.
    // Multisite/pin timeout.
    VI.ClearMeasurements    (pinb1c12);
    measurer.GetNow();
    VI.StartMeasure        (pinb1c12, VI_MEASURE_V, 8.0, VI_MEASURE_AVERAGE, 2000, 0.005, VI_TRIGGER_NOW);
    measuredDelayStart = measurer.TimeFrom();
    measurer.GetNow();
    BoolM1D timeout = VI.Wait  (pinb1c12);
    measuredDelayDelay = measurer.TimeFrom();
    if (TRACE_MODE)
        printf ("Wait time all sites = %lf\n", measuredDelayDelay + measuredDelayStart);
    // Timeouts in CX libraries are 10%-20% long.
    if (UsingTester())
    {
        CHECK (timeout == TRUE);
        CHECK (measuredDelayStart >= 1.95 && measuredDelayStart <= 2.5);
        CHECK (measuredDelayDelay >= 1.95 && measuredDelayDelay <= 2.5);
    }

    // Single site with site loop.
//    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); siter++)
//    {
//        VI.ClearMeasurements    (pinb1c12[*siter]);
//        VI.StartMeasure        (pinb1c12[*siter], VI_MEASURE_V, 8.0, VI_MEASURE_AVERAGE, 2000, 0.005, VI_TRIGGER_NOW);
//        measurer.GetNow();
//        BoolM1D timeout = VI.Wait  (pinb1c12[*siter]);
//        measuredDelay = measurer.TimeFrom();
//        if (TRACE_MODE)
//            printf ("Wait time all sites = %lf\n", measuredDelay);
//        CHECK (timeout == TRUE);
//        CHECK (measuredDelay >= 4.95 && measuredDelay <= 5.05);
//    }
    // No timeout
    VI.ClearMeasurements (pinb1c12);
    VI.StartMeasure      (pinb1c12, VI_MEASURE_V, 8.0, VI_MEASURE_AVERAGE, 2000, 0.0005, VI_TRIGGER_NOW);
    measurer.GetNow();
    timeout = VI.Wait  (pinb1c12);
    measuredDelayDelay = measurer.TimeFrom();
    if (TRACE_MODE)
        printf ("Wait time all sites = %lf\n", measuredDelayDelay);
    if (UsingTester())
    {
        CHECK (timeout == FALSE);
        CHECK (measuredDelayDelay >= 0.95 && measuredDelayDelay <= 1.05);
    }

    FloatM1D whatever = VI.ReadMeasureAverage  (pinb1c12, FloatM1D (pinb1c12.GetNumPins(), UTL_VOID));
    VI.ClearMeasurements (pinb1c12);

    VI.SetDebugTrace (0);
}

TEST(MeasureInvalidData)
{   // Measure differental voltage.
    PinML pinb1c12   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    VI.SetDebugTrace (TRACE_MODE);
    if (TRACE_MODE)
        printf ("\n--- MeasureInvalidData ---\n\n");

    // Read empty average
    FloatM1D invVA = VI.ReadMeasureAverage  (pinb1c12, FloatM1D (pinb1c12.GetNumPins(), 123456789.0));
    CHECK(invVA == 123456789.0);
    // Read empty sampled
    FloatM2D invVS = VI.ReadMeasureSamples  (pinb1c12, FloatM2D (pinb1c12.GetNumPins(), 2000, 123456789.0));
    CHECK(invVS == 123456789.0);
    // Read average after timeout
    VI.SetTimeout   (0.25);
    VI.ClearMeasurements (pinb1c12);
    VI.StartMeasure (pinb1c12, VI_MEASURE_V, 8.0, VI_MEASURE_AVERAGE, 500, 0.005, VI_TRIGGER_NOW);
    BoolM1D timeout = VI.Wait  (pinb1c12);
    invVA = VI.ReadMeasureAverage  (pinb1c12, FloatM1D (pinb1c12.GetNumPins(), 123456789.0));
    CHECK(invVA == 123456789.0);
    // Read samples after timeout
    VI.ClearMeasurements (pinb1c12);
    VI.StartMeasure (pinb1c12, VI_MEASURE_V, 8.0, VI_MEASURE_AVERAGE, 500, 0.005, VI_TRIGGER_NOW);
    timeout = VI.Wait  (pinb1c12);
    invVS = VI.ReadMeasureSamples  (pinb1c12, FloatM2D (pinb1c12.GetNumPins(), 500, 123456789.0));
    VI.SetDebugTrace (0);
    CHECK(invVS == 123456789.0);
}

TEST(MeasureAndRead)
{   // Differental but equivalient measure APIs.
    UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
    UTL_DELAY_MANAGER& myDM = *UTLDelayManager;
    PinML pinb1c12   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    PinM  pinb1c12M  = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
#ifdef DO_BOARD_2_TESTS
    PinML pinb2c12   = "pinb2c12";      // channels 1 and 2 of second board, connects with analog 1 and 3 respectively.                
    PinML pinsb12c12 = "pinsb12c12";    // channels 1 and 2 on both boards.                                          
#endif // DO_BOARD_2_TESTS
    VI.SetDebugTrace (TRACE_MODE);
    if (TRACE_MODE)
        printf ("\n--- MeasureAndRead ---\n\n");

    VI.SetTimeout   (2.0);
    VI.ForceV (pinb1c12, 5.0);
#ifdef DO_BOARD_2_TESTS
    VI.ForceV (pinb2c12,10.0);
#endif // DO_BOARD_2_TESTS
    VI.Gate (pinb1c12, VI_GATE_ON);
#ifdef DO_BOARD_2_TESTS
    VI.Gate (pinb2c12, VI_GATE_ON);
#endif // DO_BOARD_2_TESTS

    VI.SetMeasureDelay (pinb1c12, 0.00005);
    VI.SetMeasureSamples (pinb1c12, 2000);
    myDM.Wait(0.2);

    FloatM1D measVA = VI.MeasureVAverage     (pinb1c12, FloatM1D (pinb1c12.GetNumPins(), 5.0));
    FloatM2D measVS = VI.MeasureVSamples     (pinb1c12, FloatM2D (pinb1c12.GetNumPins(), 2000, 5.0));
    FloatM1D measIA = VI.MeasureIAverage     (pinb1c12, FloatM1D (pinb1c12.GetNumPins(), 0.0));
    FloatM2D measIS = VI.MeasureISamples     (pinb1c12, FloatM2D (pinb1c12.GetNumPins(), 2000, 0.0));
    CHECK(measVA > (5.0 - VOLTAGE_EPSILON) && measVA < 5.0 + VOLTAGE_EPSILON);
    CHECK(measVS > (5.0 - VOLTAGE_EPSILON) && measVS < 5.0 + VOLTAGE_EPSILON);
    CHECK(measIA > (0.0 - VOLTAGE_EPSILON) && measIA < 0.0 + VOLTAGE_EPSILON);
    CHECK(measIS > (0.0 - VOLTAGE_EPSILON) && measIS < 0.0 + VOLTAGE_EPSILON);

    VI.StartMeasure (pinb1c12, VI_MEASURE_V, 0.0005, VI_MEASURE_AVERAGE, 2, 0.0005, VI_TRIGGER_NOW);
    measVA = VI.ReadMeasureAverage  (pinb1c12, FloatM1D (pinb1c12.GetNumPins(), 5.0));
#ifdef DO_BOARD_2_TESTS
    VI.ClearMeasurements (pinsb12c12);
    VI.StartMeasure (pinsb12c12, VI_MEASURE_V, 0.0005, VI_MEASURE_AVERAGE, 2, 0.0005, VI_TRIGGER_NOW);
    FloatM measG = VI.ReadMeasureGanged   (pinsb12c12, 15.0);
#endif // DO_BOARD_2_TESTS
    VI.StartMeasure (pinb1c12, VI_MEASURE_V, 0.0005, VI_MEASURE_AVERAGE, 2, 0.0005, VI_TRIGGER_NOW);
    measVS = VI.ReadMeasureSamples  (pinb1c12, FloatM2D (pinb1c12.GetNumPins(), 2, 5.0));
    VI.StartMeasure (pinb1c12, VI_MEASURE_V, 0.0005, VI_MEASURE_AVERAGE, 2, 0.0005, VI_TRIGGER_NOW);
    myDM.Wait(0.1);
    UnsignedM1D measCount = VI.ReadMeasureCount (pinb1c12, UnsignedM1D (pinb1c12.GetNumPins(), 4));
        CHECK(measVA > ( 5.0 - VOLTAGE_EPSILON) && measVA <  5.0 + VOLTAGE_EPSILON);
        CHECK(measVS > ( 5.0 - VOLTAGE_EPSILON) && measVS <  5.0 + VOLTAGE_EPSILON);
#ifdef DO_BOARD_2_TESTS
        CHECK(measG  > (15.0 - VOLTAGE_EPSILON) && measG  < 15.0 + VOLTAGE_EPSILON);
#endif // DO_BOARD_2_TESTS
        CHECK(measCount == 4);

    VI.ClearMeasurements (pinb1c12);
    UnsignedM measCountM = VI.ReadMeasureCount (pinb1c12M, 4);
    CHECK(measCountM == 4);

    VI.Gate (pinb1c12, VI_GATE_OFF_LOZ);
#ifdef DO_BOARD_2_TESTS
    VI.Gate (pinb2c12, VI_GATE_OFF_LOZ);
#endif // DO_BOARD_2_TESTS

    VI.SetDebugTrace (0);
}

TEST(ClampsAndAlarms)
{   // Measure and verify clamp alarms.
    UTL_DELAY_MANAGER* UTLDelayManager = UTL_DELAY_MANAGER::GetDelayManager();
    UTL_DELAY_MANAGER& myDM = *UTLDelayManager;
    PinML pinb1c12   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    PinML pinb1c34   = "pinb1c34";      // channels 3 and 4 of first board, do not have connections to analog bus.     
    VI.SetDebugTrace (TRACE_MODE);
    if (TRACE_MODE)
        printf ("\n--- ClampsAndAlarms ---\n\n");

    VI.ForceI (pinb1c12,  0.04);
    VI.ForceI (pinb1c34, -0.04);
    VI.Gate (pinb1c12, VI_GATE_ON);
    VI.Gate (pinb1c34, VI_GATE_ON);
    myDM.Wait(0.2);
    VIAlarmsM1D alarmPlus  = VI.ReadAlarms (pinb1c12);
    VIAlarmsM1D alarmMinus = VI.ReadAlarms (pinb1c34);
    if (UsingTester())
    {
        CHECK(alarmPlus  == VI_ALARM_CLAMP_MAX);
        CHECK(alarmMinus == VI_ALARM_CLAMP_MIN);
    }

    VI.ForceV (pinb1c12,  0.8);
    VI.ForceV (pinb1c34, -0.8);
    myDM.Wait(0.2);
    alarmPlus  = VI.ReadAlarms (pinb1c12);
    alarmMinus = VI.ReadAlarms (pinb1c34);
    CHECK(alarmPlus  == VI_ALARM_NONE);
    CHECK(alarmMinus == VI_ALARM_NONE);

    VI.Gate (pinb1c12, VI_GATE_OFF_LOZ);
    VI.Gate (pinb1c34, VI_GATE_OFF_LOZ);
    VI.SetDebugTrace (0);
}

#ifdef RIPPLE
TEST(RippleSetGetM)
{   // Rails are not configuratable in OVI.
    PinM pinb1c12   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    VI.SetDebugTrace (TRACE_MODE);
    if (TRACE_MODE)
        printf ("\n--- RippleSetGetM ---\n\n");

    // Initial
    VIRippleConnectPathM path = VI.GetRippleConnectPath (pinb1c12);
    VIRippleModeM        mode = VI.GetRippleConnectMode (pinb1c12);
    FloatM               gain = VI.GetRippleGain        (pinb1c12);
    CHECK (path == VI_RIPPLE_DISCONNECTED);
    CHECK (mode == VI_RIPPLE_NONINVERTED);
    CHECK (gain == 1.6);
    // Ripple Execute
    VI.ConnectRipple    (pinb1c12, VI_RIPPLE_TO_DUT, VI_RIPPLE_INVERTED);
    VI.SetRippleGain    (pinb1c12, 1.6);
    path = VI.GetRippleConnectPath (pinb1c12);
    mode = VI.GetRippleConnectMode (pinb1c12);
    gain = VI.GetRippleGain        (pinb1c12);
    CHECK (path == VI_RIPPLE_TO_DUT);
    CHECK (mode == VI_RIPPLE_INVERTED);
    CHECK (gain == 1.6);

    VI.DisconnectRipple (pinb1c12);
//    VI.SetRippleGain    (pinb1c12, 1.7);
    path = VI.GetRippleConnectPath (pinb1c12);
    mode = VI.GetRippleConnectMode (pinb1c12);
    gain = VI.GetRippleGain        (pinb1c12);
    CHECK (path == VI_RIPPLE_DISCONNECTED);
    CHECK (mode == VI_RIPPLE_NONINVERTED);
    CHECK (gain == 1.6);

    VI.SetDebugTrace (0);
}
#endif // ifdef RIPPLE

#ifdef RIPPLE
TEST(RippleSetGetML)
{   // Rails are not configuratable in HCOVI.
    PinML pinb1c12   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    VI.SetDebugTrace (TRACE_MODE);
    if (TRACE_MODE)
        printf ("\n--- RippleSetGetML ---\n\n");

    // Initial
    VIRippleConnectPathM1D path = VI.GetRippleConnectPath (pinb1c12);
    VIRippleModeM1D        mode = VI.GetRippleConnectMode (pinb1c12);
    FloatM1D               gain = VI.GetRippleGain        (pinb1c12);
    CHECK (path == VI_RIPPLE_DISCONNECTED);
    CHECK (mode == VI_RIPPLE_NONINVERTED);
    CHECK (gain == 1.6);
    // Ripple Execute
    VI.ConnectRipple    (pinb1c12, VI_RIPPLE_TO_DUT, VI_RIPPLE_INVERTED);
    VI.SetRippleGain    (pinb1c12, 1.6);
    path = VI.GetRippleConnectPath (pinb1c12);
    mode = VI.GetRippleConnectMode (pinb1c12);
    gain = VI.GetRippleGain        (pinb1c12);
    CHECK (path == VI_RIPPLE_TO_DUT);
    CHECK (mode == VI_RIPPLE_INVERTED);
    CHECK (gain == 1.6);

    VI.DisconnectRipple (pinb1c12);
//    VI.SetRippleGain    (pinb1c12, 1.7);
    path = VI.GetRippleConnectPath (pinb1c12);
    mode = VI.GetRippleConnectMode (pinb1c12);
    gain = VI.GetRippleGain        (pinb1c12);
    CHECK (path == VI_RIPPLE_DISCONNECTED);
    CHECK (mode == VI_RIPPLE_NONINVERTED);
    CHECK (gain == 1.6);

    VI.SetDebugTrace (0);
}
#endif //ifdef RIPPLE

TEST(CompensationSetGetM)
{   // Test compenasation by measuring a ramp.
    PinM pinb1c12   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    VI.SetDebugTrace (TRACE_MODE);
    if (TRACE_MODE)
        printf ("\n--- CompensationSetGetM ---\n\n");

    // Initial
    VICompensationTypeM   type   = VI.GetCompensationVType  (pinb1c12);
    FloatM                vcLoad = VI.GetCompensationVCload (pinb1c12);
    CHECK (type == VI_COMP_MIN_OVERSHOOT);
    CHECK (vcLoad == 0.0);
    // Default
    VI.SetDefaultBandwidth (pinb1c12);
    type   = VI.GetCompensationVType  (pinb1c12);
    vcLoad = VI.GetCompensationVCload (pinb1c12);
    CHECK (type == VI_COMP_MIN_OVERSHOOT);
    CHECK (vcLoad == 0.0);
    // Set
    VI.SetBandwidthV (pinb1c12, VI_COMP_MIN_SETTLING_TIME, 0.0003);
    type   = VI.GetCompensationVType  (pinb1c12);
    vcLoad = VI.GetCompensationVCload (pinb1c12);
    CHECK (type == VI_COMP_MIN_SETTLING_TIME);
    CHECK (vcLoad == 0.0003);
    // Force
    VI.ForceV (pinb1c12, 3.2,  13.0);
    type   = VI.GetCompensationVType  (pinb1c12);
    vcLoad = VI.GetCompensationVCload (pinb1c12);
    CHECK (type == VI_COMP_MIN_SETTLING_TIME);
    CHECK (vcLoad == 0.0003);
    // Set Again
    VI.SetBandwidthV (pinb1c12, VI_COMP_MIN_OVERSHOOT, 0.0003);
    type   = VI.GetCompensationVType    (pinb1c12);
    vcLoad = VI.GetCompensationVCload (pinb1c12);
    CHECK (type == VI_COMP_MIN_OVERSHOOT);
    CHECK (vcLoad == 0.0003);
    // Default
    VI.SetDefaultBandwidth (pinb1c12);
    type   = VI.GetCompensationVType  (pinb1c12);
    vcLoad = VI.GetCompensationVCload (pinb1c12);
    CHECK (type == VI_COMP_MIN_OVERSHOOT);
    CHECK (vcLoad == 0.0003);

    VI.SetDebugTrace (0);
}

TEST(CompensationSetGetML)
{   // Test compenasation by measuring a ramp.
    PinML pinb1c12   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    VI.SetDebugTrace (TRACE_MODE);
    if (TRACE_MODE)
        printf ("\n--- CompensationSetGetML ---\n\n");

    // Initial
    VICompensationTypeM1D   type   = VI.GetCompensationVType  (pinb1c12);
    FloatM1D                vcLoad = VI.GetCompensationVCload (pinb1c12);
    CHECK (type == VI_COMP_MIN_OVERSHOOT);
    CHECK (vcLoad == 0.0003);   // Previous Test
    // Default
    VI.SetDefaultBandwidth (pinb1c12);
    type   = VI.GetCompensationVType  (pinb1c12);
    vcLoad = VI.GetCompensationVCload (pinb1c12);
    CHECK (type == VI_COMP_MIN_OVERSHOOT);
    CHECK (vcLoad == 0.0003);
    // Set
    VI.SetBandwidthV (pinb1c12, VI_COMP_MIN_SETTLING_TIME, 0.0003);
    type   = VI.GetCompensationVType  (pinb1c12);
    vcLoad = VI.GetCompensationVCload (pinb1c12);
    CHECK (type == VI_COMP_MIN_SETTLING_TIME);
    CHECK (vcLoad == 0.0003);
    // Force
    VI.ForceV (pinb1c12, 3.2,  13.0);
    type   = VI.GetCompensationVType  (pinb1c12);
    vcLoad = VI.GetCompensationVCload (pinb1c12);
    CHECK (type == VI_COMP_MIN_SETTLING_TIME);
    CHECK (vcLoad == 0.0003);
    // Set Again
    VI.SetBandwidthV (pinb1c12, VI_COMP_MIN_OVERSHOOT, 0.0003);
    type   = VI.GetCompensationVType    (pinb1c12);
    vcLoad = VI.GetCompensationVCload (pinb1c12);
    CHECK (type == VI_COMP_MIN_OVERSHOOT);
    CHECK (vcLoad == 0.0003);
    // Default
    VI.SetDefaultBandwidth (pinb1c12);
    type   = VI.GetCompensationVType  (pinb1c12);
    vcLoad = VI.GetCompensationVCload (pinb1c12);
    CHECK (type == VI_COMP_MIN_OVERSHOOT);
    CHECK (vcLoad == 0.0003);

    VI.SetDebugTrace (0);
}

TEST(RailsSetGetM)
{   // Rails are not configuratable in HCOVI.
    PinM pinb1c12   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    VI.SetDebugTrace (TRACE_MODE);
    if (TRACE_MODE)
        printf ("\n--- RailsSetGetM ---\n\n");
    // Initial
    FloatM railMin = VI.GetRailVmin (pinb1c12);
    FloatM railMax = VI.GetRailVmax (pinb1c12);
    CHECK(railMin == -20);
    CHECK(railMax ==  20);
    // Set
    VI.SetRailsV (pinb1c12, 20, -20);
    railMin = VI.GetRailVmin (pinb1c12);
    railMax = VI.GetRailVmax (pinb1c12);
    CHECK(railMin == -20);
    CHECK(railMax ==  20);
    // Set wrong
    VI.SetRailsV (pinb1c12, 44, -32);
    railMin = VI.GetRailVmin (pinb1c12);
    railMax = VI.GetRailVmax (pinb1c12);
    CHECK(railMin == -20);
    CHECK(railMax ==  20);
    VI.SetDebugTrace (0);
}

TEST(RailsSetGetML)
{   // Rails are not configuratable in HCOVI.
    PinML pinb1c12   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    VI.SetDebugTrace (TRACE_MODE);
    if (TRACE_MODE)
        printf ("\n--- RailsSetGetML ---\n\n");
    // Initial
    FloatM1D railMin = VI.GetRailVmin (pinb1c12);
    FloatM1D railMax = VI.GetRailVmax (pinb1c12);
    CHECK(railMin == -20);
    CHECK(railMax ==  20);
    // Set
    VI.SetRailsV (pinb1c12, 20, -20);
    railMin = VI.GetRailVmin (pinb1c12);
    railMax = VI.GetRailVmax (pinb1c12);
    CHECK(railMin == -20);
    CHECK(railMax ==  20);
    // Set wrong
    VI.SetRailsV (pinb1c12, 44, -32);
    railMin = VI.GetRailVmin (pinb1c12);
    railMax = VI.GetRailVmax (pinb1c12);
    CHECK(railMin == -20);
    CHECK(railMax ==  20);
    VI.SetDebugTrace (0);
}

#endif
