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
#include "UnisonDriver.h"
#include <utl_PinML.h>
#include <unit_test/LtxUtso.h>

//#include "/vobs/idrivers/vi/apps/VI.h"
//#include "UTLErrorHandler.hxx"
//#include "dev/UTLDelayManager.h"
//#include "dev/UTLDriverManager.h"
//#include "dev/UTLDriver.h"

//StiDrivers
#include "Hcovi/HcoviIDriver.h"



namespace {
  bool PrepSyncTable(const char *Name) {
    bool ret = false;
    BaseSymbol *symb = TR_FindSymbol(Name);
    if (symb != NULL) 
      ret = ((EVO_SyncReference *) symb) -> Execute();
    return ret;
  }

  // dump helper to debug on tester
  bool isDebug() {
    static bool debug = !!::getenv("HCOVI_DEBUG");
    return debug;
  }

  void DumpDebug0(std::string const &str) {
    if (isDebug()) {
      static char const padding[] = "********************";
      // : "----------");
      std::cout << "\n" << padding << " " << str << " " << padding << std::endl;
    }
  }
  void DumpDebug1ML(std::string const &str) {
    if (isDebug()) {
      static char const padding[] = "----------";
      std::cout << padding << " " << str << " PinML " << padding << std::endl;
    }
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
    DumpDebug0("Initialize");

    PinML pinb1c12   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    CHECK(pinb1c12.Valid());

    // initialize
    VI.Initialize (pinb1c12);

     // check Initialization values
    FloatM1D        voltage = VI.GetConfigV (pinb1c12);
    FloatM1D        current = VI.GetConfigI (pinb1c12);

    // mode should be VI_CONFIG_CONTINUOUS; only supported mode for HCOVI
    CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pinb1c12));
    // accuracy should be VI_ACCURACY_HIGH; only supported mode for HCOVI
    CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pinb1c12));
    CHECK_EQUAL(1.0, VI.GetTimeout());
    CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod());
    CHECK_CLOSE(UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pinb1c12), 0.00000001);
    CHECK_EQUAL(VI_FILTER_BYPASS, VI.GetMeasureFilterType(pinb1c12));
    CHECK_CLOSE(5.04e-6, VI.GetMeasureDelay(pinb1c12), 0.00000001);
    CHECK_EQUAL(1, VI.GetMeasureSamples(pinb1c12));
    CHECK_EQUAL(VI_SWITCH_AUTO, VI.GetSwitchMode(pinb1c12));
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pinb1c12));
    CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pinb1c12));
    CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pinb1c12, VI_TRIGGER_START));
    CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(pinb1c12, VI_TRIGGER_STEP));
    CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pinb1c12));
    CHECK_CLOSE(0.0, VI.GetCompensationVCload(pinb1c12), 0.0000001);
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pinb1c12));
    CHECK_CLOSE(-1.0, VI.GetClampImin(pinb1c12), 1e-9);
    CHECK_CLOSE( 1.0, VI.GetClampImax(pinb1c12), 1e-9);
    CHECK_CLOSE(-8.0, VI.GetClampVmin(pinb1c12), 1e-9);
    CHECK_CLOSE( 8.0, VI.GetClampVmax(pinb1c12), 1e-9);
}


TEST(Config)
{ 
    DumpDebug0("Config");

    PinML hcoviPinML   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    CHECK(hcoviPinML.Valid());

    // set config (4 parameters)
    VI.SetConfig(hcoviPinML, 5.0, 0.5, VI_CONFIG_CONTINUOUS);

    // check Cache against new values
    CHECK_CLOSE(5.0, VI.GetConfigV(hcoviPinML), 1e-6);
    CHECK_CLOSE(0.5, VI.GetConfigI(hcoviPinML), 1e-6);
    CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(hcoviPinML));

    // set config (3 parameters)
    VI.SetConfig(hcoviPinML, 4.0, 0.4);

    // check Cache against new values
    CHECK_CLOSE(4.0, VI.GetConfigV(hcoviPinML), 1e-6);
    CHECK_CLOSE(0.4, VI.GetConfigI(hcoviPinML), 1e-6);
    CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(hcoviPinML));

    // set config (4 parameters)
    VI.SetConfig(hcoviPinML, 6.0, 0.6, VI_CONFIG_PULSED);

    // check Cache against new values
    CHECK_CLOSE(6.0, VI.GetConfigV(hcoviPinML), 1e-6);
    CHECK_CLOSE(0.6, VI.GetConfigI(hcoviPinML), 1e-6);
    CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(hcoviPinML));
}


TEST(ConfigII)
{ 
    DumpDebug0("Config II");

    PinML hcoviPinML;

    ////////////////////////////////////////////////////////////////////////
    // SetConfig(pin, v, i) should fail if a pin is ganged from Package Tool
    ////////////////////////////////////////////////////////////////////////

    DumpDebug1ML("SetConfig ganged channel - should cause fault");
    hcoviPinML = "hcoviGang2";      
    CHECK(hcoviPinML.Valid());
    VI.SetConfig(hcoviPinML, 5.0, 5.0);

    DumpDebug1ML("SetConfig ganged channel - should cause fault");
    hcoviPinML = "hcoviGang3A";      
    CHECK(hcoviPinML.Valid());
    VI.SetConfig(hcoviPinML, 5.0, 5.0);

    DumpDebug1ML("SetConfig ganged channel - should cause fault");
    hcoviPinML = "hcoviGang4A";      
    CHECK(hcoviPinML.Valid());
    VI.SetConfig(hcoviPinML, 5.0, 5.0);

    DumpDebug1ML("SetConfig ganged channel - should cause fault");
    hcoviPinML = "hcoviGang5";      
    CHECK(hcoviPinML.Valid());
    VI.SetConfig(hcoviPinML, 5.0, 5.0);

    DumpDebug1ML("SetConfig ganged channel - should cause fault");
    hcoviPinML = "hcoviGang6";      
    CHECK(hcoviPinML.Valid());
    VI.SetConfig(hcoviPinML, 5.0, 5.0);

    DumpDebug1ML("SetConfig ganged channel - should cause fault");
    hcoviPinML = "hcoviGang7";      
    CHECK(hcoviPinML.Valid());
    VI.SetConfig(hcoviPinML, 5.0, 5.0);

    DumpDebug1ML("SetConfig ganged channel - should cause fault");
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
    CHECK_EQUAL(2, GetNumParallelChannels(hcoviPinML));
    CHECK_CLOSE(-2.0, min, 0.001);
    CHECK_CLOSE( 2.0, max, 0.001);
    
    // separate ganged channels
    VI.SetConfigIndependent(hcoviPinML);
    CHECK_EQUAL(1, GetNumParallelChannels(hcoviPinML));
    VI.GetConstraints(hcoviPinML, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(-1.0, min, 0.001);
    CHECK_CLOSE( 1.0, max, 0.001);

	///////////////////////////////////
	//	test added for SPR 158484
	///////////////////////////////////
	//
	Sites backup = ActiveSites;

    // ganging two channels together
    VI.SetConfig(hcoviPinML, 5.0, 2.0);
    
	//	deactivate SITE2
	RunTime.SetActiveSites(SITE_1);

    // separate ganged channels	with SITE2 deactivated
    VI.SetConfigIndependent(hcoviPinML);

    // ganging two channels together with only SITE2 active
	RunTime.SetActiveSites(SITE_2);
    VI.SetConfig(hcoviPinML, 5.0, 2.0);
    
    // separate ganged channels
    VI.SetConfigIndependent(hcoviPinML);

	RunTime.SetActiveSites(backup);
	//
	///////////////////////////////////
	//	above test added for SPR 158484
	///////////////////////////////////

    ////////////////////////////////////////////////////////
    // Attempt to gang slave channel as master channel
    ///////////////////////////////////////////////////////
    hcoviPinML = "hcoviChan2";
    CHECK(hcoviPinML.Valid());

    DumpDebug1ML("SetConfig attempting to gang channels using slave pin should cause fault");
    VI.SetConfig(hcoviPinML, 5.0, 2.0);

    ////////////////////////////////////////////////////////
    // Attempt to gang channels beyond their capacity
    ///////////////////////////////////////////////////////
    hcoviPinML = "hcoviChan3";
    CHECK(hcoviPinML.Valid());

    DumpDebug1ML("SetConfig attempting to gang channels over the limit should cause fault");
    VI.SetConfig(hcoviPinML, 5.0, 3.0);
    

    ////////////////////////////////////////////////////////
    // Attempt to gang channels which are ganged already
    ///////////////////////////////////////////////////////
    PinML hcoviPin5ML = "hcoviChan5";
    CHECK(hcoviPin5ML.Valid());
    PinML hcoviPin7ML = "hcoviChan7";
    CHECK(hcoviPin7ML.Valid());
    VI.SetConfig(hcoviPin7ML, 5.0, 2.0);    // gang channels 7 & 8

    CHECK_EQUAL(2, GetNumParallelChannels(hcoviPin7ML));
    VI.GetConstraints(hcoviPin7ML, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(-2.0, min, 0.001);
    CHECK_CLOSE( 2.0, max, 0.001);

    DumpDebug1ML("SetConfig attempting to gang unavailable channels should cause fault");
    VI.SetConfig(hcoviPin5ML, 5.0, 3.0);   // attempt to gang 5, 6 & 7

    VI.SetConfigIndependent(hcoviPin7ML);

    ///////////////////////////////////////////////////////
    PinML hcoviPin1ML ("hcoviChan1");
    PinML hcoviPin3ML ("hcoviChan3");
    VI.SetConfigIndependent(hcoviPin1ML);
    VI.SetConfigIndependent(hcoviPin3ML);

    // Checking the case, if the same channels are ganged  
    //  should not be runtime error
    VI.SetConfig(hcoviPin1ML, 8 V, 2 A, VI_CONFIG_CONTINUOUS);
    // shouldn't cause runtime error; SPR 148391
    VI.SetConfig(hcoviPin1ML, 8 V, 2 A, VI_CONFIG_CONTINUOUS); 
    //Cause runtime error - Required channels for ganging are not available
    VI.SetConfig(hcoviPin1ML, 8 V, 4 A, VI_CONFIG_CONTINUOUS); // 
    
    VI.SetConfigIndependent(hcoviPin1ML);
    VI.SetConfig(hcoviPin1ML, 8 V, 4 A, VI_CONFIG_CONTINUOUS); // Ganging 4 channels  (1-4)
    //cause runtime error because channels 3-4 are busy
    VI.SetConfig(hcoviPin3ML, 8 V, 2 A, VI_CONFIG_CONTINUOUS); // 

     // Ganging two different groups of pins: 1-2 and 3-4
    VI.SetConfigIndependent(hcoviPin1ML);
    // shouldn't cause runtime error SPR 148391
    VI.SetConfig(hcoviPin1ML, 8 V, 2 A, VI_CONFIG_CONTINUOUS); 
    VI.SetConfig(hcoviPin1ML, 8 V, 2 A, VI_CONFIG_CONTINUOUS); 
    VI.SetConfig(hcoviPin3ML, 8 V, 2 A, VI_CONFIG_CONTINUOUS); 
    VI.SetConfig(hcoviPin3ML, 8 V, 2 A, VI_CONFIG_CONTINUOUS); 

    VI.SetConfigIndependent(hcoviPin1ML);
    VI.SetConfigIndependent(hcoviPin3ML);

}

// Analog pins are one-based
TEST(AnalogPinBase)
{
  int pinIdx(0);
  int adapterChanExpect[2][2] = { {1, 3}, {5, 7} };
  PinM pin("pinb1c12");
  IntM chans(pin.GetSlotChannel());
  CHECK_EQUAL(adapterChanExpect[pinIdx][0], chans[SITE_1]);
  CHECK_EQUAL(adapterChanExpect[pinIdx][1], chans[SITE_2]);
  std::cout << "HCOVI GetSlotChannel, PinM: chans: " << chans[SITE_1] << ", " << chans[SITE_2] << std::endl;

  PinML pins("pinb1c12+pinb1c34");
  for (PinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr, ++pinIdx) {
    PinM pin(*pItr);
    IntM chans(pin.GetSlotChannel());
    CHECK_EQUAL(adapterChanExpect[pinIdx][0], chans[SITE_1]);
    CHECK_EQUAL(adapterChanExpect[pinIdx][1], chans[SITE_2]);
    std::cout << "HCOVI GetSlotChannel, PinML: chans: " << chans[SITE_1] << ", " << chans[SITE_2] << std::endl;
  }

  int chanExpects[4] = {1, 3, 5, 7};
  utl_IPinML ipins = UTL_GetInternalPinML(pins);
  ipins.DisableInvalidPins();
  utl_IPinMLIter ipinItr;
  int chanId(0);
  for (ipinItr = ipins.Begin(); !ipinItr.End(); ++ipinItr, ++chanId) {
    int chan = (*ipinItr).GetBoardChannel();
    CHECK_EQUAL(chanExpects[chanId], chan);
    std::cout << "HCOVI GetBoardChannel, IPinML: chan = " << chan << std::endl;
  }
}

TEST(Connect)
{
    DumpDebug0("Connect");

    PinML hcoviPinML = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    CHECK(hcoviPinML.Valid());

    VI.SetSwitchMode(hcoviPinML, VI_SWITCH_HOT);
    CHECK_EQUAL(VI_SWITCH_HOT, VI.GetSwitchMode(hcoviPinML));

    VI.SetSwitchMode(hcoviPinML, VI_SWITCH_AUTO);
    CHECK_EQUAL(VI_SWITCH_AUTO, VI.GetSwitchMode(hcoviPinML));

    VI.Gate(hcoviPinML, VI_GATE_ON);
    CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(hcoviPinML));

    VI.Gate(hcoviPinML, VI_GATE_OFF_LOZ);
    CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(hcoviPinML));

    VI.Gate(hcoviPinML, VI_GATE_OFF_HIZ);
    CHECK_EQUAL(VI_GATE_OFF_HIZ, VI.GetGateState(hcoviPinML));


    VI.Connect(hcoviPinML, VI_TO_DUT, VI_MODE_LOCAL);

    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(hcoviPinML));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(hcoviPinML));

    VI.Connect(hcoviPinML, VI_TO_DUT, VI_MODE_REMOTE);

    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(hcoviPinML));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectMode(hcoviPinML));

#if 0  // this may be a bug in the legacy driver
    VI.Connect(hcoviPinML, VI_TO_DUT, VI_MODE_REMOTE_HIZ);

    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(hcoviPinML));
    CHECK_EQUAL(VI_MODE_REMOTE_HIZ, VI.GetConnectMode(hcoviPinML));
#endif

    VI.Connect(hcoviPinML, VI_TO_DUT, VI_MODE_VM);

    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(hcoviPinML));
    CHECK_EQUAL(VI_MODE_VM, VI.GetConnectMode(hcoviPinML));

    VI.Disconnect(hcoviPinML);
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(hcoviPinML));

    VI.ConnectDZ(hcoviPinML, VI_MODE_LOCAL);
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectDZMode(hcoviPinML));
    
    VI.ConnectDZ(hcoviPinML, VI_MODE_REMOTE);
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(hcoviPinML));
}


TEST(ConnectMeasureTrigger)
{
    DumpDebug0("ConnectMeasureTrigger");

    CHECK(PrepSyncTable("MySyncTable"));

    PinML hcoviPinML = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    CHECK(hcoviPinML.Valid());

    // connect VI_TRIGGER_START to syncRef
    VI.ConnectMeasureTrigger(hcoviPinML, VI_TRIGGER_START, "MySyncRef1");

    // verify that VI_TRIGGER_START is connected
    CHECK_EQUAL(CONNECT_ON, VI.GetMeasureTriggerConnectState(hcoviPinML, VI_TRIGGER_START));
    CHECK_EQUAL("MySyncRef1", VI.GetMeasureTriggerSyncRef(hcoviPinML, VI_TRIGGER_START));

    // verify that VI_TRIGGER_STEP is NOT connected
    CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(hcoviPinML, VI_TRIGGER_STEP));
    CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(hcoviPinML, VI_TRIGGER_STEP));

    // disconnect VI_TRIGGER_START
    VI.DisconnectMeasureTrigger(hcoviPinML, VI_TRIGGER_START);

    // verify that VI_TRIGGER_START is disconnected
    CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(hcoviPinML, VI_TRIGGER_START));
    CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(hcoviPinML, VI_TRIGGER_START));

    // verify that VI_TRIGGER_STEP is still NOT connected
    CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(hcoviPinML, VI_TRIGGER_STEP));
    CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(hcoviPinML, VI_TRIGGER_STEP));

    // connect  VI_TRIGGER_STEP to syncref
    VI.ConnectMeasureTrigger(hcoviPinML, VI_TRIGGER_STEP, "MySyncRef1");

    // verify that VI_TRIGGER_STEP is connected
    CHECK_EQUAL(CONNECT_ON, VI.GetMeasureTriggerConnectState(hcoviPinML, VI_TRIGGER_STEP));
    CHECK_EQUAL("MySyncRef1", VI.GetMeasureTriggerSyncRef(hcoviPinML, VI_TRIGGER_STEP));

    // verify that VI_TRIGGER_START is NOT connected
    CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(hcoviPinML, VI_TRIGGER_START));
    CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(hcoviPinML, VI_TRIGGER_START));

    // disconnect VI_TRIGGER_STEP
    VI.DisconnectMeasureTrigger(hcoviPinML, VI_TRIGGER_STEP);

    // verify that VI_TRIGGER_STEP is disconnected
    CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(hcoviPinML, VI_TRIGGER_STEP));
    CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(hcoviPinML, VI_TRIGGER_STEP));

    // verify that VI_TRIGGER_START is still NOT connected
    CHECK_EQUAL(CONNECT_OFF, VI.GetMeasureTriggerConnectState(hcoviPinML, VI_TRIGGER_START));
    CHECK_EQUAL("", VI.GetMeasureTriggerSyncRef(hcoviPinML, VI_TRIGGER_START));
}

TEST (Clamps)
{
    DumpDebug0("Clamps");

    PinML hcoviPinML   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    CHECK(hcoviPinML.Valid());

    int   numPins = hcoviPinML.GetNumPins();

    // NOTE 1:    current clamps are independent of measure current range
    // NOTE 2:    current clamps are only enabled in force voltage mode only

    // set clamps I
    VI.SetClampsI(hcoviPinML, FloatM1D(numPins, 1.0));
    CHECK_CLOSE( 1.0, VI.GetClampImax(hcoviPinML), 1e-9);
    CHECK_CLOSE(-1.0, VI.GetClampImin(hcoviPinML), 1e-9);

    // set clamps I
    VI.SetClampsI(hcoviPinML, FloatM1D(numPins, 0.9), FloatM1D(numPins, -0.8));
    CHECK_CLOSE( 0.9, VI.GetClampImax(hcoviPinML), 1e-9);
    CHECK_CLOSE(-0.8, VI.GetClampImin(hcoviPinML), 1e-9);
    
    // TODO: need to add test for SetClampsI() when in FI mode; should fault
}

TEST (Compensation)
{
    DumpDebug0("Compensation");

    PinML hcoviPinML   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    CHECK(hcoviPinML.Valid());

    int                    numPins = hcoviPinML.GetNumPins();

    // set default
    VI.SetDefaultBandwidth(hcoviPinML);
    CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(hcoviPinML));  // should be _OVERSHOOT; RISE_TIME not supported in hcove
    CHECK_CLOSE(0.0, VI.GetCompensationVCload(hcoviPinML), 1e-9);

    // set compensation
    VI.SetBandwidthV(hcoviPinML, VICompensationTypeM1D(numPins, VI_COMP_MIN_OVERSHOOT), FloatM1D(numPins,500e-6));

    // Check Cache for new values
    CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(hcoviPinML));
    CHECK_CLOSE(500e-6, VI.GetCompensationVCload(hcoviPinML), 1e-9);

    // set compensation
    VI.SetBandwidthV(hcoviPinML, VICompensationTypeM1D(numPins, VI_COMP_MIN_RISE_TIME), FloatM1D(numPins,400e-6));
    
    // Check Cache for new values
    CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(hcoviPinML));  // should be _OVERSHOOT; RISE_TIME not supported in hcove
    CHECK_CLOSE(400e-6, VI.GetCompensationVCload(hcoviPinML), 1e-9);

    FloatM1D   t1   (numPins, 0.0);
    FloatM1D   t2   (numPins, 0.0);
    FloatM1D   gain (numPins, 0.0);

    // set compensation
    VI.SetBandwidthFactors(hcoviPinML, t1, FloatM1D(numPins, 3.76e-6), FloatM1D(numPins, 5120));

    // Check Cache for new values
    VI.GetBandwidthFactors(hcoviPinML, t1, t2, gain);
    CHECK_CLOSE(0.0,     t1, 1e-12);  // not used in hcovi
    CHECK_CLOSE(3.76e-6, t2, 1e-12);
    CHECK_CLOSE(5120.0, gain, 1e-12);
    
    // set compensation
    VI.SetBandwidthFactors(hcoviPinML, t1, FloatM1D(numPins, 3.77e-6), FloatM1D(numPins, 5121));

    // Check Cache for new values
    VI.GetBandwidthFactors(hcoviPinML, t1, t2, gain);
    CHECK_CLOSE(0.0,     t1, 1e-12);  // not used in hcovi
    CHECK_CLOSE(3.77e-6, t2, 1e-12);
    CHECK_CLOSE(5121.0, gain, 1e-12);

    // set it back to default
    VI.SetDefaultBandwidth(hcoviPinML);
    CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(hcoviPinML));  // should be _OVERSHOOT; RISE_TIME not supported in hcove
    CHECK_CLOSE(0.0, VI.GetCompensationVCload(hcoviPinML), 1e-9);
}


TEST (ForceV)
{
    DumpDebug0("ForceV");
    
    PinML hcoviPinML   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    CHECK(hcoviPinML.Valid());

    // just set force voltage and driver should auto range
    VI.ForceV(hcoviPinML, 1.0);
    CHECK_CLOSE(1.0, VI.GetForceV(hcoviPinML),      1e-9);
    CHECK_CLOSE(4.0, VI.GetForceVRange(hcoviPinML), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(hcoviPinML));

    VI.ForceV(hcoviPinML, 2.0);
    CHECK_CLOSE(2.0, VI.GetForceV(hcoviPinML),      1e-9);
    CHECK_CLOSE(4.0, VI.GetForceVRange(hcoviPinML), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(hcoviPinML));

    VI.ForceV(hcoviPinML, 4.0);
    CHECK_CLOSE(4.0, VI.GetForceV(hcoviPinML),      1e-9);
    CHECK_CLOSE(4.0, VI.GetForceVRange(hcoviPinML), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(hcoviPinML));

    VI.ForceV(hcoviPinML, 8.0);
    CHECK_CLOSE(8.0, VI.GetForceV(hcoviPinML),      1e-9);
    CHECK_CLOSE(8.0, VI.GetForceVRange(hcoviPinML), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(hcoviPinML));
    
    VI.ForceV(hcoviPinML, -5.0);
    CHECK_CLOSE(-5.0, VI.GetForceV(hcoviPinML),     1e-9);
    CHECK_CLOSE(8.0, VI.GetForceVRange(hcoviPinML), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(hcoviPinML));

    VI.ForceV(hcoviPinML, -8.0);
    CHECK_CLOSE(-8.0, VI.GetForceV(hcoviPinML),     1e-9);
    CHECK_CLOSE(8.0, VI.GetForceVRange(hcoviPinML), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(hcoviPinML));


    // specify force voltage and voltage range
    VI.ForceV(hcoviPinML, 1.0, 8.0);
    CHECK_CLOSE(1.0, VI.GetForceV(hcoviPinML),      1e-9);
    CHECK_CLOSE(8.0, VI.GetForceVRange(hcoviPinML), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(hcoviPinML));

    VI.ForceV(hcoviPinML, 2.0, 8.0);
    CHECK_CLOSE(2.0, VI.GetForceV(hcoviPinML),      1e-9);
    CHECK_CLOSE(8.0, VI.GetForceVRange(hcoviPinML), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(hcoviPinML));

    VI.ForceV(hcoviPinML, 4.0, 8.0);
    CHECK_CLOSE(4.0, VI.GetForceV(hcoviPinML),      1e-9);
    CHECK_CLOSE(8.0, VI.GetForceVRange(hcoviPinML), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(hcoviPinML));

    VI.ForceV(hcoviPinML, 8.0, 8.0);
    CHECK_CLOSE(8.0, VI.GetForceV(hcoviPinML),      1e-9);
    CHECK_CLOSE(8.0, VI.GetForceVRange(hcoviPinML), 1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(hcoviPinML));

    // force(pins,       type,       forceV,  forceRange, clamps)
    VI.Force(hcoviPinML, VI_FORCE_V, 1.0,     8.0,        1.0);
    CHECK_CLOSE( 1.0, VI.GetForceV(hcoviPinML),      1e-9);
    CHECK_CLOSE( 8.0, VI.GetForceVRange(hcoviPinML), 1e-9);
    CHECK_CLOSE( 1.0, VI.GetClampImax(hcoviPinML),   1e-9);
    CHECK_CLOSE(-1.0, VI.GetClampImin(hcoviPinML),   1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(hcoviPinML));

    // force(pins,       type,       forceValue, forceRange, clampMax, clampMin)
    VI.Force(hcoviPinML, VI_FORCE_V, 0.9,        3.0,        0.8,      -0.7);
    CHECK_CLOSE( 0.9, VI.GetForceV(hcoviPinML),      1e-9);
    CHECK_CLOSE( 4.0, VI.GetForceVRange(hcoviPinML), 1e-9);
    CHECK_CLOSE( 0.8, VI.GetClampImax(hcoviPinML),   1e-9);
    CHECK_CLOSE(-0.7, VI.GetClampImin(hcoviPinML),   1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(hcoviPinML));
    

    // force(pins,       type,       forceValue  forceRange, msrRange,  clampMax, clampMin, forceControl)
    VI.Force(hcoviPinML, VI_FORCE_V, 1.0,        8.0,        1.0,       0.9,      -0.8,     VI_FORCE_APPLY);
    CHECK_CLOSE( 1.0, VI.GetForceV(hcoviPinML),        1e-9);
    CHECK_CLOSE( 8.0, VI.GetForceVRange(hcoviPinML),   1e-9);
    CHECK_CLOSE( 1.0, VI.GetMeasureIRange(hcoviPinML), 1e-9);
    CHECK_CLOSE( 0.9, VI.GetClampImax(hcoviPinML),     1e-9);
    CHECK_CLOSE(-0.8, VI.GetClampImin(hcoviPinML),     1e-9);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(hcoviPinML));
}


TEST (ForceI)
{
    DumpDebug0("ForceI");
    
    PinML hcoviPinML   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    CHECK(hcoviPinML.Valid());

    VI.SetConfig(hcoviPinML, 1.0, 1.0);

    VI.ForceI(hcoviPinML, 1.0);
    CHECK_CLOSE(1.0, VI.GetForceI(hcoviPinML),      1e-9);
    CHECK_CLOSE(1.0, VI.GetForceIRange(hcoviPinML), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(hcoviPinML));

    VI.ForceI(hcoviPinML, 50e-3);
    CHECK_CLOSE(50e-3, VI.GetForceI(hcoviPinML),      1e-9);
    CHECK_CLOSE(50e-3, VI.GetForceIRange(hcoviPinML), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(hcoviPinML));

    VI.ForceI(hcoviPinML, 5e-3);
    CHECK_CLOSE(5e-3, VI.GetForceI(hcoviPinML),      1e-9);
    CHECK_CLOSE(5e-3, VI.GetForceIRange(hcoviPinML), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(hcoviPinML));

    VI.ForceI(hcoviPinML, 500e-6);
    CHECK_CLOSE(500e-6, VI.GetForceI(hcoviPinML),      1e-9);
    CHECK_CLOSE(500e-6, VI.GetForceIRange(hcoviPinML), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(hcoviPinML));

    VI.ForceI(hcoviPinML, 50e-6);
    CHECK_CLOSE(50e-6, VI.GetForceI(hcoviPinML),      1e-9);
    CHECK_CLOSE(50e-6, VI.GetForceIRange(hcoviPinML), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(hcoviPinML));

    VI.ForceI(hcoviPinML, 5e-6);
    CHECK_CLOSE(5e-6, VI.GetForceI(hcoviPinML),      1e-9);
    CHECK_CLOSE(5e-6, VI.GetForceIRange(hcoviPinML), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(hcoviPinML));

    // just set force voltage and driver should auto range
    VI.ForceI(hcoviPinML, 1.0, 1.0);
    CHECK_CLOSE(1.0, VI.GetForceI(hcoviPinML),      1e-9);
    CHECK_CLOSE(1.0, VI.GetForceIRange(hcoviPinML), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(hcoviPinML));

    VI.ForceI(hcoviPinML, 50e-3, 1.0);
    CHECK_CLOSE(50e-3, VI.GetForceI(hcoviPinML),      1e-9);
    CHECK_CLOSE(1.0,   VI.GetForceIRange(hcoviPinML), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(hcoviPinML));

    VI.ForceI(hcoviPinML, 5e-3, 50e-3);
    CHECK_CLOSE( 5e-3, VI.GetForceI(hcoviPinML),      1e-9);
    CHECK_CLOSE(50e-3, VI.GetForceIRange(hcoviPinML), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(hcoviPinML));

    VI.ForceI(hcoviPinML, 500e-6, 5e-3);
    CHECK_CLOSE(500e-6, VI.GetForceI(hcoviPinML),      1e-9);
    CHECK_CLOSE(  5e-3, VI.GetForceIRange(hcoviPinML), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(hcoviPinML));

    VI.ForceI(hcoviPinML, 50e-6, 500e-6);
    CHECK_CLOSE( 50e-6, VI.GetForceI(hcoviPinML),      1e-9);
    CHECK_CLOSE(500e-6, VI.GetForceIRange(hcoviPinML), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(hcoviPinML));

    VI.ForceI(hcoviPinML, 5e-6, 50e-6);
    CHECK_CLOSE( 5e-6, VI.GetForceI(hcoviPinML),      1e-9);
    CHECK_CLOSE(50e-6, VI.GetForceIRange(hcoviPinML), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(hcoviPinML));

    // force(pins,       type,       forceI,  forceRange, clamps)
    VI.Force(hcoviPinML, VI_FORCE_I, 1.0,     1.0,        0.77);
    CHECK_CLOSE(1.0, VI.GetForceI(hcoviPinML), 1e-9);
    CHECK_CLOSE(1.0, VI.GetForceIRange(hcoviPinML), 1e-9);
    CHECK_CLOSE( 0.77, VI.GetClampVmax(hcoviPinML), 1e-9);
    CHECK_CLOSE(-0.77, VI.GetClampVmin(hcoviPinML), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(hcoviPinML));

    // force(pins,       type,       forceValue, forceRange, clampMax, clampMin)
    VI.Force(hcoviPinML, VI_FORCE_I, 0.4,        500e-3,     0.88,     -0.66);
    CHECK_CLOSE(0.4, VI.GetForceI(hcoviPinML), 1e-9);
    CHECK_CLOSE(1, VI.GetForceIRange(hcoviPinML), 1e-9);
    CHECK_CLOSE( 0.88, VI.GetClampVmax(hcoviPinML), 1e-9);
    CHECK_CLOSE(-0.66, VI.GetClampVmin(hcoviPinML), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(hcoviPinML));

    // force(pins,       type,       forceValue, forceRange, clampMax, clampMin)
    VI.Force(hcoviPinML, VI_FORCE_I, 1e-3,        5e-3,     8.0,     -8.0);
    CHECK_CLOSE(1e-3, VI.GetForceI(hcoviPinML), 1e-9);
    CHECK_CLOSE(5e-3, VI.GetForceIRange(hcoviPinML), 1e-9);
    CHECK_CLOSE( 8.0, VI.GetClampVmax(hcoviPinML), 1e-9);
    CHECK_CLOSE(-8.0, VI.GetClampVmin(hcoviPinML), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(hcoviPinML));

    // force(pins,       type,       forceValue  forceRange, msrRange,  clampMax, clampMin, forceControl)
    VI.Force(hcoviPinML, VI_FORCE_I, 5e-3,        50e-3,     1.0,   0.77,     -0.55,     VI_FORCE_APPLY);
    CHECK_CLOSE(5e-3, VI.GetForceI(hcoviPinML), 1e-9);
    CHECK_CLOSE(50e-3, VI.GetForceIRange(hcoviPinML), 1e-9);
    CHECK_CLOSE(1.0, VI.GetMeasureVRange(hcoviPinML), 1e-9);
    CHECK_CLOSE( 0.77, VI.GetClampVmax(hcoviPinML), 1e-9);
    CHECK_CLOSE(-0.55, VI.GetClampVmin(hcoviPinML), 1e-9);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(hcoviPinML));
}


TEST (Measure)
{
    DumpDebug0("Measure");
    
    PinML hcoviPinML   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    CHECK(hcoviPinML.Valid());

    PinML refPinML     = "pinb1c34";
    CHECK(refPinML.Valid());

    int numPins  = hcoviPinML.GetNumPins();

    VI.SetInvalidMeasureValue(hcoviPinML, UTL_FAIL_VALUE);
    CHECK_CLOSE(UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(hcoviPinML), 1e-9);
    VI.SetInvalidMeasureValue(hcoviPinML, 123456789.0);
    CHECK_CLOSE(123456789.0, VI.GetInvalidMeasureValue(hcoviPinML), 1e-9);

    float vRange[]        = { 0.5, 1.0, 2.0, 3.0, 4.0, 5.0, 6.0, 7.0, 8.0};
    float rangeSelected[] = { 1.0, 1.0, 2.0, 4.0, 4.0, 8.0, 8.0, 8.0, 8.0};
    int   numRanges       = sizeof(vRange)/sizeof(float);

    for (int idx = 0; idx < numRanges; idx++)
    {
	VI.SetMeasureVRange(hcoviPinML, vRange[idx]);
	CHECK_CLOSE(rangeSelected[idx], VI.GetMeasureVRange(hcoviPinML), 1e-9);
	
    if (vRange[idx] > 2) continue;  
	VI.SetMeasureVRange(hcoviPinML, -vRange[idx]);
	CHECK_CLOSE(rangeSelected[idx], VI.GetMeasureVRange(hcoviPinML), 1e-9);
    }
    
#if 0  // kjin - revisit after ganging - should just set to available range without fault
    float iRange[]         = { 5e-9, 5e-6, 50e-6, 500e-6, 5e-3, 50e-3, 1, 2};
    float iRangeSelected[] = { 5e-6, 5e-6, 50e-6, 500e-6, 5e-3, 50e-3, 1, 1};
#endif
    
    float iRange[]         = { 50e-6, 500e-6, 5e-3, 50e-3};
    float iRangeSelected[] = { 50e-6, 500e-6, 5e-3, 50e-3};

    numRanges       = sizeof(iRange)/sizeof(float);
    
    VI.ForceV(hcoviPinML, 0);
    for (int idx = 0; idx < numRanges; idx++)
    {
	VI.SetMeasureIRange(hcoviPinML, iRange[idx]);
	CHECK_CLOSE(iRangeSelected[idx], VI.GetMeasureIRange(hcoviPinML), 1e-9);
    }

    VI.SetMeasureSamples(hcoviPinML, 1);
    CHECK_EQUAL(1, VI.GetMeasureSamples(hcoviPinML));
    VI.SetMeasureSamples(hcoviPinML, 100);
    CHECK_EQUAL(100, VI.GetMeasureSamples(hcoviPinML));

    VI.SetMeasureDelay(hcoviPinML, 5.04e-6);
    CHECK_CLOSE(5.04e-6, VI.GetMeasureDelay(hcoviPinML), 1e-9);
    VI.SetMeasureDelay(hcoviPinML, 5e-3);
    CHECK_CLOSE(5e-3, VI.GetMeasureDelay(hcoviPinML), 1e-9);

    VI.SetMeasureFilter(hcoviPinML, VI_FILTER_BYPASS, 50e6);
    CHECK_EQUAL(VI_FILTER_BYPASS, VI.GetMeasureFilterType(hcoviPinML));
    CHECK_CLOSE(100e6, VI.GetMeasureFilterFrequency(hcoviPinML), 1e-9);

    VI.SetMeasureMethod(MEASURE_PARALLEL);
    CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod());
    VI.SetMeasureMethod(MEASURE_SERIAL);
    CHECK_EQUAL(MEASURE_SERIAL, VI.GetMeasureMethod());

    VI.InitializeMeasure(hcoviPinML);
    CHECK_EQUAL(1, VI.GetMeasureSamples(hcoviPinML));
    CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod());
    CHECK_EQUAL(VI_FILTER_BYPASS, VI.GetMeasureFilterType(hcoviPinML));
    CHECK_CLOSE(5.04e-6, VI.GetMeasureDelay(hcoviPinML), 1e-9);
    CHECK_CLOSE(1.0, VI.GetMeasureIRange(hcoviPinML), 1e-9);
    CHECK_CLOSE(8.0, VI.GetMeasureVRange(hcoviPinML), 1e-9);
    CHECK_CLOSE(UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(hcoviPinML), 1e-9);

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
    DumpDebug0("Timeout");

    PinML hcoviPinML = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    CHECK(hcoviPinML.Valid());

    VI.SetTimeout(0.0);
    CHECK_CLOSE(0.0, VI.GetTimeout(), 1e-9);

    VI.SetTimeout(10.0);
    CHECK_CLOSE(10.0, VI.GetTimeout(), 1e-9);

    VI.SetTimeout(0.0);
    CHECK_CLOSE(0.0, VI.GetTimeout(), 1e-9);

    // WaitForCharge always returns 'false'
    CHECK_EQUAL(false, VI.WaitForCharge(hcoviPinML));

    BoolM1D result = VI.Wait(hcoviPinML);   // needs testing in HUT
}


TEST (Alarms)
{
    DumpDebug0("Alarms");

    PinML hcoviPinML = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    CHECK(hcoviPinML.Valid());

    IntM1D alarms = VI.ReadAlarms(hcoviPinML);   // needs testing in HUT
}

TEST (Misc)
{
    DumpDebug0("Misc");

    PinML hcoviPinML = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    CHECK(hcoviPinML.Valid());

    int numPins = hcoviPinML.GetNumPins();

    // ReadDutyCycleCredit() always returns 1.0 for hcovi
    CHECK_CLOSE(1.0, VI.ReadDutyCycleCredit(hcoviPinML), 1e-9);

    // SetRailsV() is Not Supported, but shoudl not fault
    // GetRailVmax() and GetRailVmin always return fixed value; rails are not configurable
    VI.SetRailsV(hcoviPinML, 0.77, 0.11);
    CHECK_CLOSE( 20.0, VI.GetRailVmax(hcoviPinML), 1e-9);
    CHECK_CLOSE(-20.0, VI.GetRailVmin(hcoviPinML), 1e-9);

    // SamplesAverageCount is always 1 for hcovi
    CHECK_EQUAL(1, VI.GetSamplesAverageCount(hcoviPinML));
    VI.SetSamplesAverageCount(hcoviPinML, UnsignedM1D(numPins, 10));
    CHECK_EQUAL(1, VI.GetSamplesAverageCount(hcoviPinML));
}



TEST (NoFaultStatements)
{
    DumpDebug0("NoFault Statements");

    PinML pinb1c12   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    CHECK(pinb1c12.Valid());

    int numPins  = pinb1c12.GetNumPins();

    // VI_ACCURACY_LOW doesn't fault 
    VI.SetAccuracy(pinb1c12, VI_ACCURACY_LOW);
    CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pinb1c12));

    VI.SetAccuracy(pinb1c12, VI_ACCURACY_HIGH);
    CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pinb1c12));

    // VI_CONFIG_PULSED doesn't fault
    VI.SetConfig(pinb1c12, 0.5, 0.5, VI_CONFIG_PULSED);
    CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pinb1c12));

    VI.SetConfig(pinb1c12, 0.5, 0.5, VI_CONFIG_CONTINUOUS);
    CHECK_EQUAL(VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pinb1c12));


    // SetMeasureFilterType() with VI_FILTER_LOW_PASS
    VI.SetMeasureFilter(pinb1c12, VI_FILTER_LOW_PASS, 50e6);
    CHECK_EQUAL(VI_FILTER_BYPASS, VI.GetMeasureFilterType(pinb1c12));
    CHECK_CLOSE(100e6, VI.GetMeasureFilterFrequency(pinb1c12), 1e-9);
}


TEST(Validation)
{
    DumpDebug0("Validation");

    PinML hcoviPinML   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    CHECK(hcoviPinML.Valid());

    VI.Initialize(hcoviPinML);

    FloatM1D        maxV(hcoviPinML.GetNumPins(), 0.0);
    FloatM1D        maxI(hcoviPinML.GetNumPins(), 0.0);
    VIConfigModeM1D mode(hcoviPinML.GetNumPins(), VI_CONFIG_PULSED);

    maxV = VI.GetConfigV(hcoviPinML);
    maxI = VI.GetConfigI(hcoviPinML);
    mode = VI.GetConfigMode(hcoviPinML);

    DumpDebug1ML("SetConfig maxV out of range - should cause fault");
    VI.SetConfig(hcoviPinML, 8.1, 0.81, VI_CONFIG_CONTINUOUS);
    
    // check Cache didn't change
    CHECK_CLOSE(maxV, VI.GetConfigV(hcoviPinML), 1e-6);
    CHECK_CLOSE(maxI, VI.GetConfigI(hcoviPinML), 1e-6);
    CHECK_EQUAL(mode, VI.GetConfigMode(hcoviPinML));


    VIConnectPathM1D connectPath = VI.GetConnectPath(hcoviPinML);
    VIConnectModeM1D connectMode = VI.GetConnectMode(hcoviPinML);

    DumpDebug1ML("Connect invalid mode VI_MODE_THROUGH - should cause fault");
    VI.Connect(hcoviPinML, VI_TO_DUT, VI_MODE_THROUGH);

    // verify 'invalid' Connect() did not change the cache
    CHECK_EQUAL(connectPath, VI.GetConnectPath(hcoviPinML));
    CHECK_EQUAL(connectMode, VI.GetConnectMode(hcoviPinML));


    DumpDebug1ML("Connect invalid path VI_LOOPBACK - should cause fault");
    VI.Connect(hcoviPinML, VI_LOOPBACK, VI_MODE_THROUGH);

    // verify 'invalid' Connect() did not change the cache
    CHECK_EQUAL(connectPath, VI.GetConnectPath(hcoviPinML));
    CHECK_EQUAL(connectMode, VI.GetConnectMode(hcoviPinML));

    VIConnectModeM1D dzConnectMode = VI.GetConnectDZMode(hcoviPinML);

    DumpDebug1ML("ConnectDZ invalid mode VI_MODE_REMOTE_HIZ - should cause fault");
    VI.ConnectDZ(hcoviPinML, VI_MODE_REMOTE_HIZ);

    DumpDebug1ML("ConnectDZ invalid mode VI_MODE_VM - should cause fault");
    VI.ConnectDZ(hcoviPinML, VI_MODE_VM);
    CHECK_EQUAL(dzConnectMode, VI.GetConnectDZMode(hcoviPinML));

    DumpDebug1ML("ConnectMeasureTrigger non existing syncref specified - should cause fault");
    VI.ConnectMeasureTrigger(hcoviPinML, VI_TRIGGER_START, "NonExisting");

    DumpDebug1ML("ConnectMeasureTrigger non existing syncref specified - should cause fault");
    VI.ConnectMeasureTrigger(hcoviPinML, VI_TRIGGER_START, "NonExisting");

    DumpDebug1ML("SetClampsI clamps out of range - should cause fault");
    VI.SetClampsI(hcoviPinML, 1.1);

    DumpDebug1ML("SetClampsI Imax out of range - should cause fault");
    VI.SetClampsI(hcoviPinML, 1.1, -1.0);

    DumpDebug1ML("SetClampsI Imin out of range - should cause fault");
    VI.SetClampsI(hcoviPinML, 1.0, -1.1);
    
    DumpDebug1ML("ForceV force value greater than HCOVI_MAX_VOLTAGE - should cause fault");
    VI.ForceV(hcoviPinML,  8.1);

    DumpDebug1ML("ForceV force value less than HCOVI_MIN_VOLTAGE - should cause fault");
    VI.ForceV(hcoviPinML, -8.1);

    DumpDebug1ML("ForceV force value greater than the range - should cause fault");
    VI.ForceV(hcoviPinML,  2.0, 1.0);

    DumpDebug1ML("ForceI force value greater than HCOVI_MAX_CURRENT - should cause fault");
    VI.ForceI(hcoviPinML,  1.1);

    DumpDebug1ML("ForceI force value less than HCOVI_MIN_CURRENT - should cause fault");
    VI.ForceI(hcoviPinML,  -1.1);

    DumpDebug1ML("ForceI force value greater than the range - should cause fault");
    VI.ForceI(hcoviPinML,  0.9, 500e-3);

    DumpDebug1ML("SetMeasureDelay delay value greater than 5mS - should cause fault");
    VI.SetMeasureDelay(hcoviPinML, 5.1e-3);

    DumpDebug1ML("StartMeasure invalid measure mode VI_MEASURE_RAIL_MAX should cause fault");
    VI.StartMeasure(hcoviPinML, VI_MEASURE_RAIL_MAX, VI_MEASURE_SAMPLES);

    DumpDebug1ML("StartMeasure invalid measure mode VI_MEASURE_RAIL_MIN should cause fault");
    VI.StartMeasure(hcoviPinML, VI_MEASURE_RAIL_MIN, VI_MEASURE_SAMPLES);

    DumpDebug1ML("StartMeasure invalid measure mode VI_MEASURE_MS_HS should cause fault");
    VI.StartMeasure(hcoviPinML, VI_MEASURE_MS_HS, VI_MEASURE_SAMPLES);

    DumpDebug1ML("StartMeasure invalid measure mode VI_MEASURE_MS_LS should cause fault");
    VI.StartMeasure(hcoviPinML, VI_MEASURE_MS_LS, VI_MEASURE_SAMPLES);

    DumpDebug1ML("StartMeasure invalid measure mode VI_MEASURE_VCHARGE should cause fault");
    VI.StartMeasure(hcoviPinML, VI_MEASURE_VCHARGE, VI_MEASURE_SAMPLES);
}

TEST (NotSupportedSyntax)
{
    DumpDebug0("NotSupportedSyntax");

    PinML hcoviPinML = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 

    DumpDebug1ML("ConnectMS    fault should occur");
    VI.ConnectMS(hcoviPinML);

    DumpDebug1ML("DisconnectMS    fault should occur");
    VI.DisconnectMS(hcoviPinML);

    DumpDebug1ML("GetMSState    fault should occur");
    ConnectStateM1D csv = VI.GetMSState(hcoviPinML);
    CHECK(csv == (int)UTL_VOID_VALUE);

    DumpDebug1ML("SetGateMode    fault should occur");
    VI.SetGateMode(hcoviPinML, VI_GATE_NO_AUTO_OFF );

    DumpDebug1ML("GetGateMode    fault should occur");
    VIGateModeM1D gmv = VI.GetGateMode(hcoviPinML);
    CHECK(gmv == (int)UTL_VOID_VALUE);

    DumpDebug1ML("SetGateTime    fault should occur");
    VI.SetGateTime(hcoviPinML, 1e-3);

    DumpDebug1ML("GetGateTime    fault should occur");
    FloatM1D fv = VI.GetGateTime(hcoviPinML);
    CHECK(fv == UTL_VOID_VALUE);

    DumpDebug1ML("ConnectSourceTrigger    fault should occur");
    VI.ConnectSourceTrigger(hcoviPinML, VI_TRIGGER_START, "SyncRef");

    DumpDebug1ML("DisconnectSourceTrigger    fault should occur");
    VI.DisconnectSourceTrigger(hcoviPinML, VI_TRIGGER_START);

    DumpDebug1ML("GetSourceTriggerConnectState    fault should occur");
    csv = VI.GetSourceTriggerConnectState(hcoviPinML, VI_TRIGGER_START);
    CHECK(csv == (int)UTL_VOID_VALUE);

    DumpDebug1ML("GetSourceTriggerSyncRef    fault should occur");
    StringS1D sv = VI.GetSourceTriggerSyncRef(hcoviPinML, VI_TRIGGER_START);
    CHECK(sv == "");
        
    DumpDebug1ML("ConnectRipple   fault should occur");
    VI.ConnectRipple(hcoviPinML, VI_RIPPLE_TO_DUT, VI_RIPPLE_INVERTED);

    DumpDebug1ML("DisonnectRipple   fault should occur");
    VI.DisconnectRipple(hcoviPinML);

    DumpDebug1ML("GetRippleConnectPath   fault should occur");
    VIRippleConnectPathM1D rcpv = VI.GetRippleConnectPath(hcoviPinML);
    CHECK(rcpv == (int)UTL_VOID_VALUE);

    DumpDebug1ML("GetRippleMode   fault should occur");
    VIRippleModeM1D rmv = VI.GetRippleMode(hcoviPinML);
    CHECK(rmv == (int)UTL_VOID_VALUE);

    DumpDebug1ML("SetRippleGain   fault should occur");
    VI.SetRippleGain(hcoviPinML, FloatM1D(hcoviPinML.GetNumPins(), 1.0));

    DumpDebug1ML("GetRippleGain   fault should occur");
    fv = VI.GetRippleGain(hcoviPinML);
    CHECK(fv == UTL_VOID_VALUE);

#if 0  // need to difine waveforms (of each type)
    DumpDebug1ML("DefineWaveform   fault should occur");
    VI.DefineWaveform(StringS("wave1"), hcoviPinML);

    DumpDebug1ML("DefineSineWaveform fault should occur");
    VI.DefineSineWaveform(StringS("wave1"), hcoviPinML, FloatM(1.0), FloatM(0.0), FloatM(10e6), FloatM(0.0), UnsignedM(1000));

    DumpDebug1ML("DefineRampWaveform fault should occur");
    VI.DefineRampWaveform(StringS("wave1"), hcoviPinML, FloatM(1.0), FloatM(0.0), UnsignedM(1000));

    DumpDebug1ML("DefineRampWaveform fault should occur");
    VI.DefineRampWaveform(StringS("wave1"), hcoviPinML, FloatM(-1.0), FloatM(1.0), UnsignedM(1000));
    
    DumpDebug1ML("DefineTriangleWaveform fault should occur");
    VI.DefineTriangleWaveform(StringS("wave1"), hcoviPinML, FloatM(-1.0), FloatM(1.0), UnsignedM(1000));

    DumpDebug1ML("GetWaveformType fault should occur");
    VI.GetWaveformType(StringS("wave1"));

    DumpDebug1ML("GetWaveformForceType fault should occur");
    VI.GetWaveformForceType(StringS("wave1"));

    DumpDebug1ML("SetWaveformSampleRate fault should occur");
    VI.SetWaveformSampleRate(StringS("wave1"), FloatM(10e6));

    DumpDebug1ML("GetWaveformSampleRate fault should occur");
    VI.GetWaveformSampleRate(StringS("wave1"), hcoviPinML);

    DumpDebug1ML("SetWaveformRange fault should occur");
    VI.SetWaveformRange(StringS("wave1"), FloatM(1.0));

    DumpDebug1ML("GetWaveformRange fault should occur");
    VI.GetWaveformRange(StringS("wave1"), hcoviPinML);

    DumpDebug1ML("SetWaveformLoopCount fault should occur");
    VI.SetWaveformLoopCount(StringS("wave1"), FloatM(0));

    DumpDebug1ML("GetWaveformLoopCount fault should occur");
    VI.GetWaveformLoopCount(StringS("wave1"));

    DumpDebug1ML("GetSineWaveformAmplitude fault should occur");
    VI.GetSineWaveformAmplitude(StringS("wave1"));

    DumpDebug1ML("GetSineWaveformOffset fault should occur");
    VI.GetSineWaveformOffset(StringS("wave1"));

    DumpDebug1ML("GetSineWaveformPhase fault should occur");
    VI.GetSineWaveformPhase(StringS("wave1"));

    DumpDebug1ML("GetSineWaveformFrequency fault should occur");
    VI.GetSineWaveformFrequency(StringS("wave1"));

    DumpDebug1ML("GetRampWaveformStartLevel fault should occur");
    VI.GetRampWaveformStartLevel(StringS("wave1"));

    DumpDebug1ML("GetRampWaveformStopLevel fault should occur");
    VI.GetRampWaveformStopLevel(StringS("wave1"));

    DumpDebug1ML("GetTriangleWaveformStartLevel fault should occur");
    VI.GetTriangleWaveformStartLevel(StringS("wave1"));

    DumpDebug1ML("GetTriangleWaveformPeakLevel fault should occur");
    VI.GetTriangleWaveformPeakLevel(StringS("wave1"));

    DumpDebug1ML("LoadWaveform fault should occur");
    VI.LoadWaveform(StringS("wave1"));

    DumpDebug1ML("StartWaveform fault should occur");
    VI.StartWaveform(StringS("wave1", hcoviPinML));

    DumpDebug1ML("StopWaveform fault should occur");
    VI.StopWaveform(StringS(hcoviPinML));

    DumpDebug1ML("DeleteWaveform fault should occur");
    VI.DeleteWaveform(StringS("wave1"));

    DumpDebug1ML("DeleteAllWaveforms fault should occur");
    VI.DeleteAllWaveforms();

    DumpDebug1ML("GetWaveformNames fault should occur");
    VI.GetWaveformNames(hcoviPinML);
#endif
    
    DumpDebug1ML("SetBandwidth fault should occur");
    VI.SetBandwidth(hcoviPinML, FloatM1D(hcoviPinML.GetNumPins(), 10e6));

    DumpDebug1ML("GetBandwidth fault should occur");
    fv = VI.GetBandwidth(hcoviPinML);
    CHECK(fv == UTL_VOID_VALUE);
    
    DumpDebug1ML("SetAmmeterCompensation fault should occur");
    VI.SetAmmeterCompensation(hcoviPinML, BoolS(true));

    DumpDebug1ML("GetAmmeterCompensationState fault should occur");
    BoolM1D bv = VI.GetAmmeterCompensationState(hcoviPinML);
    CHECK(bv == (int)UTL_VOID_VALUE);

    DumpDebug1ML("EnableAutomaticRails fault should occur");
    VI.EnableAutomaticRails(hcoviPinML);

    DumpDebug1ML("SetSource fault should occur");
    VI.SetSource(hcoviPinML, VI_SOURCE_PAS);

    DumpDebug1ML("GetSource fault should occur");
    VISourceM1D srcv = VI.GetSource(hcoviPinML);
    CHECK(srcv == (int)UTL_VOID_VALUE);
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
    DumpDebug0("Parallel Channels I");

    DumpDebug1ML("SetConfigIndependent with master channels");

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

    DumpDebug1ML("SetConfigIndependent(chan2) with slave channels -- should cause fault");
    VI.SetConfigIndependent(hcoviPin2);
    DumpDebug1ML("SetConfigIndependent(chan4) with slave channels -- should cause fault");
    VI.SetConfigIndependent(hcoviPin4);
    DumpDebug1ML("SetConfigIndependent(chan6) with slave channels -- should cause fault");
    VI.SetConfigIndependent(hcoviPin6);
    DumpDebug1ML("SetConfigIndependent(chan8) with slave channels -- should cause fault");
    VI.SetConfigIndependent(hcoviPin8);
}


TEST (ParallelChannels_IIA)
{
    DumpDebug0("Parallel Channels IIA (using .uno)");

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
    CHECK_CLOSE(-2.0, min, 0.001);
    CHECK_CLOSE( 2.0, max, 0.001);

    VI.ForceI(hcoviGang2Pin, 1.5);

    FloatM1D result  (hcoviGang2Pin.GetNumPins(), 0.00);
    FloatM1D simValue(hcoviGang2Pin.GetNumPins(), 1.48);
    VI.MeasureIAverage(hcoviGang2Pin, result, simValue);

    VI.GetConstraints(hcoviGang3APin, VI_CONSTR_IMEASURE, max, min);
    CHECK_CLOSE( 3.0, max, 0.001);
    CHECK_CLOSE(-3.0, min, 0.001);

    VI.ForceI(hcoviGang3APin, 2.5);

    VI.GetConstraints(hcoviGang3BPin, VI_CONSTR_IMEASURE, max, min);
    CHECK_CLOSE( 3.0, max, 0.001);
    CHECK_CLOSE(-3.0, min, 0.001);

    VI.GetConstraints(hcoviGang4APin, VI_CONSTR_IMEASURE, max, min);
    CHECK_CLOSE( 4.0, max, 0.001);
    CHECK_CLOSE(-4.0, min, 0.001);

    VI.ForceI(hcoviGang4APin, 3.5);

    VI.GetConstraints(hcoviGang4BPin, VI_CONSTR_IMEASURE, max, min);
    CHECK_CLOSE( 4.0, max, 0.001);
    CHECK_CLOSE(-4.0, min, 0.001);

    VI.GetConstraints(hcoviGang5Pin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE( 5.0, max, 0.001);
    CHECK_CLOSE(-5.0, min, 0.001);

    VI.ForceI(hcoviGang5Pin, 4.5);

    VI.GetConstraints(hcoviGang6Pin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE( 6.0, max, 0.001);
    CHECK_CLOSE(-6.0, min, 0.001);

    VI.ForceI(hcoviGang6Pin, 5.5);

    VI.GetConstraints(hcoviGang7Pin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE( 7.0, max, 0.001);
    CHECK_CLOSE(-7.0, min, 0.001);

    VI.ForceI(hcoviGang7Pin, 6.5);

    VI.GetConstraints(hcoviGang8Pin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE( 8.0, max, 0.001);
    CHECK_CLOSE(-8.0, min, 0.001);

    VI.ForceI(hcoviGang8Pin, 7.5);
}

TEST (ParallelChannels_IIB)
{
    DumpDebug0("Parallel Channels IIB (using .uno)");

    FloatS1D min, max;

    // 2 channels ganged
    PinML hcoviGang2Pin = "hcoviGang2";
    CHECK(hcoviGang2Pin.Valid());
    CHECK_EQUAL(2, GetNumParallelChannels(hcoviGang2Pin));
    VI.GetConstraints(hcoviGang2Pin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(-2.0, min, 0.001);
    CHECK_CLOSE( 2.0, max, 0.001);
    VI.SetConfigIndependent(hcoviGang2Pin);
    CHECK_EQUAL(1, GetNumParallelChannels(hcoviGang2Pin));
    VI.GetConstraints(hcoviGang2Pin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(-1.0, min, 0.001);
    CHECK_CLOSE( 1.0, max, 0.001);


    // 3 channels ganged (master chan 1)
    PinML hcoviGang3APin = "hcoviGang3A";
    CHECK(hcoviGang3APin.Valid());
    VI.GetConstraints(hcoviGang3APin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(-3.0, min, 0.001);
    CHECK_CLOSE( 3.0, max, 0.001);
    CHECK_EQUAL(3, GetNumParallelChannels(hcoviGang3APin));
    VI.SetConfigIndependent(hcoviGang3APin);
    CHECK_EQUAL(1, GetNumParallelChannels(hcoviGang3APin));
    VI.GetConstraints(hcoviGang3APin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(-1.0, min, 0.001);
    CHECK_CLOSE( 1.0, max, 0.001);

    // 3 channels ganged (master chan 5)
    PinML hcoviGang3BPin = "hcoviGang3B";
    CHECK(hcoviGang3BPin.Valid());
    VI.GetConstraints(hcoviGang3BPin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(-3.0, min, 0.001);
    CHECK_CLOSE( 3.0, max, 0.001);
    CHECK_EQUAL(3, GetNumParallelChannels(hcoviGang3BPin));
    VI.SetConfigIndependent(hcoviGang3BPin);
    CHECK_EQUAL(1, GetNumParallelChannels(hcoviGang3BPin));
    VI.GetConstraints(hcoviGang3BPin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(-1.0, min, 0.001);
    CHECK_CLOSE( 1.0, max, 0.001);

    // 4 channels ganged (master chan 1)
    PinML hcoviGang4APin = "hcoviGang4A";
    CHECK(hcoviGang4APin.Valid());
    VI.GetConstraints(hcoviGang4APin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(-4.0, min, 0.001);
    CHECK_CLOSE( 4.0, max, 0.001);
    CHECK_EQUAL(4, GetNumParallelChannels(hcoviGang4APin));
    VI.SetConfigIndependent(hcoviGang4APin);
    CHECK_EQUAL(1, GetNumParallelChannels(hcoviGang4APin));
    VI.GetConstraints(hcoviGang4APin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(-1.0, min, 0.001);
    CHECK_CLOSE( 1.0, max, 0.001);

    // 4 channels ganged (master chan 5)
    PinML hcoviGang4BPin = "hcoviGang4B";
    CHECK(hcoviGang4BPin.Valid());
    VI.GetConstraints(hcoviGang4BPin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(-4.0, min, 0.001);
    CHECK_CLOSE( 4.0, max, 0.001);
    CHECK_EQUAL(4, GetNumParallelChannels(hcoviGang4BPin));
    VI.SetConfigIndependent(hcoviGang4BPin);
    CHECK_EQUAL(1, GetNumParallelChannels(hcoviGang4BPin));
    VI.GetConstraints(hcoviGang4BPin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(-1.0, min, 0.001);
    CHECK_CLOSE( 1.0, max, 0.001);

    // 5 channels ganged (master chan 1)
    PinML hcoviGang5Pin = "hcoviGang5";
    CHECK(hcoviGang5Pin.Valid());
    VI.GetConstraints(hcoviGang5Pin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(-5.0, min, 0.001);
    CHECK_CLOSE( 5.0, max, 0.001);
    CHECK_EQUAL(5, GetNumParallelChannels(hcoviGang5Pin));
    VI.SetConfigIndependent(hcoviGang5Pin);
    CHECK_EQUAL(1, GetNumParallelChannels(hcoviGang5Pin));
    VI.GetConstraints(hcoviGang5Pin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(-1.0, min, 0.001);
    CHECK_CLOSE( 1.0, max, 0.001);

    // 6 channels ganged (master chan 1)
    PinML hcoviGang6Pin = "hcoviGang6";
    CHECK(hcoviGang6Pin.Valid());
    VI.GetConstraints(hcoviGang6Pin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(-6.0, min, 0.001);
    CHECK_CLOSE( 6.0, max, 0.001);
    CHECK_EQUAL(6, GetNumParallelChannels(hcoviGang6Pin));
    VI.SetConfigIndependent(hcoviGang6Pin);
    CHECK_EQUAL(1, GetNumParallelChannels(hcoviGang6Pin));
    VI.GetConstraints(hcoviGang6Pin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(-1.0, min, 0.001);
    CHECK_CLOSE( 1.0, max, 0.001);

    // 7 channels ganged (master chan 1)
    PinML hcoviGang7Pin = "hcoviGang7";
    CHECK(hcoviGang7Pin.Valid());
    VI.GetConstraints(hcoviGang7Pin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(-7.0, min, 0.001);
    CHECK_CLOSE( 7.0, max, 0.001);
    CHECK_EQUAL(7, GetNumParallelChannels(hcoviGang7Pin));
    VI.SetConfigIndependent(hcoviGang7Pin);
    CHECK_EQUAL(1, GetNumParallelChannels(hcoviGang7Pin));
    VI.GetConstraints(hcoviGang7Pin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(-1.0, min, 0.001);
    CHECK_CLOSE( 1.0, max, 0.001);

    // 8 channels ganged (master chan 1)
    PinML hcoviGang8Pin = "hcoviGang8";
    CHECK(hcoviGang8Pin.Valid());
    VI.GetConstraints(hcoviGang8Pin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(-8.0, min, 0.001);
    CHECK_CLOSE( 8.0, max, 0.001);
    CHECK_EQUAL(8, GetNumParallelChannels(hcoviGang8Pin));
    VI.SetConfigIndependent(hcoviGang8Pin);
    CHECK_EQUAL(1, GetNumParallelChannels(hcoviGang8Pin));
    VI.GetConstraints(hcoviGang8Pin, VI_CONSTR_IMEASURE, max,  min);
    CHECK_CLOSE(-1.0, min, 0.001);
    CHECK_CLOSE( 1.0, max, 0.001);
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
        DumpDebug1ML("ConnectDisconnectSetGetM");

    // Connect Execute
    VI.Connect         (pinb1c12, VI_TO_DUT, VI_MODE_REMOTE);
    VI.SetSwitchMode   (pinb1c12, VI_SWITCH_AUTO);
    VI.ConnectTrigger  (pinb1c12, "syncRef1");
    // Connect Get
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pinb1c12));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectHSMode(pinb1c12));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectLSMode(pinb1c12));
    CHECK_EQUAL(VI_SWITCH_AUTO, VI.GetSwitchMode(pinb1c12));
    CHECK_EQUAL("syncRef1", VI.GetTriggerSyncRef(pinb1c12));
    VI.ConnectTrigger  (pinb1c12, "syncRef2");
    CHECK_EQUAL("syncRef2", VI.GetTriggerSyncRef(pinb1c12));
    // One board different channels.
    VI.Disconnect (pinb1c12);
    VI.Connect    (pinb1c12, VI_TO_ABUS, VI_MODE_LOCAL, VI_MODE_LOCAL);
    CHECK_EQUAL(VI_TO_ABUS1, VI.GetConnectPath(pinb1c12));  // Sites are different
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectHSMode(pinb1c12));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectLSMode(pinb1c12));

#ifdef DO_BOARD_2_TESTS
    // Two boards, same channel.
    VI.Disconnect (pinb1c12);
    VI.Connect    (pinb12c1, VI_TO_ABUS, VI_MODE_LOCAL, VI_MODE_LOCAL);
    CHECK_EQUAL(VI_TO_ABUS1, VI.GetConnectPath(pinb12c1));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectHSMode(pinb12c1));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectLSMode(pinb12c1));
#endif // DO_BOARD_2_TESTS

    VI.DisconnectTrigger (pinb1c12);
    VI.Disconnect      (pinb1c12);
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pinb1c12));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectHSMode(pinb1c12)); // Random choice on disconnect.
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectLSMode(pinb1c12));
    CHECK_EQUAL(VI_SWITCH_AUTO, VI.GetSwitchMode(pinb1c12));
    CHECK_EQUAL("", VI.GetTriggerSyncRef(pinb1c12));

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
        DumpDebug1ML("ConnectDisconnectSetGetML");

    // Connect Execute
    VI.Connect         (pinb1c12, VI_TO_DUT, VI_MODE_REMOTE);
    VI.SetSwitchMode   (pinb1c12, VI_SWITCH_AUTO);
    VI.ConnectTrigger  (pinb1c12, "syncRef1");
    // Connect Get
    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pinb1c12));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectHSMode(pinb1c12));
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectLSMode(pinb1c12));
    CHECK_EQUAL(VI_SWITCH_AUTO, VI.GetSwitchMode(pinb1c12));
    CHECK_EQUAL("syncRef1", VI.GetTriggerSyncRef(pinb1c12[0]));
    VI.ConnectTrigger  (pinb1c12, "syncRef2");
    CHECK_EQUAL("syncRef2", VI.GetTriggerSyncRef(pinb1c12[0]));

    // One board different channels.
    VI.Disconnect (pinb1c12);
    VI.Connect    (pinb1c12, VI_TO_ABUS, VI_MODE_LOCAL, VI_MODE_LOCAL);
    CHECK_EQUAL(VI_TO_ABUS1, VI.GetConnectPath(pinb1c12));  // Sites are different
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectHSMode(pinb1c12));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectLSMode(pinb1c12));

#ifdef DO_BOARD_2_TESTS
    // Two boards, same channel.
    VI.Disconnect (pinb1c12);
    VI.Connect    (pinb12c1, VI_TO_ABUS, VI_MODE_LOCAL, VI_MODE_LOCAL);
    CHECK_EQUAL(VI_TO_ABUS1, VI.GetConnectPath(pinb12c1));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectHSMode(pinb12c1));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectLSMode(pinb12c1));
#endif // DO_BOARD_2_TESTS

    VI.DisconnectTrigger (pinb1c12);
    VI.Disconnect      (pinb1c12);
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pinb1c12));
    CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectHSMode(pinb1c12)); // Random choice on disconnect.
    CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectLSMode(pinb1c12));
    CHECK_EQUAL(VI_SWITCH_AUTO, VI.GetSwitchMode(pinb1c12));
    CHECK_EQUAL("", VI.GetTriggerSyncRef(pinb1c12[0]));

    VI.SetDebugTrace (0);
}

TEST(MeasureSenseSetGetM)
{   // Measure sense sets and gets.
    PinM pinb1c12   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    VI.SetDebugTrace (TRACE_MODE);
    if (TRACE_MODE)
        DumpDebug1ML("MeasureSenseSetGetM");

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
        DumpDebug1ML("MeasureSenseSetGetML");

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
        DumpDebug1ML("GateOnOffSetGetM");

    VI.Gate(pinb1c12, VI_GATE_ON);
    CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pinb1c12));
    VI.Gate(pinb1c12, VI_GATE_OFF_LOZ);
    CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pinb1c12));
    VI.SetDebugTrace (0);
}

TEST(GateOnOffSetGetML)
{   // Hot switch and gate switch.
    PinML pinb1c12   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    VI.SetDebugTrace (TRACE_MODE);
    if (TRACE_MODE)
        DumpDebug1ML("GateOnOffSetGetML");

    VI.Gate(pinb1c12, VI_GATE_ON);
    CHECK_EQUAL(VI_GATE_ON, VI.GetGateState(pinb1c12));
    VI.Gate(pinb1c12, VI_GATE_OFF_LOZ);
    CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pinb1c12));
    VI.SetDebugTrace (0);
}

TEST(GateControlSetGetM)
{   // Hot switch and gate switch.
    PinM pinb1c12   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    VI.SetDebugTrace (TRACE_MODE);
    if (TRACE_MODE)
        DumpDebug1ML("GateControlSetGetM");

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
        DumpDebug1ML("GateControlSetGetML");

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
        DumpDebug1ML("ConnectForceMeasureOnePin");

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
        DumpDebug1ML("ConnectForceMeasureAcrossAnalogBus");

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
        DumpDebug1ML("MeasureSetGetM");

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
//    PinML       x27 = VI.GetMeasureRefPins   ();
    CHECK_EQUAL(123456789.0, VI.GetInvalidMeasureValue(pinb1c12));
    CHECK_EQUAL(10.0, VI.GetMeasureVRange(pinb1c12)); // Should this be rounded ?
    CHECK_EQUAL(1.0, VI.GetMeasureIRange(pinb1c12));
    CHECK_EQUAL(4, VI.GetMeasureSamples(pinb1c12));
    CHECK_EQUAL(0.0007, VI.GetMeasureDelay(pinb1c12));
    CHECK_EQUAL(VI_TRIGGER_START, VI.GetMeasureTriggerMode(pinb1c12));
    CHECK_EQUAL(VI_MEASURE_FILTER_OFF, VI.GetMeasureFilterMode(pinb1c12));
    CHECK_EQUAL(VI_MEASURE_V, VI.GetMeasureType(pinb1c12)); // Not set by initalize, left over from last test.
    CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pinb1c12));

    VI.ClearMeasurements (pinb1c12);
    // After measurement
    VI.SetClampsI   (pinb1c12, 0.004);  // This actually sets the measure range ?
    VI.ForceV       (pinb1c12, 3.5);
    VI.StartMeasure (pinb1c12, VI_MEASURE_I, 0.0004, VI_MEASURE_AVERAGE, 2, 0.0005, VI_TRIGGER_NOW);
    // Measure Get
    CHECK_EQUAL(123456789.0, VI.GetInvalidMeasureValue(pinb1c12));
    CHECK_EQUAL(16.0, VI.GetMeasureVRange(pinb1c12)); // Rounded by execute ?
    CHECK_EQUAL(0.005, VI.GetMeasureIRange(pinb1c12));
    CHECK_EQUAL(2, VI.GetMeasureSamples(pinb1c12));
    CHECK_EQUAL(0.0005, VI.GetMeasureDelay(pinb1c12));
    CHECK_EQUAL(VI_TRIGGER_NOW, VI.GetMeasureTriggerMode(pinb1c12));
    CHECK_EQUAL(VI_MEASURE_FILTER_OFF, VI.GetMeasureFilterMode(pinb1c12));
    CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pinb1c12));
    CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pinb1c12));
    VI.SetDebugTrace (0);
}

TEST(MeasureSetGetML)
{   // Measure sets and gets to verify properties.
    // No hardware required.
    PinML pinb1c12   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    VI.SetDebugTrace (TRACE_MODE);
    if (TRACE_MODE)
        DumpDebug1ML("MeasureSetGetML");

    VI.InitializeMeasure    (pinb1c12);
    VI.SetInvalidMeasureValue (pinb1c12, 123456789.0);
    VI.SetMeasureVRange     (pinb1c12, 10.0);
    VI.SetMeasureIRange     (pinb1c12, 1.0);
    VI.SetMeasureSamples    (pinb1c12, 4);
    VI.SetMeasureDelay      (pinb1c12, 0.0007);
    VI.SetMeasureTriggerMode(pinb1c12, VI_TRIGGER_START);
    VI.SetMeasureFilterMode (pinb1c12, VI_MEASURE_FILTER_OFF);
//    VI.SetMeasureMode       (pinb1c12, VI_MEASURE_AVERAGE);
    // Measure Get
//    PinML       x27 = VI.GetMeasureRefPins   ();
    VI.ClearMeasurements (pinb1c12);
    CHECK_EQUAL(123456789.0, VI.GetInvalidMeasureValue(pinb1c12));
    CHECK_EQUAL(10.0, VI.GetMeasureVRange(pinb1c12)); // Should this be rounded ?
    CHECK_EQUAL(1.0, VI.GetMeasureIRange(pinb1c12));
    CHECK_EQUAL(4, VI.GetMeasureSamples(pinb1c12));
    CHECK_EQUAL(0.0007, VI.GetMeasureDelay(pinb1c12));
    CHECK_EQUAL(VI_TRIGGER_START, VI.GetMeasureTriggerMode(pinb1c12));
    CHECK_EQUAL(VI_MEASURE_FILTER_OFF, VI.GetMeasureFilterMode(pinb1c12));
    CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pinb1c12)); // Not set by initalize, left over from last test.
    CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pinb1c12));

    VI.ClearMeasurements    (pinb1c12);
    // After measurement
    VI.SetClampsI   (pinb1c12, 0.004);  // This actually sets the measure range ?
    VI.ForceV       (pinb1c12, 3.5);
    VI.StartMeasure (pinb1c12, VI_MEASURE_I, 0.0004, VI_MEASURE_AVERAGE, 2, 0.0005, VI_TRIGGER_NOW);
    // Measure Get
    CHECK_EQUAL(123456789.0, VI.GetInvalidMeasureValue(pinb1c12));
    CHECK_EQUAL(16.0, VI.GetMeasureVRange(pinb1c12)); // Rounded by execute ?
    CHECK_EQUAL(0.005, VI.GetMeasureIRange(pinb1c12));
    CHECK_EQUAL(2, VI.GetMeasureSamples(pinb1c12));
    CHECK_EQUAL(0.0005, VI.GetMeasureDelay(pinb1c12));
    CHECK_EQUAL(VI_TRIGGER_NOW, VI.GetMeasureTriggerMode(pinb1c12));
    CHECK_EQUAL(VI_MEASURE_FILTER_OFF, VI.GetMeasureFilterMode(pinb1c12));
    CHECK_EQUAL(VI_MEASURE_I, VI.GetMeasureType(pinb1c12));
    CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pinb1c12));
    VI.SetDebugTrace (0);
}

TEST(ForceClampsSetGetM)
{   // Measure sets and gets to verify properties.
    // No hardware required.
    PinM pinb1c12 = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    VI.SetDebugTrace (TRACE_MODE);
    if (TRACE_MODE)
        DumpDebug1ML("ForceSetGetM");

    BoolM r1 = VI.SetClampsI  (pinb1c12, 0.004);
    BoolM r2 = VI.SetClampsI  (pinb1c12, 0.04, -0.04);
    BoolM r3 = VI.SetClampsV  (pinb1c12, 2.0, -2.0);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pinb1c12)); // From previous test ?
    CHECK_EQUAL(3.5, VI.GetForceV(pinb1c12));           // From previous test ?
    CHECK_EQUAL(16.0, VI.GetForceVRange(pinb1c12));     // From previous test ?
    CHECK_EQUAL(0.0, VI.GetForceI(pinb1c12));           // Initial values
    CHECK_EQUAL(0.0005, VI.GetForceIRange(pinb1c12));   // Initial values
    CHECK_EQUAL( 0.04, VI.GetClampIMax(pinb1c12));
    CHECK_EQUAL(-0.04, VI.GetClampIMin(pinb1c12));
    CHECK_EQUAL( 2.0, VI.GetClampVMax(pinb1c12));
    CHECK_EQUAL(-2.0, VI.GetClampVMin(pinb1c12));

    VI.ForceI   (pinb1c12, 0.44, 0.50);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pinb1c12));
    CHECK_EQUAL(6.8, VI.GetForceV(pinb1c12));     // From previous test ?
    CHECK_EQUAL(16.0, VI.GetForceVRange(pinb1c12));
    CHECK_EQUAL(0.44, VI.GetForceI(pinb1c12));
    CHECK_EQUAL(1.0, VI.GetForceIRange(pinb1c12));
    CHECK_EQUAL( 0.04, VI.GetClampIMax(pinb1c12));
    CHECK_EQUAL(-0.04, VI.GetClampIMin(pinb1c12));
    CHECK_EQUAL( 2.0, VI.GetClampVMax(pinb1c12));
    CHECK_EQUAL(-2.0, VI.GetClampVMin(pinb1c12));

    // Force Execute
    VI.Force    (pinb1c12, VI_FORCE_V, 5.5,  12.0, 0.0004);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pinb1c12));
    CHECK_EQUAL(5.5, VI.GetForceV(pinb1c12));
    CHECK_EQUAL(16.0, VI.GetForceVRange(pinb1c12));
    CHECK_EQUAL(0.44, VI.GetForceI(pinb1c12));     // From previous test ?
    CHECK_EQUAL(1.0, VI.GetForceIRange(pinb1c12));
    CHECK_EQUAL( 0.0004, VI.GetClampIMax(pinb1c12));
    CHECK_EQUAL(-0.0004, VI.GetClampIMin(pinb1c12));
    CHECK_EQUAL( 2.0, VI.GetClampVMax(pinb1c12));
    CHECK_EQUAL(-2.0, VI.GetClampVMin(pinb1c12));

    VI.Force    (pinb1c12, VI_FORCE_I, 0.023, 0.05, 4, -4);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pinb1c12));
    CHECK_EQUAL(5.5, VI.GetForceV(pinb1c12));     // From previous test ?
    CHECK_EQUAL(16.0, VI.GetForceVRange(pinb1c12));
    CHECK_EQUAL(0.023, VI.GetForceI(pinb1c12));
    CHECK_EQUAL(0.05, VI.GetForceIRange(pinb1c12));
    CHECK_EQUAL( 0.0004, VI.GetClampIMax(pinb1c12));
    CHECK_EQUAL(-0.0004, VI.GetClampIMin(pinb1c12));
    CHECK_EQUAL( 4.0, VI.GetClampVMax(pinb1c12));
    CHECK_EQUAL(-4.0, VI.GetClampVMin(pinb1c12));

    VI.ForceV   (pinb1c12, 6.6,  13.0);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pinb1c12));
    CHECK_EQUAL(6.6, VI.GetForceV(pinb1c12));
    CHECK_EQUAL(16.0, VI.GetForceVRange(pinb1c12));
    CHECK_EQUAL(0.023, VI.GetForceI(pinb1c12));     // From previous test ?
    CHECK_EQUAL(0.05, VI.GetForceIRange(pinb1c12));
    CHECK_EQUAL( 0.0004, VI.GetClampIMax(pinb1c12));
    CHECK_EQUAL(-0.0004, VI.GetClampIMin(pinb1c12));
    CHECK_EQUAL( 4.0, VI.GetClampVMax(pinb1c12));
    CHECK_EQUAL(-4.0, VI.GetClampVMin(pinb1c12));

    VI.ForceI   (pinb1c12, 0.44, 0.44);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pinb1c12));
    CHECK_EQUAL(6.6, VI.GetForceV(pinb1c12));     // From previous test ?
    CHECK_EQUAL(16.0, VI.GetForceVRange(pinb1c12));
    CHECK_EQUAL(0.44, VI.GetForceI(pinb1c12));
    CHECK_EQUAL(1.0, VI.GetForceIRange(pinb1c12));
    CHECK_EQUAL( 0.0004, VI.GetClampIMax(pinb1c12));
    CHECK_EQUAL(-0.0004, VI.GetClampIMin(pinb1c12));
    CHECK_EQUAL( 4.0, VI.GetClampVMax(pinb1c12));
    CHECK_EQUAL(-4.0, VI.GetClampVMin(pinb1c12));

    VI.ForceV   (pinb1c12, 6.8);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pinb1c12));
    CHECK_EQUAL(6.8, VI.GetForceV(pinb1c12));
    CHECK_EQUAL(16.0, VI.GetForceVRange(pinb1c12));
    CHECK_EQUAL(0.44, VI.GetForceI(pinb1c12));     // From previous test ?
    CHECK_EQUAL(1.0, VI.GetForceIRange(pinb1c12));
    CHECK_EQUAL( 0.0004, VI.GetClampIMax(pinb1c12));
    CHECK_EQUAL(-0.0004, VI.GetClampIMin(pinb1c12));
    CHECK_EQUAL( 4.0, VI.GetClampVMax(pinb1c12));
    CHECK_EQUAL(-4.0, VI.GetClampVMin(pinb1c12));

    VI.ForceI   (pinb1c12, 0.42);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pinb1c12));
    CHECK_EQUAL(6.8, VI.GetForceV(pinb1c12));     // From previous test ?
    CHECK_EQUAL(16.0, VI.GetForceVRange(pinb1c12));
    CHECK_EQUAL(0.42, VI.GetForceI(pinb1c12));
    CHECK_EQUAL(1.0, VI.GetForceIRange(pinb1c12));
    CHECK_EQUAL( 0.0004, VI.GetClampIMax(pinb1c12));
    CHECK_EQUAL(-0.0004, VI.GetClampIMin(pinb1c12));
    CHECK_EQUAL( 4.0, VI.GetClampVMax(pinb1c12));
    CHECK_EQUAL(-4.0, VI.GetClampVMin(pinb1c12));

    VI.SetDebugTrace (0);
}

TEST(ForceClampsSetGetML)
{   // Measure sets and gets to verify properties.
    // No hardware required.
    PinML pinb1c12   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    VI.SetDebugTrace (TRACE_MODE);
    if (TRACE_MODE)
        DumpDebug1ML("ForceSetGetML");

    BoolM1D x50 = VI.SetClampsI  (pinb1c12, 0.004);
    BoolM1D x51 = VI.SetClampsI  (pinb1c12, 0.04, -0.04);
    BoolM1D x52 = VI.SetClampsV  (pinb1c12, 2.0, -2.0);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pinb1c12)); // From previous test ?
    CHECK_EQUAL(6.8, VI.GetForceV(pinb1c12));           // From previous test ?
    CHECK_EQUAL(16.0, VI.GetForceVRange(pinb1c12));     // From previous test ?
    CHECK_EQUAL(0.42, VI.GetForceI(pinb1c12));          // From previous test ?
    CHECK_EQUAL(1.0, VI.GetForceIRange(pinb1c12));      // From previous test ?
    CHECK_EQUAL( 0.04, VI.GetClampIMax(pinb1c12));
    CHECK_EQUAL(-0.04, VI.GetClampIMin(pinb1c12));
    CHECK_EQUAL( 2.0, VI.GetClampVMax(pinb1c12));
    CHECK_EQUAL(-2.0, VI.GetClampVMin(pinb1c12));

    VI.ForceI   (pinb1c12, 0.44, 0.50);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pinb1c12));
    CHECK_EQUAL(6.8, VI.GetForceV(pinb1c12));     // From previous test ?
    CHECK_EQUAL(16.0, VI.GetForceVRange(pinb1c12));
    CHECK_EQUAL(0.44, VI.GetForceI(pinb1c12));
    CHECK_EQUAL(1.0, VI.GetForceIRange(pinb1c12));
    CHECK_EQUAL( 0.04, VI.GetClampIMax(pinb1c12));
    CHECK_EQUAL(-0.04, VI.GetClampIMin(pinb1c12));
    CHECK_EQUAL( 2.0, VI.GetClampVMax(pinb1c12));
    CHECK_EQUAL(-2.0, VI.GetClampVMin(pinb1c12));

    // Force Execute
    VI.Force    (pinb1c12, VI_FORCE_V, 5.5,  12.0, 0.0004);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pinb1c12));
    CHECK_EQUAL(5.5, VI.GetForceV(pinb1c12));
    CHECK_EQUAL(16.0, VI.GetForceVRange(pinb1c12));
    CHECK_EQUAL(0.44, VI.GetForceI(pinb1c12));     // From previous test ?
    CHECK_EQUAL(1.0, VI.GetForceIRange(pinb1c12));
    CHECK_EQUAL( 0.0004, VI.GetClampIMax(pinb1c12));
    CHECK_EQUAL(-0.0004, VI.GetClampIMin(pinb1c12));
    CHECK_EQUAL( 2.0, VI.GetClampVMax(pinb1c12));
    CHECK_EQUAL(-2.0, VI.GetClampVMin(pinb1c12));

    VI.Force    (pinb1c12, VI_FORCE_I, 0.023, 0.05, 4, -4);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pinb1c12));
    CHECK_EQUAL(5.5, VI.GetForceV(pinb1c12));     // From previous test ?
    CHECK_EQUAL(16.0, VI.GetForceVRange(pinb1c12));
    CHECK_EQUAL(0.023, VI.GetForceI(pinb1c12));
    CHECK_EQUAL(0.05, VI.GetForceIRange(pinb1c12));
    CHECK_EQUAL( 0.0004, VI.GetClampIMax(pinb1c12));
    CHECK_EQUAL(-0.0004, VI.GetClampIMin(pinb1c12));
    CHECK_EQUAL( 4.0, VI.GetClampVMax(pinb1c12));
    CHECK_EQUAL(-4.0, VI.GetClampVMin(pinb1c12));

    VI.ForceV   (pinb1c12, 6.6,  13.0);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pinb1c12));
    CHECK_EQUAL(6.6, VI.GetForceV(pinb1c12));
    CHECK_EQUAL(16.0, VI.GetForceVRange(pinb1c12));
    CHECK_EQUAL(0.023, VI.GetForceI(pinb1c12));     // From previous test ?
    CHECK_EQUAL(0.05, VI.GetForceIRange(pinb1c12));
    CHECK_EQUAL( 0.0004, VI.GetClampIMax(pinb1c12));
    CHECK_EQUAL(-0.0004, VI.GetClampIMin(pinb1c12));
    CHECK_EQUAL( 4.0, VI.GetClampVMax(pinb1c12));
    CHECK_EQUAL(-4.0, VI.GetClampVMin(pinb1c12));

    VI.ForceI   (pinb1c12, 0.44, 0.44);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pinb1c12));
    CHECK_EQUAL(6.6, VI.GetForceV(pinb1c12));     // From previous test ?
    CHECK_EQUAL(16.0, VI.GetForceVRange(pinb1c12));
    CHECK_EQUAL(0.44, VI.GetForceI(pinb1c12));
    CHECK_EQUAL(1.0, VI.GetForceIRange(pinb1c12));
    CHECK_EQUAL( 0.0004, VI.GetClampIMax(pinb1c12));
    CHECK_EQUAL(-0.0004, VI.GetClampIMin(pinb1c12));
    CHECK_EQUAL( 4.0, VI.GetClampVMax(pinb1c12));
    CHECK_EQUAL(-4.0, VI.GetClampVMin(pinb1c12));

    VI.ForceV   (pinb1c12, 6.8);
    CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pinb1c12));
    CHECK_EQUAL(6.8, VI.GetForceV(pinb1c12));
    CHECK_EQUAL(16.0, VI.GetForceVRange(pinb1c12));
    CHECK_EQUAL(0.44, VI.GetForceI(pinb1c12));     // From previous test ?
    CHECK_EQUAL(1.0, VI.GetForceIRange(pinb1c12));
    CHECK_EQUAL( 0.0004, VI.GetClampIMax(pinb1c12));
    CHECK_EQUAL(-0.0004, VI.GetClampIMin(pinb1c12));
    CHECK_EQUAL( 4.0, VI.GetClampVMax(pinb1c12));
    CHECK_EQUAL(-4.0, VI.GetClampVMin(pinb1c12));

    VI.ForceI   (pinb1c12, 0.42);
    CHECK_EQUAL(VI_FORCE_I, VI.GetForceType(pinb1c12));
    CHECK_EQUAL(6.8, VI.GetForceV(pinb1c12));     // From previous test ?
    CHECK_EQUAL(16.0, VI.GetForceVRange(pinb1c12));
    CHECK_EQUAL(0.42, VI.GetForceI(pinb1c12));
    CHECK_EQUAL(1.0, VI.GetForceIRange(pinb1c12));
    CHECK_EQUAL( 0.0004, VI.GetClampIMax(pinb1c12));
    CHECK_EQUAL(-0.0004, VI.GetClampIMin(pinb1c12));
    CHECK_EQUAL( 4.0, VI.GetClampVMax(pinb1c12));
    CHECK_EQUAL(-4.0, VI.GetClampVMin(pinb1c12));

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
        DumpDebug1ML("MeasureParallelAndSerial");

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
        DumpDebug1ML("MeasureDifferential");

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
    CHECK(diffVA > (-3.0 - VOLTAGE_EPSILON) && diffVA < -3.0 + VOLTAGE_EPSILON);
    CHECK(diffVS > ( 3.0 - VOLTAGE_EPSILON) && diffVS <  3.0 + VOLTAGE_EPSILON);
    CHECK_EQUAL(4, VI.ReadMeasureCount(pinb1c34, UnsignedM1D(pinb1c34.GetNumPins(), 4)));
    VI.ClearMeasurements (pinb1c12);
    CHECK_EQUAL(4, VI.ReadMeasureCount(pinb1c12, UnsignedM1D(pinb1c34.GetNumPins(), 4)));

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
        DumpDebug1ML("MeasureTimeout");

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
        CHECK_EQUAL(TRUE, timeout);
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
//        CHECK_EQUAL(TRUE, timeout);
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
      CHECK_EQUAL(FALSE, timeout);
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
        DumpDebug1ML("MeasureInvalidData");

    // Read empty average
    CHECK_EQUAL(123456789.0, VI.ReadMeasureAverage(pinb1c12, FloatM1D(pinb1c12.GetNumPins(), 123456789.0)));
    // Read empty sampled
    CHECK_EQUAL(123456789.0, VI.ReadMeasureSamples(pinb1c12, FloatM2D(pinb1c12.GetNumPins(), 2000, 123456789.0)));
    // Read average after timeout
    VI.SetTimeout   (0.25);
    VI.ClearMeasurements (pinb1c12);
    VI.StartMeasure (pinb1c12, VI_MEASURE_V, 8.0, VI_MEASURE_AVERAGE, 500, 0.005, VI_TRIGGER_NOW);
    BoolM1D timeout = VI.Wait  (pinb1c12);
    CHECK_EQUAL(123456789.0, VI.ReadMeasureAverage(pinb1c12, FloatM1D(pinb1c12.GetNumPins(), 123456789.0)));
    // Read samples after timeout
    VI.ClearMeasurements (pinb1c12);
    VI.StartMeasure (pinb1c12, VI_MEASURE_V, 8.0, VI_MEASURE_AVERAGE, 500, 0.005, VI_TRIGGER_NOW);
    timeout = VI.Wait  (pinb1c12);
    VI.SetDebugTrace (0);
    CHECK_EQUAL(123456789.0, VI.ReadMeasureSamples(pinb1c12, FloatM2D(pinb1c12.GetNumPins(), 500, 123456789.0)));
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
        DumpDebug1ML("MeasureAndRead");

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
    CHECK(measVA > ( 5.0 - VOLTAGE_EPSILON) && measVA <  5.0 + VOLTAGE_EPSILON);
    CHECK(measVS > ( 5.0 - VOLTAGE_EPSILON) && measVS <  5.0 + VOLTAGE_EPSILON);
#ifdef DO_BOARD_2_TESTS
    CHECK(measG  > (15.0 - VOLTAGE_EPSILON) && measG  < 15.0 + VOLTAGE_EPSILON);
#endif // DO_BOARD_2_TESTS
    CHECK_EQUAL(4, VI.ReadMeasureCount(pinb1c12, UnsignedM1D(pinb1c12.GetNumPins(), 4)));

    VI.ClearMeasurements (pinb1c12);
    CHECK_EQUAL(4, VI.ReadMeasureCount(pinb1c12M, 4));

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
        DumpDebug1ML("ClampsAndAlarms");

    VI.ForceI (pinb1c12,  0.04);
    VI.ForceI (pinb1c34, -0.04);
    VI.Gate (pinb1c12, VI_GATE_ON);
    VI.Gate (pinb1c34, VI_GATE_ON);
    myDM.Wait(0.2);
    if (UsingTester())
    {
        CHECK_EQUAL(VI_ALARM_CLAMP_MAX, VI.ReadAlarms(pinb1c12));
        CHECK_EQUAL(VI_ALARM_CLAMP_MIN, VI.ReadAlarms(pinb1c34));
    }

    VI.ForceV (pinb1c12,  0.8);
    VI.ForceV (pinb1c34, -0.8);
    myDM.Wait(0.2);
    CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pinb1c12));
    CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pinb1c34));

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
        DumpDebug1ML("RippleSetGetM");

    // Initial
    CHECK_EQUAL(VI_RIPPLE_DISCONNECTED, VI.GetRippleConnectPath(pinb1c12));
    CHECK_EQUAL(VI_RIPPLE_NONINVERTED, VI.GetRippleConnectMode(pinb1c12));
    CHECK_EQUAL(1.6, VI.GetRippleGain(pinb1c12));
    // Ripple Execute
    VI.ConnectRipple    (pinb1c12, VI_RIPPLE_TO_DUT, VI_RIPPLE_INVERTED);
    VI.SetRippleGain    (pinb1c12, 1.6);
    CHECK_EQUAL(VI_RIPPLE_TO_DUT, VI.GetRippleConnectPath(pinb1c12));
    CHECK_EQUAL(VI_RIPPLE_INVERTED, VI.GetRippleConnectMode(pinb1c12));
    CHECK_EQUAL(1.6, VI.GetRippleGain(pinb1c12));

    VI.DisconnectRipple (pinb1c12);
//    VI.SetRippleGain    (pinb1c12, 1.7);
    CHECK_EQUAL(VI_RIPPLE_DISCONNECTED, VI.GetRippleConnectPath(pinb1c12));
    CHECK_EQUAL(VI_RIPPLE_NONINVERTED, VI.GetRippleConnectMode(pinb1c12));
    CHECK_EQUAL(1.6, VI.GetRippleGain(pinb1c12));

    VI.SetDebugTrace (0);
}
#endif // ifdef RIPPLE

#ifdef RIPPLE
TEST(RippleSetGetML)
{   // Rails are not configuratable in HCOVI.
    PinML pinb1c12   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    VI.SetDebugTrace (TRACE_MODE);
    if (TRACE_MODE)
        DumpDebug1ML("RippleSetGetML");

    // Initial
    CHECK_EQUAL(VI_RIPPLE_DISCONNECTED, VI.GetRippleConnectPath(pinb1c12));
    CHECK_EQUAL(VI_RIPPLE_NONINVERTED, VI.GetRippleConnectMode(pinb1c12));
    CHECK_EQUAL(1.6, VI.GetRippleGain(pinb1c12));
    // Ripple Execute
    VI.ConnectRipple    (pinb1c12, VI_RIPPLE_TO_DUT, VI_RIPPLE_INVERTED);
    VI.SetRippleGain    (pinb1c12, 1.6);
    CHECK_EQUAL(VI_RIPPLE_TO_DUT, VI.GetRippleConnectPath(pinb1c12));
    CHECK_EQUAL(VI_RIPPLE_INVERTED, VI.GetRippleConnectMode(pinb1c12));
    CHECK_EQUAL(1.6, VI.GetRippleGain(pinb1c12));

    VI.DisconnectRipple (pinb1c12);
//    VI.SetRippleGain    (pinb1c12, 1.7);
    CHECK_EQUAL(VI_RIPPLE_DISCONNECTED, VI.GetRippleConnectPath(pinb1c12));
    CHECK_EQUAL(VI_RIPPLE_NONINVERTED, VI.GetRippleConnectMode(pinb1c12));
    CHECK_EQUAL(1.6, VI.GetRippleGain(pinb1c12));

    VI.SetDebugTrace (0);
}
#endif //ifdef RIPPLE

TEST(CompensationSetGetM)
{   // Test compenasation by measuring a ramp.
    PinM pinb1c12   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    VI.SetDebugTrace (TRACE_MODE);
    if (TRACE_MODE)
        DumpDebug1ML("CompensationSetGetM");

    // Initial
    CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pinb1c12));
    CHECK_EQUAL(0.0, VI.GetCompensationVCload(pinb1c12));
    // Default
    VI.SetDefaultBandwidth (pinb1c12);
    CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pinb1c12));
    CHECK_EQUAL(0.0, VI.GetCompensationVCload(pinb1c12));
    // Set
    VI.SetBandwidthV (pinb1c12, VI_COMP_MIN_SETTLING_TIME, 0.0003);
    CHECK_EQUAL(VI_COMP_MIN_SETTLING_TIME, VI.GetCompensationVType(pinb1c12));
    CHECK_EQUAL(0.0003, VI.GetCompensationVCload(pinb1c12));
    // Force
    VI.ForceV (pinb1c12, 3.2,  13.0);
    CHECK_EQUAL(VI_COMP_MIN_SETTLING_TIME, VI.GetCompensationVType(pinb1c12));
    CHECK_EQUAL(0.0003, VI.GetCompensationVCload(pinb1c12));
    // Set Again
    VI.SetBandwidthV (pinb1c12, VI_COMP_MIN_OVERSHOOT, 0.0003);
    CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pinb1c12));
    CHECK_EQUAL(0.0003, VI.GetCompensationVCload(pinb1c12));
    // Default
    VI.SetDefaultBandwidth (pinb1c12);
    CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pinb1c12));
    CHECK_EQUAL(0.0003, VI.GetCompensationVCload(pinb1c12));

    VI.SetDebugTrace (0);
}

TEST(CompensationSetGetML)
{   // Test compenasation by measuring a ramp.
    PinML pinb1c12   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    VI.SetDebugTrace (TRACE_MODE);
    if (TRACE_MODE)
        DumpDebug1ML("CompensationSetGetML");

    // Initial
    CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pinb1c12));
    CHECK_EQUAL(0.0003, VI.GetCompensationVCload(pinb1c12));   // Previous Test
    // Default
    VI.SetDefaultBandwidth (pinb1c12);
    CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pinb1c12));
    CHECK_EQUAL(0.0003, VI.GetCompensationVCload(pinb1c12));
    // Set
    VI.SetBandwidthV (pinb1c12, VI_COMP_MIN_SETTLING_TIME, 0.0003);
    CHECK_EQUAL(VI_COMP_MIN_SETTLING_TIME, VI.GetCompensationVType(pinb1c12));
    CHECK_EQUAL(0.0003, VI.GetCompensationVCload(pinb1c12));
    // Force
    VI.ForceV (pinb1c12, 3.2,  13.0);
    CHECK_EQUAL(VI_COMP_MIN_SETTLING_TIME, VI.GetCompensationVType(pinb1c12));
    CHECK_EQUAL(0.0003, VI.GetCompensationVCload(pinb1c12));
    // Set Again
    VI.SetBandwidthV (pinb1c12, VI_COMP_MIN_OVERSHOOT, 0.0003);
    CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pinb1c12));
    CHECK_EQUAL(0.0003, VI.GetCompensationVCload(pinb1c12));
    // Default
    VI.SetDefaultBandwidth (pinb1c12);
    CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pinb1c12));
    CHECK_EQUAL(0.0003, VI.GetCompensationVCload(pinb1c12));

    VI.SetDebugTrace (0);
}

TEST(RailsSetGetM)
{   // Rails are not configuratable in HCOVI.
    PinM pinb1c12   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    VI.SetDebugTrace (TRACE_MODE);
    if (TRACE_MODE)
        DumpDebug1ML("RailsSetGetM");
    // Initial
    CHECK_EQUAL(-20, VI.GetRailVmin(pinb1c12));
    CHECK_EQUAL( 20, VI.GetRailVmax(pinb1c12));
    // Set
    VI.SetRailsV (pinb1c12, 20, -20);
    CHECK_EQUAL(-20, VI.GetRailVmin(pinb1c12));
    CHECK_EQUAL( 20, VI.GetRailVmax(pinb1c12));
    // Set wrong
    VI.SetRailsV (pinb1c12, 44, -32);
    CHECK_EQUAL(-20, VI.GetRailVmin(pinb1c12));
    CHECK_EQUAL( 20, VI.GetRailVmax(pinb1c12));
    VI.SetDebugTrace (0);
}

TEST(RailsSetGetML)
{   // Rails are not configuratable in HCOVI.
    PinML pinb1c12   = "pinb1c12";      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively. 
    VI.SetDebugTrace (TRACE_MODE);
    if (TRACE_MODE)
      DumpDebug1ML("RailsSetGetML");
    // Initial
    CHECK_EQUAL(-20, VI.GetRailVmin(pinb1c12));
    CHECK_EQUAL( 20, VI.GetRailVmax(pinb1c12));
    // Set
    VI.SetRailsV (pinb1c12, 20, -20);
    CHECK_EQUAL(-20, VI.GetRailVmin(pinb1c12));
    CHECK_EQUAL( 20, VI.GetRailVmax(pinb1c12));
    // Set wrong
    VI.SetRailsV (pinb1c12, 44, -32);
    CHECK_EQUAL(-20, VI.GetRailVmin(pinb1c12));
    CHECK_EQUAL( 20, VI.GetRailVmax(pinb1c12));
    VI.SetDebugTrace (0);
}

#endif
