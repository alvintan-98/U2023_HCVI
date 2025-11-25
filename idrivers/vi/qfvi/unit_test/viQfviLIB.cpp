////////////////////////////////////////////////////////////////////////////////
// LTX-Credence 2014,
// Levon Babayan
// EUT for the QFVI driver - HUT now separate
////////////////////////////////////////////////////////////////////////////////

#include <RunTimeData.hxx>
#include <unit_test/LtxUtso.h>
#include "UnisonDriver.h"
// #include "UTLDriverManager.h"

// idrivers/config
#include "config/xseries_qfvi/QFVIGlobals.h"
#ifndef IGNORE_CBITS
#include "support_lib/include/system/CbitCtrl.h"
#endif
#include "manager/TesterBusIf.h"
#include "config/phx_qfvi/QFVI_MatrixDefines.h"
#include "cosmlib/time/CpuTickTime.h"

extern bool LtxSoftwareUnitTest;

using namespace LTXC;

const double Precision = .0001;

// Ground sense voltage:
const double Vgs = 0.0; //      0.211;

UTL::UTL_TIME UTL::TIME;

namespace {
	UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

    // return true is on simulator
    bool isSim() {
       static bool isSim = dvrMgr->isSimulator();
       return isSim;
    }
    // return true if QFVIx (PHX tester instrument)
    bool isQFVIx()
    {
    	static bool isQFVIx = (!(Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))); // is tester type Phoenix ?
    	return isQFVIx;
    }

    bool isHUT()
    {
        return UTL::SYS.GetProgramFileName().Length() != 0;
    }

    bool SetupEntryObject(const char *Name)
    {
      BaseSymbol *symb = TR_FindSymbol(Name);
      bool ret = false;
      if (symb != NULL) {
        switch(symb -> GetType()) {
        case EV_PAT_SETUP: {
          EVO_PatSetup *setup = (EVO_PatSetup *)symb;
          ev_RunTime. SetLastPatSetup(setup, true);
          boolean stat = symb -> Execute();
          int cid = ev_RunTime.GetLastSpecCxt ();
          setup -> LoadTiming(/*cid*/);
          ev_RunTime.RegisterPatSetup(setup);
          ret = true;
          break;
        }
        case EV_THREAD:
          break;
        case EV_SPEC:
          break;
        case EV_MASK:
          ((EVO_Mask *)symb) -> Setup();
          ret = true;
          break;
        case EV_LEVELS:
          symb -> Execute();
          ret = true;
          break;
        case EV_FLOWNODE:
          ev_RunTime.RegisterFlowNode((EVO_FlowNode *)symb);
          ((EVO_FlowNode *)symb) -> ExecSpec();
          ret = true;
          break;
        case EV_SYNC_REFERENCE:
          ret = ((EVO_SyncReference *) symb) -> Execute();
          break;
        }
      }
      return ret;
    }

    void CloseCbitsAdapter(PinML pins)
	{
#ifndef IGNORE_CBITS
		std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
		if (testerType.empty())
			return; // no tester type found (when no user_config)

		if (!testerType.compare("Xseries") && !isSim()) { // legacy tester
			CloseCbits (pins, ECBIT);
		}
		else if (!testerType.compare("PHX")) {
		}
#endif
	}
	void OpenCbitsAdapter(PinML pins)
	{
#ifndef IGNORE_CBITS
		std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
		if (testerType.empty())
			return; // no tester type found (when no user_config)
		if (!testerType.compare("Xseries") && !isSim()) { // legacy tester
			OpenCbits (pins, ECBIT);
		}
		else if (!testerType.compare("PHX")) {
		}
#endif
	}
}

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    if(isHUT()) {
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(979, 1574, 0, 100) +  // Osprey
                                                 UT_LoadBoard(974, 1555, 0, 100))); // SQA_xUT
    }
}

TEST(Check_Resources)
{
    // run on simulator

    if ( ! isSim())
    return;

if (isQFVIx())
{

    printf ("\n\n--- Check Resources ---\n");

      Core::ResourceManager &tbusRMgr(Core::ResourceManager::Reference());
//	  tbusRMgr.displayConfig(std::cout, Core::ConfigDisplay::Extra);
//	  std::cout<<std::endl;

      UTL_RESOURCE_MANAGER *utlRMgr(UTL_RESOURCE_MANAGER::instance());
      int iDescriptorsCount = utlRMgr->GetDescriptorNum();
      std::cout << "Descriptor count is " << iDescriptorsCount << std::endl;
      UTL_RESOURCE_DESCRIPTOR *pRDcr = NULL;
      for(int iDescIndex = 0; iDescIndex < iDescriptorsCount; ++iDescIndex)
      {
	  UTL_RESOURCE_DESCRIPTOR *pTmpRDcr = utlRMgr->GetDescriptorByIndex(iDescIndex);
	  if(pTmpRDcr && !strcmp(pTmpRDcr->GetResourceTypeName(), UTL_HWTYPE_QFVI))
	  {
	      pRDcr = pTmpRDcr;
	      break;
	  }
      }
      if(pRDcr)
      {
	  std::cout << "Resources count is " << pRDcr->GetResourceNum() << std::endl;
	  std::cout << "Channels count is " << pRDcr->GetNumChannelsPerBoard() << std::endl;
	  std::cout << "First resource is " << pRDcr->GetFirstResource() << std::endl;
	  bool failed = false;
	  int resNum = pRDcr->GetResourceNum();
	  int firstRes = pRDcr->GetFirstResource();
	  for(int Res = firstRes; Res < (firstRes + resNum); ++Res)
	  {
		  bool valid;
	      int module = 0;
	      int slot = -1;
	      int channel = -1;
	      utlRMgr->GetSlotAndChannel(Res, slot, channel);
	      // int instance = utlRMgr->GetInstance(Res);
	      const char *rsrcName(utlRMgr->GetResourceName(Res));
		  Core::Resource tbusRsrc(rsrcName, &valid);

		  const utl_PinSRec &pinSRec(utl_PinSRec::Lookup(tbusRsrc.getFirstResourceItem()));
		  if (slot     != pinSRec.GetBoardSlot())    valid = false;
		  if (channel  != pinSRec.GetBoardChannel()) valid = false;
		  // if (instance != pinSRec.GetInstance())     valid = false;

			int instance(Phoenix::QFVI_MatrixDefines::calcChanId(pinSRec.GetTesterBusResourceItem().getInstrRelativeId()));
			instance += (pinSRec.GetTesterBusResourceItem().getInstrInfo().getInstanceIndex() * Phoenix::QFVI_MatrixDefines::ChanSize) + 1;

	      std::cout <<"  " <<std::setw(20)<< rsrcName 
					<<"  Slot=" << std::setw(2) << slot
					<<", Channel=" << channel
					<<", Instance=" <<std::setw(2) <<instance
					<<", InstrRelId="<<std::setw(2) << pinSRec.GetTesterBusResourceItem().getInstrRelativeId()
					<<", Pgid=" << std::setw(5) << pinSRec.GetPgid()
					<<", PinName=" << pinSRec.GetPinName()
					<<", TesterBus:Rsrc= "<< tbusRsrc;
		  if (!valid) {
			  failed = true;
			  std::cout << " **NotValid";
		  }
	      std::cout << std::endl;
	  }
	  if (failed)
	      std::cout << "Check Resources is failed." << std::endl;
	  }
}
}

// Test the default status values
// Defaults are tested after testprogram load and again after start-of-test TEST(Defaults)
TEST(Defaults)
{
  // run both on simulator and tester

  printf ("\n--- Defaults ---\n");

  PinML pins("allqvfipins");
  CHECK(pins.Valid());

  VI.Initialize (pins);
  VI.SetDefaultBandwidth(pins);

  // loop twice: first loop for POST_LOAD and second loop for PROGRAM_START
  for (int cnt = 0; cnt < 2; ++cnt) {
	// Config
	CHECK_EQUAL(QFVI_MAX_VOLTAGE, VI.GetConfigV(pins));
	CHECK_EQUAL(QFVI_MAX_CURRENT, VI.GetConfigI(pins));
	CHECK_EQUAL(VI_CONFIG_PULSED, VI.GetConfigMode(pins));

	// Connect
	CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pins));
	CHECK_EQUAL(VI_MODE_LOCAL, VI.GetConnectMode(pins));
	CHECK_EQUAL(VI_MODE_REMOTE, VI.GetConnectDZMode(pins));
	CHECK_EQUAL(VI_SWITCH_AUTO, VI.GetSwitchMode(pins));
	CHECK_EQUAL(VI_GATE_OFF_LOZ, VI.GetGateState(pins));
	CHECK_EQUAL(VI_GATE_NO_AUTO_OFF, VI.GetGateMode(pins));

	// Force / Clamps
	CHECK_EQUAL(VI_FORCE_V, VI.GetForceType(pins));
	CHECK_EQUAL(0.0, VI.GetForceV(pins));
	CHECK_EQUAL(QFVI_INIT_VRANGE, VI.GetForceVRange(pins));
	CHECK_EQUAL(QFVI_INIT_ICLAMP_MAX, VI.GetClampImax(pins));
	CHECK_EQUAL(QFVI_INIT_ICLAMP_MIN, VI.GetClampImin(pins));
	CHECK_EQUAL(QFVI_INIT_VCLAMP_MAX, VI.GetClampVmax(pins));
	CHECK_EQUAL(QFVI_INIT_VCLAMP_MIN, VI.GetClampVmin(pins));

	// Measure
	CHECK_CLOSE(UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins), 1e-10);
	CHECK_EQUAL(QFVI_INIT_VRANGE, VI.GetMeasureVRange(pins));
	CHECK_CLOSE(QFVI_INIT_IRANGE, VI.GetMeasureIRange(pins), 1e-10);
	CHECK_EQUAL(1, VI.GetMeasureSamples(pins));
	CHECK_CLOSE(QFVI_SAMPLE_PERIOD_MINIMUM_R, VI.GetMeasureDelay(pins), 1e-10);
	CHECK_EQUAL(VI_FILTER_LOW_PASS, VI.GetMeasureFilterType(pins));
	CHECK_EQUAL(20e3, VI.GetMeasureFilterFrequency(pins));
	CHECK_EQUAL(MEASURE_PARALLEL, VI.GetMeasureMethod());

	CHECK_EQUAL(VI_MEASURE_UNDEFINED, VI.GetMeasureType(pins));
	CHECK_EQUAL(VI_MEASURE_AVERAGE, VI.GetMeasureMode(pins));

	// Bandwidth and Compensation
	CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pins));
	CHECK_EQUAL(false, VI.GetAmmeterCompensationState(pins));
	CHECK_CLOSE(QFVI_MIN_BANDWIDTH, VI.GetBandwidth(pins), 1e-10);
	FloatM1D factorsT1( pins.GetNumPins() );
	FloatM1D factorsT2( pins.GetNumPins() );
	FloatM1D factorsGain( pins.GetNumPins() );
	VI.GetBandwidthFactors( pins, factorsT1, factorsT2, factorsGain );
	CHECK_CLOSE( 0.0, factorsGain, 1e-10 );


	// Misc
	CHECK_CLOSE( 1.0, VI.GetTimeout(), 1e-10 );
	CHECK_EQUAL(VI_ALARM_NONE, VI.ReadAlarms(pins));
	CHECK_EQUAL(1.0, VI.ReadDutyCycleCredit(pins));
	CHECK_EQUAL(QFVI_ZERO_MAX_VOLTAGE, VI.GetRailVmax(pins));
	CHECK_EQUAL(QFVI_ZERO_MIN_VOLTAGE, VI.GetRailVmin(pins));
	CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));
// added 2 lines
	CHECK_EQUAL(VI_RAILS_BALANCED, VI.GetRailsMode(pins));
	CHECK_EQUAL(true, VI.GetAutoRailsState(pins));

	if (isQFVIx())
	{
	// Transient Detect
	CHECK_EQUAL(false, VI.GetTransientEnable(pins));
	CHECK_EQUAL(VI_MEASURE_V, VI.GetTransientType(pins));
	CHECK_EQUAL(VI_TRANSIENT_TRIP_BOTH, VI.GetTransientMode(pins));
	CHECK_EQUAL(QFVI_MAX_VOLTAGE, VI.GetTransientHighLimit(pins));
	CHECK_EQUAL(QFVI_MIN_VOLTAGE, VI.GetTransientLowLimit(pins));
	}
	// test again after sot
	dvrMgr->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_START);
  }
}  // TEST(Defaults)



// Test the noop routines
// Test APIs which are not supported and not issuing an error (noop, bypass)
TEST(NoOp)
{
  // run on simulator only
  if ( ! isSim())
    return;

  printf ("\n--- NoOp ---\n");

  PinML pins("allqvfipins");

  // Connect
  VI.SetSwitchMode(pins, VI_SWITCH_AUTO);
  CHECK_EQUAL(VI_SWITCH_AUTO, VI.GetSwitchMode(pins));

  // Measure
  VI.InitializeMeasure (pins);
  CHECK_EQUAL(VI_FILTER_LOW_PASS, VI.GetMeasureFilterType(pins));
  CHECK_CLOSE(UTL_FAIL_VALUE, VI.GetInvalidMeasureValue(pins), 1e-10);
  CHECK_EQUAL(1, VI.GetMeasureSamples(pins));
  CHECK_CLOSE(QFVI_SAMPLE_PERIOD_MINIMUM_R, VI.GetMeasureDelay(pins), 1e-10);
  CHECK_EQUAL(QFVI_INIT_VRANGE, VI.GetMeasureVRange(pins));

  VI.SetMeasureFilter(pins, VI_FILTER_LOW_PASS, 10000.0);
  CHECK_EQUAL(VI_FILTER_LOW_PASS, VI.GetMeasureFilterType(pins));
  VI.SetMeasureFilter(pins, VI_FILTER_BYPASS, 1990.0);
  CHECK_EQUAL(VI_FILTER_BYPASS, VI.GetMeasureFilterType(pins));
  VI.ClearMeasurements(pins);

  // Compensation
  VI.SetDefaultBandwidth(pins);
  // Test VI_COMPENSATION_TYPE
  VI.SetBandwidthV(pins, VI_COMP_MIN_RISE_TIME, 10e-9);
  CHECK_EQUAL(VI_COMP_MIN_SETTLING_TIME, VI.GetCompensationVType(pins));
  VI.SetBandwidthV(pins, VI_COMP_MIN_OVERSHOOT, 0.0);
  CHECK_EQUAL(VI_COMP_MIN_OVERSHOOT, VI.GetCompensationVType(pins));

  // Miscellaneous
  CHECK_EQUAL(1.0, VI.ReadDutyCycleCredit(pins));
  VI.SetAccuracy(pins, VI_ACCURACY_HIGH);
  CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));
  VI.SetAccuracy(pins, VI_ACCURACY_LOW);
  CHECK_EQUAL(VI_ACCURACY_HIGH, VI.GetAccuracy(pins));
  CHECK_CLOSE( 0.0, VI.ReadOutputResistance( pins ), 1e-10 );
}


// Test the Constraints routines
TEST(Constraints)
{
  printf ("\n--- Constraints ---\n");

  PinML pins("allqvfipins");
  // Config

  // Connect

  // Force
  FloatS1D    fmin, fmax;
  UnsignedS1D minUnsigned, maxUnsigned;

  VI.GetConstraints (pins, VI_CONSTR_CONFIG_V, fmax, fmin);
  CHECK(fmax ==  QFVI_MAX_VOLTAGE);
  CHECK(fmin ==  QFVI_MIN_VOLTAGE);

  VI.GetConstraints(pins, VI_CONSTR_CONFIG_I, fmax, fmin);
  CHECK(fmax ==  QFVI_MAX_CURRENT);
  CHECK(fmin ==  QFVI_MIN_CURRENT);

  VI.GetConstraints (pins, VI_CONSTR_GATE_TIME, fmax, fmin);
  CHECK (fmax == QFVI_MAX_GATE_TIME);
  CHECK (fmin == QFVI_MIN_GATE_TIME);

// ------------------------
  // Force and ranges:
  VI.GetConstraints (pins, VI_CONSTR_VFORCE, fmax, fmin); //?? PR_VFORCE_RANGE
  CHECK_EQUAL( QFVI_MAX_VOLTAGE, fmax );
  CHECK_EQUAL( QFVI_MIN_VOLTAGE, fmin );

  VI.GetConstraints (pins, VI_CONSTR_VMEASURE, fmax, fmin); //?? PR_MEASURE_VRANGE
  CHECK_EQUAL( QFVI_MAX_VOLTAGE, fmax );
  CHECK_EQUAL( QFVI_MIN_VOLTAGE, fmin );

  VI.GetConstraints (pins, VI_CONSTR_IFORCE, fmax, fmin); //?? PR_IFORCE_RANGE
  CHECK_EQUAL( QFVI_MAX_CURRENT, fmax );
  CHECK_EQUAL( QFVI_MIN_CURRENT, fmin );

  VI.GetConstraints (pins, VI_CONSTR_IMEASURE, fmax, fmin); //?? PR_MEASURE_IRANGE
  CHECK_EQUAL( QFVI_MAX_CURRENT, fmax );
  CHECK_EQUAL( QFVI_MIN_CURRENT, fmin );

	// Clamps:
  VI.GetConstraints (pins, VI_CONSTR_VCLAMP_MAX, fmax, fmin);
  CHECK_EQUAL( QFVI_MAX_VOLTAGE, fmax );
  CHECK_EQUAL( 0, fmin );

  VI.GetConstraints (pins, VI_CONSTR_VCLAMP_MIN, fmax, fmin);
  CHECK_EQUAL( 0, fmax );
  CHECK_EQUAL( QFVI_MIN_VOLTAGE, fmin );

  VI.GetConstraints (pins, VI_CONSTR_ICLAMP_MAX, fmax, fmin);
  CHECK_EQUAL( QFVI_MAX_CURRENT, fmax );
  CHECK_EQUAL( 0, fmin );

  VI.GetConstraints (pins, VI_CONSTR_ICLAMP_MIN, fmax, fmin);
  CHECK_EQUAL( QFVI_MIN_CURRENT, fmin );
  CHECK_EQUAL( 0, fmax );

	// Measure parameters:
  VI.GetConstraints (pins, VI_CONSTR_MEASURE_SAMPLES, maxUnsigned, minUnsigned);
  CHECK(minUnsigned == 1);
  CHECK(maxUnsigned == QFVI_MAX_SAMPLES);

  VI.GetConstraints (pins, VI_CONSTR_MEASURE_DELAY, fmax, fmin);
  CHECK(fmin == QFVI_SAMPLE_PERIOD_MINIMUM_R);
  CHECK(fmax == QFVI_SAMPLE_PERIOD_MAXIMUM);

  VI.GetConstraints (pins, VI_CONSTR_CLOAD, fmax, fmin);
  CHECK(fmin == 0);
  CHECK(fmax == DBL_MAX);

  VI.GetConstraints (pins, VI_CONSTR_RIPPLE_GAIN, fmax, fmin);
  CHECK (fmax == 1);
  CHECK (fmin == 1);

  VI.GetConstraints (pins, VI_CONSTR_COMP_GAIN, fmax, fmin); // bandwide_gain
  CHECK (fmin == 0);
  CHECK (fmax == QFVI_MAX_BANDWIDTH_GAIN);

  VI.GetConstraints(pins, VI_CONSTR_BANDWIDTH_FREQUENCY, fmax, fmin);
  CHECK (fmax == QFVI_MAX_BANDWIDTH);
  CHECK (fmin == QFVI_MIN_BANDWIDTH);

  VI.GetConstraints(pins, VI_CONSTR_TRANSIENT_VOLTAGE, fmax, fmin);
  CHECK_EQUAL(QFVI_MAX_VOLTAGE * 1 + 1.0, fmax);
  CHECK_EQUAL(QFVI_MIN_VOLTAGE * 1 - 1.0, fmin);

  VI.GetConstraints(pins, VI_CONSTR_TRANSIENT_CURRENT, fmax, fmin);
  CHECK_EQUAL(QFVI_MAX_CURRENT * 1 * 1.1, fmax);
  CHECK_EQUAL(QFVI_MIN_CURRENT * 1 * 1.1, fmin);
}


// Test DUT Connection path verification
TEST(DUT_Connection_path)
{
if (isQFVIx())
{
  printf ("\n--- DUT Connection path ---\n");

  PinML pins("allqvfipins");
  PinML pin13B_24C("pin5+pin6");
  PinML pin_D("pin7+pin8");
  PinML pin_15Alt_A("pin9");
  PinML pin_26Alt_B("pin10");

  VI.Initialize (pins);
  VI.Initialize (pin13B_24C);
  VI.Initialize (pin_D);
  VI.Initialize (pin_15Alt_A);
  VI.Initialize (pin_26Alt_B);

  //
  PinML matrixPins("pin9+pin10");
  MATRIX.Disconnect(pins, true); // clean all
  MATRIX.Disconnect(matrixPins, true); // clean all
  TIME.Wait (8 msec);  // ??? why it need

  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL); // ????
  TIME.Wait (8 msec);  // ??? why it need

  VI.Disconnect(pins); // ???

  MATRIX.Connect(pins,   matrixPins, false);
  TIME.Wait (8 msec);  // ??? why it need

  VI.Connect("pin7+pin8", VI_TO_DUT, VI_MODE_LOCAL); // ????

  MATRIX.Disconnect(pins, true); // clean all
  TIME.Wait (8 msec);  // ??? why it need

  VI.Disconnect("pin7+pin8"); // ???

  // have to test connect before disconnect, because of cached defaults
  enum { VIConnectPathSize = 1, VIConnectModeSize = 3 };
  VI_CONNECT_PATH paths[VIConnectPathSize] = { VI_TO_DUT };
  VI_CONNECT_MODE modes[VIConnectModeSize] = { VI_MODE_LOCAL, VI_MODE_REMOTE, VI_MODE_VM };

  PinML  pin_tmp;
  PinML  pin_list[] = { pin13B_24C, pin_D, pin_15Alt_A , pin_26Alt_B};
  VIConnectPathM1D path;
  VIConnectModeM1D modehs;
  VIConnectModeM1D models;

  for (int i = 0; i < 4; i++)
   {
 	 pin_tmp = pin_list[i];

 	 // test VI.Connect(PinML, path, mode)
 	 VI.Connect(pin_tmp, VI_TO_DUT, VI_MODE_LOCAL);
 	 VI.ConnectDZ(pin_tmp, VI_MODE_REMOTE);
 	 path = VI.GetConnectPath(pin_tmp);
 	 modehs = VI.GetConnectMode(pin_tmp);
 	 models = VI.GetConnectDZMode(pin_tmp);
 	 CHECK(path == VI_TO_DUT && modehs == VI_MODE_LOCAL && models == VI_MODE_REMOTE);

 	 VI.Connect(pin_tmp, VI_TO_DUT, VI_MODE_REMOTE);
 	 VI.ConnectDZ(pin_tmp, VI_MODE_LOCAL);
 	 path = VI.GetConnectPath(pin_tmp);
 	 modehs = VI.GetConnectMode(pin_tmp);
 	 models = VI.GetConnectDZMode(pin_tmp);
 	 CHECK(path == VI_TO_DUT && modehs == VI_MODE_REMOTE && models == VI_MODE_LOCAL);

 	 VI.Connect(pin_tmp, VI_TO_DUT, VI_MODE_VM);
 	 VI.ConnectDZ(pin_tmp, VI_MODE_REMOTE);
 	 path = VI.GetConnectPath(pin_tmp);
 	 modehs = VI.GetConnectMode(pin_tmp);
 	 models = VI.GetConnectDZMode(pin_tmp);
 	 CHECK(path == VI_TO_DUT && modehs == VI_MODE_VM && models == VI_MODE_REMOTE);

 	 VI.SetSwitchMode(pin_tmp, VI_SWITCH_AUTO);
 	 VISwitchModeM1D value = VI.GetSwitchMode(pin_tmp);
 	 CHECK(value == VI_SWITCH_AUTO);

 	  // test Disconnect
 	 VI.Disconnect(pin_tmp);
 	 path = VI.GetConnectPath(pin_tmp);
 	 modehs = VI.GetConnectMode(pin_tmp);
 	 models = VI.GetConnectDZMode(pin_tmp);
 	 CHECK(path == VI_DISCONNECTED && modehs == VI_MODE_LOCAL && models == VI_MODE_REMOTE);
   }

  PinML pin_g("allqvfipins");

  // Matrix Connection
  MATRIX.Connect(pin_g);  // Leaf close method
  TIME.Wait (8 msec);  // ??? why it need
  ConnectStateM1D stateM1D = MATRIX.GetConnectState(pin_g);
  CHECK_EQUAL(CONNECT_ON, stateM1D);

  MATRIX.Disconnect(pin_g, false); // otherwise leaf open.
  TIME.Wait (8 msec);  // ??? why it need
  stateM1D = MATRIX.GetConnectState(pin_g);
  CHECK_EQUAL(CONNECT_OFF, stateM1D);

  // Path method
  MATRIX.Connect(pin_g,   matrixPins, false);
  TIME.Wait (8 msec);  // ??? why it need
  stateM1D = MATRIX.GetConnectState(pin_g, matrixPins);
  CHECK_EQUAL(CONNECT_ON, stateM1D);

  MATRIX.Disconnect(pin_g, false); // clean all
  TIME.Wait (8 msec);  // ??? why it need
  stateM1D = MATRIX.GetConnectState(pin_g, matrixPins);
  CHECK_EQUAL(CONNECT_OFF, stateM1D);

  MATRIX.Connect(pin_g,   matrixPins, true);
  TIME.Wait (8 msec);  // ??? why it need
  stateM1D = MATRIX.GetConnectState(pin_g, matrixPins);
  CHECK_EQUAL(CONNECT_ON, stateM1D);

  MATRIX.Disconnect(pin_g, true); // clean all
  TIME.Wait (8 msec);  // ??? why it need
  stateM1D = MATRIX.GetConnectState(pin_g, matrixPins);
  CHECK_EQUAL(CONNECT_OFF, stateM1D);


    // test ForceV and MeasureV
//	pin_D       = pin7 + pin8 (1_D,  3_D;   2_D,  4_D) ; 100K
//	pin_15Alt_A = pin9        (1_AltA,  5_AltA)        ; 4K
//	pin_26Alt_B = pin10       (2_AltB,  6_AltB)        ; 10
//	pin13B_24C  = pin5 + pin6 (1_B,  3_B;   2_C,  4_C)
//	pin18B_48C  = pin12 + pin13 (1_B,  8_B;   4_C,  8_C)
//	PinML  pin_list_1[] = { pin_D, pin_15Alt_A, pin13B_24C};
//	PinML pin18B_48C("pin12+pin13);

	double clamp_list[] = {5e-5, 5e-3, 0.5, 5e-4, 5e-2};
	PinML  pin_list_1[] = { pin_D, pin_15Alt_A, pin_26Alt_B};
	double ACC1 = 0.1;	// 10%

	for (int i = 0; i < 3; i++)
	{
		pin_tmp = pin_list_1[i];
//		cout << "i = "<< i << endl;
//		cout << "Pin Temp = "<< pin_tmp << endl;

		int num_pins = pin_tmp.GetNumPins();
		FloatM1D measresi(num_pins);
		FloatM1D measresv(num_pins);

		FloatM1D force_temp     (num_pins, 4);
		FloatM1D f_range_temp   (num_pins, 5);
		FloatM1D hclamp_temp    (num_pins, clamp_list[i]);
		FloatM1D lclamp_temp    (num_pins, -clamp_list[i]);
		FloatM1D mv_range_temp  (num_pins, 5);
		FloatM1D irange_temp    (num_pins, clamp_list[i]);
		FloatM1D measv_exp_temp (num_pins, 4);
		FloatM1D rail_min 		(num_pins, 0.0);
		FloatM1D rail_max 		(num_pins, 5.0);
		IntM1D 	 samples_temp	(num_pins, 1);

		VI.Initialize( pin_tmp );
		VI.ForceV ( pin_tmp, 0 V );
		VI.Connect ( pin_tmp, VI_TO_DUT, VI_MODE_LOCAL );
		VI.Gate ( pin_tmp, VI_GATE_ON );

		VI.SetMeasureDelay ( pin_tmp, 5.04 usec );
		VI.SetBandwidthV ( pin_tmp, VI_COMP_MIN_RISE_TIME, 1 );
		VI.SetBandwidth  (pin_tmp, 80000);
		VI.SetBandwidthFactors ( pin_tmp, UTL_VOID, UTL_VOID, 0 );
		VI.SetMeasureMethod (MEASURE_SERIAL);
		//	  VI.SetMeasureMethod (MEASURE_PARALLEL);

		VI.ForceV (pin_tmp, 0 V);
		VI.SetRailsV ( pin_tmp, rail_max, rail_min);
		TIME.Wait (15 msec);
		VI.Connect (pin_tmp, VI_TO_DUT, VI_MODE_REMOTE);
		TIME.Wait (10 msec);  // ??? why it need
		VI.Gate (pin_tmp, VI_GATE_ON);

		VI.SetMeasureIRange ( pin_tmp, irange_temp );
		VI.SetMeasureVRange ( pin_tmp, mv_range_temp );
		VI.Force ( pin_tmp, VI_FORCE_V, force_temp, f_range_temp, hclamp_temp,lclamp_temp );
		//		TIME.Wait (3 msec);
		VI.MeasureVAverage ( pin_tmp, measresv, measv_exp_temp );
		CHECK_CLOSE( measv_exp_temp, measresv, MATH.Abs( measv_exp_temp * ACC1 ) );

		VI.Disconnect ( pin_tmp );
		VI.Gate ( pin_tmp, VI_GATE_OFF_LOZ );
		TIME.Wait (10 msec);
	}

//  test using single pin
//  int idx = 0;
//  for (PinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr, ++idx) {
//    PinM pin(*pItr);
  for (int idx = 0; idx < pins.GetNumPins(); ++idx)
  {
	PinM pin(pins[idx]);

	// test VI.Connect(PinM, path, mode)
	VI.Connect(pin, VI_TO_DUT, VI_MODE_REMOTE);
	VI.ConnectDZ(pin, VI_MODE_REMOTE);
	CHECK_EQUAL( VI_TO_DUT, VI.GetConnectPath(pin) );
	CHECK_EQUAL( VI_MODE_REMOTE, VI.GetConnectMode(pin) );
	CHECK_EQUAL( VI_MODE_REMOTE, VI.GetConnectDZMode(pin) );

	// test Disconnect to restore the pin's setup to default
	VI.Disconnect(pin);
	CHECK_EQUAL( VI_DISCONNECTED, VI.GetConnectPath(pin) );
	CHECK_EQUAL( VI_MODE_LOCAL, VI.GetConnectMode(pin) );
	CHECK_EQUAL( VI_MODE_REMOTE, VI.GetConnectDZMode(pin) );
  }

  //check non-scalar connection
  VIConnectModeM1D cMode(pin13B_24C.GetNumPins());
  cMode.SetValue(0 , modes[0]);
  cMode.SetValue(1 , modes[1]);

  VIConnectPathM1D cPath(pin13B_24C.GetNumPins());
  cPath.SetValue(0 , paths[0]);
  cPath.SetValue(1 , paths[0]);

  VI.Connect(pin13B_24C, cPath, cMode);
  CHECK_EQUAL(cPath, VI.GetConnectPath(pin13B_24C));
  CHECK_EQUAL(cMode, VI.GetConnectMode(pin13B_24C));
  VI.Disconnect(pin13B_24C);

  VI.Initialize (pins);
  VI.Disconnect(pins);
}
} // TEST(DUT_Connection_path)

// Negative test of routines
// Test Error message expected from APIs (exception path in routines)
// Refer to section Unit Test support in
// http://pdeng.ltx.com/projects/UTL/Worksheets/ErrorHandlingConcept.pdf
// to generate DMDxViQfviEUT.err gold file
//   setenv LTX_UT_ERROR_HANDLER Learn
//   DMDxViQfviEUT.ut
//   unsetenv LTX_UT_ERROR_HANDLER
TEST(NegativeTests)
{
	// run on simulator only
	if ( ! isSim())
		return;

	printf ("\n--- NegativeTests ---\n");

    PinML pins("allqvfipins");
    VI.Initialize (pins);

    // Connection
    VI.ConnectMS( pins );
    VI.Connect( pins, VI_LOOPBACK, VI_MODE_LOCAL );
    VI.Connect( pins, VI_TO_DUT, VI_MODE_REMOTE_HIZ );
    VI.Connect( pins, VI_TO_DUT, VI_MODE_THROUGH );
    VI.DisconnectMS( pins );
    VI.SetSwitchMode( pins, VI_SWITCH_HOT );
    VI.SetGateMode( pins, VI_GATE_AUTO_OFF );
    VI.ConnectSourceTrigger( pins, VI_TRIGGER_START, "MySyncRef2" );
    VI.ConnectSourceTrigger( pins, VI_TRIGGER_STEP, "MySyncRef2" );
    VI.DisconnectSourceTrigger( pins, VI_TRIGGER_START );
    VI.DisconnectSourceTrigger( pins, VI_TRIGGER_STEP );
    ConnectStateM1D csv = VI.GetMSState( pins );
    CHECK(csv == (int)UTL_VOID_VALUE);

    // Force and Clamp
    VI.ForceV( pins, 20 V, 15 V );	// force > range
    VI.ForceV( pins, 70 V, 80 V );	// force and range out of range
	VI.SetBandwidth(pins, 320e3);	// Max Bandwidth frequency for ForceV is 160KHz (Fail)
    VI.ForceI( pins, 6 mA, 5 mA );	// force > range
    VI.ForceI( pins, 6, 7 );	    // force and range out of range
    VI.SetClampsV (pins, 30 V, -30 V);	// Clamps don't match any VRails region
    VI.ForceI( pins, 6 mA, 10 mA );	// Correct ForceI
    VI.SetBandwidth(pins, 320e3);	// Max Bandwidth frequency for ForceI is 640KHz (OK)
    VI.ForceV( pins, 15 V, 25 V );	// BW freq. greater than allowed for ForceV (Fail)

    // Measure
    // SetMeasureDelay fail under Extended Validation
    ////////////////////////////////////////////////////////////////////////////////
    //. no error when extended validation is off
    VI.SetMeasureDelay(pins, 1 msec);

    UTL_DRIVER_MANAGER::SetExtendedValidation(true);
    EV_CURTP->SetExtendedValidationMode(true);   
    VI.SetMeasureDelay(pins, 1 msec);
    VI.SetMeasureDelay(pins, 1.9 msec);
    EV_CURTP->SetExtendedValidationMode(false);
    UTL_DRIVER_MANAGER::SetExtendedValidation(false);
          
    VI.StartMeasureDiff( pins, pins, VI_MEASURE_VDIFF, VI_MEASURE_AVERAGE );

    // Ripple
    VI.ConnectRipple( pins, VI_RIPPLE_TO_DUT, VI_RIPPLE_NONINVERTED );
    VI.ConnectRipple( pins, VI_RIPPLE_TO_DUT_DIFF, VI_RIPPLE_INVERTED );
    VI.ConnectRipple( pins, VI_RIPPLE_TO_ABUS, VI_RIPPLE_INVERTED );
    VI.ConnectRipple( pins, VI_RIPPLE_TO_ABUS_DIFF, VI_RIPPLE_INVERTED );
    VI.ConnectRipple( pins, VI_RIPPLE_SOURCE, VI_RIPPLE_INVERTED );
    VI.SetRippleGain( pins, 2.0 );

	// Miscellaneous
	VI.SetTimeout( 130.0 );
	VI.SetSource( pins, VI_SOURCE_VIS );
	VISourceM1D srcv = VI.GetSource( pins );
    CHECK(srcv == (int)UTL_VOID_VALUE);

	// Only AutoRails mode is avaliable in the continuous mode
	VI.SetConfig(pins, 35.0, 1.0, VI_CONFIG_CONTINUOUS);
	VI.SetRailsV( pins, 30.0, 2.0, VI_RAILS_POSITIVE );

	if (isQFVIx())
	{
	// Transient Detect
	VI.Initialize (pins); // Restore Defaults
	VI.SetTransientLimits(pins, VI_MEASURE_VDIFF, VI_TRANSIENT_TRIP_BOTH, 2.0, 1.0);
	VI.SetTransientLimits(pins, VI_MEASURE_V, (VI_TRANSIENT_STATUS)-1, 2.0, 1.0);
	VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_HIGH, QFVI_MAX_VOLTAGE + 1.0, 1.0); // valid
	VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_HIGH, QFVI_MIN_VOLTAGE - 1.0, 1.0); // valid
	VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_LOW, 2.0, QFVI_MAX_VOLTAGE + 1.0);  // valid
	VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_LOW, 2.0, QFVI_MIN_VOLTAGE - 1.0);  // valid
	VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_HIGH, QFVI_MAX_CURRENT * 1.1, 1.0); // valid
	VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_HIGH, QFVI_MIN_CURRENT * 1.1, 1.0); // valid
	VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_LOW, 2.0, QFVI_MAX_CURRENT * 1.1);  // valid
	VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_LOW, 2.0, QFVI_MIN_CURRENT * 1.1);  // valid
	VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_HIGH, QFVI_MAX_VOLTAGE + 1.1, 1.0);
	VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_HIGH, QFVI_MIN_VOLTAGE - 1.1, 1.0);
	VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_LOW, 2.0, QFVI_MAX_VOLTAGE + 1.1);
	VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_LOW, 2.0, QFVI_MIN_VOLTAGE - 1.1);
	VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_HIGH, QFVI_MAX_CURRENT * 1.1 + 0.1, 1.0);
	VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_HIGH, QFVI_MIN_CURRENT * 1.1 - 0.1, 1.0);
	VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_LOW, 2.0, QFVI_MAX_CURRENT * 1.1 + 0.1);
	VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_LOW, 2.0, QFVI_MIN_CURRENT * 1.1 - 0.1);
	VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, 1.0, 2.0);
    VI.SetMeasureIRange(pins, 0.005);
	VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_HIGH, 0.005 * 1.1, 0.1);  // valid
	VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_HIGH, -0.005 * 1.1, 0.1); // valid
	VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_LOW, 0.2, 0.005 * 1.1);   // valid
	VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_LOW, 0.2, -0.005 * 1.1);  // valid
	VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_HIGH, 0.005 * 1.1 + 0.0001, 0.1);
	VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_HIGH, -0.005 * 1.1 - 0.0001, 0.1);
	VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_LOW, 0.2, 0.005 * 1.1 + 0.0001);
	VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_LOW, 0.2, -0.005 * 1.1 - 0.0001);
	}
	else
	{
		PinML qfviPin = "pin1";
		PinM  dvmPin  = "dvmPin";
		// Transient Detect
		VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, 2.0, 1.0);

		// ABUS connection
		SYS.Connect (qfviPin, SYS_PATH_DUT, SYS_VI_MODE_LOCAL,
					 dvmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
		SYS.Connect (qfviPin, SYS_PATH_RIPPLE, SYS_VI_MODE_LOCAL,
					 dvmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
		SYS.Connect (qfviPin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_REMOTE_HIZ,
					 dvmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
		SYS.Connect (qfviPin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_SE,
					 dvmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
		SYS.Connect (qfviPin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_DIFF,
					 dvmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);
	}

	VI.Initialize (pins); // Restore Defaults
}	// TEST(NegativeTests)


TEST(InitializeQFVI)
{
	printf ("\n--- Initialize QFVI ---\n");

	PinML pins("allqvfipins");      // channels 1 and 2 of first board, connects with analog 1 and 3 respectively.

	// Start from different settings:
	VI.SetRailsV(pins, 30.0, 2.0, VI_RAILS_POSITIVE);
	VI.SetRailsV(pins, 1.0, -31.0);
	VI.SetBandwidthV(pins, VI_COMP_MIN_RISE_TIME, 10e-9);
	VI.SetSwitchMode (pins, VI_SWITCH_AUTO);
	VI.ConnectDZ (pins, VI_MODE_LOCAL);
	VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE);
	VI.SetInvalidMeasureValue (pins, 9999);
	CHECK_CLOSE( 9999, VI.GetInvalidMeasureValue ( pins ), 0.1 );
//    VI.Force (pins, VI_FORCE_V, 1 V, 5 V, 5 mA, 5 mA, -5 mA, UTL_VOID);
//    VI.Force (pins, VI_FORCE_I, 1 mA, 5 mA, 5 V, 4 V, -4 V, UTL_VOID);
//    VI.Gate (pins, VI_GATE_ON);
//    VI.StartMeasure (pins, VI_MEASURE_V, VI_MEASURE_SAMPLES, 5 V, 100, 10 usec);

	VI.Initialize (pins);

	// Config:
	FloatM1D config_v = VI.GetConfigV (pins);
	FloatM1D config_i = VI.GetConfigI (pins);
	VIConfigModeM1D config_mode = VI.GetConfigMode (pins);
	CHECK(config_v < QFVI_MAX_VOLTAGE + Precision && config_v > QFVI_MAX_VOLTAGE - Precision);
	CHECK(config_i < QFVI_MAX_CURRENT + Precision && config_i > QFVI_MAX_CURRENT - Precision);
	CHECK(config_mode == VI_CONFIG_PULSED);

	// Connect:
	VISwitchModeM1D switchMode      = VI.GetSwitchMode(pins);
	VIConnectPathM1D connectPath    = VI.GetConnectPath(pins);
	VIConnectModeM1D connectModeHS  = VI.GetConnectMode(pins);
	VIConnectModeM1D connectModeLS  = VI.GetConnectDZMode(pins);
	VIGateStateM1D  gateState       = VI.GetGateState(pins);
	CHECK (switchMode == VI_SWITCH_AUTO);
	CHECK (connectPath == UTL::VI_DISCONNECTED);
	CHECK (connectModeHS == VI_MODE_LOCAL);
	CHECK (connectModeLS == VI_MODE_REMOTE);
	CHECK (gateState == VI_GATE_OFF_LOZ);

	ConnectStateM1D State = VI.GetMeasureTriggerConnectState (pins, VI_TRIGGER_START);
	CHECK (State == CONNECT_OFF);
	State = VI.GetMeasureTriggerConnectState (pins, VI_TRIGGER_STEP);
	CHECK (State == CONNECT_OFF);
	StringS1D SyncRef = VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_START);
	CHECK (SyncRef == "");
	SyncRef = VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_STEP);
	CHECK (SyncRef == "");
	FloatM1D Time = VI.GetGateTime(pins);
	CHECK (Time == QFVI_MIN_GATE_TIME);

	// Rails:
	FloatM1D vmax = VI.GetRailVmax(pins);
	CHECK(vmax == QFVI_ZERO_MAX_VOLTAGE);
	FloatM1D vmin = VI.GetRailVmin(pins);
	CHECK(vmin == QFVI_ZERO_MIN_VOLTAGE);

	// Accuracy:
	VIAccuracyM1D accuracy = VI.GetAccuracy (pins);
	CHECK(accuracy == VI_ACCURACY_HIGH);

	// Compensation:
	VICompensationTypeM1D comp_type = VI.GetCompensationVType (pins);
	CHECK(comp_type == VI_COMP_MIN_OVERSHOOT);
	FloatM1D cload = VI.GetCompensationVCload (pins);
	CHECK(cload == 0);

	// Force:
	VIForceTypeM1D  forceType   = VI.GetForceType(pins);
	FloatM1D        forceV      = VI.GetForceV(pins);
	FloatM1D        forceVR     = VI.GetForceVRange(pins);
	FloatM1D        forceI      = VI.GetForceI(pins);
	FloatM1D        forceIR     = VI.GetForceIRange(pins);
	FloatM1D        clampIMax   = VI.GetClampImax(pins);
	FloatM1D        clampIMin   = VI.GetClampImin(pins);
	// Initial values
	CHECK (forceType == VI_FORCE_V);
	CHECK (forceV    == 0.0);
	CHECK (forceVR   == QFVI_INIT_VRANGE);
	CHECK (forceI    == 0.0);
	CHECK (forceIR   == QFVI_INIT_IRANGE);
	CHECK (clampIMax == QFVI_INIT_ICLAMP_MAX);
	CHECK (clampIMin == QFVI_INIT_ICLAMP_MIN);

	// Measure setup:
	FloatS timeout = VI.GetTimeout();
	CHECK(timeout == 1);

	FloatM1D    measureInvalid  = VI.GetInvalidMeasureValue(pins);
	FloatM1D    measureVoltage  = VI.GetMeasureVRange(pins);
	FloatM1D    measureCurrent  = VI.GetMeasureIRange(pins);
	FloatM1D    measureDelay    = VI.GetMeasureDelay(pins);
	UnsignedM1D measureSamples  = VI.GetMeasureSamples(pins);
	CHECK (measureInvalid   ==  UTL_FAIL_VALUE);
	CHECK (measureVoltage   ==  QFVI_INIT_VRANGE);
	CHECK (measureCurrent   ==  QFVI_INIT_IRANGE);
	CHECK (measureDelay     ==  QFVI_SAMPLE_PERIOD_MINIMUM_R);
	CHECK (measureSamples   ==  1);

	VIFilterTypeM1D filter_type = VI.GetMeasureFilterType(pins);
	CHECK(filter_type == VI_FILTER_LOW_PASS);
	VIMeasureTypeM1D meas_type = VI.GetMeasureType (pins);
	CHECK(meas_type == VI_MEASURE_UNDEFINED);
	VIMeasureModeM1D meas_mode = VI.GetMeasureMode (pins);
	CHECK(meas_mode == VI_MEASURE_AVERAGE);
	MeasureMethodS meas_method = VI.GetMeasureMethod();
	CHECK(meas_method == MEASURE_PARALLEL);
	FloatM1D filter_freq = VI.GetMeasureFilterFrequency(pins);
	CHECK(filter_freq == 20e3);
}

// Test the Config routines
TEST(Config)
{
	printf ("\n--- Config ---\n");

	PinML pins("allqvfipins");

	VI.Initialize (pins);
	VI.SetConfig(pins, 5.0, 2.0);
	VI.SetConfigIndependent(pins);

	FloatM1D vConfig = VI.GetConfigV(pins);
	FloatM1D iConfig = VI.GetConfigI(pins);
	VIConfigModeM1D modeConfig = VI.GetConfigMode(pins);

	CHECK (vConfig    == QFVI_MAX_VOLTAGE);
	CHECK (iConfig    == QFVI_MAX_CURRENT);
	CHECK (modeConfig == VI_CONFIG_PULSED);

	VI.SetConfig(pins, 35.0, 1.0, VI_CONFIG_CONTINUOUS);
	vConfig = VI.GetConfigV(pins);
	iConfig = VI.GetConfigI(pins);
	modeConfig = VI.GetConfigMode(pins);
	CHECK_CLOSE (35.0, vConfig, 1.0e-3 );
	CHECK_CLOSE ( 1.0, iConfig, 1.0e-3 );
	CHECK (modeConfig == VI_CONFIG_CONTINUOUS);

	VI.SetConfig(pins, 12.0, 3.0, VI_CONFIG_PULSED);
	vConfig = VI.GetConfigV(pins);
	iConfig = VI.GetConfigI(pins);
	modeConfig = VI.GetConfigMode(pins);
	CHECK_CLOSE (12.0, vConfig, 1.0e-3 );
	CHECK_CLOSE ( 3.0, iConfig, 1.0e-3 );
	CHECK_EQUAL( VI_CONFIG_PULSED, modeConfig );

	if (isQFVIx())   // PHX
	{
		PinML pins1("pin1");
		PinML pins2("pin2");
		PinML pins3("pin3");
		PinML pins4("pin4");

		VI.SetConfig(pins, 35.0, 2.5, VI_CONFIG_CONTINUOUS);
		vConfig = VI.GetConfigV(pins);
		iConfig = VI.GetConfigI(pins);
		modeConfig = VI.GetConfigMode(pins);
		CHECK_CLOSE (35.0, vConfig, 1.0e-3 );
		CHECK_CLOSE ( 2.5, iConfig, 1.0e-3 );
		CHECK (modeConfig == VI_CONFIG_CONTINUOUS);

		VI.SetConfig(pins1, 35.0, 4.5, VI_CONFIG_CONTINUOUS);
		vConfig = VI.GetConfigV(pins1);
		iConfig = VI.GetConfigI(pins1);
		modeConfig = VI.GetConfigMode(pins1);
		CHECK_CLOSE (35.0, vConfig, 1.0e-3 );
		CHECK_CLOSE ( 4.5, iConfig, 1.0e-3 );
		CHECK_EQUAL( VI_CONFIG_CONTINUOUS, modeConfig );

		VI.SetClampsI( pins1, 4.5 );
		VI.ForceV( pins1, 20.0 );

		VI.SetClampsI( pins1, 1.5 );
		VI.ForceV( pins1, 2.0 );

		VI.SetClampsI( pins1, 3.0 );
		VI.ForceV( pins1, -2.0 );

		VI.SetConfig(pins3, 5.0, 5.0, VI_CONFIG_CONTINUOUS);
		vConfig = VI.GetConfigV(pins3);
		iConfig = VI.GetConfigI(pins3);
		modeConfig = VI.GetConfigMode(pins3);
		CHECK_CLOSE ( 5.0, vConfig, 1.0e-3 );
		CHECK_CLOSE ( 5.0, iConfig, 1.0e-3 );
		CHECK_EQUAL( VI_CONFIG_CONTINUOUS, modeConfig );

		VI.SetClampsI( pins3, 5.0 );
		VI.ForceV( pins3, 2.1 );

		if ( LtxSoftwareUnitTest ) //EUT execution only
		{
		    FloatS1D fmin, fmax;
		    VI.GetConstraints(pins1, VI_CONSTR_TRANSIENT_VOLTAGE, fmax, fmin);
		    CHECK_EQUAL(QFVI_MAX_VOLTAGE * 1 + 1.0, fmax);
		    CHECK_EQUAL(QFVI_MIN_VOLTAGE * 1 - 1.0, fmin);
		    VI.GetConstraints(pins1, VI_CONSTR_TRANSIENT_CURRENT, fmax, fmin);
		    CHECK_EQUAL(QFVI_MAX_CURRENT * 1 * 1.1, fmax);
		    CHECK_EQUAL(QFVI_MIN_CURRENT * 1 * 1.1, fmin);
		}

		VI.SetConfig(pins2, 60.0, 2.5, VI_CONFIG_CONTINUOUS);
		vConfig = VI.GetConfigV(pins2);
		iConfig = VI.GetConfigI(pins2);
		modeConfig = VI.GetConfigMode(pins2);
		CHECK_CLOSE (60.0, vConfig, 1.0e-3 );
		CHECK_CLOSE ( 2.5, iConfig, 1.0e-3 );
		CHECK_EQUAL( VI_CONFIG_CONTINUOUS, modeConfig );

		VI.SetClampsI( pins2, 2.5 );
		VI.ForceV( pins2, 57.5 );

		VI.SetConfig(pins1, 60.0, 6.0, VI_CONFIG_CONTINUOUS);
		vConfig = VI.GetConfigV(pins1);
		iConfig = VI.GetConfigI(pins1);
		modeConfig = VI.GetConfigMode(pins1);
		CHECK_CLOSE (60.0, vConfig, 1.0e-3 );
		CHECK_CLOSE ( 6.0, iConfig, 1.0e-3 );
		CHECK_EQUAL ( VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins1) );
		VI.SetClampsI( pins1, 6.0 );
		VI.ForceV( pins1, 21.0 );

		VI.SetConfig(pins1, 60.0, 7.5, VI_CONFIG_CONTINUOUS);
		vConfig = VI.GetConfigV(pins1);
		iConfig = VI.GetConfigI(pins1);
		modeConfig = VI.GetConfigMode(pins1);
		CHECK_CLOSE (60.0, vConfig, 1.0e-3 );
		CHECK_CLOSE ( 7.5, iConfig, 1.0e-3 );
		CHECK_EQUAL ( VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins1) );
		VI.SetClampsI( pins1, 7.5 );
		VI.ForceV( pins1, 21.0 );

		VI.SetConfig(pins1, 60.0, 9.9, VI_CONFIG_CONTINUOUS);
		vConfig = VI.GetConfigV(pins1);
		iConfig = VI.GetConfigI(pins1);
		modeConfig = VI.GetConfigMode(pins1);
		CHECK_CLOSE (60.0, vConfig, 1.0e-3 );
		CHECK_CLOSE ( 9.9, iConfig, 1.0e-3 );
		CHECK_EQUAL ( VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins1) );
		VI.SetClampsI( pins1, 9.9 );
		VI.ForceV( pins1, 21.0 );

		VI.SetConfig(pins1, 60.0, 10.0, VI_CONFIG_CONTINUOUS);
		vConfig = VI.GetConfigV(pins1);
		iConfig = VI.GetConfigI(pins1);
		modeConfig = VI.GetConfigMode(pins1);
		CHECK_CLOSE ( 60.0, vConfig, 1.0e-3 );
		CHECK_CLOSE ( 10.0, iConfig, 1.0e-3 );
		CHECK_EQUAL ( VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins1) );
		VI.SetClampsI( pins1, 10.0 );
		VI.ForceV( pins1, 21.0 ); 

		if ( LtxSoftwareUnitTest ) //EUT execution only
		{
		    FloatS1D fmin, fmax;
		    VI.GetConstraints(pins1, VI_CONSTR_TRANSIENT_VOLTAGE, fmax, fmin);
		    CHECK_EQUAL(QFVI_MAX_VOLTAGE * 1 + 1.0, fmax);
		    CHECK_EQUAL(QFVI_MIN_VOLTAGE * 1 - 1.0, fmin);
		    VI.GetConstraints(pins1, VI_CONSTR_TRANSIENT_CURRENT, fmax, fmin);
		    CHECK_EQUAL(QFVI_MAX_CURRENT * 2 * 1.1, fmax);
		    CHECK_EQUAL(QFVI_MIN_CURRENT * 2 * 1.1, fmin);
		}

		VI.SetConfigIndependent(pins1);
		VI.SetConfigIndependent(pins2);
		VI.SetConfigIndependent(pins3);
		VI.SetConfigIndependent(pins4);

		////////////////////////////////////////////////////////////////////////////////////////
		//	following is for EUT use only - error message checking
		//

		if ( LtxSoftwareUnitTest )			//	EUT execution only
		{
			std::cerr << "\n\t #########################################  SPECIAL CONTINUOUS TEST START" << std::endl;

			VI.SetConfig(pins1, 120.0, 5.0, VI_CONFIG_CONTINUOUS);
			CHECK_EQUAL ( 120.0, VI.GetConfigV(pins1) );
			CHECK_EQUAL ( 5.0, 	 VI.GetConfigI(pins1) );
			CHECK_EQUAL ( VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins1) );
			VI.SetClampsI( pins1, 5.0 );
			VI.ForceV( pins1, 21.0 );

			VI.SetRailsV ( pins1, 25.0, -25.0);							//	can't set rails in continuous mode
			VI.SetRailsV ( pins1, 25.0, -25.0, VI_RAILS_NEGATIVE);		//	can't set rails in continuous mode
			VI.EnableAutomaticRails ( pins1 );							//	can't set rails	in continuous mode
			VI.SetClampsV( pins1, 2.4, -1.5 );							//	can't set V clamps in continuous mode
			VI.ForceI( pins1, 1.0 ); 									//	can't force current in continuous mode

			FloatS1D fmin, fmax;
			VI.GetConstraints(pins1, VI_CONSTR_TRANSIENT_VOLTAGE, fmax, fmin);
			CHECK_EQUAL(QFVI_MAX_VOLTAGE * 2 + 1.0, fmax);
			CHECK_EQUAL(QFVI_MIN_VOLTAGE * 2 - 1.0, fmin);
			VI.GetConstraints(pins1, VI_CONSTR_TRANSIENT_CURRENT, fmax, fmin);
			CHECK_EQUAL(QFVI_MAX_CURRENT * 1 * 1.1, fmax);
			CHECK_EQUAL(QFVI_MIN_CURRENT * 1 * 1.1, fmin);

			VI.SetConfigIndependent(pins1);
			VI.SetConfigIndependent(pins2);
			VI.SetConfigIndependent(pins3);
			VI.SetConfigIndependent(pins4);

			VI.SetConfig(pins1, 240.0, 2.5, VI_CONFIG_CONTINUOUS);
			CHECK_EQUAL ( 240.0, VI.GetConfigV(pins1) );
			CHECK_EQUAL ( 2.5, 	 VI.GetConfigI(pins1) );
			CHECK_EQUAL ( VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins1) );
			VI.SetClampsI( pins1, 2.5 );
			VI.ForceV( pins1, 21.0 );

			VI.ForceV( pins1, 0.0 );
			VI.ForceV( pins2, 0.0 ); 									//	can't force current with a slave channel
			VI.ForceV( pins3, 0.0 );  									//	can't force current with a slave channel
			VI.ForceV( pins4, 0.0 );  									//	can't force current with a slave channel

			VI.GetConstraints(pins1, VI_CONSTR_TRANSIENT_VOLTAGE, fmax, fmin);
			CHECK_EQUAL(QFVI_MAX_VOLTAGE * 4 + 1.0, fmax);
			CHECK_EQUAL(QFVI_MIN_VOLTAGE * 4 - 1.0, fmin);
			VI.GetConstraints(pins1, VI_CONSTR_TRANSIENT_CURRENT, fmax, fmin);
			CHECK_EQUAL(QFVI_MAX_CURRENT * 1 * 1.1, fmax);
			CHECK_EQUAL(QFVI_MIN_CURRENT * 1 * 1.1, fmin);

			PinML pins1a("pin1a");
			PinML pins2a("pin2a");

			VI.SetConfig(pins1a, 60.0, 5.0, VI_CONFIG_CONTINUOUS);
			CHECK_EQUAL ( 60.0, VI.GetConfigV(pins1a) );
			CHECK_EQUAL (  5.0, VI.GetConfigI(pins1a) );
			CHECK_EQUAL ( VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins1a) );
			VI.SetConfig(pins2a, 35.0, 4.5, VI_CONFIG_CONTINUOUS);
			CHECK_EQUAL ( 35.0, VI.GetConfigV(pins2a) );
			CHECK_EQUAL ( 4.5, VI.GetConfigI(pins2a) );
			CHECK_EQUAL ( VI_CONFIG_CONTINUOUS, VI.GetConfigMode(pins2a) );

			VI.GetConstraints(pins2a, VI_CONSTR_TRANSIENT_VOLTAGE, fmax, fmin);
			CHECK_EQUAL(QFVI_MAX_VOLTAGE * 1 + 1.0, fmax);
			CHECK_EQUAL(QFVI_MIN_VOLTAGE * 1 - 1.0, fmin);
			VI.GetConstraints(pins2a, VI_CONSTR_TRANSIENT_CURRENT, fmax, fmin);
			CHECK_EQUAL(QFVI_MAX_CURRENT * 1 * 1.1, fmax);
			CHECK_EQUAL(QFVI_MIN_CURRENT * 1 * 1.1, fmin);

			VI.Gate( pins1a, VI_GATE_ON );
			VI.Gate( pins2a, VI_GATE_ON );

			VI.ForceV( pins1a, 21.0 ); 						//	this can change rails
			VI.ForceV( pins2a, 10.0 ); 						//	this can change rails also
			VI.Gate  ( pins2a, VI_GATE_ON );
			VI.Gate  ( pins1a, VI_GATE_ON );
			VI.Gate  ( pins2a, VI_GATE_OFF_LOZ );
			VI.Gate  ( pins1a, VI_GATE_ON );
			VI.Gate  ( pins2a, VI_GATE_ON );
			VI.Gate  ( pins1a, VI_GATE_OFF_LOZ );

			VI.SetConfigIndependent(pins1a);
			VI.SetConfigIndependent(pins2a);

			std::cerr << "\t #########################################  SPECIAL CONTINUOUS TEST END" << std::endl;

		}				//	end of EUT only

		//	above is for EUT use only - error message checking
		//
		////////////////////////////////////////////////////////////////////////////////////////
	}  // isQFVIx

	VI.SetConfig(pins, 5.0, 2.0);
	vConfig = VI.GetConfigV(pins);
	iConfig = VI.GetConfigI(pins);
	modeConfig = VI.GetConfigMode(pins);
	CHECK (vConfig    == 5.0);
	CHECK (iConfig    == 2.0);
	CHECK (modeConfig == VI_CONFIG_PULSED);

	VI.SetConfigIndependent(pins);

	PinML pins11("pin11");
	VI.Initialize(pins11);
	VI.Connect(pins11, VI_TO_DUT, VI_MODE_REMOTE);
	VI.SetBandwidth(pins11, 80e3);
	CHECK_CLOSE( 80e3, VI.GetBandwidth( pins11 ), 1 );

	VI.SetConfig(pins11, 120.0, 5.0);
	VI.SetRailsV(pins11, 120.0,-1.0);
	TIME.Wait(15 msec);
	VI.Wait(pins11);
	VI.SetMeasureVRange (pins11, 120.0 );
	VI.SetClampsI(pins11, 5.0, -5.0);

	if (!isQFVIx())      // XSeries
	{
	    PinML cbitpin("hcovicbit9");
	//	CBIT.Close(cbitpin);
		CloseCbitsAdapter (cbitpin);
		TIME.Wait(10e-3);
	}

	VI.WaitForCharge(pins11);
//	VI.Gate(pins11, VI_GATE_ON);
	VI.ForceV(pins11, 110);
	VI.Gate(pins11, VI_GATE_ON);
	CHECK_CLOSE( 110, VI.GetForceV( pins11 ), 0.1 );
	CHECK_CLOSE( 120, VI.GetForceVRange( pins11 ), 0.1 );
	CHECK_EQUAL( VI_FORCE_V, VI.GetForceType( pins11 ) );
	TIME.Wait(5 msec);

	FloatM1D 	measres;
	VI.MeasureVAverage (pins11, measres, 110.0);
	CHECK_CLOSE( 110.0, measres, 12.0 );

	VI.ForceV(pins11, 0);
	VI.Gate(pins11, VI_GATE_OFF_HIZ);
	VI.Disconnect(pins11);

	if (!isQFVIx())      // XSeries
	{
	    PinML cbitpin("hcovicbit9");
		OpenCbitsAdapter(cbitpin);
		TIME.Wait(10e-3);
	}

	VI.SetConfigIndependent(pins11);
}


// Test the Config routines
TEST(ConfigMT)
{
    if ( ! isSim())
	return;

if (isQFVIx())  //
{
	if ( ! LtxSoftwareUnitTest )
		return;

    printf ("\n--- Config MT ---\n\n");

    PinML pins("qfviMtHFPins");

	VI.Initialize (pins);
    VI.SetConfig(pins, 5.0, 2.0);
	VI.SetConfigIndependent(pins);

	FloatM1D vConfig = VI.GetConfigV(pins);
	FloatM1D iConfig = VI.GetConfigI(pins);
	VIConfigModeM1D modeConfig = VI.GetConfigMode(pins);

	CHECK (vConfig    == QFVI_MAX_VOLTAGE);
	CHECK (iConfig    == QFVI_MAX_CURRENT);
	CHECK (modeConfig == VI_CONFIG_PULSED);

	VI.SetConfig(pins, 35.0, 1.0, VI_CONFIG_CONTINUOUS);
	vConfig = VI.GetConfigV(pins);
	iConfig = VI.GetConfigI(pins);
	modeConfig = VI.GetConfigMode(pins);
	CHECK (vConfig    == 35.0);
	CHECK (iConfig    ==  1.0);
	CHECK (modeConfig == VI_CONFIG_CONTINUOUS);

	VI.SetConfig(pins, 12.0, 3.0, VI_CONFIG_PULSED);
	vConfig = VI.GetConfigV(pins);
	iConfig = VI.GetConfigI(pins);
	modeConfig = VI.GetConfigMode(pins);
	CHECK (vConfig    == 12.0);
	CHECK (iConfig    ==  3.0);
	CHECK (modeConfig == VI_CONFIG_PULSED);

	VI.SetConfig(pins, 5.0, 2.0);
	vConfig = VI.GetConfigV(pins);
	iConfig = VI.GetConfigI(pins);
	modeConfig = VI.GetConfigMode(pins);
	CHECK (vConfig    == 5.0);
	CHECK (iConfig    == 2.0);
	CHECK (modeConfig == VI_CONFIG_PULSED);

	VI.SetConfigIndependent(pins);

	PinML pins1("pin11");
//	PinML pins2("pin11_ext");
	VI.Initialize(pins1);
//	VI.Initialize(pins2);
//	VI.Disconnect(pins2);
//	TIME.Wait (10 msec);  // ??? why it need
//	VI.Connect(pins2, VI_TO_DUT, VI_MODE_REMOTE);
	VI.Connect(pins1, VI_TO_DUT, VI_MODE_REMOTE);
	TIME.Wait (10 msec);  // ??? why it need
	VI.SetConfig(pins1, 120.0, 5.0);
	VI.SetRailsV(pins1, 120.0, -1.0); //????? exception
	TIME.Wait(8e-3);
	VI.Wait(pins1);
	VI.SetClampsI(pins1, 5.0, -5.0);

//	VI.Connect(pins1, VI_TO_DUT, VI_MODE_REMOTE);
//	TIME.Wait (10 msec);  // ??? why it need
	VI.SetBandwidth(pins1, 80e3);
	CHECK_CLOSE( 80e3, VI.GetBandwidth( pins1 ), 1 );
	VI.Gate(pins1, VI_GATE_ON);

	VI.WaitForCharge(pins1);
	VI.ForceV(pins1, 110); //???  exception
	CHECK_CLOSE( 110, VI.GetForceV( pins1 ), 0.1 );
	CHECK_CLOSE( 120, VI.GetForceVRange( pins1 ), 0.1 );
	CHECK_EQUAL( VI_FORCE_V, VI.GetForceType( pins1 ) );
	TIME.Wait(15e-3);

	FloatM1D 	measres;
	VI.SetMeasureVRange (pins1, 120.0 ); //???  exception
	VI.MeasureVAverage (pins1, measres, 110.0);
	CHECK_CLOSE( 110.0, measres, 12.0 );

	VI.ForceV(pins1, 0);
	VI.Gate(pins1, VI_GATE_OFF_HIZ);
	VI.Disconnect(pins1);
//	VI.Disconnect(pins2);
	TIME.Wait(10e-3);
	VI.SetConfigIndependent(pins1);
}  // isQFVIx
}


// Test the Connect routines
TEST(Connect)
{
  printf ("\n--- Connect ---\n");

  PinML pins("allqvfipins");

  // have to test connect before disconnect, because of cached defaults
  enum { VIConnectPathSize = 1, VIConnectModeSize = 3 };
  VI_CONNECT_PATH paths[VIConnectPathSize] = { VI_TO_DUT };
  VI_CONNECT_MODE modes[VIConnectModeSize] = { VI_MODE_LOCAL, VI_MODE_REMOTE, VI_MODE_VM };
  VIConnectPathM1D path;
  VIConnectModeM1D modehs;
  VIConnectModeM1D models;

  // test VI.Connect(PinML, path, mode)
  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.ConnectDZ(pins, VI_MODE_REMOTE);
  path = VI.GetConnectPath(pins);
  modehs = VI.GetConnectMode(pins);
  models = VI.GetConnectDZMode(pins);
  CHECK(path == VI_TO_DUT && modehs == VI_MODE_LOCAL && models == VI_MODE_REMOTE);

  VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
  VI.ConnectDZ(pins, VI_MODE_LOCAL);
  path = VI.GetConnectPath(pins);
  modehs = VI.GetConnectMode(pins);
  models = VI.GetConnectDZMode(pins);
  CHECK(path == VI_TO_DUT && modehs == VI_MODE_REMOTE && models == VI_MODE_LOCAL);

  VI.Connect(pins, VI_TO_DUT, VI_MODE_VM);
  VI.ConnectDZ(pins, VI_MODE_REMOTE);
  path = VI.GetConnectPath(pins);
  modehs = VI.GetConnectMode(pins);
  models = VI.GetConnectDZMode(pins);
  CHECK(path == VI_TO_DUT && modehs == VI_MODE_VM && models == VI_MODE_REMOTE);

  VI.SetSwitchMode(pins, VI_SWITCH_AUTO);
  VISwitchModeM1D value = VI.GetSwitchMode(pins);
  CHECK(value == VI_SWITCH_AUTO);

  // test Disconnect
  VI.Disconnect(pins);
  path = VI.GetConnectPath(pins);
  modehs = VI.GetConnectMode(pins);
  models = VI.GetConnectDZMode(pins);
  CHECK(path == VI_DISCONNECTED && modehs == VI_MODE_LOCAL && models == VI_MODE_REMOTE);

  // test using single pin
//  int idx = 0;
//  for (PinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr, ++idx) {
//    PinM pin(*pItr);
  for (int idx = 0; idx < pins.GetNumPins(); ++idx)
  {
    PinM pin(pins[idx]);

    // test VI.Connect(PinM, path, mode)
    VI.Connect(pin, VI_TO_DUT, VI_MODE_REMOTE);
    VI.ConnectDZ(pin, VI_MODE_REMOTE);
    CHECK_EQUAL( VI_TO_DUT, VI.GetConnectPath(pin) );
    CHECK_EQUAL( VI_MODE_REMOTE, VI.GetConnectMode(pin) );
    CHECK_EQUAL( VI_MODE_REMOTE, VI.GetConnectDZMode(pin) );

    // test Disconnect to restore the pin's setup to default
    VI.Disconnect(pin);
    CHECK_EQUAL( VI_DISCONNECTED, VI.GetConnectPath(pin) );
    CHECK_EQUAL( VI_MODE_LOCAL, VI.GetConnectMode(pin) );
    CHECK_EQUAL( VI_MODE_REMOTE, VI.GetConnectDZMode(pin) );
  }
  VI.Disconnect(pins);
}

// Test the Connect routines
TEST(ConnectMT)
{
    if ( ! isSim())
	return;

if (isQFVIx())   //
{
	if ( ! LtxSoftwareUnitTest )
		return;

  printf ("\n--- Connect MT ---\n\n");

  PinML pins("qfviMtHFPins");

  // have to test connect before disconnect, because of cached defaults
  enum { VIConnectPathSize = 1, VIConnectModeSize = 3 };
  VI_CONNECT_PATH paths[VIConnectPathSize] = { VI_TO_DUT };
  VI_CONNECT_MODE modes[VIConnectModeSize] = { VI_MODE_LOCAL, VI_MODE_REMOTE, VI_MODE_VM };
  VIConnectPathM1D path;
  VIConnectModeM1D modehs;
  VIConnectModeM1D models;

  // test VI.Connect(PinML, path, mode)
  VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
  VI.ConnectDZ(pins, VI_MODE_REMOTE);
  path = VI.GetConnectPath(pins);
  modehs = VI.GetConnectMode(pins);
  models = VI.GetConnectDZMode(pins);
  CHECK(path == VI_TO_DUT && modehs == VI_MODE_LOCAL && models == VI_MODE_REMOTE);

  VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
  VI.ConnectDZ(pins, VI_MODE_LOCAL);
  path = VI.GetConnectPath(pins);
  modehs = VI.GetConnectMode(pins);
  models = VI.GetConnectDZMode(pins);
  CHECK(path == VI_TO_DUT && modehs == VI_MODE_REMOTE && models == VI_MODE_LOCAL);

  VI.Connect(pins, VI_TO_DUT, VI_MODE_VM);
  VI.ConnectDZ(pins, VI_MODE_REMOTE);
  path = VI.GetConnectPath(pins);
  modehs = VI.GetConnectMode(pins);
  models = VI.GetConnectDZMode(pins);
  CHECK(path == VI_TO_DUT && modehs == VI_MODE_VM && models == VI_MODE_REMOTE);

  VI.SetSwitchMode(pins, VI_SWITCH_AUTO);
  VISwitchModeM1D value = VI.GetSwitchMode(pins);
  CHECK(value == VI_SWITCH_AUTO);

  // test Disconnect
  VI.Disconnect(pins);
  path = VI.GetConnectPath(pins);
  modehs = VI.GetConnectMode(pins);
  models = VI.GetConnectDZMode(pins);
  CHECK(path == VI_DISCONNECTED && modehs == VI_MODE_LOCAL && models == VI_MODE_REMOTE);

  // test using single pin
//  int idx = 0;
//  for (PinMLIter pItr = pins.Begin(); !pItr.End(); ++pItr, ++idx) {
//    PinM pin(*pItr);
  for (int idx = 0; idx < pins.GetNumPins(); ++idx)
  {
    PinM pin(pins[idx]);

    // test VI.Connect(PinM, path, mode)
	VI.Connect(pin, VI_TO_DUT, VI_MODE_REMOTE);
	VI.ConnectDZ(pin, VI_MODE_REMOTE);
	CHECK_EQUAL( VI_TO_DUT, VI.GetConnectPath(pin) );
	CHECK_EQUAL( VI_MODE_REMOTE, VI.GetConnectMode(pin) );
	CHECK_EQUAL( VI_MODE_REMOTE, VI.GetConnectDZMode(pin) );

	// test Disconnect to restore the pin's setup to default
    VI.Disconnect(pin);
	CHECK_EQUAL( VI_DISCONNECTED, VI.GetConnectPath(pin) );
	CHECK_EQUAL( VI_MODE_LOCAL, VI.GetConnectMode(pin) );
	CHECK_EQUAL( VI_MODE_REMOTE, VI.GetConnectDZMode(pin) );
  }
  VI.Disconnect(pins);
}  // isQFVIx
}

TEST(Compensation)
{
	printf ("\n--- Compensation ---\n");

	PinML pins("allqvfipins");
	VI.Initialize (pins);

	VI.SetAmmeterCompensation( pins, TRUE );
	CHECK_EQUAL( TRUE, VI.GetAmmeterCompensationState( pins ) );

}	// TEST(Compensation)

// Test the Miscellaneous Instructions
TEST(Miscellaneous)
{
	printf ("\n--- Miscellaneous ---\n");

	PinML pins("allqvfipins");
	VI.Initialize (pins);

	// Timeout
	VI.SetTimeout( 30.0 );
	CHECK_CLOSE( 30.0, VI.GetTimeout(), 1e-10 );

	// Rails
	VI.SetRailsV( pins, 40.0, 1.0 );
	TIME.Wait( 30 msec );
	CHECK_EQUAL( 40.0, VI.GetRailVmax( pins ) );
	CHECK_EQUAL( 1.0, VI.GetRailVmin(pins) );

	VI.SetRailsV( pins, 30.0, 2.0, VI_RAILS_POSITIVE );
	CHECK_EQUAL(VI_RAILS_POSITIVE, VI.GetRailsMode(pins));

	TIME.Wait( 30 msec );
	CHECK_EQUAL( 60.0, VI.GetRailVmax(pins) );
	CHECK_EQUAL( -1.0, VI.GetRailVmin(pins) );

	CHECK_EQUAL( VI_CONFIG_PULSED, VI.GetConfigMode( pins ) );
	CHECK_CLOSE( QFVI_MAX_VOLTAGE, VI.GetConfigV( pins ), QFVI_MAX_VOLTAGE * 0.01 );
	CHECK_CLOSE( QFVI_MAX_CURRENT, VI.GetConfigI( pins ), QFVI_MAX_CURRENT * 0.01 );

	VI.SetRailsV( pins, 0.0, -45.0, VI_RAILS_NEGATIVE );
	CHECK_EQUAL(VI_RAILS_NEGATIVE, VI.GetRailsMode(pins));

	TIME.Wait( 30 msec );
	CHECK_EQUAL( 1.0, VI.GetRailVmax(pins) );
	CHECK_EQUAL( -60.0, VI.GetRailVmin(pins) );

	VI.SetRailsV( pins, 15.0, -15.0, VI_RAILS_BALANCED );
	CHECK_EQUAL(VI_RAILS_BALANCED, VI.GetRailsMode(pins));

	TIME.Wait( 30 msec );
	CHECK_EQUAL( 25.0, VI.GetRailVmax(pins) );
	CHECK_EQUAL( -25.0, VI.GetRailVmin(pins) );

	VI.SetRailsV( pins, 30.0, 2.0 );
	TIME.Wait( 30 msec );
	CHECK_EQUAL( 30.0, VI.GetRailVmax(pins) );
	CHECK_EQUAL( 2.0, VI.GetRailVmin(pins) );

	VI.EnableAutomaticRails( pins );
	CHECK_CLOSE( 25.0, VI.GetRailVmax( pins ), 0.001 );
    CHECK_CLOSE(-25.0, VI.GetRailVmin( pins ), 0.001 );
    CHECK_EQUAL(VI_RAILS_BALANCED, VI.GetRailsMode(pins));
	CHECK_EQUAL(true, VI.GetAutoRailsState(pins));

	if (!isQFVIx())      // XSeries
	{
		VI.SetRailsV(pins, 30.0, -1.0, VI_RAILS_POSITIVE);
		TIME.Wait(30 msec);
		CHECK_EQUAL(60.0, VI.GetRailVmax(pins));
		CHECK_EQUAL(-1.0, VI.GetRailVmin(pins));
	    CHECK_EQUAL(VI_RAILS_POSITIVE, VI.GetRailsMode(pins));
	    CHECK_EQUAL(false, VI.GetAutoRailsState(pins));

		VI.SetRailsV(pins, 30.0, -1.0);
		TIME.Wait(30 msec);
		CHECK_EQUAL(30.0, VI.GetRailVmax(pins));
		CHECK_EQUAL(-1.0, VI.GetRailVmin(pins));
	    CHECK_EQUAL(VI_RAILS_POSITIVE, VI.GetRailsMode(pins));
	    CHECK_EQUAL(true, VI.GetAutoRailsState(pins));

		VI.SetRailsV(pins, 10.0, 5.0);
		TIME.Wait(30 msec);
		CHECK_EQUAL(10.0, VI.GetRailVmax(pins));
		CHECK_EQUAL(5.0, VI.GetRailVmin(pins));
	    CHECK_EQUAL(VI_RAILS_POSITIVE, VI.GetRailsMode(pins));

		VI.SetRailsV(pins, 0.5, -1.1);
		TIME.Wait(30 msec);
		CHECK_EQUAL(0.5, VI.GetRailVmax(pins));
		CHECK_EQUAL(-1.1, VI.GetRailVmin(pins));
	    CHECK_EQUAL(VI_RAILS_BALANCED, VI.GetRailsMode(pins));

		VI.SetRailsV(pins, 1.0, -21.0);
		TIME.Wait(30 msec);
		CHECK_EQUAL(1.0, VI.GetRailVmax(pins));
		CHECK_EQUAL(-21.0, VI.GetRailVmin(pins));
	    CHECK_EQUAL(VI_RAILS_BALANCED, VI.GetRailsMode(pins));

		VI.SetRailsV(pins, 1.0, -30.0);
		TIME.Wait(30 msec);
		CHECK_EQUAL(1.0, VI.GetRailVmax(pins));
		CHECK_EQUAL(-30.0, VI.GetRailVmin(pins));
	    CHECK_EQUAL(VI_RAILS_NEGATIVE, VI.GetRailsMode(pins));

		VI.SetRailsV(pins, 1.0, -3.0);
		TIME.Wait(30 msec);
		CHECK_EQUAL(1.0, VI.GetRailVmax(pins));
		CHECK_EQUAL(-3.0, VI.GetRailVmin(pins));
	    CHECK_EQUAL(VI_RAILS_NEGATIVE, VI.GetRailsMode(pins));

		VI.SetRailsV(pins, 2.0, -23.0);
		TIME.Wait(30 msec);
		CHECK_EQUAL(2.0, VI.GetRailVmax(pins));
		CHECK_EQUAL(-23.0, VI.GetRailVmin(pins));
	    CHECK_EQUAL(VI_RAILS_BALANCED, VI.GetRailsMode(pins));

	}

	VI.SetBandwidth  (pins, 5000);
	CHECK_EQUAL(5000.0, VI.GetBandwidth (pins));
	VI.SetBandwidth  (pins, 160000);
	CHECK_EQUAL(160000.0, VI.GetBandwidth (pins));

	VI.SetTimeout( 1.0 );	// Restore default timeout
	CHECK_CLOSE( 1.0, VI.GetTimeout(), 1e-10 );
}


// Various accuracies:
const double ACC1 = 0.1;	// 10%
const double ACC20 = 0.2;	// 20%
const double ACC12 = 0.12;	// 15%

struct ripple_test_values
{
	double 	force, force_range,
			high_clamp, low_clamp,
			measv_range, measi_range, measv_exp;
	VICompensationTypeS comp;
};

// for XSeries
ripple_test_values RippleOviTestValues[] =
{
//  force, 	frange,	hclamp, lclamp, mv_range, mi_range, mv_exp, comp
	{  1,		4,	0.1,	-0.1,		2,		5e-6,	 1,		VI_COMP_MIN_OVERSHOOT},
	{ -1,		4,	0.1,	-0.1,		2,		5e-6,	-1,		VI_COMP_MIN_SETTLING_TIME},
  {9999},
};

ripple_test_values RippleQfviTestValues[] =
{
//  force, 	frange,	hclamp, lclamp, mv_range, mi_range, mv_exp, comp
	{   3,		10,	0.3,	-0.3,		10,		0.5,     3,     VI_COMP_MIN_SETTLING_TIME},
	{  -3,		10,	0.3,	-0.3,		10,		0.5,	-3,     VI_COMP_MIN_SETTLING_TIME},
  {9999},
};
// end for XSeries


ripple_test_values RippleQfviTestValues_D[] =
{
//  force,  frange, hclamp, lclamp, mv_range, mi_range, mv_exp, comp
	{   3,    10,    0.5,    -0.5,    10,        0.5,     3,     VI_COMP_MIN_SETTLING_TIME},
	{   3,    10,    0.5,    -0.5,    10,        0.5,     3,     VI_COMP_MIN_SETTLING_TIME},
	{  -3,    10,    0.5,    -0.5,    10,        0.5,    -3,     VI_COMP_MIN_SETTLING_TIME},
	{  -3,    10,    0.5,    -0.5,    10,        0.5,    -3,     VI_COMP_MIN_SETTLING_TIME},
	{ 6.5,    10,    0.5,    -0.5,    10,        0.5,   6.5,     VI_COMP_MIN_SETTLING_TIME},
	{ 6.5,    10,    0.5,    -0.5,    10,        0.5,   6.5,     VI_COMP_MIN_SETTLING_TIME},
	{-6.5,    10,    0.5,    -0.5,    10,        0.5,  -6.5,     VI_COMP_MIN_SETTLING_TIME},
	{-6.5,    10,    0.5,    -0.5,    10,        0.5,  -6.5,     VI_COMP_MIN_SETTLING_TIME},
};

// Test the Ripple routines
TEST(Ripple)
{
	printf ("\n--- Ripple ---\n");

if (isQFVIx())   // PHX
{

	//	SWG_1_AP  --->  ModIn_A (ModIn_37_48)
	//	SWG_1_BP  --->  ModIn_C (ModIn_15_26)
	PinML ripplePin("dspRipple");  // SWG_1_BP
	PinML qfviPins("pin1d");// VI_1_D_HF, VI_5_D_HF

	float	outVals[] = { 1.0, -1.0, 1.0, -1.0, 1.5, -1.5, 1.5, -1.5  };
	float	expValue, outValue;

	FloatM1D 	measres;
	ripple_test_values *pQfviValues;

	/////////////////////////////////////////////
	DSP.Disconnect	(ripplePin, DSP_TO_DUT);
	VI.Disconnect   (qfviPins);
	/////////////////////////////////////////////

	DSP.Connect	        (ripplePin, DSP_TO_DUT, DSP_MODE_DIFF);
	DSP.ConnectDZ		(ripplePin, DSP_DZ_LOCAL);
	DSP.SetResolution   (ripplePin, DSP_RESOLUTION_HS);
	DSP.SetOffsetMode   (ripplePin, DSP_OFFSET_GROUND);
	DSP.SetStaticDCOutput(ripplePin, 0 V);
	TIME.Wait ( 5 msec);

	VI.Initialize  (qfviPins);
	VI.ForceV  (qfviPins, 0 V);
	VI.Connect (qfviPins, VI_TO_DUT, VI_MODE_LOCAL);
	VI.SetMeasureDelay (qfviPins, 5.04 usec);
	VI.SetMeasureSamples (qfviPins, 1);
	VI.SetBandwidthV (qfviPins, VI_COMP_MIN_OVERSHOOT, 1);
	VI.SetBandwidth  (qfviPins, 10000);
	VI.SetBandwidthFactors (qfviPins, UTL_VOID, UTL_VOID, 0);
	VI.SetAmmeterCompensation (qfviPins, false );
	VI.SetRailsV (qfviPins, 25, -25);
	TIME.Wait ( 15 msec);
	CHECK_EQUAL( VI_RIPPLE_INVERTED, VI.GetRippleMode (qfviPins) );
	CHECK_CLOSE( 1.0, VI.GetRippleGain (qfviPins), 0.0001 );
	VI.SetMeasureMethod(MEASURE_SERIAL);
    SITE firstSite = ActiveSites.Begin().GetValue();    

	for ( int i = 0; i < 8; i++ )
	{
		pQfviValues = RippleQfviTestValues_D + i;

		outValue = outVals[i];
		expValue = pQfviValues->measv_exp;
//		cout << "outValue = " << outValue << endl;

		DSP.SetStaticDCOutput(ripplePin, outValue);
		TIME.Wait( 5.0 msec );

		VI.SetMeasureIRange (qfviPins, pQfviValues->measi_range);
		VI.SetMeasureVRange (qfviPins, pQfviValues->measv_range);
		VI.SetClampsI (qfviPins, pQfviValues->high_clamp, pQfviValues->low_clamp);
		VI.ForceV (qfviPins, pQfviValues->force, pQfviValues->force_range);
		TIME.Wait ( 1 msec);
		VI.Gate   (qfviPins, VI_GATE_ON);
		TIME.Wait ( 15 msec);

		VI.MeasureVAverage (qfviPins, measres, expValue);
		CHECK_CLOSE(expValue, measres[firstSite], fabs(expValue) * ACC1);

		VI.ConnectRipple( qfviPins, VI_RIPPLE_TO_DUT, VI_RIPPLE_INVERTED );
		CHECK_EQUAL( VI_RIPPLE_TO_DUT, VI.GetRippleConnectPath( qfviPins ) );

		VI.ClearMeasurements(qfviPins);
		TIME.Wait ( 20 msec);

		VI.MeasureVAverage (qfviPins, measres, expValue - outValue );
		CHECK_CLOSE( expValue - outValue, measres[firstSite], fabs(expValue - outValue) * ACC1);

		VI.Gate ( qfviPins, VI_GATE_OFF_LOZ );
		VI.DisconnectRipple (qfviPins);
		CHECK_EQUAL(VI_RIPPLE_DISCONNECTED, VI.GetRippleConnectPath(qfviPins));
		
		// SPR157492 added for the testing ConnectRipple() API 
		// if the channel happens to be gated off at the time the ripple connection is attempted
		VI.ConnectRipple( qfviPins, VI_RIPPLE_TO_DUT, VI_RIPPLE_INVERTED );
		VI.Gate   (qfviPins, VI_GATE_ON);
		TIME.Wait ( 15 msec);
		VI.ClearMeasurements(qfviPins);
		TIME.Wait ( 20 msec);
		VI.MeasureVAverage (qfviPins, measres, expValue - outValue );
		CHECK_CLOSE( expValue - outValue, measres, fabs(expValue - outValue) * ACC1);

		VI.Gate ( qfviPins, VI_GATE_OFF_LOZ );
		VI.DisconnectRipple (qfviPins);
	}

	DSP.SetStaticDCOutput (ripplePin, 0 V);
	DSP.Disconnect	(ripplePin, DSP_TO_DUT);
	DSP.Stop		(ripplePin);

	VI.ForceV ( qfviPins, 0 V );
	VI.Gate ( qfviPins, VI_GATE_OFF_LOZ );
	VI.Disconnect( qfviPins );
}
else // XSeries
{

	PinML qfviPins("pin22");
	PinML oviPins("oviRipple");

	FloatM1D 	measres;
	ripple_test_values *pOviValues, *pQfviValues;

	VI.Initialize  (qfviPins);
	VI.Initialize  (oviPins);
	VI.ForceV  (oviPins, 0 V);
	/////////////////////////////////////////////
	VI.Disconnect (oviPins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
	/////////////////////////////////////////////
	VI.Gate    (oviPins, VI_GATE_ON);
	VI.SetMeasureDelay (oviPins, 5.04 usec);
	VI.SetMeasureSamples (oviPins, 1);

	VI.Initialize  (qfviPins);
	VI.ForceV  (qfviPins, 0 V);
	VI.SetRailsV( qfviPins, 10, -10 );
	TIME.Wait ( 30 msec);
	/////////////////////////////////////////////
	VI.Disconnect (qfviPins);  // DON'T REMOVE THAT - YOU'LL BLOW UP THE CHICKLET!
	/////////////////////////////////////////////
	VI.Gate    (qfviPins, VI_GATE_ON);
	VI.SetMeasureDelay (qfviPins, 5.04 usec);
	VI.SetMeasureSamples (qfviPins, 1);
	CHECK_EQUAL( VI_RIPPLE_INVERTED, VI.GetRippleMode( qfviPins ) );
	CHECK_CLOSE( 1.0, VI.GetRippleGain( qfviPins ), 0.0001 );
    SITE firstSite = ActiveSites.Begin().GetValue();    

	for ( int i = 0; i < 2; i++ )
	{
		pOviValues = RippleOviTestValues + i;
		pQfviValues = RippleQfviTestValues + i;

		VI.SetBandwidthV (oviPins, pOviValues->comp, 0);
		// The I range is needed here for the correct settling time calculation:
		VI.SetMeasureIRange (oviPins, pOviValues->measi_range);
		VI.SetClampsI (oviPins, pOviValues->high_clamp, pOviValues->low_clamp);
		VI.ForceV (oviPins, pOviValues->force, pOviValues->force_range);

//		TIME.Wait ( 5 msec);

		VI.SetMeasureVRange (oviPins, pOviValues->measv_range);
		VI.MeasureVAverage (oviPins, measres, pOviValues->measv_exp);
		CHECK_CLOSE(pOviValues->measv_exp, measres, fabs(pOviValues->measv_exp) * ACC1);

		VI.SetBandwidthV (qfviPins, pQfviValues->comp, UTL_VOID );	// For testing SPR_144770
		// The I range is needed here for the correct settling time calculation:
		VI.SetMeasureIRange (qfviPins, pQfviValues->measi_range);
		VI.SetClampsI (qfviPins, pQfviValues->high_clamp, pQfviValues->low_clamp);
		VI.ForceV (qfviPins, pQfviValues->force, pQfviValues->force_range);

//		TIME.Wait ( 20 msec);

		VI.SetMeasureVRange (qfviPins, pQfviValues->measv_range);
		VI.MeasureVAverage (qfviPins, measres, pQfviValues->measv_exp);
		CHECK_CLOSE(pQfviValues->measv_exp, measres[firstSite], fabs(pQfviValues->measv_exp) * ACC1);

		VI.Connect( oviPins, VI_TO_DUT, VI_MODE_REMOTE );
		VI.Connect( qfviPins, VI_TO_DUT, VI_MODE_REMOTE );
		VI.ConnectRipple( qfviPins, VI_RIPPLE_TO_DUT, VI_RIPPLE_INVERTED );
		CHECK_EQUAL( VI_RIPPLE_TO_DUT, VI.GetRippleConnectPath( qfviPins ) );

//		TIME.Wait ( 20 msec);

		VI.MeasureVAverage (qfviPins, measres, pQfviValues->measv_exp - pOviValues->measv_exp );
		CHECK_CLOSE( pQfviValues->measv_exp - pOviValues->measv_exp,
					measres[firstSite], fabs(pQfviValues->measv_exp - pOviValues->measv_exp) * ACC1);

		VI.Disconnect( oviPins );
		VI.Disconnect( qfviPins );
		VI.DisconnectRipple( qfviPins );
	}

	VI.Gate ( oviPins, VI_GATE_OFF_LOZ );
	VI.ForceV ( oviPins, 0 V );
	VI.Gate ( qfviPins, VI_GATE_OFF_LOZ );
	VI.ForceV ( qfviPins, 0 V );
}
}	// TEST(Ripple)


int GAIN[] =	{ 0, 2, 4 };
// Short list of Bandwidth values
double BW_S[] =	{5e+3,	10e+3,	20e+3,	40e+3,	80e+3};
// Complete list of Bandwidth values
double BW_C[] =	{5e+3,	10e+3,	20e+3,	40e+3,	80e+3,	160e+3,	320e+3,	640e+3};

enum { GAIN_COUNT = 3, BW_S_COUNT	= 5, BW_C_COUNT	= 8, COMP_COUNT = 2 };
VI_COMPENSATION_TYPE comp[ COMP_COUNT ] = { VI_COMP_MIN_SETTLING_TIME, VI_COMP_MIN_OVERSHOOT };

struct test_values
{
	double 	force, force_range,
			high_clamp, low_clamp,
			measv_range, measi_range;
	int		samples;
	double 	measv_exp, rail_min, rail_max, measi_exp;
};

test_values FVMVTestValues[] =
{
//   force   force     high_    low_   measv_  measi_  samples  measv   rail   rail
//   value   _range   clampI   clampI  range   range            _exp     min    max
	{  0.9,    2.5,    5e-5,   -5e-5,     1,	5e-5,	  1,     0.9,    0.0,   5.0},
	{ -0.9,   -2.5,    5e-5,   -5e-5,     1,	5e-5,	  1,    -0.9,   -5.0,   0.0},
	{  1.3,    2.5,    5e-5,   -5e-5,   2.5,	5e-5,	  1,     1.3,    0.0,   5.0},
	{ -1.3,   -2.5,    5e-5,   -5e-5,   2.5,	5e-5,	  1,    -1.3,   -5.0,   0.0},
	{  4.9,      5,    5e-4,   -5e-4,     5,	5e-4,	  1,     4.9,    1.0,   7.0},
	{ -4.9,     -5,    5e-4,   -5e-4,     5,	5e-4,	  1,    -4.9,   -7.0,  -1.0},
	{  9.9,     10,    5e-4,   -5e-4,    10,	5e-4,	  1,     9.9,    5.0,  15.0},
	{ -9.9,    -10,    5e-4,   -5e-4,    10,	5e-4,	  1,    -9.9,  -15.0,  -5.0},
	{ 24.9,     25,    5e-3,   -5e-3,    25,	5e-3,	  1,    24.9,   10.0,  30.0},
	{-24.9,    -25,    5e-3,   -5e-3,    25,	5e-3,	  1,   -24.9,  -30.0, -10.0},
	{ 45.0,     60,    5e-3,   -5e-3,    60,	5e-3,	  1,    45.0,   -1.0,  50.0},
	{-45.0,    -60,    5e-3,   -5e-3,    60,	5e-3,	  1,   -45.0,  -50.0,   1.0},

	{9999}
};

test_values FVMVTestValues_MultiS[] =
{
	{  0.9,   2.5,  5e-5,  -5e-5,    1,   5e-5,  10,    0.9},
	{ -0.9,  -2.5,  5e-5,  -5e-5,    1,   5e-5,  10,   -0.9},
	{  1.3,   2.5,  5e-5,  -5e-5,  2.5,   5e-5,  10,    1.3},
	{ -1.3,  -2.5,  5e-5,  -5e-5,  2.5,   5e-5,  10,   -1.3},
	{  4.9,     5,  5e-5,  -5e-5,    5,   5e-5,  10,    4.9},
	{ -4.9,    -5,  5e-4,  -5e-4,    5,   5e-4,  10,   -4.9},
	{  9.9,    10,  5e-4,  -5e-4,   10,   5e-4,  10,    9.9},
	{ -9.9,   -10,  5e-4,  -5e-4,   10,   5e-4,  10,   -9.9},
	{ 24.9,    25,  5e-3,  -5e-3,   25,   5e-3,  10,   24.9},
	{-24.9,   -25,  5e-3,  -5e-3,   25,   5e-3,  10,  -24.9},
	{-45.0,   -60,  5e-3,  -5e-3,   60,   5e-3,  10,  -45.0},
	{ 45.0,    60,  5e-3,  -5e-3,   60,   5e-3,  10,   45.0},
	{9999}
};

// QFVI TestPlan: 1. Independent mode - 1.1. FVMV
TEST(Independent_mode_FVMV)
{
	printf ("\n--- Independent mode ---\n");

	double ACC = 0.1;

	PinML pins;
	if (isQFVIx())   //
		pins = "qfvi_group_D";
	else
	    pins = "allqvfipins";
	VI.Initialize( pins );
	VI.SetConfigIndependent(pins);
	printf ("--- \t1. FVMV ---\n");

	FloatM1D 	measureAverage;
	FloatM2D 	measureSamples;
	VI.SetTimeout ( 1.0 );
	int gainCount((isHUT()) ? 1 : GAIN_COUNT); // hut: lb designed for gain=0 only
	for( int c = 0; c < COMP_COUNT; c++ )
		for( int b = 0; b < BW_S_COUNT; b++ )
			for( int g = 0; g < gainCount; ++g )
			{
//				cout << " c = "<< c << " b = "<< b <<  " g = "<< g << endl;
//    			VI.Initialize( pins ); // ??? can be removed ???
				VI.ForceV  ( pins, 0 V );
				VI.Connect( pins, VI_TO_DUT, VI_MODE_LOCAL );
				VI.Gate( pins, VI_GATE_ON );

				VI.SetMeasureDelay ( pins, 5.04 usec );
				VI.SetBandwidthV ( pins, comp[ c ], 1 );	// CLoad currently doesn't usable
				VI.SetBandwidth  ( pins, BW_S[ b ] );
				VI.SetBandwidthFactors ( pins, UTL_VOID, UTL_VOID, GAIN[ g ] );
				VI.SetMeasureMethod (MEASURE_SERIAL);
				CHECK_EQUAL(MEASURE_SERIAL, VI.GetMeasureMethod());

				for ( int t = 0; FVMVTestValues[ t ].force < 9999; t++ )
				{
					VI.SetRailsV( pins, FVMVTestValues[t].rail_max, FVMVTestValues[t].rail_min);
					TIME.Wait (10 msec);
					VI.ReadAlarms (pins);
					VI.ClearMeasurements (pins);

					VI.SetMeasureSamples( pins, FVMVTestValues[ t ].samples );
					VI.SetMeasureIRange( pins, FVMVTestValues[ t ].measi_range );
					VI.SetClampsI( pins, FVMVTestValues[ t ].high_clamp, FVMVTestValues[ t ].low_clamp );
					VI.SetMeasureVRange( pins, FVMVTestValues[ t ].measv_range );
					VI.ForceV( pins, FVMVTestValues[ t ].force, FVMVTestValues[ t ].force_range );

//					CHECK_EQUAL(false, VI.WaitForCharge(pins));
//					TIME.Wait (2 msec);
					ACC = (BW_S[ b ] >= 40e+3) ? ACC12: ACC1;
					VI.MeasureVAverage ( pins, measureAverage, FVMVTestValues[ t ].measv_exp );
//					cout << " measureAverage = "<< measureAverage << endl;
					CHECK_CLOSE( FVMVTestValues[ t ].measv_exp,
							measureAverage, fabs( FVMVTestValues[ t ].measv_exp * ACC ) );
//					CHECK_EQUAL(false, VI.Wait(pins));
				}
				VI.Gate( pins, VI_GATE_OFF_LOZ );
				VI.Disconnect( pins );
			}

	printf ("--- \t2. FVMV Multisample ---\n");
	for( int c = 0; c < COMP_COUNT; c++ )
		for( int b = 0; b < BW_S_COUNT; b++ )
			for( int g = 0; g < gainCount; ++g )
			{
				VI.Initialize( pins );
				VI.ForceV  (pins, 0 V);
				VI.Connect ( pins, VI_TO_DUT, VI_MODE_LOCAL );
				VI.Gate ( pins, VI_GATE_ON );
				VI.SetRailsV ( pins, 25.0, -25.0, VI_RAILS_BALANCED );
				VI.SetBandwidthV ( pins, comp[ c ], 1 );	// CLoad currently doesn't usable
				VI.SetBandwidth ( pins, BW_S[ b ] );
				VI.SetBandwidthFactors ( pins, UTL_VOID, UTL_VOID, GAIN[ g ] );
//				VI.SetMeasureMethod (MEASURE_PARALLEL);
				VI.SetMeasureMethod (MEASURE_SERIAL);
				for ( int t = 0; FVMVTestValues_MultiS[ t ].force < 9999; t++ )
				{
					if (FVMVTestValues_MultiS[ t ].force > 25.0 )
						VI.SetRailsV( pins, 50.0, -1.0);
					else if (FVMVTestValues_MultiS[ t ].force < -25.0 )
						VI.SetRailsV( pins, 1.0, -50.0);

					TIME.Wait (10 msec);
					VI.ReadAlarms (pins);

					if (FVMVTestValues_MultiS[ t ].force >  50.0 &&
						FVMVTestValues_MultiS[ t ].force < -50.0	)
						VI.SetBandwidthFactors ( pins, UTL_VOID, UTL_VOID, GAIN[ 0 ] );

					VI.SetMeasureSamples ( pins, FVMVTestValues_MultiS[ t ].samples );
					VI.SetMeasureIRange ( pins, FVMVTestValues_MultiS[ t ].measi_range );
					VI.Force ( pins, VI_FORCE_V,
							FVMVTestValues_MultiS[ t ].force,
							FVMVTestValues_MultiS[ t ].force_range,
							FVMVTestValues_MultiS[ t ].high_clamp,
							FVMVTestValues_MultiS[ t ].low_clamp );
					VI.SetMeasureVRange ( pins, FVMVTestValues_MultiS[ t ].measv_range );
					TIME.Wait (2 msec);
					VI.MeasureVSamples ( pins, measureSamples, FVMVTestValues_MultiS[ t ].measv_exp );
					CHECK_CLOSE( FVMVTestValues_MultiS[ t ].measv_exp,
							measureSamples, fabs( FVMVTestValues_MultiS[ t ].measv_exp * ACC1 ) );
				}
				VI.Gate( pins, VI_GATE_OFF_LOZ );
				VI.Disconnect( pins );
			}
	VI.SetBandwidthFactors( pins, UTL_VOID, UTL_VOID, GAIN[0] );
}	// TEST(Independent_mode_FVMV)

// need to add current clamps ???
test_values FVMVITestValues[] =
{
//	force,  frange, hclmp,  lclmp,  mv_r,  mi_r, samp, mv_exp, rmin,  rmax,  mi_exp;
	{ 0.04,   2.5,   5e-3,  -5e-3,    1,   5e-3,   1,   0.04,   0.0,   5.0,  0.004}, // 10 OM
	{  0.4,   2.5,   5e-2,  -5e-2,  2.5,   5e-2,   1,    0.4,   0.0,   5.0,   0.04},
	{    4,     5,    0.5,   -0.5,    5,    0.5,   1,      4,   0.0,   5.0,    0.4},
	{  7.5,    10,      5,     -5,   10,      5,   1,    7.5,   0.0,  15.0,   0.75},

	{  0.2,   2.5,   5e-6,  -5e-6,    1,   5e-6,   1,    0.2,   0.0,   5.0,   2e-6}, // 100 K
	{    2,   2.5,   5e-5,  -5e-5,  2.5,   5e-5,   1,      2,   0.0,   5.0,   2e-5},
	{   20,    25,   5e-4,  -5e-4,   25,   5e-4,   1,     20,   0.0,  25.0,   2e-4},
	{   40,    60,   5e-4,  -5e-4,   60,   5e-4,   1,     40,   0.0,  50.0,   4e-4},

	{-0.04,   2.5,   5e-3,  -5e-3,    1,   5e-3,   1,  -0.04,  -5.0,   0.0, -0.004}, // 10 OM
	{ -0.4,   2.5,   5e-2,  -5e-2,  2.5,   5e-2,   1,   -0.4,  -5.0,   0.0,  -0.04},
	{   -4,     5,    0.5,   -0.5,    5,    0.5,   1,     -4,  -5.0,   0.0,   -0.4},
	{ -7.5,    10,      5,     -5,   10,      5,   1,   -7.5, -15.0,   0.0,  -0.75},

	{ -0.2,   2.5,   5e-6,  -5e-6,    1,   5e-6,   1,   -0.2,  -5.0,   0.0,  -2e-6}, // 100 K
	{   -2,   2.5,   5e-5,  -5e-5,  2.5,   5e-5,   1,     -2,  -5.0,   0.0,  -2e-5},
	{  -20,    25,   5e-4,  -5e-4,   25,   5e-4,   1,    -20, -25.0,   0.0,  -2e-4},
	{  -40,    60,   5e-4,  -5e-4,   60,   5e-4,   1,    -40, -50.0,   0.0,  -4e-4},

	{9999}
};

// XSeries
test_values FVMVITestValues_X[] =
{
//	force, 	frange, hclmp, lclmp, 	mv_r, 	mi_r, samp, mv_exp, rmin, rmax, 	mi_exp;
	{  0.4,	  2.5, 	5e-6, 	-5e-6,	  1,	5e-6,	1,	 0.4,   0.0,   5.0,		4e-6},
	{  0.4,	  2.5, 	5e-5, 	-5e-5,	  1,	5e-5,	1,	 0.4,   0.0,   5.0,		4e-5},
	{  0.4,	  2.5, 	5e-3, 	-5e-3,	  1,	5e-3,	1,	 0.4,   0.0,   5.0,		4e-3},
	{  	 4,	    5, 	 0.5, 	 -0.5,	  5,	 0.5,	1,	   4,   0.0,   5.0,		 0.4},

	{  	 4,	    5, 	5e-5, 	-5e-5,	  5,	5e-5,	1,	   4,   0.0,   5.0,		4e-5},
	{  	 4,	    5, 	5e-4, 	-5e-4,	  5,	5e-4,	1,	   4,   0.0,   5.0,		4e-4},
	{  	 4,	    5, 	0.05, 	-0.05,	  5,	0.05,	1,	   4,   0.0,   5.0,		0.04},
	{  7.5,	   10, 	   1, 	   -1,	 10,	   5,	1,	 7.5,   0.0,  10.0,		0.75},

	{  0.5,	  2.5, 	6e-6, 	-6e-6,	  1,	5e-5,	1,	 0.5,   0.0,   5.0,		5e-6},
	{  0.5,	  2.5, 	6e-5, 	-6e-5,	  1,	5e-4,	1,	 0.5,   0.0,   5.0,		5e-5},
	{  0.5,	  2.5, 	6e-3, 	-6e-3,	  1,	5e-2,	1,	 0.5,   0.0,   5.0,		5e-3},
	{    5,	    5, 	 0.6, 	 -0.6,	  5,	 0.5,	1,	   5,   0.0,  10.0,		 0.5},

	{    5,	    5, 	6e-5, 	-6e-5,	  5,	5e-5,	1,	   5,   0.0,  10.0,		5e-5},
	{    5,	    5, 	6e-4, 	-6e-4,	  5,	5e-4,	1,	   5,   0.0,  10.0,		5e-4},
	{    5,	    5, 	6e-2, 	-6e-2,	  5,	5e-2,	1,	   5,   0.0,  10.0,		5e-2},
	{   10,	   10, 	   1, 	   -1,	 10,	   5,	1,	  10,   0.0,  15.0,		   1},

	{ -0.5,	  2.5, 	6e-6, 	-6e-6,	  1,	5e-6,	1,	-0.5,    -5,     0,		-5e-6},
	{ -0.5,	  2.5, 	6e-5, 	-6e-5,	  1,	5e-5,	1,	-0.5,    -5,     0,		-5e-5},
	{ -0.5,	  2.5, 	6e-3, 	-6e-3,	  1,	5e-3,	1,	-0.5,    -5,     0,		-5e-3},
	{   -5,	    5, 	 0.6, 	 -0.6,	  5,	 0.5,	1,	  -5,   -10,     0,		 -0.5},

	{   -5,	    5, 	6e-5, 	-6e-5,	  5,	5e-5,	1,	  -5,   -10,     0,		-5e-5},
	{   -5,	    5, 	6e-4, 	-6e-4,	  5,	5e-4,	1,	  -5,   -10,     0,		-5e-4},
	{   -5,	    5, 	0.06, 	-0.06,	  5,	0.05,	1,	  -5,   -10,     0,		-0.05},
	{  -10,	   10, 	   1, 	   -1,	 10,	   5,	1,	 -10,   -15,     0,		   -1},

	{9999}
};

test_values FVMVITestValues_MultiS_X[] =
{
//	force, 	frange, hclmp, lclmp, 	mv_r, 	mi_r, samp, mv_exp, rmin, rmax, 	mi_exp;
	{  0.4,	  2.5, 	5e-6, 	-5e-6,	  1,	5e-6,	10,	 0.4,   0.0,   5.0,		4e-6},
	{  0.4,	  2.5, 	5e-5, 	-5e-5,	  1,	5e-5,	10,	 0.4,   0.0,   5.0,		4e-5},
	{  0.4,	  2.5, 	5e-3, 	-5e-3,	  1,	5e-3,	10,	 0.4,   0.0,   5.0,		4e-3},
	{  	 4,	    5, 	 0.5, 	 -0.5,	  5,	 0.5,	10,	   4,   0.0,   5.0,		 0.4},

	{  	 4,	    5, 	5e-5, 	-5e-5,	  5,	5e-5,	10,	   4,   0.0,   5.0,		4e-5},
	{  	 4,	    5, 	5e-4, 	-5e-4,	  5,	5e-4,	10,	   4,   0.0,   5.0,		4e-4},
	{  	 4,	    5, 	0.05, 	-0.05,	  5,	0.05,	10,	   4,   0.0,   5.0,		0.04},
	{  7.5,	   10, 	   1, 	   -1,	 10,	   5,	10,	 7.5,   0.0,  10.0,		0.75},
	{9999}
};


TEST(Independent_mode_FVMVI)
{
	printf ("--- \t3. FVMVI and current clamps ---\n");

	PinML pins;
	if (isQFVIx())   //
	{
		pins = "qfvi_group_A";
		VI.Initialize( pins );
		VI.SetTimeout( 1.0 );
	}
	else
	{
		PinML cbitpins("hcovicbitpins");
		pins = "allqvfipins";
		VI.Initialize( pins );
		VI.SetTimeout( 1.0 );
		// Close CBIT_100 & CBIT102
		CloseCbitsAdapter (cbitpins);
	}

//	VI.Initialize( pins );
//	VI.SetTimeout( 1.0 );

	int Samples = 1;
	int num_pins  = pins.GetNumPins();
	FloatM1D 	measresi(pins.GetNumPins());
	FloatM1D 	measresv(pins.GetNumPins());
	test_values *pvalues;

	FloatM1D force_temp     (num_pins, 0);
	FloatM1D f_range_temp   (num_pins, 0);
	FloatM1D hclamp_temp    (num_pins, 0);
	FloatM1D lclamp_temp    (num_pins, 0);
	FloatM1D mv_range_temp  (num_pins, 0);
	FloatM1D irange_temp    (num_pins, 0);
	FloatM1D measv_exp_temp (num_pins, 0);
	FloatM1D measi_exp_temp (num_pins, 0);
	IntM1D 	 samples_temp	(num_pins, 0);
	FloatM1D rail_min 		(num_pins, 0);
	FloatM1D rail_max 		(num_pins, 0);
	int gainCount((isHUT()) ? 1 : GAIN_COUNT); // hut: lb designed for gain=0 only
    SITE firstSite = ActiveSites.Begin().GetValue();    
	
	for( int c = 0; c < COMP_COUNT; c++ )
		for( int b = 0; b < BW_S_COUNT; b++ )
			for( int g = 0; g < gainCount; ++g )
			  if (isQFVIx())   // PHX
			  {
				PinML pins_A("qfvi_group_A");
				PinML pins_D("qfvi_group_D");
				PinML pin_list[] = { pins_A, pins_D, pins_A, pins_D };
				for (int i = 0; i < 4; i++)
				{
					PinML pins (pin_list[i]);
					int num_pins  = pins.GetNumPins();

					VI.Initialize (pins);
					VI.ForceV (pins, 0 V);
					VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE);
					VI.Gate (pins, VI_GATE_ON);
					VI.SetMeasureDelay (pins, 5.04 usec);
					VI.SetBandwidthV (pins, comp[ c ], 1);	// CLoad currently doesn't usable
					VI.SetBandwidth  (pins, BW_S[ b ]);
					VI.SetBandwidthFactors (pins, UTL_VOID, UTL_VOID, GAIN[ g ]);
					for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
					{
						pvalues = FVMVITestValues + i*num_pins;
						for (int n=0; n < num_pins; n++)
						{
							force_temp[*siter][n]		= pvalues->force;
							irange_temp[*siter][n]		= pvalues->measi_range;
							f_range_temp[*siter][n]		= pvalues->force_range;
							mv_range_temp[*siter][n]	= pvalues->force_range;
							hclamp_temp[*siter][n]		= pvalues->high_clamp;
							lclamp_temp[*siter][n]		= pvalues->low_clamp;
							measv_exp_temp[*siter][n]	= pvalues->measv_exp;
							measi_exp_temp[*siter][n]	= pvalues->measi_exp;
							rail_min[*siter][n] 		= pvalues->rail_min;
							rail_max[*siter][n] 		= pvalues->rail_max;
							pvalues++;
						}
					}
					VI.SetRailsV (pins, rail_max, rail_min);
					TIME.Wait (15 msec);
					VI.SetMeasureSamples (pins, Samples);
					VI.SetMeasureIRange (pins, irange_temp);
					VI.SetMeasureVRange (pins, mv_range_temp);
					VI.Force( pins, VI_FORCE_V, force_temp, f_range_temp, hclamp_temp, lclamp_temp );
					VI.MeasureVAverage ( pins, measresv, measv_exp_temp );
					CHECK_CLOSE( measv_exp_temp, measresv, MATH.Abs( measv_exp_temp * ACC1 ) );
					VI.MeasureIAverage ( pins, measresi, measi_exp_temp );
					CHECK_CLOSE( measi_exp_temp, measresi, MATH.Abs( measi_exp_temp * ACC1 ) );

					VI.Gate( pins, VI_GATE_OFF_LOZ );
					VI.Disconnect( pins );
				}
			  }
			  else   // XSeries
			  {
				  VI.Initialize( pins );
				  VI.SetMeasureDelay (pins, 5.04 usec);
				  VI.SetMeasureSamples (pins, 1 );

				  VI.SetBandwidthV( pins, comp[ c ], 1 );	// CLoad currently doesn't usable
				  VI.SetBandwidth( pins, BW_S[ b ] );
				  VI.SetBandwidthFactors( pins, UTL_VOID, UTL_VOID, GAIN[ g ] );

				  for (int m = 0; FVMVITestValues_X[m].force < 999; m += 4)
				  {
					  //pvalues = FVMVITestValues_X + m;
					  for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
					  {
						  if (*siter == firstSite)
							  pvalues = FVMVITestValues_X + m;
						  else
							  pvalues = FVMVITestValues_X + m + 2;
	//	cout << "Site = "<< (int)(*siter) << endl;
						  for (int n=0; n < num_pins; n++)
						  {
							  force_temp[*siter][n]		= pvalues->force;
							  irange_temp[*siter][n]		= pvalues->measi_range;
							  f_range_temp[*siter][n]		= pvalues->force_range;
							  mv_range_temp[*siter][n]	= pvalues->force_range;
							  hclamp_temp[*siter][n]		= pvalues->high_clamp;
							  lclamp_temp[*siter][n]		= pvalues->low_clamp;
							  measv_exp_temp[*siter][n]	= pvalues->force;
							  measi_exp_temp[*siter][n]	= pvalues->measi_exp;
							  rail_min[*siter][n] 		= pvalues->rail_min;
							  rail_max[*siter][n] 		= pvalues->rail_max;
							  pvalues++;
							}
					  }

					  VI.ForceV  (pins, 0 V);
					  VI.SetRailsV( pins, rail_max, rail_min);
					  TIME.Wait  (15 msec);
					  VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE);
					  VI.Gate    (pins, VI_GATE_ON);
					  VI.SetMeasureIRange( pins, irange_temp );
					  VI.SetMeasureVRange( pins, mv_range_temp );
					  VI.Force( pins, VI_FORCE_V, force_temp, f_range_temp, hclamp_temp,
							  lclamp_temp );
//					  TIME.Wait (3 msec);
					  VI.MeasureVAverage ( pins, measresv, measv_exp_temp );
					  CHECK_CLOSE( measv_exp_temp, measresv, MATH.Abs( measv_exp_temp * ACC1 ) );
					  VI.MeasureIAverage ( pins, measresi, measi_exp_temp );
					  CHECK_CLOSE( measi_exp_temp, measresi, MATH.Abs( measi_exp_temp * ACC1 ) );

					  VI.Disconnect( pins );
					  VI.Gate( pins, VI_GATE_OFF_LOZ );
					  TIME.Wait (10 msec);
				  }
			  }

	Samples = 10;
	FloatM2D  measi (num_pins,Samples);
	FloatM2D  measv (num_pins,Samples);
	printf ("--- \t4. FVMVI and current clamps (multisample)---\n");
	FloatM2D 	measureSamplesI (num_pins,Samples);
	FloatM2D 	measureSamplesV (num_pins,Samples);
	for( int c = 0; c < COMP_COUNT; c++ )
		for( int b = 0; b < BW_S_COUNT; b++ )
			for( int g = 0; g < gainCount; ++g )
			  if (isQFVIx())   // PHX
			  {
				PinML pins_A("qfvi_group_A");
				PinML pins_D("qfvi_group_D");
				PinML pin_list[] = { pins_A, pins_D, pins_A, pins_D };
				for (int i = 0; i < 4; i++)
				{
					PinML pins (pin_list[i]);
					int num_pins  = pins.GetNumPins();


					VI.Initialize( pins );
					VI.ForceV  (pins, 0 V);
					VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE);
					VI.Gate    (pins, VI_GATE_ON);
					VI.SetMeasureDelay (pins, 5.04 usec);
					VI.SetBandwidthV( pins, comp[ c ], 1 );	// CLoad currently doesn't usable
					VI.SetBandwidth( pins, BW_S[ b ] );
					VI.SetBandwidthFactors( pins, UTL_VOID, UTL_VOID, GAIN[ g ] );
					for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
					{
						pvalues = FVMVITestValues + i*num_pins;
						for (int n=0; n < num_pins; n++)
						{
							force_temp[*siter][n]     = pvalues->force;
							irange_temp[*siter][n]    = pvalues->measi_range;
							f_range_temp[*siter][n]   = pvalues->force_range;
							mv_range_temp[*siter][n]  = pvalues->measv_range;
							hclamp_temp[*siter][n]    = pvalues->high_clamp;
							lclamp_temp[*siter][n]    = pvalues->low_clamp;
							measv_exp_temp[*siter][n] = pvalues->measv_exp;
							measi_exp_temp[*siter][n] = pvalues->measi_exp;
							samples_temp[*siter][n]   = pvalues->samples * Samples;
							rail_min[*siter][n]       = pvalues->rail_min;
							rail_max[*siter][n]       = pvalues->rail_max;
							pvalues++;
						}
					}
					for (int n=0; n < num_pins; n++)
					{
						measi.SetValue( n, FloatM1D( Samples, measi_exp_temp[ n ]));
						measv.SetValue( n, FloatM1D( Samples, measv_exp_temp[ n ]));
					}
					VI.SetRailsV( pins, rail_max, rail_min);
					TIME.Wait  (15 msec);

					VI.SetMeasureSamples (pins, Samples );
					VI.SetMeasureIRange( pins, irange_temp );
					VI.SetMeasureVRange( pins, mv_range_temp );
					VI.Force( pins, VI_FORCE_V, force_temp, f_range_temp, hclamp_temp, lclamp_temp );
//    				TIME.Wait (5 msec);

					VI.MeasureVSamples( pins, measureSamplesV, measv );
					CHECK_CLOSE( measv, measureSamplesV, MATH.Abs( measv * ACC1 ) );
					VI.MeasureISamples ( pins, measureSamplesI, measi );
					CHECK_CLOSE( measi, measureSamplesI, MATH.Abs( measi * ACC1 ) );

					VI.Disconnect( pins );
					VI.Gate( pins, VI_GATE_OFF_LOZ );
					TIME.Wait (10 msec);
				}
			  }
			  else  // XSeries
			  {

					VI.Initialize( pins );
					VI.SetMeasureDelay (pins, 5.04 usec);

					VI.SetBandwidthV( pins, comp[ c ], 1 );	// CLoad currently doesn't usable
					VI.SetBandwidth( pins, BW_S[ b ] );
					VI.SetBandwidthFactors( pins, UTL_VOID, UTL_VOID, GAIN[ g ] );
					VI.SetMeasureSamples (pins, 10 );

					for (int m = 0; FVMVITestValues_MultiS_X[m].force < 999; m += 4)
					{
						pvalues = FVMVITestValues_MultiS_X + m;
						for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
							for (int n=0; n < num_pins; n++)
							{
								force_temp[*siter][n]     = pvalues->force;
								irange_temp[*siter][n]    = pvalues->measi_range;
								f_range_temp[*siter][n]   = pvalues->force_range;
								mv_range_temp[*siter][n]  = pvalues->measv_range;
								hclamp_temp[*siter][n]    = pvalues->high_clamp;
								lclamp_temp[*siter][n]    = pvalues->low_clamp;
								measv_exp_temp[*siter][n] = pvalues->measv_exp;
								measi_exp_temp[*siter][n] = pvalues->measi_exp;
								samples_temp[*siter][n]		= pvalues->samples;
								rail_min[*siter][n] 		= pvalues->rail_min;
								rail_max[*siter][n] 		= pvalues->rail_max;
								pvalues++;
							}

						for (int n=0; n < num_pins; n++)
						{
							measi.SetValue( n, FloatM1D( 10, measi_exp_temp[ n ]));
							measv.SetValue( n, FloatM1D( 10, measv_exp_temp[ n ]));
						}
						VI.ForceV  (pins, 0 V);
						VI.SetRailsV( pins, rail_max, rail_min);
						TIME.Wait  (15 msec);
						VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE);
						VI.Gate    (pins, VI_GATE_ON);

						VI.SetMeasureIRange( pins, irange_temp );
						VI.SetMeasureVRange( pins, mv_range_temp );
						VI.Force( pins, VI_FORCE_V, force_temp, f_range_temp, hclamp_temp,
													lclamp_temp );
//						TIME.Wait (5 msec);

						VI.MeasureVSamples( pins, measureSamplesV, measv );
						CHECK_CLOSE( measv, measureSamplesV, MATH.Abs( measv * ACC1 ) );
						VI.MeasureISamples ( pins, measureSamplesI, measi );
						CHECK_CLOSE( measi, measureSamplesI, MATH.Abs( measi * ACC1 ) );

						VI.Disconnect( pins );
						VI.Gate( pins, VI_GATE_OFF_LOZ );
						TIME.Wait (10 msec);
					}
			  }

	if (!isQFVIx())   // XSeries
	{
		PinML cbitpins("hcovicbitpins");
		// OPEN CBIT_100 & CBIT102
		OpenCbitsAdapter (cbitpins);
	}
	VI.SetBandwidthFactors( pins, UTL_VOID, UTL_VOID, GAIN[0] );
}	// TEST(Independent_mode_FVMVI)

TEST(Independent_mode_FVMVI_MT)
{
    if ( ! isSim())
	return;

if (isQFVIx())   //
{
	if ( ! LtxSoftwareUnitTest )
		return;

    printf ("--- \t3. FVMVI and current clamps MT ---\n");

	PinML pins_A("qfviMtHFPins");
	PinML pin_list[] = { pins_A };

	PinML pins("qfviMtHFPins");
	VI.Initialize( pins );
	VI.SetTimeout( 1.0 );

//	UnsignedM   Samples = 1;
	int Samples = 1;
	int num_pins  = pins.GetNumPins();
	FloatM1D 	measresi(pins.GetNumPins());
	FloatM1D 	measresv(pins.GetNumPins());
	test_values *pvalues;

	FloatM1D force_temp     (num_pins, 0);
	FloatM1D f_range_temp   (num_pins, 0);
	FloatM1D hclamp_temp    (num_pins, 0);
	FloatM1D lclamp_temp    (num_pins, 0);
	FloatM1D mv_range_temp  (num_pins, 0);
	FloatM1D irange_temp    (num_pins, 0);
	FloatM1D measv_exp_temp (num_pins, 0);
	FloatM1D measi_exp_temp (num_pins, 0);
	IntM1D 	 samples_temp	(num_pins, 0);
	FloatM1D rail_min 		(num_pins, 0);
	FloatM1D rail_max 		(num_pins, 0);
	int gainCount((isHUT()) ? 1 : GAIN_COUNT); // hut: lb designed for gain=0 only
    for( int c = 0; c < COMP_COUNT; c++ )
    	for( int b = 0; b < BW_S_COUNT; b++ )
    		for( int g = 0; g < gainCount; ++g )
				for (int i = 0; i < 1; i++)
				{
					PinML pins (pin_list[i]);
					int num_pins  = pins.GetNumPins();

					VI.Initialize (pins);
					VI.SetMeasureDelay (pins, 5.04 usec);
					VI.SetMeasureSamples (pins, Samples);
					VI.SetBandwidthV (pins, comp[ c ], 1);	// CLoad currently doesn't usable
					VI.SetBandwidth  (pins, BW_S[ b ]);
					VI.SetBandwidthFactors (pins, UTL_VOID, UTL_VOID, GAIN[ g ]);
					for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
					{
						pvalues = FVMVITestValues + i*num_pins;
//	cout << "Site = "<< (int)(*siter) << endl;
						for (int n=0; n < num_pins; n++)
						{
							force_temp[*siter][n]		= pvalues->force;
							irange_temp[*siter][n]		= pvalues->measi_range;
							f_range_temp[*siter][n]		= pvalues->force_range;
							mv_range_temp[*siter][n]	= pvalues->force_range;
							hclamp_temp[*siter][n]		= pvalues->high_clamp;
							lclamp_temp[*siter][n]		= pvalues->low_clamp;
							measv_exp_temp[*siter][n]	= pvalues->force;
							measi_exp_temp[*siter][n]	= pvalues->measi_exp;
							rail_min[*siter][n] 		= pvalues->rail_min;
							rail_max[*siter][n] 		= pvalues->rail_max;
							pvalues++;
						}
					}
					VI.ForceV (pins, 0 V);
					VI.SetRailsV (pins, rail_max, rail_min);
					TIME.Wait (15 msec);
					VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE);
    				TIME.Wait (10 msec); //??
					VI.Gate (pins, VI_GATE_ON);
					VI.SetMeasureIRange (pins, irange_temp);
					VI.SetMeasureVRange (pins, mv_range_temp);
//   std::cout << "Force value = " << force_temp << std::endl;
					VI.Force( pins, VI_FORCE_V, force_temp, f_range_temp, hclamp_temp, lclamp_temp );
//    				TIME.Wait (3 msec);
					VI.MeasureVAverage ( pins, measresv, measv_exp_temp );
					CHECK_CLOSE( measv_exp_temp, measresv, MATH.Abs( measv_exp_temp * ACC1 ) );
					VI.MeasureIAverage ( pins, measresi, measi_exp_temp );
					CHECK_CLOSE( measi_exp_temp, measresi, MATH.Abs( measi_exp_temp * ACC1 ) );

	    			VI.Disconnect( pins );
	    			VI.Gate( pins, VI_GATE_OFF_LOZ );
					TIME.Wait (10 msec);
				}

	Samples = 10;
	FloatM2D  measi (num_pins,10);
	FloatM2D  measv (num_pins,10);
    printf ("--- \t4. FVMVI and current clamps (multisample)---\n");
    FloatM2D 	measureSamplesI (num_pins,10);
    FloatM2D 	measureSamplesV (num_pins,10);
    for( int c = 0; c < COMP_COUNT; c++ )
    	for( int b = 0; b < BW_S_COUNT; b++ )
    		for( int g = 0; g < gainCount; ++g )
				for (int i = 0; i < 1; i++)
				{
					PinML pins (pin_list[i]);
					int num_pins  = pins.GetNumPins();

					VI.Initialize( pins );
					VI.SetMeasureDelay (pins, 5.04 usec);
					VI.SetBandwidthV( pins, comp[ c ], 1 );	// CLoad currently doesn't usable
					VI.SetBandwidth( pins, BW_S[ b ] );
					VI.SetBandwidthFactors( pins, UTL_VOID, UTL_VOID, GAIN[ g ] );
					VI.SetMeasureSamples (pins, Samples );
					for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
					{
						pvalues = FVMVITestValues + i*num_pins;
						for (int n=0; n < num_pins; n++)
						{
							force_temp[*siter][n]     = pvalues->force;
							irange_temp[*siter][n]    = pvalues->measi_range;
							f_range_temp[*siter][n]   = pvalues->force_range;
							mv_range_temp[*siter][n]  = pvalues->measv_range;
							hclamp_temp[*siter][n]    = pvalues->high_clamp;
							lclamp_temp[*siter][n]    = pvalues->low_clamp;
							measv_exp_temp[*siter][n] = pvalues->measv_exp;
							measi_exp_temp[*siter][n] = pvalues->measi_exp;
							samples_temp[*siter][n]   = pvalues->samples;
							rail_min[*siter][n]       = pvalues->rail_min;
							rail_max[*siter][n]       = pvalues->rail_max;
							pvalues++;
						}
					}
					for (int n=0; n < num_pins; n++)
					{
						measi.SetValue( n, FloatM1D( 10, measi_exp_temp[ n ]));
						measv.SetValue( n, FloatM1D( 10, measv_exp_temp[ n ]));
					}
	    			VI.ForceV  (pins, 0 V);
	    			VI.SetRailsV( pins, rail_max, rail_min);
    				TIME.Wait  (15 msec);
	    		    VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE);
	    		    VI.Gate    (pins, VI_GATE_ON);

					VI.SetMeasureIRange( pins, irange_temp );
					VI.SetMeasureVRange( pins, mv_range_temp );
	    		    VI.Force( pins, VI_FORCE_V, force_temp, f_range_temp, hclamp_temp, lclamp_temp );
//    				TIME.Wait (5 msec);

					VI.MeasureVSamples( pins, measureSamplesV, measv );
					CHECK_CLOSE( measv, measureSamplesV, MATH.Abs( measv * ACC1 ) );
					VI.MeasureISamples ( pins, measureSamplesI, measi );
					CHECK_CLOSE( measi, measureSamplesI, MATH.Abs( measi * ACC1 ) );

	    			VI.Disconnect( pins );
	    			VI.Gate( pins, VI_GATE_OFF_LOZ );
					TIME.Wait (10 msec);
				}

    VI.SetBandwidthFactors( pins, UTL_VOID, UTL_VOID, GAIN[0] );
    printf ("\n");
}
}	// TEST(Independent_mode_FVMVI)

TEST(FVMVDCtest)
{
	printf ("\n--- FVMV DC test ---\n");

	PinML  pins("allqvfipins");
	VI.Initialize( pins );

	// Setup an initial condition
	VI.SetMeasureIRange (pins, 500 mA);
	VI.ForceV (pins, 0 V);
	VI.Disconnect (pins); // Taking this out may fry the chicklet!
	VI.Gate (pins, VI_GATE_ON);

	DCTEST.Setup (pins, VI_FORCE_V, 0.4 V, 2.5 V,
						VI_MEASURE_V, 1 V, 500 mA, -500 mA,
						0.4 V * (1 + ACC1), 0.4 V * (1 - ACC1));

	// Test parallel:
	FloatM1D measurements;
	DCTEST.Measure (pins, MEASURE_PARALLEL, OPTIMIZE_FOR_SPEED, VI_NO_BREAK,
						0 sec, UTL_VOID, 1, measurements, 0.4 V);

//  IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", FloatS(0.4 V), measurements);
	CHECK(measurements > DCTEST.GetLowLimits(pins) &&
			measurements < DCTEST.GetHighLimits(pins));

	// Test serial:
	DCTEST.Measure (pins, MEASURE_SERIAL,OPTIMIZE_FOR_ACCURACY, VI_NO_BREAK,
						0 sec, UTL_VOID, 1, measurements, 0.4 V);

//  IO.Print (IO.Stdout, "Exp: %gV, Meas: %gV\n", FloatS(0.4 V), measurements);
	CHECK(measurements > DCTEST.GetLowLimits(pins) &&
			measurements < DCTEST.GetHighLimits(pins));

	VI.Gate (pins, VI_GATE_OFF_LOZ);

	VI.Disconnect (pins);
	// Test the info structure parameters:
	DCTESTInfoStruct info = DCTEST.GetInfo (pins);
	CHECK(info.ResourceTypes == VI_RESOURCE_LOCAL);
	CHECK(info.ForceTypes == VI_FORCE_V);
	CHECK(info.MeasureTypes == VI_MEASURE_V);
	CHECK(info.Sequence == VI_NO_BREAK);
	CHECK_CLOSE(0.4 V, info.ForceValues, 1 uV);
	CHECK_CLOSE(2.5 V, info.ForceRanges, 1 uV);
	CHECK_CLOSE(1 V, info.MeasureRanges, 1 uV);
	CHECK_CLOSE(-500 mA, info.ClampMinValues, 1 uA);
	CHECK_CLOSE(500 mA, info.ClampMaxValues, 1 uA);
	CHECK_CLOSE(0 sec, info.SettlingDelay, 1 usec);
	CHECK(info.MeasureDelays >= 0);
}   // TEST(FVMVDCtest)


// ***************************************************************

const double ACC2 = 0.1;	// 10%
const double ACC3 = 0.15;	// 15%
const double ACC4 = 0.2;	// 20%
const double ACC5 = 0.01;	//  1%

// for XSeries
struct test_values_cur
{
	double 	force, force_range,
	        high_clamp, low_clamp,
    		measv_range, measi_range;
	int		samples;
	double 	measv_exp, measi_exp;    // , resistor;
};

test_values_cur FIMVITestValues_X[] =
{
//     force   force    high_  low_   measv_  measi_  samples  measv   measi      resistor
//     value   _range  clampV  clampV  range   range            _exp    _exp

	{   4e-6,   5e-6,     1,    -1,     1,     5e-6,     1,      0.4,    4e-6}, //  100e3
	{  40e-6,  50e-6,     1,    -1,     1,    50e-6,     1,      0.4,   40e-6}, //   10e3
	{   4e-3,   5e-3,     1,    -1,     1,     5e-3,     1,      0.4,    4e-3}, //    100
	{    0.4,    0.5,     5,    -5,     5,      0.5,     1,        4,     0.4}, //     10

	{  40e-6,  50e-6,     5,    -5,     5,    50e-6,     1,        4,   40e-6}, //  100e3
	{ 400e-6, 500e-6,     5,    -5,     5,   500e-6,     1,        4,  400e-6}, //   10e3
	{  40e-3,  50e-3,     5,    -5,     5,    50e-3,     1,        4,   40e-3}, //    100
	{   0.75,      5,    10,   -10,    10,        5,     1,      7.5,    0.75}, //     10

//  clamp

	{ 100e-6, 500e-6,     4,    -4,    10,   500e-6,     1,        4,   40e-6}, //  100e3
	{   1e-3,   5e-3,     4,    -4,    10,     5e-3,     1,        4,  400e-6}, //   10e3
	{    0.1,    0.5,     4,    -4,    10,      0.5,     1,        4,    0.04}, //    100
	{      1,      5,     4,    -4,    10,        5,     1,        4,     0.4}, //     10

	{ 200e-6, 500e-6,    10,   -10,    25,   500e-6,     1,       10,  100e-6}, //  100e3
	{   2e-3,   5e-3,    10,   -10,    25,     5e-3,     1,       10,    1e-3}, //   10e3
	{    0.2,    0.5,    10,   -10,    25,      0.5,     1,       10,     0.1}, //    100
	{      2,      5,    10,   -10,    25,        5,     1,       10,       1}, //     10

	{-100e-6, 500e-6,     4,    -4,    10,   500e-6,     1,       -4,  -40e-6}, //  100e3
	{  -1e-3,   5e-3,     4,    -4,    10,     5e-3,     1,       -4, -400e-6}, //   10e3
	{   -0.1,    0.5,     4,    -4,    10,      0.5,     1,       -4,   -0.04}, //    100
	{     -1,      5,     4,    -4,    10,        5,     1,       -4,    -0.4}, //     10

	{-200e-6, 500e-6,    10,   -10,    25,   500e-6,     1,      -10, -100e-6}, //  100e3
	{  -2e-3,   5e-3,    10,   -10,    25,     5e-3,     1,      -10,   -1e-3}, //   10e3
	{   -0.2,    0.5,    10,   -10,    25,      0.5,     1,      -10,    -0.1}, //    100
	{     -2,      5,    10,   -10,    25,        5,     1,      -10,      -1}, //     10

	{999}
};

// for PHX
test_values FIMVITestValues[] =
{
//     force   force    high_  low_   measv_  measi_   samp  measv  rmin,  rmax,   measi      resistor
//     value   _range  clampV  clampV  range   range   les    _exp                  _exp
	{   4e-6,   5e-6,     1,    -1,     1,     5e-6,    1,    0.4,   0.0,   5.0,    4e-6}, //  100e3
	{  40e-6,  50e-6,     5,    -5,     5,    50e-6,    1,      4,   0.0,   5.0,   40e-6}, //  100e3
	{ 100e-6, 500e-6,    25,   -25,    25,   500e-6,    1,     10,   0.0,  25.0,  100e-6}, //  100e3
	{ 400e-6, 500e-6,    50,    -1,    60,   500e-6,    1,     40,   0.0,  60.0,  400e-6}, //  100e3

	{   4e-3,   5e-3,     1,    -1,     1,     5e-3,    1,   4e-2,   0.0,   2.0,    4e-3}, //  10
	{   4e-2,   5e-2,     1,    -1,   2.5,     5e-2,    1,    0.4,   0.0,   5.0,    4e-2}, //  10
	{    0.4,    0.5,     5,    -5,     5,      0.5,    1,      4,   0.0,  10.0,     0.4}, //  10
	{   0.75,      5,    10,   -10,    10,        5,    1,    7.5,   0.0,  10.0,    0.75}, //  10

//  clamp
	{ 100e-6, 500e-6,     4,    -4,     5,    50e-6,    1,      4,  -5.0,   5.0,   40e-6}, //  100e3
	{ 100e-6, 500e-6,     8,    -8,    10,    50e-6,    1,      8, -10.0,  10.0,   80e-6}, //  100e3
	{ 200e-6, 500e-6,    15,   -15,    25,   500e-6,    1,     15, -25.0,  25.0,  150e-6}, //  100e3
	{   1e-3,   5e-3,    40,    -1,    60,   500e-6,    1,     40,  -1.0,  50.0,  400e-6}, //  100e3

	{      1,      5,     1,    -1,     5,      0.5,    1,      1,  -5.0,   5.0,     0.1}, //  10
	{      1,      5,     4,    -4,    10,      0.5,    1,      4, -10.0,  10.0,     0.4}, //  10
	{      1,      5,     6,    -6,    10,        5,    1,      6, -10.0,  10.0,     0.6}, //  10
	{      2,      5,    10,   -10,    25,        5,    1,     10, -15.0,  15.0,     1.0}, //  10

	{999}
};


TEST(FIMVIAverage)
{
	printf ("\n  ---  Independent FIMVI and Voltage Clamp Test ...\n");

	if (isQFVIx())      // PHX
	{
		PinML pins_A("qfvi_group_A");
		PinML pins_D("qfvi_group_D");
		PinML pin_list[] = { pins_D, pins_A, pins_D, pins_A };

		double VCA   = 0.5;  // Voltage Clamp Accuracy
		int Samples  = 10;
		test_values *pvalues;

		for(int p = 0; p < 4; p++)
		{
			PinML pins (pin_list[p]);
// 			std::cout << "    Subtest: p=" << p << ", pins=" << pins << std::endl;
			int num_pins  = pins.GetNumPins();
			FloatM1D force_temp     (num_pins, 0);
			FloatM1D f_range_temp   (num_pins, 0);
			FloatM1D hclamp_temp    (num_pins, 0);
			FloatM1D lclamp_temp    (num_pins, 0);
			FloatM1D mv_range_temp  (num_pins, 0);
			FloatM1D mi_range_temp  (num_pins, 0);
			FloatM1D measv_exp_temp (num_pins, 0);
			FloatM1D measi_exp_temp (num_pins, 0);
			FloatM1D rail_min       (num_pins, 0);
			FloatM1D rail_max       (num_pins, 0);

			FloatM1D measresi(num_pins);
			FloatM1D measresv(num_pins);
			FloatM1D accuracy;

			VI.Initialize (pins);
			VI.ForceV (pins, 0 V);
			VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE);
			VI.SetMeasureDelay (pins, 5.04 usec);
			VI.SetMeasureSamples (pins, Samples);
			VI.SetAmmeterCompensation(pins, true);

			VI.SetTimeout( 1.0 );
			VI.SetMeasureMethod (MEASURE_SERIAL);
	//		VI.SetMeasureMethod (MEASURE_PARALLEL);

			for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
			{
				pvalues = FIMVITestValues + p*num_pins;
				for (int n=0; n < num_pins; n++)
				{
					force_temp[*siter][n]     = pvalues->force;
					f_range_temp[*siter][n]   = pvalues->force_range;
					mv_range_temp[*siter][n]  = pvalues->measv_range;
					mi_range_temp[*siter][n]  = pvalues->measi_range;
					hclamp_temp[*siter][n]    = (p < 2) ? pvalues->high_clamp : (pvalues->high_clamp - VCA);
					lclamp_temp[*siter][n]    = (p < 2) ? pvalues->low_clamp  : (pvalues->low_clamp  + VCA);
					measv_exp_temp[*siter][n] = pvalues->measv_exp;
					measi_exp_temp[*siter][n] = pvalues->measi_exp;
					rail_min[*siter][n]       = pvalues->rail_min;
					rail_max[*siter][n]       = pvalues->rail_max;
					pvalues++;
				}
			}
			VI.SetRailsV (pins, rail_max, rail_min);
			TIME.Wait (15 msec);

			for( int i = 0; i < COMP_COUNT; i++ )
			  for( int j = 0; j < BW_S_COUNT; j++ )
				for( int k = 0; k < 2; k++ )
				{
// 					std::cout << "      Test: i=" << i << " (comp[i]=" << comp[i] << "), j= " << j << " (BW_C[j]=" << BW_C[j] << "), k=" << k << " (GAIN[k]=" << GAIN[k] << ")" << std::endl;
					VI.SetBandwidthV (pins, comp[i], 1);
					VI.SetBandwidth  (pins, BW_C[j]);
					VI.SetBandwidthFactors (pins, UTL_VOID, UTL_VOID, GAIN[k]);

					VI.SetMeasureIRange (pins, mi_range_temp);
					VI.SetMeasureVRange (pins, mv_range_temp);
					VI.SetClampsV (pins, hclamp_temp, lclamp_temp);
					TIME.Wait (1 msec);
					if (force_temp > 750 mA) { // For higher power measurement, make sure we have enough credit
						VI.WaitForCharge (pins);
					}
					VI.ForceI (pins, force_temp, f_range_temp);
	//				VI.Force( pins, VI_FORCE_I, force_temp, f_range_temp, hclamp_temp, lclamp_temp );
					TIME.Wait (5 msec);
					VI.ReadAlarms (pins);
					VI.Gate (pins, VI_GATE_ON);
					TIME.Wait (10 msec);

					// Clear alarms:
					VI.ReadAlarms (pins);
					VI.ClearMeasurements (pins);

					VI.MeasureIAverage (pins, measresi, measi_exp_temp);
					accuracy = MATH.Abs(measi_exp_temp * ACC3);
					CHECK_CLOSE (measi_exp_temp, measresi, accuracy);

					TIME.Wait (1 msec);

					VI.MeasureVAverage (pins, measresv, measv_exp_temp);
					accuracy = MATH.Abs(measv_exp_temp * ACC3);
					CHECK_CLOSE (measv_exp_temp, measresv, accuracy);

					// Clear alarms:
					VI.ReadAlarms (pins);

					FloatM1D clampmax_temp = VI.GetClampVmax (pins);
					FloatM1D clampmin_temp = VI.GetClampVmin (pins);
					CHECK_EQUAL (clampmax_temp, hclamp_temp);
					CHECK_EQUAL (clampmin_temp, lclamp_temp);

					FloatM1D mvrange_temp  = VI.GetMeasureVRange(pins);
					FloatM1D mirange_temp  = VI.GetMeasureIRange(pins);
					FloatM1D msample_temp  = VI.GetMeasureSamples(pins);

	//				IO.Print (IO.Stdout, "I Meas: %g A \n", measresi);
	//				IO.Print (IO.Stdout, "V Meas: %g V \n", measresv);

					VI.Gate (pins, VI_GATE_OFF_LOZ);
					TIME.Wait (1 msec);
				}
			VI.Disconnect (pins);
			TIME.Wait (1 msec);
		}
	}
	else   // XSeries
	{
		   PinML pins("allqvfipins");
		   PinML cbitpins("hcovicbitpins");

		   VI.Initialize( pins );

		   int Samples = 10;
		   int num_pins = pins.GetNumPins();
		   FloatM1D 	measureAverage;
		   FloatM1D 	measres;
		   FloatM1D 	measresi(pins.GetNumPins());
		   FloatM1D 	measresv(pins.GetNumPins());
		   FloatM1D 	accuracy;
		   test_values_cur *pvalues;
		   double ACC = 0.1;

		   VI.ForceV  (pins, 0 V);
		   VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE);
		   VI.Gate    (pins, VI_GATE_ON);
		   VI.SetMeasureDelay (pins, 5.04 usec);
		   VI.SetMeasureSamples (pins, Samples);
		   VI.SetRailsV( pins, 25.0, -25.0, VI_RAILS_BALANCED );

		   // Close CBIT_100 & CBIT102
		   CloseCbitsAdapter (cbitpins);

		   for( int i = 0; i < COMP_COUNT; i++ )
		    for( int j = 0; j < BW_S_COUNT; j++ )
		     for( int k = 0; k < 2; k++ )
		      {
		        VI.Gate    (pins, VI_GATE_ON);
		    	VI.SetBandwidthV (pins, comp[i], 1);
		    	VI.SetBandwidth  (pins, BW_C[j]);
		    	VI.SetBandwidthFactors (pins, UTL_VOID, UTL_VOID, GAIN[k]);
		//        VI.SetMeasureMethod (MEASURE_SERIAL);
		        VI.SetMeasureMethod (MEASURE_PARALLEL);

		        for (int m = 0; FIMVITestValues_X[m].force < 999; m += 4)
		         {
		           pvalues = FIMVITestValues_X + m;
		           FloatM1D force_temp     (num_pins, 0);
		           FloatM1D f_range_temp   (num_pins, 0);
		           FloatM1D mv_range_temp  (num_pins, 0);
		           FloatM1D mi_range_temp  (num_pins, 0);
		           FloatM1D hclamp_temp    (num_pins, 0);
		           FloatM1D lclamp_temp    (num_pins, 0);
		           FloatM1D measv_exp_temp (num_pins, 0);
		           FloatM1D measi_exp_temp (num_pins, 0);

		           for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
		            for (int n=0; n < num_pins; n++)
		             {
		               force_temp[*siter][n]     = pvalues->force;
		               f_range_temp[*siter][n]   = pvalues->force_range;
		               mv_range_temp[*siter][n]  = pvalues->measv_range;
		               mi_range_temp[*siter][n]  = pvalues->measi_range;
		               hclamp_temp[*siter][n]    = pvalues->high_clamp;
		               lclamp_temp[*siter][n]    = pvalues->low_clamp;
		               measv_exp_temp[*siter][n] = pvalues->measv_exp;
		               measi_exp_temp[*siter][n] = pvalues->measi_exp;
		               pvalues++;
		             }
		           VI.Gate    (pins, VI_GATE_ON);

		           VI.SetMeasureIRange (pins, mi_range_temp);
		           VI.SetMeasureVRange (pins, mv_range_temp);
		           VI.SetClampsV (pins, hclamp_temp, lclamp_temp);
		           VI.ForceI (pins, force_temp, f_range_temp);
		//           VI.SetMeasureVRange (pins, mv_range_temp);

		           // The queued delays in drivers do not apply to FI, hence this wait.
		           TIME.Wait (5 msec);
		           // Clear alarms:
		           VI.ReadAlarms (pins);

		           ACC = (measv_exp_temp <= 5.0) ? ACC4: ACC3;

		           VI.MeasureIAverage (pins, measresi, measi_exp_temp);
		           accuracy = MATH.Abs(measi_exp_temp * ACC);
		           CHECK_CLOSE (measi_exp_temp, measresi, accuracy);

		           TIME.Wait (1 msec);

		           VI.MeasureVAverage (pins, measresv, measv_exp_temp);
		           accuracy = MATH.Abs(measv_exp_temp * ACC);
		           CHECK_CLOSE (measv_exp_temp, measresv, accuracy);

		           // Clear alarms:
		           VI.ReadAlarms (pins);

		           FloatM1D clampmax_temp = VI.GetClampVmax (pins);
		           FloatM1D clampmin_temp = VI.GetClampVmin (pins);
		           CHECK_EQUAL (clampmax_temp, hclamp_temp);
		           CHECK_EQUAL (clampmin_temp, lclamp_temp);

		           FloatM1D mvrange_temp  = VI.GetMeasureVRange(pins);
		           FloatM1D mirange_temp  = VI.GetMeasureIRange(pins);
		           FloatM1D msample_temp  = VI.GetMeasureSamples(pins);

		//	       IO.Print (IO.Stdout, "I Meas: %g A \n", measresi);
		//         IO.Print (IO.Stdout, "V Meas: %g V \n", measresv);

		           VI.Gate (pins, VI_GATE_OFF_LOZ);
		           TIME.Wait (10 msec);
		         }
			  }
		   // OPEN CBIT_100 & CBIT102
		   OpenCbitsAdapter (cbitpins);

		   VI.Gate (pins, VI_GATE_OFF_LOZ);
		   VI.Disconnect (pins);
	}
}

// for XSeries
test_values_cur FIMVITestValues_Multi[] =
{
	{  4e-6,    5e-6,     1,    -1,     1,     5e-6,    10,      0.4,    4e-6}, //  100e3},
	{ 40e-6,   50e-6,     1,    -1,     1,    50e-6,    10,      0.4,   40e-6}, //   10e3},
	{  4e-3,    5e-3,     1,    -1,     1,     5e-3,    10,      0.4,    4e-3}, //    100},
	{   0.4,     0.5,     5,    -5,     5,      0.5,    10,        4,     0.4}, //     10},
	{ 40e-6,   50e-6,     5,    -5,     5,    50e-6,    10,        4,   40e-6}, //  100e3},
	{400e-6,  500e-6,     5,    -5,     5,   500e-6,    10,        4,  400e-6}, //   10e3},
	{ 40e-3,   50e-3,     5,    -5,     5,    50e-3,    10,        4,   40e-3}, //    100},
	{  0.75,       5,    10,   -10,    10,        5,    10,      7.5,    0.75}, //     10},
	{999}
};

TEST(FIMVISamples)
{
	printf ("\n  ---  FIMVI samples HUT test...\n");

	int Samples = 10;

	if (isQFVIx())      // PHX
	{
		PinML pins_A("qfvi_group_A");
		PinML pins_D("qfvi_group_D");
		PinML pin_list[] = { pins_D, pins_A };

//		int Samples = 10;
		test_values *pvalues;

		for(int p = 0; p < 2; p++)
		{
			//		cout << "p = " <<  p << endl;
			PinML pins (pin_list[p]);
			int num_pins  = pins.GetNumPins();
			FloatM1D force_temp     (num_pins, 0);
			FloatM1D f_range_temp   (num_pins, 0);
			FloatM1D hclamp_temp    (num_pins, 0);
			FloatM1D lclamp_temp    (num_pins, 0);
			FloatM1D mv_range_temp  (num_pins, 0);
			FloatM1D mi_range_temp  (num_pins, 0);
			FloatM1D measv_exp_temp (num_pins, 0);
			FloatM1D measi_exp_temp (num_pins, 0);
			FloatM1D rail_min       (num_pins, 0);
			FloatM1D rail_max       (num_pins, 0);

			FloatM2D  measi (num_pins,Samples);
			FloatM2D  measv (num_pins,Samples);
			FloatM2D  measresi;
			FloatM2D  measresv;
			FloatM2D  accuracy;

			VI.Initialize (pins);
			VI.ForceV (pins, 0 V);
			VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE);
			VI.SetMeasureDelay (pins, 5.04 usec);
			VI.SetMeasureSamples (pins, Samples);
			VI.SetTimeout( 1.0 );
			//		VI.SetMeasureMethod (MEASURE_SERIAL);
			VI.SetMeasureMethod (MEASURE_PARALLEL);

			for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
			{
				pvalues = FIMVITestValues + p*num_pins;
				for (int n=0; n < num_pins; n++)
				{
					force_temp[*siter][n]     = pvalues->force;
					f_range_temp[*siter][n]   = pvalues->force_range;
					mv_range_temp[*siter][n]  = pvalues->measv_range;
					mi_range_temp[*siter][n]  = pvalues->measi_range;
					hclamp_temp[*siter][n]    = pvalues->high_clamp;
					lclamp_temp[*siter][n]    = pvalues->low_clamp;
					measv_exp_temp[*siter][n] = pvalues->measv_exp;
					measi_exp_temp[*siter][n] = pvalues->measi_exp;
					rail_min[*siter][n]       = pvalues->rail_min;
					rail_max[*siter][n]       = pvalues->rail_max;
					pvalues++;
				}
			}
			VI.SetRailsV (pins, rail_max, rail_min);
			TIME.Wait (15 msec);

			for( int i = 0; i < COMP_COUNT; i++ )
				for( int j = 0; j < BW_S_COUNT; j++ )
					for( int k = 0; k < 2; k++ )
					{
						VI.SetBandwidthV (pins, comp[i], 1);
						VI.SetBandwidth  (pins, BW_C[j]);
						VI.SetBandwidthFactors (pins, UTL_VOID, UTL_VOID, GAIN[k]);

						VI.SetMeasureIRange (pins, mi_range_temp);
						VI.SetMeasureVRange (pins, mv_range_temp);
						VI.SetClampsV (pins, hclamp_temp - Vgs, lclamp_temp - Vgs);
						VI.ForceI (pins, force_temp, f_range_temp);
						TIME.Wait (5 msec);
						VI.ReadAlarms (pins);
						VI.Gate (pins, VI_GATE_ON);
						TIME.Wait (15 msec);
						// Clear alarms:
						VI.ReadAlarms (pins);
						VI.ClearMeasurements (pins);
						for (int kk=0; kk < num_pins; kk++)
						{
							measi.SetValue(kk, FloatM1D(Samples, measi_exp_temp[kk]));
							measv.SetValue(kk, FloatM1D(Samples, measv_exp_temp[kk]));
						}
						VI.MeasureISamples (pins, measresi, measi);
						accuracy = MATH.Abs(measi * ACC2);
						CHECK_CLOSE(measi, measresi,accuracy);

						//					TIME.Wait (1 msec);
						VI.MeasureVSamples (pins, measresv, measv);
						accuracy = MATH.Abs(measv * ACC2);
						CHECK_CLOSE(measv, measresv,accuracy);

#if 0
						for (int kk=0; kk < num_pins; kk++)
						{
							cout << "kk =  " << kk  << "   Measi =  " << measi[kk] << endl;
							cout << " m =  " <<  m  << "   Measresi =  " << measresi[kk] << endl;
						}
#endif

						VI.Gate (pins, VI_GATE_OFF_LOZ);
						TIME.Wait (1 msec);
					}
			VI.Disconnect (pins);
			TIME.Wait (1 msec);
		}
	}
	else
	{
		   PinML pins("allqvfipins");
		   PinML cbitpins("hcovicbitpins");

//		   int Samples = 10;
		   int num_pins = pins.GetNumPins();
		   FloatM2D  accuracy;
		   FloatM2D  measi (num_pins,Samples);
		   FloatM2D  measv (num_pins,Samples);
		   FloatM2D  measresi;
		   FloatM2D  measresv;
		   test_values_cur *pvalues;

		   VI.ForceV  (pins, 0 V);
		   VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE);
		   VI.Gate    (pins, VI_GATE_ON);
		   VI.SetMeasureDelay (pins, 5.04 usec);
		   VI.SetMeasureSamples (pins, Samples);

		   // Close CBIT_100 & CBIT102
		   CloseCbitsAdapter (cbitpins);

		   for( int i = 0; i < COMP_COUNT; i++ )
		   	for( int j = 0; j < BW_S_COUNT; j++ )
		     for( int k = 0; k < 2; k++ )
		      {
		        VI.Gate    (pins, VI_GATE_ON);
			    VI.SetBandwidthV (pins, comp[i], 1);
			    VI.SetBandwidth  (pins, BW_C[j]);
			    VI.SetBandwidthFactors (pins, UTL_VOID, UTL_VOID, GAIN[k]);
		        VI.SetMeasureMethod (MEASURE_PARALLEL);
		        //
		        for (int m = 0; FIMVITestValues_Multi[m].force < 999; m += 4)
		         {
		           pvalues = FIMVITestValues_Multi + m;
		//         UnsignedM1D samples_temp (num_pins, 1);
		           FloatM1D force_temp     (num_pins, 0);
		           FloatM1D f_range_temp   (num_pins, 0);
		           FloatM1D mv_range_temp  (num_pins, 0);
		           FloatM1D mi_range_temp  (num_pins, 0);
		           FloatM1D hclamp_temp    (num_pins, 0);
		           FloatM1D lclamp_temp    (num_pins, 0);
		           FloatM1D measv_exp_temp (num_pins, 0);
		           FloatM1D measi_exp_temp (num_pins, 0);

		           for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
		            for (int n=0; n < num_pins; n++)
		             {
		//             samples_temp[*siter][n]   = pvalues->samples;
		               force_temp[*siter][n]     = pvalues->force;
		               f_range_temp[*siter][n]   = pvalues->force_range;
		               mv_range_temp[*siter][n]  = pvalues->measv_range;
		               mi_range_temp[*siter][n]  = pvalues->measi_range;
		               hclamp_temp[*siter][n]    = pvalues->high_clamp;
		               lclamp_temp[*siter][n]    = pvalues->low_clamp;
		               measv_exp_temp[*siter][n] = pvalues->measv_exp;
		               measi_exp_temp[*siter][n] = pvalues->measi_exp;
		               pvalues++;
		             }

		           VI.SetMeasureIRange (pins, mi_range_temp);
		           VI.SetMeasureVRange (pins, mv_range_temp);
		           VI.SetClampsV (pins, hclamp_temp - Vgs, lclamp_temp - Vgs);
		           VI.ForceI (pins, force_temp, f_range_temp);
		//           VI.SetMeasureVRange (pins, mv_range_temp);

				   // The queued delays in drivers do not apply to FI, hence this wait.
			       TIME.Wait (5 msec);

		           for (int kk=0; kk < num_pins; kk++)
		            {
		              measi.SetValue(kk, FloatM1D(Samples, measi_exp_temp[kk]));
		              measv.SetValue(kk, FloatM1D(Samples, measv_exp_temp[kk]));
		            }

		           VI.MeasureISamples (pins, measresi, measi);
		           accuracy = MATH.Abs(measi * ACC2);
		           CHECK_CLOSE(measi, measresi,accuracy);

		           VI.MeasureVSamples (pins, measresv, measv);
		           accuracy = MATH.Abs(measv * ACC2);
		           CHECK_CLOSE(measv, measresv,accuracy);

		#if 0
			   for (int kk=0; kk < num_pins; kk++)
		            {
		               cout << "kk =  " << kk  << "   Measi =  " << measi[kk] << endl;
		               cout << " m =  " <<  m  << "   Measresi =  " << measresi[kk] << endl;
		            }
		#endif

		         }
		        VI.Gate (pins, VI_GATE_OFF_LOZ);
		        TIME.Wait (10 msec);
		     }
		   // OPEN CBIT_100 & CBIT102
		   OpenCbitsAdapter (cbitpins);

		   VI.Gate (pins, VI_GATE_OFF_LOZ);
		   VI.Disconnect (pins);

	}
}

// for XSeries
test_values FIMVITestLocalValues_X[] =
{
	{  40e-6,  50e-6,     5,    -5,     5,    50e-6,     1,     4, -20.0,  20.0,   40e-6}, //  100e3},
	{ 400e-6, 500e-6,     5,    -5,     5,   500e-6,     1,     4, -20.0,  20.0,  400e-6}, //   10e3},
	{  40e-3,  50e-3,     5,    -5,     5,    50e-3,     1,     4, -20.0,  20.0,   40e-3}, //    100},
	{   0.75,      5,    10,   -10,    10,        5,     1,   7.5, -20.0,  20.0,    0.75}, //     10},
//	{    1.5,      5,    25,   -25,    25,        5,     1,    15, -20.0,  20.0,     1.5}, //     10},
	{999}
};

// for PHX
test_values FIMVITestLocalValues[] =
{
//     force   force    high_  low_   measv_  measi_   samp  measv  rmin,  rmax,   measi      resistor
//     value   _range  clampV  clampV  range   range   les    _exp                  _exp
	{   4e-6,   5e-6,     1,    -1,     1,     5e-6,     1,   0.4,   0.0,   5.0,    4e-6}, //  100e3
	{  40e-6,  50e-6,     5,    -5,     5,    50e-6,     1,     4,   0.0,   5.0,   40e-6}, //  100e3
	{ 100e-6, 500e-6,    25,   -25,    25,   500e-6,     1,    10,   0.0,   5.0,  100e-6}, //  100e3
	{ 400e-6, 500e-6,    50,    -1,    60,   500e-6,     1,    40,   0.0,  60.0,  400e-6}, //  100e3
	{   4e-4,   5e-4,     1,    -1,     1,     5e-4,     1,  4e-3,   0.0,   5.0,    4e-4}, //  10
	{   4e-3,   5e-3,     1,    -1,     1,     5e-3,     1,  4e-2,   0.0,   5.0,    4e-3}, //  10
	{   4e-2,   5e-2,     1,    -1,   2.5,     5e-2,     1,   0.4,   0.0,   5.0,    4e-2}, //  10
	{    0.4,    0.5,     5,    -5,     5,      0.5,     1,     4,   0.0,  10.0,     0.4}, //  10
//	{   0.75,      5,    10,   -10,    10,        5,     1,   7.5,   0.0,  10.0,    0.75}, //  10
	{999}
};

TEST(LocalMode)
{
	printf ("\n  ---  Local mode and gate off test...\n");

	// Ground sense voltage:
	double Vgs_L = 0.05;     // 0.1;
	PinML  pins;
	FloatM1D 	measres1;
	FloatM1D 	measres2;
	test_values *pvalues;

	if (isQFVIx())      // PHX
	{
		pins = "qfvi_group_A";
		VI.Initialize( pins );
		pvalues = FIMVITestLocalValues;
	}
	else
	{
		pins = "allqvfipins";
		PinML  cbitpins("hcovicbitpins");
		PinML  cbitpins_ovi ("ovicbitpins");
//		VI.Initialize( pins );
		// Close CBIT_100 & CBIT102
		CloseCbitsAdapter (cbitpins);
		// Close CBIT_56
		CloseCbitsAdapter (cbitpins_ovi);
		pvalues = FIMVITestLocalValues_X;
	}

	int num_pins = pins.GetNumPins();
	FloatM1D force_temp     (num_pins, 0);
	FloatM1D f_range_temp   (num_pins, 0);
	FloatM1D hclamp_temp    (num_pins, 0);
	FloatM1D lclamp_temp    (num_pins, 0);
	FloatM1D mv_range_temp  (num_pins, 0);
	FloatM1D mi_range_temp  (num_pins, 0);
	FloatM1D measv_exp_temp (num_pins, 0);
	FloatM1D measi_exp_temp (num_pins, 0);
	FloatM1D rail_min       (num_pins, 0);
	FloatM1D rail_max       (num_pins, 0);

//	VI.Initialize(pins);
	VI.ForceV  (pins, 0 V);
	VI.Connect (pins, VI_TO_DUT, VI_MODE_LOCAL);
	VI.ConnectDZ (pins, VI_MODE_LOCAL);
//	VI.Gate (pins, VI_GATE_ON);

	VI.SetMeasureDelay (pins, 5.04 usec);
	VI.SetMeasureSamples (pins, 10);
//	VI.SetRailsV( pins, 20.0, -20.0, VI_RAILS_BALANCED );

	VI.SetBandwidthV (pins, VI_COMP_MIN_OVERSHOOT, 1);
	VI.SetBandwidth  (pins, 5000);
	VI.SetBandwidthFactors (pins, UTL_VOID, UTL_VOID, 0);

	for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
	{
		if (isQFVIx())      // PHX
			pvalues = FIMVITestLocalValues;
		for (int n=0; n < num_pins; n++)
		{
			force_temp[*siter][n]     = pvalues->force;
			f_range_temp[*siter][n]   = pvalues->force_range;
			mv_range_temp[*siter][n]  = pvalues->measv_range;
			mi_range_temp[*siter][n]  = pvalues->measi_range;
			hclamp_temp[*siter][n]    = pvalues->high_clamp;
			lclamp_temp[*siter][n]    = pvalues->low_clamp;
			measv_exp_temp[*siter][n] = pvalues->measv_exp;
			measi_exp_temp[*siter][n] = pvalues->measi_exp;
			rail_min[*siter][n]       = pvalues->rail_min;
			rail_max[*siter][n]       = pvalues->rail_max;
			pvalues++;
		}
	}
	if (isQFVIx())      // PHX
	{
		VI.SetRailsV (pins, rail_max, rail_min);
		TIME.Wait (15 msec);
	}

	VI.SetMeasureIRange (pins, mi_range_temp);
	VI.SetMeasureVRange (pins, mv_range_temp);
//	VI.SetClampsV (pins, hclamp_temp, lclamp_temp);
	VI.Gate (pins, VI_GATE_ON);
	VI.Force (pins, VI_FORCE_I, force_temp, f_range_temp, hclamp_temp, lclamp_temp);
	TIME.Wait (10 msec);
	VI.MeasureVAverage (pins, measres1, measv_exp_temp);

	VI.ConnectDZ  (pins, VI_MODE_REMOTE);
	TIME.Wait (5 msec);
	VI.MeasureVAverage (pins, measres2, measv_exp_temp);

	VI.Gate (pins, VI_GATE_OFF_LOZ);
	TIME.Wait (5 msec);

	CHECK_CLOSE(0, measres1 - measres2, Vgs_L);

	if (!isQFVIx())      // XSeries
	{
		PinML  cbitpins("hcovicbitpins");
		PinML  cbitpins_ovi ("ovicbitpins");
	    // OPEN CBIT_100 & CBIT102
	    OpenCbitsAdapter (cbitpins);
	    // Open CBIT_56
	    OpenCbitsAdapter (cbitpins_ovi);
	}

	VI.ConnectDZ (pins, VI_MODE_LOCAL);
	VI.Disconnect (pins);
}

// for XSeries
test_values TrigMeasurValues_X[] =
{
//  Trigger Source = SYSTRIGOUT1
//  Trigger Type   = VI_TRIGGER_START
//  For VI_TRIGGER_START  samples = 1000
//  Trigger Type   = VI_TRIGGER_STEP
//  For VI_TRIGGER_STEP   samples = 10
//     force    force   high_   low_   measv_  measi_ samples measv                  measi
//     value   _range   clamp   clamp  range   range           _exp                   _exp
	{    0.4,    2.5,   5e-6,   -5e-6,   1,    5e-6,   1000,   0.4, -25.0,  25.0,   4e-6}, //  100e3  // ForceV
	{    0.4,    2.5,  50e-6,  -50e-6,   1,   50e-6,   1000,   0.4, -25.0,  25.0,  40e-6}, //   10e3
	{    0.4,    2.5,   5e-3,   -5e-3,   1,    5e-3,   1000,   0.4, -25.0,  25.0,   4e-3}, //    100
	{    0.4,    2.5,  50e-3,  -50e-3,   1,   50e-3,   1000,   0.4, -25.0,  25.0,  40e-3}, //     10
	{  40e-6,  50e-6,      5,      -5,   5,   50e-6,   1000,     4, -25.0,  25.0,  40e-6}, //  100e3  // ForceI
	{ 400e-6, 500e-6,      5,      -5,   5,  500e-6,   1000,     4, -25.0,  25.0, 400e-6}, //   10e3
	{  40e-3,  50e-3,      5,      -5,   5,   50e-3,   1000,     4, -25.0,  25.0,  40e-3}, //    100
	{   0.75,      5,     10,     -10,  10,       5,   1000,   7.5, -25.0,  25.0,   0.75}, //     10
    {999}
};


// for PHX
test_values TrigMeasurValues[] =
{
//  Trigger Source = SYSTRIGOUT1
//  Trigger Type   = VI_TRIGGER_START
//  For VI_TRIGGER_START  samples = 1000
//  Trigger Type   = VI_TRIGGER_STEP
//  For VI_TRIGGER_STEP   samples = 10
//   force    force   high_    low_   measv_  measi_ samples  measv  rmin  rmax    measi
//   value   _range   clamp   clamp   range    range           _exp                 _exp
// ForceV
	{  0.2,    2.5,    5e-6,  -5e-6,     1,    5e-6,    10,    0.2,   0.0,   5.0,   2e-6}, // 100 K
	{    2,    2.5,    5e-5,  -5e-5,   2.5,    5e-5,    10,      2,   0.0,   5.0,   2e-5}, // 100 K
	{   20,     25,    5e-4,  -5e-4,    25,    5e-4,    10,     20,   0.0,  25.0,   2e-4}, // 100 K
	{   40,     60,    5e-3,  -5e-3,    60,    5e-3,    10,     40,   0.0,  50.0,   4e-4}, // 100 K
// ForceI
	{ 4e-3,   5e-3,       1,     -1,     1,    5e-3,    10,   4e-2,   0.0,   2.0,   4e-3}, // 10
	{ 4e-2,   5e-2,       1,     -1,   2.5,    5e-2,    10,    0.4,   0.0,   2.0,   4e-2}, // 10
	{  0.1,    0.5,       5,     -5,     5,     0.5,    10,      1,   0.0,  10.0,    0.1}, // 10
	{  0.4,    0.5,       5,     -5,     5,     0.5,    10,      4,   0.0,  10.0,    0.4}, // 10
	{999}
};


TEST(TriggeredMeasurement)
{
	printf ("\n  ---  TriggeredMeasurement API test...\n");

    int Samples = 1000;
	PinML  pins;
	PinML  trigpin;
	test_values *pvalues;
	if (isQFVIx())      // PHX
	{
		pins = "qfvi_group_A";
		trigpin = "trigpin1";
		SetupEntryObject ("MySyncTable");
		SYS.ConnectSyncRef (trigpin, "MySyncRef1");
//		pvalues = TrigMeasurValues;
	}
	else
	{
		pins = "allqvfipins";
		trigpin = "trigpin1";
	    UnitTestSetupObjects setupObjects("MySyncTable_X");
	    CHECK(setupObjects.Valid());
	    SYS.ConnectSyncRef (trigpin, "MySyncRef1");
//		pvalues = TrigMeasurValues_X;

	    PinML  cbitpins ("hcovicbitpins");
	    PinML  cbitpins_ovi ("ovicbitpins");
		// Close CBIT_100 & CBIT102
		CloseCbitsAdapter (cbitpins);
		// Close CBIT_56
//		CloseCbitsAdapter (cbitpins_ovi);
	}

	int num_pins = pins.GetNumPins();
	FloatM1D force_temp     (num_pins, 0);
	FloatM1D f_range_temp   (num_pins, 0);
	FloatM1D hclamp_temp    (num_pins, 0);
	FloatM1D lclamp_temp    (num_pins, 0);
	FloatM1D mv_range_temp  (num_pins, 0);
	FloatM1D mi_range_temp  (num_pins, 0);
	FloatM1D measv_exp_temp (num_pins, 0);
	FloatM1D measi_exp_temp (num_pins, 0);
	FloatM1D rail_min       (num_pins, 0);
	FloatM1D rail_max       (num_pins, 0);
	FloatM1D meas_delays    (num_pins, 5.04 usec);
	VIMeasureModeM1D meas_mode (num_pins, VI_MEASURE_SAMPLES);
    SITE firstSite = ActiveSites.Begin().GetValue();    

	VI.SetRailsV ( pins, 25.0, -25.0, VI_RAILS_BALANCED );
	printf ("\n  ---  TriggeredMeasurement VI_TRIGGER_START test...\n");

	for (int i = 0; i < 2; i++)
	{
//	    PinML  pins ("allqvfipins");
		if (isQFVIx())      // PHX
		{
			PinML pins_A("qfvi_group_A");
			PinML pins_D("qfvi_group_D");
			PinML pin_list[] = { pins_D, pins_A };
		    pins = pin_list[i];
		}

		int num_pins  = pins.GetNumPins();
		FloatM2D   measresi(num_pins, 1000);
		FloatM2D   measresv(num_pins, 1000);
		FloatM2D   measi (num_pins,Samples);
		FloatM2D   measv (num_pins,Samples);
		FloatM2D   accuracy;
		UnsignedM1D meas_samples (num_pins, Samples);

		VI.Initialize (pins);
		VI.ForceV  (pins, 0 V);
		VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE);
		VI.SetMeasureDelay (pins, 5.04 usec);
		VI.SetMeasureSamples (pins, Samples);
		VI.SetBandwidthV (pins, comp[0], 1);
		VI.SetBandwidth  (pins, BW_C[0]);
		VI.SetBandwidthFactors (pins, UTL_VOID, UTL_VOID, GAIN[0]);

		if (!isQFVIx())      // XSeries
			pvalues = TrigMeasurValues_X + i*4;

		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
		{
			if (isQFVIx())      // PHX
				pvalues = TrigMeasurValues + i*num_pins;
			for (int n=0; n < num_pins; n++)
			{
				force_temp[*siter][n]     = pvalues->force;
				f_range_temp[*siter][n]   = pvalues->force_range;
				hclamp_temp[*siter][n]    = pvalues->high_clamp;
				lclamp_temp[*siter][n]    = pvalues->low_clamp;
				mv_range_temp[*siter][n]  = pvalues->measv_range;
				mi_range_temp[*siter][n]  = pvalues->measi_range;
				measv_exp_temp[*siter][n] = pvalues->measv_exp;
				measi_exp_temp[*siter][n] = pvalues->measi_exp;
				rail_min[*siter][n]       = pvalues->rail_min;
				rail_max[*siter][n]       = pvalues->rail_max;
				pvalues++;
			}
		}
		if (isQFVIx())      // PHX
		{
			VI.SetRailsV (pins, rail_max, rail_min);
			TIME.Wait (15 msec);
		}

		// The I range is needed here for the correct settling time calculation:
		VI.SetMeasureIRange (pins, mi_range_temp);
		VI.SetMeasureVRange (pins, mv_range_temp);
//		VI.Gate (pins, VI_GATE_ON);
		if (i == 0)
		{
			// ForceV
			printf ("\n  ---  TriggeredMeasurement VI_TRIGGER_START test    1.ForceV ...\n");
			VI.SetClampsI (pins, hclamp_temp, lclamp_temp);
			VI.Gate (pins, VI_GATE_ON);
			VI.ForceV (pins, force_temp - Vgs, f_range_temp);
		} else {
			// ForceI
			printf ("\n  ---  TriggeredMeasurement VI_TRIGGER_START test    2.ForceI ...\n");
			VI.SetClampsV (pins, hclamp_temp - Vgs, lclamp_temp - Vgs);
			VI.Gate (pins, VI_GATE_ON);
			VI.ForceI (pins, force_temp, f_range_temp);
		}
		// The queued delays in drivers do not apply to FI, hence this wait.
		TIME.Wait (5 msec);

		// Test start trigger:
		VI.ConnectMeasureTrigger (pins, VI_TRIGGER_START, "MySyncRef1");
		ConnectStateM1D State = VI.GetMeasureTriggerConnectState (pins, VI_TRIGGER_START);
		CHECK (State == CONNECT_ON);

		UnsignedM1D  meascountval;
		BoolM1D      timeoutstatus;

		VI.ClearMeasurements (pins);
		VI.StartMeasure (pins, VI_MEASURE_I, meas_mode, mi_range_temp, meas_samples, meas_delays);

//*********
		VIMeasureTypeM1D meas_type_1 = VI.GetMeasureType (pins);
		CHECK(meas_type_1 == VI_MEASURE_I);
		VIMeasureModeM1D meas_mode_1 = VI.GetMeasureMode (pins);
		CHECK(meas_mode_1 == VI_MEASURE_SAMPLES);
		MeasureMethodS meas_method_1 = VI.GetMeasureMethod();
		CHECK(meas_method_1 == MEASURE_PARALLEL);
//
		TIME.Wait (10 msec);
		VI.ReadMeasureCount (pins, meascountval, 0);
		CHECK_EQUAL (0, meascountval);

		SYS.GenerateTrigger (trigpin);
		timeoutstatus = VI.Wait (pins);
		CHECK_EQUAL (false, timeoutstatus);

		TIME.Wait (10 msec);
		VI.ReadMeasureCount (pins, meascountval, 1000);
		CHECK_EQUAL (1000, meascountval);

		VI.StartMeasure (pins, VI_MEASURE_V, meas_mode, mv_range_temp, meas_samples, meas_delays);

		SYS.GenerateTrigger (trigpin);
		timeoutstatus = VI.Wait (pins);
		CHECK_EQUAL (false, timeoutstatus);

		TIME.Wait (10 msec);
		VI.ReadMeasureCount (pins, meascountval, 2000);
		CHECK_EQUAL (2000, meascountval);

		for (int kk=0; kk < num_pins; kk++)
		{
			measi.SetValue(kk, FloatM1D(Samples, measi_exp_temp[kk]));
			measv.SetValue(kk, FloatM1D(Samples, measv_exp_temp[kk]));
		}

		VI.ReadMeasureSamples (pins, measresi, measi);
		accuracy = MATH.Abs(measi * ACC3);
		CHECK_CLOSE(measi, measresi,accuracy);

#if 0
		for (int kk=0; kk < num_pins; kk++)
		{
			cout << "kk =  " << kk  << "   Measi =  " << measi[kk] << endl;
			cout << " m =  " << kk  << "   Measresi =  " << measresi[kk] << endl;
		}
#endif
		TIME.Wait (1 msec);

		VI.ReadMeasureSamples (pins, measresv, measv);
		accuracy = MATH.Abs(measv * ACC3);
		CHECK_CLOSE(measv, measresv,accuracy);

#if 0
		for (int kk=0; kk < num_pins; kk++)
		{
			cout << "kk =  " << kk  << "   Measv =  " << measv[kk] << endl;
			cout << " m =  " << kk  << "   Measresv =  " << measresv[kk] << endl;
		}
#endif

		VI.DisconnectMeasureTrigger (pins, VI_TRIGGER_START);
		VI.Gate (pins, VI_GATE_OFF_LOZ);
		VI.Disconnect (pins);
		TIME.Wait (10 msec);
	}


  // ********************************************
  // Test step trigger:
  // ********************************************
	printf ("\n  ---  TriggeredMeasurement VI_TRIGGER_STEP test...\n");

	Samples = 10;
//	pvalues = TrigMeasurValues;
//	if (!isQFVIx())      // XSeries
//		pvalues = TrigMeasurValues_X;

	for (int i = 0; i < 2; i++)
	{
//	    PinML  pins ("allqvfipins");
		if (isQFVIx())      // PHX
		{
			PinML pins_A("qfvi_group_A");
			PinML pins_D("qfvi_group_D");
			PinML pin_list[] = { pins_D, pins_A };
		    pins = pin_list[i];
		}

		int num_pins  = pins.GetNumPins();
		FloatM2D   measresi(num_pins, 10);
		FloatM2D   measresv(num_pins, 10);
		FloatM2D   measi (num_pins,Samples);
		FloatM2D   measv (num_pins,Samples);
		FloatM2D   accuracy;
		UnsignedM1D meas_samples  (num_pins, Samples);

		VI.ForceV  (pins, 0 V);
		VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE);
		VI.SetMeasureDelay (pins, 5.04 usec);
		VI.SetMeasureSamples (pins, Samples);

		if (!isQFVIx())      // XSeries
			pvalues = TrigMeasurValues_X + i*4;
		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
		{
			if (isQFVIx())      // PHX
				pvalues = TrigMeasurValues + i*num_pins;
			for (int n=0; n < num_pins; n++)
			{
				force_temp[*siter][n]     = pvalues->force;
				f_range_temp[*siter][n]   = pvalues->force_range;
				hclamp_temp[*siter][n]    = pvalues->high_clamp;
				lclamp_temp[*siter][n]    = pvalues->low_clamp;
				mv_range_temp[*siter][n]  = pvalues->measv_range;
				mi_range_temp[*siter][n]  = pvalues->measi_range;
				measv_exp_temp[*siter][n] = pvalues->measv_exp;
				measi_exp_temp[*siter][n] = pvalues->measi_exp;
				rail_min[*siter][n]       = pvalues->rail_min;
				rail_max[*siter][n]       = pvalues->rail_max;
				pvalues++;
			}
		}
		if (isQFVIx())      // PHX
		{
			VI.SetRailsV (pins, rail_max, rail_min);
			TIME.Wait (15 msec);
		}

		// The I range is needed here for the correct settling time calculation:
		VI.SetMeasureIRange (pins, mi_range_temp);
		VI.SetMeasureVRange (pins, mv_range_temp);
//		VI.Gate (pins, VI_GATE_ON);
		if (i == 0)  // ForceV
		{
			printf ("\n  ---  TriggeredMeasurement VI_TRIGGER_STEP test    1.ForceV ...\n");
			VI.SetClampsI (pins, hclamp_temp, lclamp_temp);
			VI.Gate (pins, VI_GATE_ON);
			VI.ForceV (pins, force_temp - Vgs, f_range_temp);
		}
		else  // ForceI
		{
			printf ("\n  ---  TriggeredMeasurement VI_TRIGGER_STEP test    2.ForceI ...\n");
			VI.SetClampsV (pins, hclamp_temp - Vgs, lclamp_temp - Vgs);
			VI.Gate (pins, VI_GATE_ON);
			VI.ForceI (pins, force_temp, f_range_temp);
		}
		TIME.Wait (5 msec);

		// Test step trigger:
		VI.ConnectMeasureTrigger (pins, VI_TRIGGER_STEP, "MySyncRef1");
		ConnectStateM1D State = VI.GetMeasureTriggerConnectState (pins, VI_TRIGGER_STEP);
		CHECK (State == CONNECT_ON);

		UnsignedM1D  meascountval;
		BoolM1D      timeoutstatus;

		VI.ClearMeasurements (pins);
		VI.StartMeasure (pins, VI_MEASURE_I, meas_mode, mi_range_temp, meas_samples, meas_delays);
		TIME.Wait (5 msec);

		for (int i = 1; i <= 10; i++)
		{
			SYS.GenerateTrigger (trigpin);
			TIME.Wait (1 msec);
			VI.ReadMeasureCount (pins, meascountval, i);
			CHECK_EQUAL (i, meascountval);
		}

		TIME.Wait (5 msec);

		VI.StartMeasure (pins, VI_MEASURE_V, meas_mode, mv_range_temp, meas_samples, meas_delays);
		for (int i = 11; i <= 20; i++)
		{
			SYS.GenerateTrigger (trigpin);
			TIME.Wait (1 msec);
			VI.ReadMeasureCount (pins, meascountval, i);
			CHECK_EQUAL (i, meascountval);
		}

		for (int kk=0; kk < num_pins; kk++)
		{
			measi.SetValue(kk, FloatM1D(Samples, measi_exp_temp[kk]));
			measv.SetValue(kk, FloatM1D(Samples, measv_exp_temp[kk]));
		}

		VI.ReadMeasureSamples (pins, measresi, measi);
		accuracy = MATH.Abs(measi * ACC3);
		CHECK_CLOSE(measi, measresi, accuracy);

#if 0
		for (int kk=0; kk < num_pins; kk++)
		{
			cout << "kk =  " << kk  << "   Measi =  " << measi[kk] << endl;
			cout << " m =  " << kk  << "   Measresi =  " << measresi[kk] << endl;
		}
#endif


#if 0
		for (int kk=0; kk < num_pins; kk++)
			for (int p=0; p < Samples; p++)
			{
				cout << "pins =   " << kk  << "     MeasiS1 =     " << measi[firstSite][kk][p] << "   MeasiS2 =     "<< measi[(SITE)(firstSite+1)][kk][p]<< endl;
				cout << "Samples =  " <<  p  << "   MeasresiS1 =  " << measresi[firstSite][kk][p] << "   MeasresiS2 =  "<< measresi[(SITE)(firstSite+1)][kk][p]<< endl;
			}
#endif

//		TIME.Wait (1 msec);

		VI.ReadMeasureSamples (pins, measresv, measv);
		accuracy = MATH.Abs((measv - Vgs) * ACC3);
		CHECK_CLOSE(measv - Vgs, measresv, accuracy);

#if 0
		for (int kk=0; kk < num_pins; kk++)
		{
			cout << "kk =  " << kk  << "   Measv =     " << measv[kk] << endl;
			cout << " m =  " << kk  << "   Measresv =  " << measresv[kk] << endl;
		}
#endif

		VI.DisconnectMeasureTrigger (pins, VI_TRIGGER_STEP);
		VI.Gate (pins, VI_GATE_OFF_LOZ);
		VI.Disconnect (pins);
	}
	SYS.DisconnectSyncRef (trigpin);

	if (!isQFVIx())      // XSeries
	{
	    PinML  cbitpins ("hcovicbitpins");
	    PinML  cbitpins_ovi ("ovicbitpins");
	    // OPEN CBIT_100 & CBIT102
	    OpenCbitsAdapter (cbitpins);
	    // OPEN CBIT_56
	    OpenCbitsAdapter (cbitpins_ovi);
	}
}

// This test is to verify fix for SEQ bug if there are more than one Trigger in SEQ
// This error shows up in hw only
// It is modelled after TriggeredMeasurement test
TEST(SPR178794)
{
    printf ("\n  ---  spr178794 SEQ test...\n");

    PinML  pins;
    PinML  trigpin("trigpin1");
    StringS syncTable("MySyncTable");
    test_values *pvalues;

    if (isQFVIx()) {     // PHX
        pins = "qfvi_group_A";
        pvalues = TrigMeasurValues;
    }
    else {               // XSeries
        pins = "allqvfipins";
        syncTable += "_X";
        pvalues = TrigMeasurValues_X;
        PinML  cbitpins ("hcovicbitpins");
        CloseCbitsAdapter (cbitpins);
    }

    UnitTestSetupObjects setupObjects(syncTable);
    CHECK(setupObjects.Valid());
    SYS.ConnectSyncRef (trigpin, "MySyncRef1");

    VI.SetRailsV ( pins, 25.0, -25.0, VI_RAILS_BALANCED );

    if (isQFVIx())      // PHX
    {
        pins = "qfvi_group_D";
    }

    int Samples = 10;
    int num_pins = pins.GetNumPins();
    FloatM1D force_temp     (num_pins, 0);
    FloatM1D f_range_temp   (num_pins, 0);
    FloatM1D rail_min       (num_pins, 0);
    FloatM1D rail_max       (num_pins, 0);

    for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
    {
        for (int n=0; n < num_pins; n++)
        {
            force_temp[*siter][n]     = pvalues->force;
            f_range_temp[*siter][n]   = pvalues->force_range;
            rail_min[*siter][n]       = pvalues->rail_min;
            rail_max[*siter][n]       = pvalues->rail_max;
            pvalues++;
        }
    }

    VI.Initialize (pins);
    VI.ForceV  (pins, 0 V);
    VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE);

    if (isQFVIx())      // PHX
    {
        VI.SetRailsV (pins, rail_max, rail_min);
        TIME.Wait (15 msec);
    }

    SEQ.BeginRecording("mySEQ");
        VI.ForceV  (pins, 0 V);
        for (int i = 1; i <= 5; i++)
        {
            SYS.GenerateTrigger (trigpin);
            SEQ.Wait (1 msec);
        }

        VI.ForceV (pins, force_temp - Vgs, f_range_temp);

        for (int i = 6; i <= 10; i++)
        {
            SYS.GenerateTrigger (trigpin);
            SEQ.Wait (1 msec);
        }
    SEQ.EndRecording();

    VI.Gate (pins, VI_GATE_OFF_LOZ);
    VI.Disconnect (pins);

    SEQ.DeleteAll();

    if (!isQFVIx())      // XSeries
    {
        PinML  cbitpins ("hcovicbitpins");
        OpenCbitsAdapter (cbitpins);
    }
}

struct test_value_volt
{
	double 	force, force_range,
			high_clamp, low_clamp,
			measv_range, measi_range;
	int		samples;
	double 	measv_exp, measi_exp;
};

// for Xseries
test_value_volt FVMVIStartMeasureValues_X[] =
{
//    force    force    high_    low_   measv_  measi_  samples  measv    measi
//    value   _range   clamp    clamp   range   range             _exp     _exp
	{   0.4,    2.5,    5e-6,   -5e-6,    1,     5e-6,     10,     0.4,    4e-6}, //  100e3  1
	{   0.4,    2.5,   50e-6,  -50e-6,    1,    50e-6,     10,     0.4,   40e-6}, //   10e3
	{   0.4,    2.5,    5e-3,   -5e-3,    1,     5e-3,     10,     0.4,    4e-3}, //    100
	{   0.4,    2.5,   50e-3,  -50e-3,    1,    50e-3,     10,     0.4,   40e-3}, //     10
	{     4,      5,   50e-6,  -50e-6,    5,    50e-6,     10,       4,   40e-6}, //  100e3  2
	{     4,      5,  500e-6, -500e-6,    5,   500e-6,     10,       4,  400e-6}, //   10e3
	{     4,      5,   50e-3,  -50e-3,    5,    50e-3,     10,       4,   40e-3}, //    100
	{     4,      5,  500e-3, -500e-3,    5,   500e-3,     10,       4,     0.4}, //     10
	{     8,     10,  500e-6, -500e-6,   10,   500e-6,     10,       8,   80e-6}, //  100e3  3
	{     8,     10,    5e-3,   -5e-3,   10,     5e-3,     10,       8,  800e-6}, //   10e3
	{     8,     10,  500e-3, -500e-3,   10,   500e-3,     10,       8,   80e-3}, //    100
	{     8,     10,       5,      -5,   10,        5,     10,       8,     0.8}, //     10
	{    20,     25,  500e-6, -500e-6,   25,   500e-6,     10,      20,  200e-6}, //  100e3  4
	{    20,     25,    5e-3,   -5e-3,   25,     5e-3,     10,      20,    2e-3}, //   10e3
	{    20,     25,  500e-3, -500e-3,   25,   500e-3,     10,      20,  200e-3}, //    100
	{    15,     25,       5,      -5,   25,        5,     10,      15,     1.5}, //     10
    {999}
};


test_value_volt FVMVIStartMeasureValues[] =
{
//    force    force    high_    low_   measv_  measi_  samples  measv    measi
//    value   _range   clamp    clamp   range   range             _exp     _exp
	{   0.4,    2.5,    5e-6,   -5e-6,    1,     5e-6,     10,     0.4,    4e-6}, //  100e3 1.
	{     4,      5,    5e-5,   -5e-5,    5,     5e-5,     10,       4,    4e-5}, //  100e3
	{     8,     10,    5e-4,   -5e-4,   10,     5e-4,     10,       8,    8e-5}, //  100e3
	{    20,     25,    5e-3,   -5e-3,   25,     5e-3,     10,      20,    2e-4}, //  100e3

	{   0.4,    2.5,   50e-3,  -50e-3,    1,    50e-3,     10,     0.4,   40e-3}, //  10    2.
	{     4,      5,     0.5,    -0.5,    5,      0.5,     10,       4,     0.4}, //  10
	{     8,     10,       5,      -5,   10,        5,     10,       8,     0.8}, //  10
	{    15,     25,       5,      -5,   25,        5,     10,      15,     1.5}, //  10

	{999}
};

TEST(FVMVIStartMeasure)
{
	printf ("\n  ---  Independent StartMeasure and ReadMeasure  ...\n");

	PinML  pins;
	test_value_volt *pvalues;
	int cycle_num;
	int Samples = 100;
	if (isQFVIx())      // PHX
	{
		pins = "qfvi_group_A";
//		pvalues = FVMVIStartMeasureValues;
		cycle_num = 2;
	}
	else
	{
		pins = "allqvfipins";
//		pvalues = FVMVIStartMeasureValues_X;
		cycle_num = 4;

		PinML  cbitpins ("hcovicbitpins");
		// Close CBIT_100 & CBIT102
		CloseCbitsAdapter (cbitpins);
	}

	VI.SetMeasureMethod (MEASURE_PARALLEL);
//	VI.SetMeasureMethod (MEASURE_SERIAL);

	printf ("\n  ---  StartMeasure and ReadMeasure    1.Average ...\n");
	for (int i = 0; i < cycle_num; i++)
	{
//		PinML  pins ("allqvfipins");
		if (isQFVIx())      // PHX
		{
			PinML pins_A("qfvi_group_A");
			PinML pins_D("qfvi_group_D");
			PinML pin_list[] = { pins_D, pins_A };
			pins = pin_list[i];
		}

		int num_pins  = pins.GetNumPins();
		VI.Initialize (pins);
		VI.InitializeMeasure (pins);
		FloatM1D  measureAverage;
		FloatM1D  measres;
		FloatM1D  measresi(num_pins);
		FloatM1D  measresv(num_pins);
		FloatM1D  accuracy;

		UnsignedM1D samples_temp (num_pins, 1);
		FloatM1D force_temp     (num_pins, 0);
		FloatM1D f_range_temp   (num_pins, 0);
		FloatM1D hclamp_temp    (num_pins, 0);
		FloatM1D lclamp_temp    (num_pins, 0);
		FloatM1D mv_range_temp  (num_pins, 0);
		FloatM1D mi_range_temp  (num_pins, 0);
		FloatM1D measv_exp_temp (num_pins, 0);
		FloatM1D measi_exp_temp (num_pins, 0);

		VI.ForceV  (pins, 0 V);
		VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE);
//		VI.Gate (pins, VI_GATE_ON);
		VI.SetMeasureDelay (pins, 5.04 usec);

		VI.SetRailsV( pins, 25.0, -25.0, VI_RAILS_BALANCED );
		VI.SetBandwidthV (pins, comp[0], 1);
		VI.SetBandwidth  (pins, BW_C[0]);
		VI.SetBandwidthFactors (pins, UTL_VOID, UTL_VOID, GAIN[0]);

		if (!isQFVIx())      // XSeries
			pvalues = FVMVIStartMeasureValues_X + i*4;

		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
		{
			if (isQFVIx())      // PHX
				pvalues = FVMVIStartMeasureValues + i*num_pins;
			for (int n=0; n < num_pins; n++)
			{
				samples_temp[*siter][n]   = pvalues->samples;
				force_temp[*siter][n]     = pvalues->force;
				f_range_temp[*siter][n]   = pvalues->force_range;
				hclamp_temp[*siter][n]    = pvalues->high_clamp;
				lclamp_temp[*siter][n]    = pvalues->low_clamp;
				mv_range_temp[*siter][n]  = pvalues->measv_range;
				mi_range_temp[*siter][n]  = pvalues->measi_range;
				measv_exp_temp[*siter][n] = pvalues->measv_exp;
				measi_exp_temp[*siter][n] = pvalues->measi_exp;
				pvalues++;
			}
		}
		if (isQFVIx())      // PHX
		{
			VI.SetRailsV( pins, 25.0, -25.0, VI_RAILS_BALANCED );
			TIME.Wait (15 msec);
		}

		VI.SetMeasureSamples (pins, samples_temp);
		VI.SetMeasureIRange (pins, mi_range_temp);
		VI.SetMeasureVRange (pins, mv_range_temp);
		VI.SetClampsI (pins, hclamp_temp, lclamp_temp);
		VI.Gate (pins, VI_GATE_ON);
		VI.ForceV (pins, force_temp, f_range_temp);
		TIME.Wait (5 msec);
		// Clear alarms:
		VI.ReadAlarms (pins);

		VI.ClearMeasurements (pins);
		VI.StartMeasure (pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
		TIME.Wait (2 msec);
		VI.StartMeasure (pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);

		VI.ReadMeasureAverage (pins, measresv, measv_exp_temp);
		accuracy = MATH.Abs(measv_exp_temp * ACC2);
		CHECK_CLOSE (measv_exp_temp, measresv, accuracy);
		TIME.Wait (1 msec);

		VI.ReadMeasureAverage (pins, measresi, measi_exp_temp);
		accuracy = MATH.Abs(measi_exp_temp * ACC2);
		CHECK_CLOSE (measi_exp_temp, measresi, accuracy);

		// Clear alarms:
		VI.ReadAlarms (pins);

//*********
		VIMeasureModeM1D meas_mode_1 = VI.GetMeasureMode (pins);
		CHECK(meas_mode_1 == VI_MEASURE_AVERAGE);
		VIMeasureTypeM1D meas_type_1 = VI.GetMeasureType (pins);
		CHECK(meas_type_1 == VI_MEASURE_I);
		MeasureMethodS meas_method_1 = VI.GetMeasureMethod();
		CHECK(meas_method_1 == MEASURE_PARALLEL);
//
		VI.Gate (pins, VI_GATE_OFF_LOZ);
		VI.Disconnect (pins);
	}

	printf ("\n  ---  StartMeasure and ReadMeasure    2.Samples ...\n");
	for (int i = 0; i < cycle_num; i++)
	{
//		PinML  pins ("allqvfipins");
		if (isQFVIx())      // PHX
		{
			PinML pins_A("qfvi_group_A");
			PinML pins_D("qfvi_group_D");
			PinML pin_list[] = { pins_D, pins_A };
			pins = pin_list[i];
		}

		int num_pins  = pins.GetNumPins();
		UnsignedM1D samples_temp (num_pins, Samples);
		FloatM1D force_temp     (num_pins, 0);
		FloatM1D f_range_temp   (num_pins, 0);
		FloatM1D hclamp_temp    (num_pins, 0);
		FloatM1D lclamp_temp    (num_pins, 0);
		FloatM1D mv_range_temp  (num_pins, 0);
		FloatM1D mi_range_temp  (num_pins, 0);
		FloatM1D measv_exp_temp (num_pins, 0);
		FloatM1D measi_exp_temp (num_pins, 0);

		VI.ForceV  (pins, 0 V);
		VI.SetRailsV( pins, 25.0, -25.0, VI_RAILS_BALANCED );
		TIME.Wait (15 msec);
		VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE);
		VI.Gate (pins, VI_GATE_ON);
		VI.SetMeasureDelay (pins, 5.04 usec);

		VI.SetBandwidthV (pins, comp[0], 1);
		VI.SetBandwidth  (pins, BW_C[0]);
		VI.SetBandwidthFactors (pins, UTL_VOID, UTL_VOID, GAIN[0]);
		VI.SetMeasureFilter(pins, VI_FILTER_LOW_PASS, 20000.0);

		if (!isQFVIx())      // XSeries
			pvalues = FVMVIStartMeasureValues_X + i*4;

		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
		{
			if (isQFVIx())      // PHX
				pvalues = FVMVIStartMeasureValues + i*num_pins;
			for (int n=0; n < num_pins; n++)
			{
//				samples_temp[*siter][n]   = pvalues->samples;
				force_temp[*siter][n]     = pvalues->force;
				f_range_temp[*siter][n]   = pvalues->force_range;
				hclamp_temp[*siter][n]    = pvalues->high_clamp;
				lclamp_temp[*siter][n]    = pvalues->low_clamp;
				mv_range_temp[*siter][n]  = pvalues->measv_range;
				mi_range_temp[*siter][n]  = pvalues->measi_range;
				measv_exp_temp[*siter][n] = pvalues->measv_exp;
				measi_exp_temp[*siter][n] = pvalues->measi_exp;
				pvalues++;
			}
		}
		VI.SetMeasureSamples (pins, samples_temp);
		VI.SetMeasureIRange (pins, mi_range_temp);
		VI.SetMeasureVRange (pins, mv_range_temp);
		VI.SetClampsI (pins, hclamp_temp, lclamp_temp);
		VI.ForceV (pins, force_temp, f_range_temp);

		TIME.Wait (3 msec);
		// Clear alarms:
		VI.ReadAlarms (pins);

		VI.ClearMeasurements (pins);
		VI.StartMeasure (pins, VI_MEASURE_I, VI_MEASURE_SAMPLES);
		TIME.Wait (2 msec);
		VI.StartMeasure (pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);

		FloatM2D   measresi(pins.GetNumPins(), Samples);
		FloatM2D   measresv(pins.GetNumPins(), Samples);
		FloatM2D   measi (num_pins,Samples);
		FloatM2D   measv (num_pins,Samples);
		FloatM2D   accuracy;

		for (int kk=0; kk < num_pins; kk++)
		{
			measi.SetValue(kk, FloatM1D(Samples, measi_exp_temp[kk]));
			measv.SetValue(kk, FloatM1D(Samples, measv_exp_temp[kk]));
		}
		TIME.Wait (2 msec);

		VI.ReadMeasureSamples (pins, measresi, measi);
		accuracy = MATH.Abs(measi * ACC2);
		CHECK_CLOSE(measi, measresi,accuracy);

#if 0
		for (int kk=0; kk < num_pins; kk++)
		{
			cout << "kk =  " << kk  << "   Measi =  " << measi[kk] << endl;
			cout << " m =  " << kk  << "   Measresi =  " << measresi[kk] << endl;
		}
#endif

		TIME.Wait (2 msec);

		VI.ReadMeasureSamples (pins, measresv, measv);
		accuracy = MATH.Abs(measv * ACC2);
		CHECK_CLOSE(measv, measresv,accuracy);

#if 0
		for (int kk=0; kk < num_pins; kk++)
		{
			cout << "kk =  " << kk  << "   Measv =  " << measv[kk] << endl;
			cout << " m =  " << kk  << "   Measresv =  " << measresv[kk] << endl;
		}
#endif

//*********
		VIMeasureModeM1D meas_mode_1 = VI.GetMeasureMode (pins);
		CHECK(meas_mode_1 == VI_MEASURE_SAMPLES);
		VIMeasureTypeM1D meas_type_1 = VI.GetMeasureType (pins);
		CHECK(meas_type_1 == VI_MEASURE_V);
		MeasureMethodS meas_method_1 = VI.GetMeasureMethod();
		CHECK(meas_method_1 == MEASURE_PARALLEL);
		//
		VI.Gate (pins, VI_GATE_OFF_LOZ);
		VI.Disconnect (pins);
	}
	if (!isQFVIx())      // XSeries
	{
	    PinML  cbitpins ("hcovicbitpins");
	    // OPEN CBIT_100 & CBIT102
	    OpenCbitsAdapter (cbitpins);
	}
}

TEST(FVMVIStartMeasureMT)
{
	if ( ! isSim())
		return;

if (isQFVIx())      // PHX
{
	if ( ! LtxSoftwareUnitTest )
		return;

    printf ("\n  ---  Independent StartMeasure and ReadMeasure MT ...\n");

	PinML pins_A("qfviMtHFPins");
	PinML pin_list[] = { pins_A };

	int Samples = 100;
	test_value_volt *pvalues;
	//   VI.SetMeasureMethod (MEASURE_SERIAL);
	VI.SetMeasureMethod (MEASURE_PARALLEL);

   printf ("\n  ---  StartMeasure and ReadMeasure    1.Average ...\n");
	for (int i = 0; i < 1; i++)
	{
		PinML pins (pin_list[i]);
		int num_pins  = pins.GetNumPins();
		VI.Initialize (pins);
		VI.InitializeMeasure (pins);
		FloatM1D  measureAverage;
		FloatM1D  measres;
		FloatM1D  measresi(num_pins);
		FloatM1D  measresv(num_pins);
		FloatM1D  accuracy;

      UnsignedM1D samples_temp (num_pins, 1);
      FloatM1D force_temp     (num_pins, 0);
      FloatM1D f_range_temp   (num_pins, 0);
      FloatM1D hclamp_temp    (num_pins, 0);
      FloatM1D lclamp_temp    (num_pins, 0);
      FloatM1D mv_range_temp  (num_pins, 0);
      FloatM1D mi_range_temp  (num_pins, 0);
      FloatM1D measv_exp_temp (num_pins, 0);
      FloatM1D measi_exp_temp (num_pins, 0);

		VI.ForceV  (pins, 0 V);
		VI.SetRailsV( pins, 25.0, -25.0, VI_RAILS_BALANCED );
		TIME.Wait (15 msec);
		VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE);
		VI.Gate (pins, VI_GATE_ON);
		VI.SetMeasureDelay (pins, 5.04 usec);

		VI.SetBandwidthV (pins, comp[0], 1);
		VI.SetBandwidth  (pins, BW_C[0]);
		VI.SetBandwidthFactors (pins, UTL_VOID, UTL_VOID, GAIN[0]);

		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
		{
			pvalues = FVMVIStartMeasureValues + i*num_pins;
			for (int n=0; n < num_pins; n++)
			{
				samples_temp[*siter][n]   = pvalues->samples;
				force_temp[*siter][n]     = pvalues->force;
				f_range_temp[*siter][n]   = pvalues->force_range;
				hclamp_temp[*siter][n]    = pvalues->high_clamp;
				lclamp_temp[*siter][n]    = pvalues->low_clamp;
				mv_range_temp[*siter][n]  = pvalues->measv_range;
				mi_range_temp[*siter][n]  = pvalues->measi_range;
				measv_exp_temp[*siter][n] = pvalues->measv_exp;
				measi_exp_temp[*siter][n] = pvalues->measi_exp;
				pvalues++;
			}
		}
		VI.SetMeasureSamples (pins, samples_temp);
		VI.SetMeasureIRange (pins, mi_range_temp);
		VI.SetMeasureVRange (pins, mv_range_temp);
		VI.SetClampsI (pins, hclamp_temp, lclamp_temp);
		VI.ForceV (pins, force_temp, f_range_temp);
      TIME.Wait (5 msec);
      // Clear alarms:
      VI.ReadAlarms (pins);

      VI.ClearMeasurements (pins);
      VI.StartMeasure (pins, VI_MEASURE_V, VI_MEASURE_AVERAGE);
      TIME.Wait (2 msec);
      VI.StartMeasure (pins, VI_MEASURE_I, VI_MEASURE_AVERAGE);

      VI.ReadMeasureAverage (pins, measresv, measv_exp_temp);
      accuracy = MATH.Abs(measv_exp_temp * ACC2);
      CHECK_CLOSE (measv_exp_temp, measresv, accuracy);
      TIME.Wait (1 msec);

      VI.ReadMeasureAverage (pins, measresi, measi_exp_temp);
      accuracy = MATH.Abs(measi_exp_temp * ACC2);
      CHECK_CLOSE (measi_exp_temp, measresi, accuracy);

      // Clear alarms:
      VI.ReadAlarms (pins);

//*********
     VIMeasureModeM1D meas_mode_1 = VI.GetMeasureMode (pins);
     CHECK(meas_mode_1 == VI_MEASURE_AVERAGE);
     VIMeasureTypeM1D meas_type_1 = VI.GetMeasureType (pins);
	 if ( LtxSoftwareUnitTest )
	 {
		 CHECK(meas_type_1 == VI_MEASURE_I);
	 }
     MeasureMethodS meas_method_1 = VI.GetMeasureMethod();
     CHECK(meas_method_1 == MEASURE_PARALLEL);
//
		VI.Gate (pins, VI_GATE_OFF_LOZ);
		VI.Disconnect (pins);
	}

   printf ("\n  ---  StartMeasure and ReadMeasure    2.Samples ...\n");
	for (int i = 0; i < 1; i++)
	{
		PinML pins (pin_list[i]);
		int num_pins  = pins.GetNumPins();
      UnsignedM1D samples_temp (num_pins, Samples);
      FloatM1D force_temp     (num_pins, 0);
      FloatM1D f_range_temp   (num_pins, 0);
      FloatM1D hclamp_temp    (num_pins, 0);
      FloatM1D lclamp_temp    (num_pins, 0);
      FloatM1D mv_range_temp  (num_pins, 0);
      FloatM1D mi_range_temp  (num_pins, 0);
      FloatM1D measv_exp_temp (num_pins, 0);
      FloatM1D measi_exp_temp (num_pins, 0);

		VI.ForceV  (pins, 0 V);
		VI.SetRailsV( pins, 25.0, -25.0, VI_RAILS_BALANCED );
		TIME.Wait (15 msec);
		VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE);
		VI.Gate (pins, VI_GATE_ON);
		VI.SetMeasureDelay (pins, 5.04 usec);

		VI.SetBandwidthV (pins, comp[0], 1);
		VI.SetBandwidth  (pins, BW_C[0]);
		VI.SetBandwidthFactors (pins, UTL_VOID, UTL_VOID, GAIN[0]);

		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
		{
			pvalues = FVMVIStartMeasureValues + i*num_pins;
			for (int n=0; n < num_pins; n++)
			{
//				samples_temp[*siter][n]   = pvalues->samples;
				force_temp[*siter][n]     = pvalues->force;
				f_range_temp[*siter][n]   = pvalues->force_range;
				hclamp_temp[*siter][n]    = pvalues->high_clamp;
				lclamp_temp[*siter][n]    = pvalues->low_clamp;
				mv_range_temp[*siter][n]  = pvalues->measv_range;
				mi_range_temp[*siter][n]  = pvalues->measi_range;
				measv_exp_temp[*siter][n] = pvalues->measv_exp;
				measi_exp_temp[*siter][n] = pvalues->measi_exp;
				pvalues++;
			}
		}
      VI.SetMeasureSamples (pins, samples_temp);
      VI.SetMeasureIRange (pins, mi_range_temp);
      VI.SetMeasureVRange (pins, mv_range_temp);
      VI.SetClampsI (pins, hclamp_temp, lclamp_temp);
      VI.ForceV (pins, force_temp, f_range_temp);

      TIME.Wait (3 msec);
      // Clear alarms:
      VI.ReadAlarms (pins);

      VI.ClearMeasurements (pins);
      VI.StartMeasure (pins, VI_MEASURE_I, VI_MEASURE_SAMPLES);
      TIME.Wait (2 msec);
      VI.StartMeasure (pins, VI_MEASURE_V, VI_MEASURE_SAMPLES);

      FloatM2D   measresi(pins.GetNumPins(), Samples);
      FloatM2D   measresv(pins.GetNumPins(), Samples);
      FloatM2D   measi (num_pins,Samples);
      FloatM2D   measv (num_pins,Samples);
      FloatM2D   accuracy;

 	  for (int kk=0; kk < num_pins; kk++)
        {
          measi.SetValue(kk, FloatM1D(Samples, measi_exp_temp[kk]));
          measv.SetValue(kk, FloatM1D(Samples, measv_exp_temp[kk]));
        }
      TIME.Wait (2 msec);

      VI.ReadMeasureSamples (pins, measresi, measi);
      accuracy = MATH.Abs(measi * ACC2);
      CHECK_CLOSE(measi, measresi,accuracy);

#if 0
      for (int kk=0; kk < num_pins; kk++)
           {
             cout << "kk =  " << kk  << "   Measi =  " << measi[kk] << endl;
             cout << " m =  " << kk  << "   Measresi =  " << measresi[kk] << endl;
           }
#endif

      TIME.Wait (2 msec);

      VI.ReadMeasureSamples (pins, measresv, measv);
      accuracy = MATH.Abs(measv * ACC2);
      CHECK_CLOSE(measv, measresv,accuracy);

#if 0
      for (int kk=0; kk < num_pins; kk++)
           {
             cout << "kk =  " << kk  << "   Measv =  " << measv[kk] << endl;
             cout << " m =  " << kk  << "   Measresv =  " << measresv[kk] << endl;
           }
#endif

//*********
      VIMeasureModeM1D meas_mode_1 = VI.GetMeasureMode (pins);
      VIMeasureTypeM1D meas_type_1 = VI.GetMeasureType (pins);
	  if ( LtxSoftwareUnitTest )
	  {
		  CHECK(meas_mode_1 == VI_MEASURE_SAMPLES);
		  CHECK(meas_type_1 == VI_MEASURE_V);
	  }
      MeasureMethodS meas_method_1 = VI.GetMeasureMethod();
      CHECK(meas_method_1 == MEASURE_PARALLEL);
      //
		VI.Gate (pins, VI_GATE_OFF_LOZ);
		VI.Disconnect (pins);
	}
}
} // end of TEST(FVMVIStartMeasureMT)


//XSeries
test_value_volt TrigGateValues_X[] =
{
//  Trigger Source = SYSTRIGOUT1
//  Trigger Type   = VI_TRIGGER_GATE
//  For VI_TRIGGER_START  samples = 100
//     force   force    high_    low_    measv_   measi_  samples  measv   measi
//     value  _range    clamp    clamp   range    range             _exp    _exp
	{      4,      5,   50e-6,  -50e-6,     4,    50e-6,    10,       4,   40e-6}, //   100e3  1 // ForceV
	{      4,      5,  500e-6, -500e-6,     3,   500e-6,    10,       4,  400e-6}, //    10e3
	{      4,      5,   50e-3,  -50e-3,   4.5,    50e-3,    10,       4,   40e-3}, //     100
	{      4,      5,  500e-3, -500e-3,   4.2,   500e-3,    10,       4,     0.4}, //      10
	{    0.4,    2.5,    5e-6,   -5e-6,     1,     5e-6,    10,     0.4,    4e-6}, //   100e3  2
	{    0.4,    2.5,   50e-6,  -50e-6,     1,    50e-6,    10,     0.4,   40e-6}, //    10e3
	{    0.4,    2.5,    5e-3,   -5e-3,     1,     5e-3,    10,     0.4,    4e-3}, //     100
	{    0.4,    2.5,   50e-3,  -50e-3,     1,    50e-3,    10,     0.4,   40e-3}, //      10
	{      8,     10,  500e-6, -500e-6,    10,   500e-6,    10,       8,   80e-6}, //   100e3  3
	{      8,     10,    5e-3,   -5e-3,    10,     5e-3,    10,       8,  800e-6}, //    10e3
	{      8,     10,  500e-3, -500e-3,    10,   500e-3,    10,       8,   80e-3}, //     100
	{      8,     10,       5,      -5,    10,        5,    10,       8,     0.8}, //      10
	{    4.0,      5,   50e-6,  -50e-6,     5,    50e-6,    10,     4.0,   40e-6}, //   100e3  4
	{    3.0,      5,  500e-6, -500e-6,     5,   500e-6,    10,     3.0,  300e-6}, //    10e3
	{    2.0,    2.5,   50e-3,  -50e-3,     5,    50e-3,    10,     2.0,   20e-3}, //     100
	{    1.0,    2.5,  500e-3, -500e-3,     1,   500e-3,    10,     1.0,     0.1}, //      10
	{  40e-6,  50e-6,       5,      -5,     5,    50e-6,   1000,       4,   40e-6}, //  100e3   // ForceI
	{ 400e-6, 500e-6,       5,      -5,     5,   500e-6,   1000,       4,  400e-6}, //   10e3
	{  40e-3,  50e-3,       5,      -5,     5,    50e-3,   1000,       4,   40e-3}, //    100
	{   0.75,      5,      10,     -10,    10,        5,   1000,     7.5,    0.75}, //     10
    {999}
};

// PHX
test_value_volt TrigGateValues[] =
{
//  Trigger Source = SYSTRIGOUT1
//  Trigger Type   = VI_TRIGGER_GATE
//  For VI_TRIGGER_START  samples = 100
//     force   force    high_    low_    measv_   measi_  samples  measv   measi
//     value  _range    clamp    clamp   range    range             _exp    _exp
	{     4,      5,    5e-5,   -5e-5,    5,     5e-5,     10,       4,    4e-5}, //  100e3 ForceV
	{   0.4,    2.5,    5e-6,   -5e-6,    1,     5e-6,     10,     0.4,    4e-6}, //  100e3
	{     8,     10,    5e-4,   -5e-4,   10,     5e-4,     10,       8,    8e-5}, //  100e3
	{    16,     25,    5e-3,   -5e-3,   25,     5e-3,     10,      16,   16e-5}, //  100e3

	{     4,      5,     0.5,    -0.5,    5,      0.5,     10,       4,     0.4}, //  10
	{   0.4,    2.5,    5e-2,   -5e-2,    1,     5e-2,     10,     0.4,    4e-2}, //  10
	{     8,     10,       5,      -5,   10,        5,     10,       8,     0.8}, //  10
	{     1,    2.5,     0.5,    -0.5,    1,      0.5,     10,       1,     0.1}, //  10

	{   2e-6,   5e-6,     1,       -1,    1,     5e-6,    1000,    0.2,     2e-6}, //  100e3  ForceI
	{  20e-6,  50e-6,     5,       -5,    5,    50e-6,    1000,      2,    20e-6}, //  100e3
	{  40e-6,  50e-6,     5,       -5,   10,    50e-6,    1000,      4,    40e-6}, //  100e3
	{ 100e-6, 500e-6,    25,      -25,   25,   500e-6,    1000,     10,   100e-6}, //  100e3

	{   4e-4,   5e-4,     1,       -1,    1,     5e-4,    1000,   4e-3,     4e-4}, //  10
	{   4e-3,   5e-3,     1,       -1,    1,     5e-3,    1000,   4e-2,     4e-3}, //  10
	{   4e-2,   5e-2,     1,       -1,  2.5,     5e-2,    1000,    0.4,     4e-2}, //  10
	{    0.4,    0.5,     5,       -5,    5,      0.5,    1000,      4,      0.4}, //  10

	{999}
};


TEST(VITriggerGate)
{
	printf ("\n  ---  VI_Trigger_Gate API test...\n");

	PinML  pins;
	test_value_volt *pvalues;
	int cycle_num = 4, numV_cycle = 2;
	int Samples = 100;
	if (isQFVIx())      // PHX
	{
		pins = "qfvi_group_A";
		SetupEntryObject ("MySyncTable");
	}
	else
	{
		pins = "allqvfipins";
		SetupEntryObject ("MySyncTable_X");
		cycle_num  = 5;
		numV_cycle = 4;

	    PinML  cbitpins ("hcovicbitpins");
	    PinML  cbitpins_ovi ("ovicbitpins");
		// Close CBIT_100 & CBIT102
		CloseCbitsAdapter (cbitpins);
		// Close CBIT_56
//		CloseCbitsAdapter (cbitpins_ovi);
	}


	PinML  trigpin1 ("trigpin1");
	PinML  trigpin2 ("trigpin2");
	SYS.ConnectSyncRef (trigpin1, "MySyncRef1");
	SYS.ConnectSyncRef (trigpin2, "MySyncRef2");

//*************************************************
	ConnectStateM1D State = VI.GetSourceTriggerConnectState (pins, VI_TRIGGER_GATE);
	StringS1D SyncRef = VI.GetSourceTriggerSyncRef(pins, VI_TRIGGER_GATE);
	CHECK_EQUAL(CONNECT_OFF, State);
	CHECK_EQUAL("", SyncRef);

	for (int i = 0; i < cycle_num; i++)
	{
		if (isQFVIx())      // PHX
		{
			PinML pins_A("qfvi_group_A");
			PinML pins_D("qfvi_group_D");
			PinML pin_list[] = { pins_D, pins_A, pins_D, pins_A };
			pins = pin_list[i];
		}

		int num_pins  = pins.GetNumPins();
		FloatM1D force_temp     (num_pins, 0);
		FloatM1D f_range_temp   (num_pins, 0);
		FloatM1D hclamp_temp    (num_pins, 0);
		FloatM1D lclamp_temp    (num_pins, 0);
		FloatM1D mv_range_temp  (num_pins, 0);
		FloatM1D mi_range_temp  (num_pins, 0);
		FloatM1D measv_exp_temp (num_pins, 0);
		FloatM1D measi_exp_temp (num_pins, 0);
		FloatM1D meas_delays    (num_pins, 5.04 usec);
		VIMeasureModeM1D meas_mode (num_pins, VI_MEASURE_SAMPLES);

		FloatM2D   measresi(pins.GetNumPins(), Samples);
		FloatM2D   measresv(pins.GetNumPins(), Samples);
		FloatM2D   measi (num_pins,Samples);
		FloatM2D   measv (num_pins,Samples);
		FloatM2D   accuracy;
		UnsignedM1D meas_samples  (num_pins, Samples);

		UnsignedM1D  meascountval;
		BoolM1D      timeoutstatus;

		VI.ForceV  (pins, 0 V);
		VI.Connect (pins, VI_TO_DUT, VI_MODE_REMOTE);
		VI.SetMeasureDelay (pins, 5.04 usec);
		VI.SetRailsV( pins, 25.0, -25.0, VI_RAILS_BALANCED );
		VI.SetBandwidthV (pins, comp[0], 1);
		VI.SetBandwidth  (pins, BW_C[0]);
		VI.SetBandwidthFactors (pins, UTL_VOID, UTL_VOID, GAIN[0]);
		VI.SetMeasureFilter(pins, VI_FILTER_LOW_PASS, 20000.0);

		if (!isQFVIx())      // XSeries
			pvalues = TrigGateValues_X + i*4;

		for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
		{
			if (isQFVIx())      // PHX
				pvalues = TrigGateValues + i*num_pins;
			for (int n=0; n < num_pins; n++)
			{
				force_temp[*siter][n]     = pvalues->force;
				f_range_temp[*siter][n]   = pvalues->force_range;
				hclamp_temp[*siter][n]    = pvalues->high_clamp;
				lclamp_temp[*siter][n]    = pvalues->low_clamp;
				mv_range_temp[*siter][n]  = pvalues->measv_range;
				mi_range_temp[*siter][n]  = pvalues->measi_range;
				measv_exp_temp[*siter][n] = pvalues->measv_exp;
				measi_exp_temp[*siter][n] = pvalues->measi_exp;
				pvalues++;
			}
		}
		if (isQFVIx())      // PHX
		{
			VI.SetRailsV( pins, 25.0, -25.0, VI_RAILS_BALANCED );
			TIME.Wait (15 msec);
		}

//*********************************************************
		VI.SetGateMode (pins,VI_GATE_TRIGGERED);
		VI.SetGateTime (pins, 0.01);
//*********************************************************
		// The I range is needed here for the correct settling time calculation:
		VI.SetMeasureSamples (pins, meas_samples);
		VI.SetMeasureIRange (pins, mi_range_temp);
		VI.SetMeasureVRange (pins, mv_range_temp);
		if (i < numV_cycle) {
			// ForceV
			printf ("\n  ---  VI_Trigger_Gate test     %d.ForceV ...\n", i+1);
			VI.SetClampsI (pins, hclamp_temp, lclamp_temp);
			VI.Gate (pins, VI_GATE_ON);
			VI.ForceV (pins, force_temp - Vgs, f_range_temp);
		} else {
			// ForceI
			printf ("\n  ---  VI_Trigger_Gate test     %d.ForceI ...\n", i+1);
			VI.SetClampsV (pins, hclamp_temp - Vgs, lclamp_temp - Vgs);
			VI.Gate (pins, VI_GATE_ON);
			VI.ForceI (pins, force_temp, f_range_temp);
		}
		TIME.Wait (5 msec);
//		cout << "meas_samples =  " << meas_samples  << endl;

		// Connect trigger:
		VI.ConnectSourceTrigger  (pins, VI_TRIGGER_GATE, "MySyncRef2");
		VI.ConnectMeasureTrigger (pins, VI_TRIGGER_START, "MySyncRef1");

		// Clear alarms:
		VI.ReadAlarms (pins);
		VI.ClearMeasurements (pins);
//		VI.StartMeasure (pins, VI_MEASURE_V, meas_mode, mv_range_temp, meas_samples, meas_delays);
		VI.StartMeasure (pins, VI_MEASURE_I, meas_mode, mi_range_temp, meas_samples, meas_delays);
		TIME.Wait (1 msec);

		VI.ReadMeasureCount (pins, meascountval, 0);
		CHECK_EQUAL (0, meascountval);
//		cout << "meascountval =  " << meascountval  << endl;

		SYS.GenerateTrigger (trigpin2);
		TIME.Wait (5 msec);
		SYS.GenerateTrigger (trigpin1);
		timeoutstatus = VI.Wait (pins);
		CHECK_EQUAL (false, timeoutstatus);

		TIME.Wait (1 msec);
		VI.ReadMeasureCount (pins, meascountval, 100);
		CHECK_EQUAL (100, meascountval);
//		cout << "meascountval =  " << meascountval  << endl;

		for (int kk=0; kk < num_pins; kk++)
		{
			measv.SetValue(kk, FloatM1D(Samples, measv_exp_temp[kk]));
			measi.SetValue(kk, FloatM1D(Samples, measi_exp_temp[kk]));
		}

//		VI.ReadMeasureSamples (pins, measresv, measv);
//		accuracy = MATH.Abs(measv * ACC2);
//		CHECK_CLOSE(measv, measresv,accuracy);
//		TIME.Wait (1 msec);

		VI.ReadMeasureSamples (pins, measresi, measi);
		accuracy = MATH.Abs(measi * ACC2);
		CHECK_CLOSE(measi, measresi,accuracy);

#if 0
		for (int kk=0; kk < num_pins; kk++)
		{
			cout << "kk =  " << kk  << "   Measv =  " << measv[kk] << endl;
			cout << " m =  " << kk  << "   Measresv =  " << measresv[kk] << endl;
		}
#endif

//*************************************************
		State = VI.GetSourceTriggerConnectState (pins, VI_TRIGGER_GATE);
		SyncRef = VI.GetSourceTriggerSyncRef(pins, VI_TRIGGER_GATE);
		CHECK_EQUAL(CONNECT_ON, State);
		CHECK_EQUAL("MySyncRef2", SyncRef);
		SyncRef = VI.GetMeasureTriggerSyncRef(pins, VI_TRIGGER_START);
		CHECK_EQUAL("MySyncRef1", SyncRef);
		FloatM1D Time = VI.GetGateTime(pins);
		CHECK (Time == 0.01);

		VI.SetGateMode(pins, VI_GATE_NO_AUTO_OFF);
		CHECK_EQUAL(VI_GATE_NO_AUTO_OFF, VI.GetGateMode(pins));

		VI.Gate (pins, VI_GATE_OFF_LOZ);
		VI.Disconnect (pins);
		VI.DisconnectSourceTrigger(pins, VI_TRIGGER_GATE);
		VI.DisconnectMeasureTrigger (pins, VI_TRIGGER_START);
	}
	if (!isQFVIx())      // XSeries
	{
		PinML  cbitpins ("hcovicbitpins");
		// OPEN CBIT_100 & CBIT102
		OpenCbitsAdapter (cbitpins);
	}
}

///////////////////////////////////////////////////////////////////////////////
// Transient Detect Test
///////////////////////////////////////////////////////////////////////////////

struct TD_test_values
{
	double hlim;			// high limit for Transient Detect (voltage or current)
	double llim;			// low limit for Transient Detect (voltage or current)
	double force;			// force voltage (voltage or current)
	double force_hlim;		// force voltage for exceeding high limit (voltage or current)
	double force_llim;		// force voltage for exceeding low  limit (voltage or current)
	double force_range; 	// voltage force range (voltage or current)
	double high_clamp;		// high clamp (current or voltage)
	double low_clamp;		// low  clamp (current or voltage)
	double meas_range;		// measure range (current or voltage)
	double rail_min;		// rail minimum voltage
	double rail_max;		// rail maximum voltage
};

// Values table for Transient Detect voltage checking test
const TD_test_values TD_VTest_Values[] =
{
//  all channels have 100kOm resistance
//	hlim	llim	 force	 force	 force	 force	 high	 low	 meas	 rail	rail   channel
//							_hlim	_llim	_range	_clamp	_clamp	_range	 _min	_max
	{   -1,    -4,	 -2.5,      2,     -6,     10,   5e-4,  -5e-4,   5e-4,  -15.0,  15.0}, // 1,5
	{    4,     1,	  2.5,      6,     -1,     10,   5e-4,  -5e-4,   5e-4,  -15.0,  15.0}, // 2,6
	{ 30.0,  15.0,	 20.0,   40.0,   10.0,     50,   5e-3,  -5e-3,   5e-3,   -1.0,  60.0}, // 3.7
	{-15.0, -30.0,	-20.0,  -10.0,  -35.0,     50,   5e-3,  -5e-3,   5e-3,  -60.0,   1.0}, // 4,8

	{9999.0} // end of table
};

// Values table for Transient Detect current checking test
const TD_test_values TD_ITest_Values[] =
{
//  all channels have 100kOm resistance
//	hlim	llim	 force	 force	 force	 force	 high	 low	 meas	 rail	rail   channel
//							_hlim	_llim	_range	_clamp	_clamp	_range	 _min	_max
	{ 2e-5, -1e-5,   1e-5,   4e-5,  -3e-5,   5e-5,     5,     -5,      5,   -15.0,  15.0}, // 1,5
	{ 1e-5, -2e-5,  -1e-5,   3e-5,  -4e-5,   5e-5,     5,     -5,      5,   -15.0,  15.0}, // 2,6
	{ 4e-4,  2e-4,   3e-4,   5e-4,   1e-4,   5e-4,    50,     -1,     60,    -1.0,  60.0}, // 3,7
	{-2e-4, -4e-4,  -3e-4,  -1e-4,  -5e-4,   5e-4,     1,    -50,     60,   -60.0,   1.0}, // 4,8

	{9999.0} // end of table
};


// Initialize test values
static void Init_TD_test_values(const TD_test_values *&pvalues,
								FloatM1D &a_hlim,
								FloatM1D &a_llim,
								FloatM1D &a_force,
								FloatM1D &a_force_hlim,
								FloatM1D &a_force_llim,
								FloatM1D &a_force_range,
								FloatM1D &a_high_clamp,
								FloatM1D &a_low_clamp,
								FloatM1D &a_meas_range,
								FloatM1D &a_rail_min,
								FloatM1D &a_rail_max)
{
	int asize = a_hlim.GetSize();
	const TD_test_values *pvalues_;

	for (SiteIter siter = ActiveSites.Begin(); !siter.End(); ++siter)
	{
			pvalues_ = pvalues;
		for (int i = 0; i < asize; ++i)
		{
			a_hlim[*siter][i]			= pvalues_->hlim;
			a_llim[*siter][i]			= pvalues_->llim;
			a_force[*siter][i]			= pvalues_->force;
			a_force_hlim[*siter][i]		= pvalues_->force_hlim;
			a_force_llim[*siter][i]		= pvalues_->force_llim;
			a_force_range[*siter][i]	= pvalues_->force_range;
			a_high_clamp[*siter][i]		= pvalues_->high_clamp;
			a_low_clamp[*siter][i]		= pvalues_->low_clamp;
			a_meas_range[*siter][i]		= pvalues_->meas_range;
			a_rail_min[*siter][i]		= pvalues_->rail_min;
			a_rail_max[*siter][i]		= pvalues_->rail_max;
			++pvalues_;
		}
	}
	pvalues += 2 * asize;
}

// Test of Transient Detect (only for QFVIx)
TEST(TransientDetect)
{
if (isQFVIx())  //
{
	const int ALARM_MASK (VI_ALARM_TRANSIENT_HIGHLIMIT + VI_ALARM_TRANSIENT_LOWLIMIT);

	printf("\n--- Transient Detect ---\n");

	PinML pins("qfvi_group_D");
	int num_pins = pins.GetNumPins();
	const TD_test_values *pvalues;
	const TD_test_values *p_end;
	VIMeasureTypeS VIMode;
	VITransientStatusS LimMode;

	FloatM1D a_hlim 		(num_pins, 0); // high limit for Transient Detect (voltage or current)
	FloatM1D a_llim 		(num_pins, 0); // low limit for Transient Detect (voltage or current)
	FloatM1D a_force 		(num_pins, 0); // force voltage
	FloatM1D a_force_hlim 	(num_pins, 0); // force voltage for exceeding high limit
	FloatM1D a_force_llim 	(num_pins, 0); // force voltage for exceeding low limit
	FloatM1D a_force_range	(num_pins, 0); // voltage force range
	FloatM1D a_high_clamp 	(num_pins, 0); // current high clamp
	FloatM1D a_low_clamp	(num_pins, 0); // current low clamp
	FloatM1D a_meas_range 	(num_pins, 0); // current measure range
	FloatM1D a_rail_min 	(num_pins, 0); // rail minimum voltage
	FloatM1D a_rail_max 	(num_pins, 0); // rail maximum voltage

//	printf("\n Transient Detect Test...\n");
	VI.Initialize(pins);
	VI.SetBandwidthV(pins, VI_COMP_MIN_OVERSHOOT, 1);
	VI.SetBandwidth(pins, 5000);
	VI.SetBandwidthFactors(pins, UTL_VOID, UTL_VOID, 0);
	VI.SetTimeout(1.0);

	//===========================================
	// Functional Test
	//===========================================
	printf("\n  --- Functional Test ---\n");

	VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, 10.0, -10.0);
	CHECK_EQUAL(true, VI.GetTransientEnable(pins));
	CHECK_EQUAL(VI_MEASURE_V, VI.GetTransientType(pins));
	CHECK_EQUAL(VI_TRANSIENT_TRIP_BOTH, VI.GetTransientMode(pins));
	CHECK_EQUAL(10.0, VI.GetTransientHighLimit(pins));
	CHECK_EQUAL(-10.0, VI.GetTransientLowLimit(pins));

	VI.DisableTransientDetect(pins);
	CHECK_EQUAL(false, VI.GetTransientEnable(pins));

	VI.EnableTransientDetect(pins);
	CHECK_EQUAL(true, VI.GetTransientEnable(pins));

	VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, QFVI_MAX_VOLTAGE, QFVI_MIN_VOLTAGE);
	CHECK_EQUAL(true, VI.GetTransientEnable(pins));
	CHECK_EQUAL(VI_MEASURE_V, VI.GetTransientType(pins));
	CHECK_EQUAL(VI_TRANSIENT_TRIP_BOTH, VI.GetTransientMode(pins));
	CHECK_EQUAL(QFVI_MAX_VOLTAGE, VI.GetTransientHighLimit(pins));
	CHECK_EQUAL(QFVI_MIN_VOLTAGE, VI.GetTransientLowLimit(pins));

	VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, QFVI_MAX_CURRENT, QFVI_MIN_CURRENT);
	CHECK_EQUAL(true, VI.GetTransientEnable(pins));
	CHECK_EQUAL(VI_MEASURE_I, VI.GetTransientType(pins));
	CHECK_EQUAL(VI_TRANSIENT_TRIP_BOTH, VI.GetTransientMode(pins));
	CHECK_EQUAL(QFVI_MAX_CURRENT, VI.GetTransientHighLimit(pins));
	CHECK_EQUAL(QFVI_MIN_CURRENT, VI.GetTransientLowLimit(pins));

	VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_HIGH, 10.0, 20.0);
	CHECK_EQUAL(true, VI.GetTransientEnable(pins));
	CHECK_EQUAL(VI_MEASURE_V, VI.GetTransientType(pins));
	CHECK_EQUAL(VI_TRANSIENT_TRIP_HIGH, VI.GetTransientMode(pins));
	CHECK_EQUAL(10.0, VI.GetTransientHighLimit(pins));
	CHECK_EQUAL(QFVI_MIN_VOLTAGE, VI.GetTransientLowLimit(pins));

	VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_HIGH, 1.0, 2.0);
	CHECK_EQUAL(true, VI.GetTransientEnable(pins));
	CHECK_EQUAL(VI_MEASURE_I, VI.GetTransientType(pins));
	CHECK_EQUAL(VI_TRANSIENT_TRIP_HIGH, VI.GetTransientMode(pins));
	CHECK_EQUAL(1.0, VI.GetTransientHighLimit(pins));
	CHECK_EQUAL(QFVI_MIN_CURRENT, VI.GetTransientLowLimit(pins));

	VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_LOW, -20.0, -10.0);
	CHECK_EQUAL(true, VI.GetTransientEnable(pins));
	CHECK_EQUAL(VI_MEASURE_V, VI.GetTransientType(pins));
	CHECK_EQUAL(VI_TRANSIENT_TRIP_LOW, VI.GetTransientMode(pins));
	CHECK_EQUAL(QFVI_MAX_VOLTAGE, VI.GetTransientHighLimit(pins));
	CHECK_EQUAL(-10.0, VI.GetTransientLowLimit(pins));

	VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_LOW, -2.0, -1.0);
	CHECK_EQUAL(true, VI.GetTransientEnable(pins));
	CHECK_EQUAL(VI_MEASURE_I, VI.GetTransientType(pins));
	CHECK_EQUAL(VI_TRANSIENT_TRIP_LOW, VI.GetTransientMode(pins));
	CHECK_EQUAL(QFVI_MAX_CURRENT, VI.GetTransientHighLimit(pins));
	CHECK_EQUAL(-1.0, VI.GetTransientLowLimit(pins));

	VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_NONE, 0.0, 0.0);
	CHECK_EQUAL(false, VI.GetTransientEnable(pins));
	CHECK_EQUAL(VI_MEASURE_V, VI.GetTransientType(pins));
	CHECK_EQUAL(VI_TRANSIENT_TRIP_NONE, VI.GetTransientMode(pins));
	CHECK_EQUAL(QFVI_MAX_VOLTAGE, VI.GetTransientHighLimit(pins));
	CHECK_EQUAL(QFVI_MIN_VOLTAGE, VI.GetTransientLowLimit(pins));

	VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_NONE, 0.0, 0.0);
	CHECK_EQUAL(false, VI.GetTransientEnable(pins));
	CHECK_EQUAL(VI_MEASURE_I, VI.GetTransientType(pins));
	CHECK_EQUAL(VI_TRANSIENT_TRIP_NONE, VI.GetTransientMode(pins));
	CHECK_EQUAL(QFVI_MAX_CURRENT, VI.GetTransientHighLimit(pins));
	CHECK_EQUAL(QFVI_MIN_CURRENT, VI.GetTransientLowLimit(pins));

//*************************************************
	printf("\n     --- Check TD limits in accordance with Irange\n");

	PinML pinsA("qfvi_group_A");
	VI.Initialize(pinsA);
	VI.SetBandwidthV(pinsA, VI_COMP_MIN_OVERSHOOT, 1);
	VI.SetBandwidth(pinsA, 5000);
	VI.SetBandwidthFactors(pinsA, UTL_VOID, UTL_VOID, 0);
	VI.SetTimeout(1.0);
	VI.SetRailsV(pinsA, 0.0, 10.0);
	TIME.Wait(10 msec);
	VI.ReadAlarms(pinsA);
	VI.SetClampsV(pinsA, 5.0, -5.0);

	FloatM limits = 0.03;
	FloatM range = 0.05;
	FloatM forcI = 0.0;
	VI.ForceI(pinsA, forcI , range);
	VI.SetMeasureIRange(pinsA, range);
	VI.SetTransientLimits(pinsA, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, limits, -limits);
	CHECK_EQUAL(true, VI.GetTransientEnable(pinsA));
	CHECK_EQUAL(VI_MEASURE_I, VI.GetTransientType(pinsA));
	CHECK_EQUAL(VI_TRANSIENT_TRIP_BOTH, VI.GetTransientMode(pinsA));
	CHECK_EQUAL(limits, VI.GetTransientHighLimit(pinsA));
	CHECK_EQUAL(-limits, VI.GetTransientLowLimit(pinsA));

	range = 0.5;
	forcI = 0.4;
	VI.ForceI(pinsA, forcI , range);
	CHECK_EQUAL(true, VI.GetTransientEnable(pinsA));
	CHECK_EQUAL(VI_MEASURE_I, VI.GetTransientType(pinsA));
	CHECK_EQUAL(VI_TRANSIENT_TRIP_BOTH, VI.GetTransientMode(pinsA));
	CHECK_EQUAL(limits, VI.GetTransientHighLimit(pinsA));
	CHECK_EQUAL(-limits, VI.GetTransientLowLimit(pinsA));

	range = 0.005;
	forcI = 0.004;
	VI.SetClampsV(pinsA, 1.0, -1.0);
	VI.ForceI(pinsA, forcI, range);
	CHECK_EQUAL(true, VI.GetTransientEnable(pinsA));
	CHECK_EQUAL(VI_MEASURE_I, VI.GetTransientType(pinsA));
	CHECK_EQUAL(VI_TRANSIENT_TRIP_BOTH, VI.GetTransientMode(pinsA));
	CHECK_EQUAL(limits, VI.GetTransientHighLimit(pinsA));
	CHECK_EQUAL(-limits, VI.GetTransientLowLimit(pinsA));

	range = 0.0005;
	forcI = 0.0004;
	VI.SetMeasureIRange(pinsA, 0.05);
	VI.ForceI(pinsA, forcI , range);
	CHECK_EQUAL(true, VI.GetTransientEnable(pinsA));
	CHECK_EQUAL(VI_MEASURE_I, VI.GetTransientType(pinsA));
	CHECK_EQUAL(VI_TRANSIENT_TRIP_BOTH, VI.GetTransientMode(pinsA));
	CHECK_EQUAL(limits, VI.GetTransientHighLimit(pinsA));
	CHECK_EQUAL(-limits, VI.GetTransientLowLimit(pinsA));

	range = 5.0;
	forcI = 0.5;
	VI.SetClampsV(pinsA, 10.0, -10.0);
	VI.ForceI(pinsA, forcI , range);
	CHECK_EQUAL(true, VI.GetTransientEnable(pinsA));
	CHECK_EQUAL(VI_MEASURE_I, VI.GetTransientType(pinsA));
	CHECK_EQUAL(VI_TRANSIENT_TRIP_BOTH, VI.GetTransientMode(pinsA));
	CHECK_EQUAL(limits, VI.GetTransientHighLimit(pinsA));
	CHECK_EQUAL(-limits, VI.GetTransientLowLimit(pinsA));

	range = 0.00005;
	forcI = 0.00004;
	VI.SetClampsV(pinsA, 1.0, -1.0);
	VI.ForceI(pinsA, forcI , range);
	CHECK_EQUAL(true, VI.GetTransientEnable(pinsA));
	CHECK_EQUAL(VI_MEASURE_I, VI.GetTransientType(pinsA));
	CHECK_EQUAL(VI_TRANSIENT_TRIP_BOTH, VI.GetTransientMode(pinsA));
	CHECK_EQUAL(limits, VI.GetTransientHighLimit(pinsA));
	CHECK_EQUAL(-limits, VI.GetTransientLowLimit(pinsA));

	VI.DisableTransientDetect(pinsA);
	range = 0.005;
	forcI = 0.004;
	VI.Force (pinsA, VI_FORCE_I, forcI, range, 1.0, -1.0);
	CHECK_EQUAL(false, VI.GetTransientEnable(pinsA));
	CHECK_EQUAL(VI_MEASURE_I, VI.GetTransientType(pinsA));
	CHECK_EQUAL(VI_TRANSIENT_TRIP_BOTH, VI.GetTransientMode(pinsA));
	CHECK_EQUAL(limits, VI.GetTransientHighLimit(pinsA));
	CHECK_EQUAL(-limits, VI.GetTransientLowLimit(pinsA));

	VI.EnableTransientDetect(pinsA);
	range = 0.5;
	forcI = 0.004;
	limits = 0.003;
	VI.SetTransientLimits(pinsA, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, limits, -limits);
	VI.SetMeasureIRange(pinsA, 0.00005);
	VI.Force (pinsA, VI_FORCE_I, forcI, range, 1.0, -1.0);
	CHECK_EQUAL(true, VI.GetTransientEnable(pinsA));
	CHECK_EQUAL(VI_MEASURE_I, VI.GetTransientType(pinsA));
	CHECK_EQUAL(VI_TRANSIENT_TRIP_BOTH, VI.GetTransientMode(pinsA));
	CHECK_EQUAL(limits, VI.GetTransientHighLimit(pinsA));
	CHECK_EQUAL(-limits, VI.GetTransientLowLimit(pinsA));

	range = 0.000005;
	forcI = 0.000004;
	VI.ForceI(pinsA, forcI);
	CHECK_EQUAL(true, VI.GetTransientEnable(pinsA));
	CHECK_EQUAL(VI_MEASURE_I, VI.GetTransientType(pinsA));
	CHECK_EQUAL(VI_TRANSIENT_TRIP_BOTH, VI.GetTransientMode(pinsA));
	CHECK_EQUAL(limits, VI.GetTransientHighLimit(pinsA));
	CHECK_EQUAL(-limits, VI.GetTransientLowLimit(pinsA));

	range = 0.05;
	forcI = 0.04;
	VI.ForceI(pinsA, forcI , range);
	VI.SetMeasureIRange(pinsA, range);
	CHECK_EQUAL(true, VI.GetTransientEnable(pinsA));
	CHECK_EQUAL(VI_MEASURE_I, VI.GetTransientType(pinsA));
	CHECK_EQUAL(VI_TRANSIENT_TRIP_BOTH, VI.GetTransientMode(pinsA));
	CHECK_EQUAL(limits, VI.GetTransientHighLimit(pinsA));
	CHECK_EQUAL(-limits, VI.GetTransientLowLimit(pinsA));

//*************************************************

	pvalues = TD_VTest_Values;
	VIMode = VI_MEASURE_V;

	for (int i = 0; i < 2; i++)
	{
		Init_TD_test_values(pvalues, a_hlim, a_llim,
							a_force, a_force_hlim, a_force_llim, a_force_range,
							a_high_clamp, a_low_clamp, a_meas_range,
							a_rail_min, a_rail_max);

		VI.SetTransientLimits(pins, VIMode, VI_TRANSIENT_TRIP_BOTH, a_hlim, a_llim);
		CHECK_EQUAL(true, VI.GetTransientEnable(pins));
		CHECK_EQUAL(VIMode, VI.GetTransientType(pins));
		CHECK_EQUAL(VI_TRANSIENT_TRIP_BOTH, VI.GetTransientMode(pins));
		CHECK_EQUAL(a_hlim, VI.GetTransientHighLimit(pins));
		CHECK_EQUAL(a_llim, VI.GetTransientLowLimit(pins));
		if (VIMode == VI_MEASURE_V)
		{
			pvalues = TD_ITest_Values;
			VIMode = VI_MEASURE_I;
		}
	}

	VI.DisableTransientDetect(pins);
	CHECK_EQUAL(false, VI.GetTransientEnable(pins));

	//===========================================
	// Voltage Checking Test
	//===========================================
	printf("\n  --- Voltage Checking Test ---\n");

	VI.ForceV(pins,0 V);
	VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
	VI.Gate(pins, VI_GATE_ON);
	VI.SetRailsV(pins, 25.0, -25.0, VI_RAILS_BALANCED);
	TIME.Wait(15 msec);

	pvalues = TD_VTest_Values;
	p_end = pvalues + sizeof(TD_VTest_Values) / sizeof(TD_VTest_Values[0]);
	bool check_alarm_reset = false;

	while (pvalues < p_end)
	{
		Init_TD_test_values(pvalues, a_hlim, a_llim,
							a_force, a_force_hlim, a_force_llim, a_force_range,
							a_high_clamp, a_low_clamp, a_meas_range,
							a_rail_min, a_rail_max);

		VI.SetRailsV(pins, a_rail_max, a_rail_min);
		TIME.Wait(15 msec);
		VI.ReadAlarms(pins);
		VI.SetMeasureIRange(pins, a_meas_range);
		VI.SetClampsI(pins, a_high_clamp, a_low_clamp);
		VI.ForceV(pins, a_force, a_force_range);
		TIME.Wait(10 msec);

		VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, a_hlim, a_llim);
		TIME.Wait(10 msec);
		CHECK_EQUAL(VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pins, 0)));

		VI.ForceV(pins, a_force_hlim, a_force_range);
		TIME.Wait(10 msec);
		if ( ! isSim())
			CHECK_EQUAL(VI_ALARM_TRANSIENT_HIGHLIMIT, ALARM_MASK & (VI.ReadAlarms(pins, 0)));
		VI.ForceV(pins, a_force_llim, a_force_range);
		TIME.Wait(10 msec);
		if ( ! isSim())
			CHECK_EQUAL((VI_ALARM_TRANSIENT_HIGHLIMIT + VI_ALARM_TRANSIENT_LOWLIMIT), ALARM_MASK & (VI.ReadAlarms(pins, 0)));

		if ( ! check_alarm_reset && ! isSim())
		{
			VI.ForceV(pins, a_force, a_force_range);
			TIME.Wait(10 msec);
			VI.ReadAlarms(pins, VI_ALARM_TRANSIENT_HIGHLIMIT);
//			CHECK_EQUAL(VI_ALARM_TRANSIENT_LOWLIMIT, ALARM_MASK & (VI.ReadAlarms(pins, 0)));
//			VI.ReadAlarms(pins, VI_ALARM_TRANSIENT_LOWLIMIT);
			CHECK_EQUAL(VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pins, 0)));
			check_alarm_reset = true;
		}
		VI.DisableTransientDetect(pins);
//		VI.Gate(pins, VI_GATE_OFF_LOZ);
	}

	VI.Disconnect(pins);
	VI.Gate(pins, VI_GATE_OFF_LOZ);
	TIME.Wait(5 msec);

	//===========================================
	// Current Checking Test
	//===========================================
	printf("\n  --- Current Checking Test\n");

	VI.ForceV(pins,0 V);
	VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
	VI.Gate(pins, VI_GATE_ON);
	VI.SetRailsV(pins, 25.0, -25.0, VI_RAILS_BALANCED);
	TIME.Wait(15 msec);

	pvalues = TD_ITest_Values;
	p_end = pvalues + sizeof(TD_ITest_Values) / sizeof(TD_ITest_Values[0]);

	while (pvalues < p_end)
	{
		Init_TD_test_values(pvalues, a_hlim, a_llim,
							a_force, a_force_hlim, a_force_llim, a_force_range,
							a_high_clamp, a_low_clamp, a_meas_range,
							a_rail_min, a_rail_max);

		VI.SetRailsV(pins, a_rail_max, a_rail_min);
		TIME.Wait(15 msec);
		VI.ReadAlarms(pins);
		VI.SetMeasureVRange(pins, a_meas_range);
		VI.SetClampsV(pins, a_high_clamp, a_low_clamp);
		VI.ForceI(pins, a_force, a_force_range);
		TIME.Wait(10 msec);

		VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, a_hlim, a_llim);
		TIME.Wait(10 msec);
		CHECK_EQUAL(VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pins, 0)));

		VI.ForceI(pins, a_force_hlim, a_force_range);
		TIME.Wait(10 msec);
		if ( ! isSim())
			CHECK_EQUAL(VI_ALARM_TRANSIENT_HIGHLIMIT, ALARM_MASK & (VI.ReadAlarms(pins, 0)));
		VI.ForceI(pins, a_force_llim, a_force_range);
		TIME.Wait(10 msec);
		if ( ! isSim())
			CHECK_EQUAL((VI_ALARM_TRANSIENT_HIGHLIMIT + VI_ALARM_TRANSIENT_LOWLIMIT), ALARM_MASK & (VI.ReadAlarms(pins, 0)));
		VI.DisableTransientDetect(pins);
	}

	VI.Disconnect(pins);
	VI.Gate(pins, VI_GATE_OFF_LOZ);
	TIME.Wait(5 msec);

	//***********************************************************
	printf("\n     --- Check for false transient alarms\n");

	VI.ReadAlarms(pinsA);
	VI.ForceV(pinsA,0 V);
	VI.Connect(pinsA, VI_TO_DUT, VI_MODE_REMOTE);
	VI.Gate(pinsA, VI_GATE_ON);
	VI.SetRailsV(pinsA, 25.0, -25.0, VI_RAILS_BALANCED);

	limits = 0.003;
	range = 0.005;
	forcI = 0.0;
	VI.SetMeasureVRange(pinsA, 5.0);
	VI.SetClampsV(pinsA, 1.0, -1.0);
	VI.ForceI(pinsA, forcI, range);
	VI.SetMeasureIRange(pinsA, range);
	VI.SetTransientLimits(pinsA, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, limits, -limits);
	CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pinsA, 0)));

	printf("        --- Range = 50mA,  Alarm_NONE\n");
	range = 0.05;
	forcI = 0.001;
	VI.ForceI(pinsA, forcI, range);
	VI.SetMeasureIRange(pinsA, range);
	TIME.Wait(10 msec);
	CHECK_EQUAL(true, VI.GetTransientEnable(pinsA));
	if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
		CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pinsA, 0)));
	VI.ForceI(pinsA, -forcI, range);
	TIME.Wait(10 msec);
	if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
		CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pinsA, 0)));

	limits = 0.03;
	VI.SetTransientLimits(pinsA, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, limits, -limits);

	printf("        --- Range = 5mA,   Alarm_NONE\n");
	range = 0.005;
	forcI = 0.004;
	VI.ForceI(pinsA, forcI, range);
	TIME.Wait(10 msec);
	CHECK_EQUAL(true, VI.GetTransientEnable(pinsA));
	if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
		CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pinsA, 0)));
	VI.ForceI(pinsA, -forcI, range);
	if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
		CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pinsA, 0)));

	printf("        --- Range = 50mA,  Alarm_NONE\n");
	range = 0.05;
	forcI = 0.01;
	VI.ForceI(pinsA, forcI, range);
	VI.SetMeasureIRange(pinsA, range);
	TIME.Wait(10 msec);
	CHECK_EQUAL(true, VI.GetTransientEnable(pinsA));
	CHECK_EQUAL(VI_MEASURE_I, VI.GetTransientType(pinsA));
	CHECK_EQUAL(VI_TRANSIENT_TRIP_BOTH, VI.GetTransientMode(pinsA));
	CHECK_EQUAL(limits, VI.GetTransientHighLimit(pinsA));
	CHECK_EQUAL(-limits, VI.GetTransientLowLimit(pinsA));
	if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
		CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pinsA, 0)));
	VI.ForceI(pinsA, -forcI, range);
	TIME.Wait(10 msec);
	if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
		CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pinsA, 0)));

	printf("        --- Range = 500uA, Alarm_NONE\n");
	range = 0.0005;
	forcI = 0.0003;
	VI.ForceI(pinsA, forcI, range);
	VI.SetMeasureIRange(pinsA, range);
	CHECK_EQUAL(true, VI.GetTransientEnable(pinsA));
	if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
		CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pinsA, 0)));
	VI.ForceI(pinsA, -forcI, range);
	if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
		CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pinsA, 0)));

	printf("        --- Range = 50uA,  Alarm_NONE\n");
	range = 0.00005;
	forcI = 0.00003;
	VI.ForceI(pinsA, forcI, range);
	VI.SetMeasureIRange(pinsA, range);
	CHECK_EQUAL(true, VI.GetTransientEnable(pinsA));
	if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
		CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pinsA, 0)));
	VI.ForceI(pinsA, -forcI, range);
	if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
		CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pinsA, 0)));

	printf("        --- Range = 5uA,   Alarm_NONE\n");
	range = 0.000005;
	forcI = 0.000004;
	VI.ForceI(pinsA, forcI, range);
	VI.SetMeasureIRange(pinsA, range);
	CHECK_EQUAL(true, VI.GetTransientEnable(pinsA));
	if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
		CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pinsA, 0)));
	VI.ForceI(pinsA, -forcI, range);
	if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
		CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pinsA, 0)));

	printf("        --- Range = 50uA,  Alarm_NONE\n");
	range = 0.00005;
	forcI = 0.00002;
	VI.ForceI(pinsA, forcI, range);
	VI.SetMeasureIRange(pinsA, range);
	CHECK_EQUAL(true, VI.GetTransientEnable(pinsA));
	if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
		CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pinsA, 0)));
	VI.ForceI(pinsA, -forcI, range);
	if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
		CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pinsA, 0)));

	printf("        --- Range = 500uA, Alarm_NONE\n");
	range = 0.0005;
	forcI = 0.0004;
	VI.ForceI(pinsA, forcI, range);
	VI.SetMeasureIRange(pinsA, range);
	CHECK_EQUAL(true, VI.GetTransientEnable(pinsA));
	if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
		CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pinsA, 0)));
	VI.ForceI(pinsA, -forcI, range);
	if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
		CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pinsA, 0)));

	printf("        --- Range = 5mA,   Alarm_NONE\n");
	range = 0.005;
	forcI = 0.003;
	VI.ForceI(pinsA, forcI, range);
	CHECK_EQUAL(true, VI.GetTransientEnable(pinsA));
	if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
		CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pinsA, 0)));
	VI.ForceI(pinsA, -forcI, range);
	if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
		CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pinsA, 0)));

	//	printf("        --- Range = 500mA, Alarm_HLim - Alarm_LoLim\n");
	printf("        --- Range = 500mA, Alarm_NONE\n");
	range = 0.5;
	forcI = 0.01; // 0.005
	VI.ForceI(pinsA, forcI, range);
	VI.SetMeasureIRange(pinsA, range);
	TIME.Wait(10 msec);
	CHECK_EQUAL(true, VI.GetTransientEnable(pinsA));
	CHECK_EQUAL(VI_MEASURE_I, VI.GetTransientType(pinsA));
	CHECK_EQUAL(VI_TRANSIENT_TRIP_BOTH, VI.GetTransientMode(pinsA));
	CHECK_EQUAL(limits, VI.GetTransientHighLimit(pinsA));
	CHECK_EQUAL(-limits, VI.GetTransientLowLimit(pinsA));
	if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
		CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pinsA, 0)));
	VI.ForceI(pinsA, -forcI, range);
	TIME.Wait(10 msec);
	if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
		CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pinsA, 0)));

	printf("        --- Range = 50mA,  Alarm_NONE\n");
	range = 0.05;
	forcI = 0.01;
	VI.ForceI(pinsA, forcI, range);
	VI.SetMeasureIRange(pinsA, range);
	TIME.Wait(10 msec);
	CHECK_EQUAL(true, VI.GetTransientEnable(pinsA));
	CHECK_EQUAL(VI_MEASURE_I, VI.GetTransientType(pinsA));
	CHECK_EQUAL(VI_TRANSIENT_TRIP_BOTH, VI.GetTransientMode(pinsA));
	CHECK_EQUAL(limits, VI.GetTransientHighLimit(pinsA));
	CHECK_EQUAL(-limits, VI.GetTransientLowLimit(pinsA));
	if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
		CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pinsA, 0)));
	VI.ForceI(pinsA, -forcI, range);
	TIME.Wait(10 msec);
	if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
		CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pinsA, 0)));

	printf("        --- Range = 5A,    Alarm_NONE\n");
	range = 5.0;
	forcI = 0.01; // 0.005
	VI.SetMeasureVRange(pinsA, 5.0);
	VI.SetClampsV(pinsA, 1.0, -1.0);
	VI.ForceI(pinsA, forcI, range);
	VI.SetMeasureIRange(pinsA, range);
	TIME.Wait(10 msec);
	CHECK_EQUAL(true, VI.GetTransientEnable(pinsA));
	if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
		CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pinsA, 0)));
	VI.ForceI(pinsA, -forcI, range);
	TIME.Wait(10 msec);
	if (!UTL_DRIVER_MANAGER::GetDriverManager()->isSimulator())
		CHECK_EQUAL(UTL::VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pinsA, 0)));

//cout << "HiLimits = " << VI.GetTransientHighLimit(pinsA) << "   LoLimits = " << VI.GetTransientLowLimit(pinsA) << endl;
//    VI.ReadAlarms(pinsA,(VI_ALARM_TRANSIENT_HIGHLIMIT + VI_ALARM_TRANSIENT_LOWLIMIT));

	VI.DisableTransientDetect(pinsA);
	VI.Gate(pinsA, VI_GATE_OFF_LOZ);
	TIME.Wait(5 msec);
	VI.Disconnect(pinsA);
	TIME.Wait(2 msec);

	cout << endl;
} // if PHX
} // end of TEST(TransientDetect)

// Test of Transient Detect (only for QFVIx)
TEST(TransientDetectMT)
{
    if ( ! isSim())
		return;

if (isQFVIx())  //
{
	if ( ! LtxSoftwareUnitTest )
		return;

	const int ALARM_MASK (VI_ALARM_TRANSIENT_HIGHLIMIT + VI_ALARM_TRANSIENT_LOWLIMIT);

	printf("\n--- Transient Detect MT ---\n");

	PinML pins("qfviMtHFPins");
	int num_pins = pins.GetNumPins();
	const TD_test_values *pvalues;
	const TD_test_values *p_end;
	VIMeasureTypeS VIMode;
	VITransientStatusS LimMode;

	FloatM1D a_hlim 		(num_pins, 0); // high limit for Transient Detect (voltage or current)
	FloatM1D a_llim 		(num_pins, 0); // low limit for Transient Detect (voltage or current)
	FloatM1D a_force 		(num_pins, 0); // force voltage
	FloatM1D a_force_hlim 	(num_pins, 0); // force voltage for exceeding high limit
	FloatM1D a_force_llim 	(num_pins, 0); // force voltage for exceeding low limit
	FloatM1D a_force_range	(num_pins, 0); // voltage force range
	FloatM1D a_high_clamp 	(num_pins, 0); // current high clamp
	FloatM1D a_low_clamp	(num_pins, 0); // current low clamp
	FloatM1D a_meas_range 	(num_pins, 0); // current measure range
	FloatM1D a_rail_min 	(num_pins, 0); // rail minimum voltage
	FloatM1D a_rail_max 	(num_pins, 0); // rail maximum voltage

//	printf("\n Transient Detect Test...\n");
    VI.Initialize(pins);
	VI.SetBandwidthV(pins, VI_COMP_MIN_OVERSHOOT, 1);
	VI.SetBandwidth(pins, 5000);
	VI.SetBandwidthFactors(pins, UTL_VOID, UTL_VOID, 0);
    VI.SetTimeout(1.0);

    //===========================================
    // Functional Test
    //===========================================
	printf("\n  --- Functional Test ---\n");

	VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, 10.0, -10.0);
	CHECK_EQUAL(true, VI.GetTransientEnable(pins));
	CHECK_EQUAL(VI_MEASURE_V, VI.GetTransientType(pins));
	CHECK_EQUAL(VI_TRANSIENT_TRIP_BOTH, VI.GetTransientMode(pins));
	CHECK_EQUAL(10.0, VI.GetTransientHighLimit(pins));
	CHECK_EQUAL(-10.0, VI.GetTransientLowLimit(pins));

	VI.DisableTransientDetect(pins);
	CHECK_EQUAL(false, VI.GetTransientEnable(pins));

	VI.EnableTransientDetect(pins);
	CHECK_EQUAL(true, VI.GetTransientEnable(pins));

	VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, QFVI_MAX_VOLTAGE, QFVI_MIN_VOLTAGE);
	CHECK_EQUAL(true, VI.GetTransientEnable(pins));
	CHECK_EQUAL(VI_MEASURE_V, VI.GetTransientType(pins));
	CHECK_EQUAL(VI_TRANSIENT_TRIP_BOTH, VI.GetTransientMode(pins));
	CHECK_EQUAL(QFVI_MAX_VOLTAGE, VI.GetTransientHighLimit(pins));
	CHECK_EQUAL(QFVI_MIN_VOLTAGE, VI.GetTransientLowLimit(pins));

	VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, QFVI_MAX_CURRENT, QFVI_MIN_CURRENT);
	CHECK_EQUAL(true, VI.GetTransientEnable(pins));
	CHECK_EQUAL(VI_MEASURE_I, VI.GetTransientType(pins));
	CHECK_EQUAL(VI_TRANSIENT_TRIP_BOTH, VI.GetTransientMode(pins));
	CHECK_EQUAL(QFVI_MAX_CURRENT, VI.GetTransientHighLimit(pins));
	CHECK_EQUAL(QFVI_MIN_CURRENT, VI.GetTransientLowLimit(pins));

	VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_HIGH, 10.0, 20.0);
	CHECK_EQUAL(true, VI.GetTransientEnable(pins));
	CHECK_EQUAL(VI_MEASURE_V, VI.GetTransientType(pins));
	CHECK_EQUAL(VI_TRANSIENT_TRIP_HIGH, VI.GetTransientMode(pins));
	CHECK_EQUAL(10.0, VI.GetTransientHighLimit(pins));
	CHECK_EQUAL(QFVI_MIN_VOLTAGE, VI.GetTransientLowLimit(pins));

	VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_HIGH, 1.0, 2.0);
	CHECK_EQUAL(true, VI.GetTransientEnable(pins));
	CHECK_EQUAL(VI_MEASURE_I, VI.GetTransientType(pins));
	CHECK_EQUAL(VI_TRANSIENT_TRIP_HIGH, VI.GetTransientMode(pins));
	CHECK_EQUAL(1.0, VI.GetTransientHighLimit(pins));
	CHECK_EQUAL(QFVI_MIN_CURRENT, VI.GetTransientLowLimit(pins));

	VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_LOW, -20.0, -10.0);
	CHECK_EQUAL(true, VI.GetTransientEnable(pins));
	CHECK_EQUAL(VI_MEASURE_V, VI.GetTransientType(pins));
	CHECK_EQUAL(VI_TRANSIENT_TRIP_LOW, VI.GetTransientMode(pins));
	CHECK_EQUAL(QFVI_MAX_VOLTAGE, VI.GetTransientHighLimit(pins));
	CHECK_EQUAL(-10.0, VI.GetTransientLowLimit(pins));

	VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_LOW, -2.0, -1.0);
	CHECK_EQUAL(true, VI.GetTransientEnable(pins));
	CHECK_EQUAL(VI_MEASURE_I, VI.GetTransientType(pins));
	CHECK_EQUAL(VI_TRANSIENT_TRIP_LOW, VI.GetTransientMode(pins));
	CHECK_EQUAL(QFVI_MAX_CURRENT, VI.GetTransientHighLimit(pins));
	CHECK_EQUAL(-1.0, VI.GetTransientLowLimit(pins));

	VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_NONE, 0.0, 0.0);
	CHECK_EQUAL(false, VI.GetTransientEnable(pins));
	CHECK_EQUAL(VI_MEASURE_V, VI.GetTransientType(pins));
	CHECK_EQUAL(VI_TRANSIENT_TRIP_NONE, VI.GetTransientMode(pins));
	CHECK_EQUAL(QFVI_MAX_VOLTAGE, VI.GetTransientHighLimit(pins));
	CHECK_EQUAL(QFVI_MIN_VOLTAGE, VI.GetTransientLowLimit(pins));

	VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_NONE, 0.0, 0.0);
	CHECK_EQUAL(false, VI.GetTransientEnable(pins));
	CHECK_EQUAL(VI_MEASURE_I, VI.GetTransientType(pins));
	CHECK_EQUAL(VI_TRANSIENT_TRIP_NONE, VI.GetTransientMode(pins));
	CHECK_EQUAL(QFVI_MAX_CURRENT, VI.GetTransientHighLimit(pins));
	CHECK_EQUAL(QFVI_MIN_CURRENT, VI.GetTransientLowLimit(pins));

	pvalues = TD_VTest_Values;
	VIMode = VI_MEASURE_V;

	for (int i = 0; i < 2; i++)
	{
		Init_TD_test_values(pvalues, a_hlim, a_llim,
							a_force, a_force_hlim, a_force_llim, a_force_range,
							a_high_clamp, a_low_clamp, a_meas_range,
							a_rail_min, a_rail_max);

		VI.SetTransientLimits(pins, VIMode, VI_TRANSIENT_TRIP_BOTH, a_hlim, a_llim);
		CHECK_EQUAL(true, VI.GetTransientEnable(pins));
		CHECK_EQUAL(VIMode, VI.GetTransientType(pins));
		CHECK_EQUAL(VI_TRANSIENT_TRIP_BOTH, VI.GetTransientMode(pins));
		CHECK_EQUAL(a_hlim, VI.GetTransientHighLimit(pins));
		CHECK_EQUAL(a_llim, VI.GetTransientLowLimit(pins));
		if (VIMode == VI_MEASURE_V)
		{
			pvalues = TD_ITest_Values;
			VIMode = VI_MEASURE_I;
		}
	}

	VI.DisableTransientDetect(pins);
	CHECK_EQUAL(false, VI.GetTransientEnable(pins));

	//===========================================
    // Voltage Checking Test
    //===========================================
	printf("\n  --- Voltage Checking Test ---\n");

	VI.ForceV(pins,0 V);
	VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
	VI.Gate(pins, VI_GATE_ON);
	TIME.Wait(5 msec);
	VI.SetRailsV(pins, 25.0, -25.0, VI_RAILS_BALANCED);

	pvalues = TD_VTest_Values;
	p_end = pvalues + sizeof(TD_VTest_Values) / sizeof(TD_VTest_Values[0]);
	bool check_alarm_reset = false;

	while (pvalues < p_end)
	{
		Init_TD_test_values(pvalues, a_hlim, a_llim,
							a_force, a_force_hlim, a_force_llim, a_force_range,
							a_high_clamp, a_low_clamp, a_meas_range,
							a_rail_min, a_rail_max);

		VI.SetRailsV(pins, a_rail_max, a_rail_min);
		TIME.Wait(5 msec);
	    VI.ReadAlarms(pins);
		VI.SetMeasureIRange(pins, a_meas_range);
		VI.SetClampsI(pins, a_high_clamp, a_low_clamp);
		VI.ForceV(pins, a_force, a_force_range);
		TIME.Wait(0.1 msec);

		VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_BOTH, a_hlim, a_llim);
		TIME.Wait(0.1 msec);
		CHECK_EQUAL(VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pins, 0)));

		VI.ForceV(pins, a_force_hlim, a_force_range);
		TIME.Wait(0.1 msec);
		if ( ! isSim())
			CHECK_EQUAL(VI_ALARM_TRANSIENT_HIGHLIMIT, ALARM_MASK & (VI.ReadAlarms(pins, 0)));
		VI.ForceV(pins, a_force_llim, a_force_range);
		TIME.Wait(0.1 msec);
		if ( ! isSim())
			CHECK_EQUAL((VI_ALARM_TRANSIENT_HIGHLIMIT + VI_ALARM_TRANSIENT_LOWLIMIT), ALARM_MASK & (VI.ReadAlarms(pins, 0)));

		if ( ! check_alarm_reset && ! isSim())
		{
			VI.ForceV(pins, a_force, a_force_range);
			TIME.Wait(0.1 msec);
		    VI.ReadAlarms(pins, VI_ALARM_TRANSIENT_HIGHLIMIT);
			CHECK_EQUAL(VI_ALARM_TRANSIENT_LOWLIMIT, ALARM_MASK & (VI.ReadAlarms(pins, 0)));
		    VI.ReadAlarms(pins, VI_ALARM_TRANSIENT_LOWLIMIT);
			CHECK_EQUAL(VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pins, 0)));
			check_alarm_reset = true;
		}
		VI.DisableTransientDetect(pins);
	}

	VI.Disconnect(pins);
	VI.Gate(pins, VI_GATE_OFF_LOZ);
	TIME.Wait(5 msec);

	//===========================================
    // Current Checking Test
    //===========================================
	printf("\n  --- Current Checking Test ---\n");

	VI.ForceV(pins,0 V);
	VI.Connect(pins, VI_TO_DUT, VI_MODE_REMOTE);
	VI.Gate(pins, VI_GATE_ON);
	TIME.Wait(5 msec);
	VI.SetRailsV(pins, 25.0, -25.0, VI_RAILS_BALANCED);

	pvalues = TD_ITest_Values;
	p_end = pvalues + sizeof(TD_ITest_Values) / sizeof(TD_ITest_Values[0]);

	while (pvalues < p_end)
	{
		Init_TD_test_values(pvalues, a_hlim, a_llim,
							a_force, a_force_hlim, a_force_llim, a_force_range,
							a_high_clamp, a_low_clamp, a_meas_range,
							a_rail_min, a_rail_max);

		VI.SetRailsV(pins, a_rail_max, a_rail_min);
		TIME.Wait(5 msec);
	    VI.ReadAlarms(pins);
	    VI.SetMeasureVRange(pins, a_meas_range);
//		VI.SetClampsV(pins, a_high_clamp, a_low_clamp);
		VI.ForceI(pins, a_force, a_force_range);
		TIME.Wait(0.1 msec);

		VI.SetTransientLimits(pins, VI_MEASURE_I, VI_TRANSIENT_TRIP_BOTH, a_hlim, a_llim);
		TIME.Wait(0.1 msec);
		CHECK_EQUAL(VI_ALARM_NONE, ALARM_MASK & (VI.ReadAlarms(pins, 0)));

		VI.ForceI(pins, a_force_hlim, a_force_range);
		TIME.Wait(0.1 msec);
		if ( ! isSim())
			CHECK_EQUAL(VI_ALARM_TRANSIENT_HIGHLIMIT, ALARM_MASK & (VI.ReadAlarms(pins, 0)));
		VI.ForceI(pins, a_force_llim, a_force_range);
		TIME.Wait(0.1 msec);
		if ( ! isSim())
			CHECK_EQUAL((VI_ALARM_TRANSIENT_HIGHLIMIT + VI_ALARM_TRANSIENT_LOWLIMIT), ALARM_MASK & (VI.ReadAlarms(pins, 0)));
		VI.DisableTransientDetect(pins);
	}

	VI.Disconnect(pins);
	VI.Gate(pins, VI_GATE_OFF_LOZ);
	TIME.Wait(5 msec);

	cout << endl;
} // if PHX
} // end of TEST(TransientDetect)


TEST(SYSConnectQFVItoDVM)
{
	// run on tester
	if (isSim())
		return;

	printf ("\n  ---  VI connect to DVM using SYS.Connect API test...\n");

	PinML Pin1 ("pin1");
	CHECK(Pin1.Valid());

	PinM dvmPin ("dvmPin");
	CHECK(dvmPin.Valid());

	VIConnectPathM1D connect_path;
	VIConnectModeM1D connect_mode;
	FloatS forceVal;
	FloatM simVal, measuredVal;

	VI.Initialize (Pin1); // ??

	// making sure to disconnect from the DUT
	// do not want to fry anything out at DUT
	VI.Disconnect(Pin1);

	// Configure DMM
	DMM.Initialize    	  (dvmPin);
	DMM.SetMeasureMode    (dvmPin, DMM_MODE_MEASURE_V);
	DMM.SetMeasureSamples (dvmPin, 10);

	VI.SetClampsI (Pin1, 0.3, -0.3);
	VI.ForceV     (Pin1, 0.0, 5.0);
	VI.Gate       (Pin1, VI_GATE_ON);

	double testVal[] = { 5.0, 4.0, 3.0, 2.0, 0.31415926, 1.0 };

	Sites saved_sites = ActiveSites;
	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)
	{
		RunTime.SetActiveSites (*siter);

		// connect qfvi and dvm via cal bus
		SYS.Connect(Pin1, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL,
				  dvmPin, SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V);

		connect_path = VI.GetConnectPath (Pin1);
		CHECK_EQUAL(VI_TO_ABUS, connect_path);
		connect_mode = VI.GetConnectMode (Pin1);
		CHECK_EQUAL(VI_MODE_LOCAL, connect_mode);

		for (int idx = 0; idx < 6; idx++)
		{
			forceVal = testVal[idx];
			VI.ForceV (Pin1, forceVal, 5.0);
			TIME.Wait(0.01);
			simVal = forceVal;
			measuredVal = 0.0;

			// Measure with range 5.0V
			DMM.Measure (dvmPin, FloatS(5.0), FloatS(0.0001), measuredVal, simVal);
			CHECK_CLOSE (simVal, measuredVal, simVal*0.03);
		}

		SYS.Disconnect(Pin1, dvmPin);
		connect_path = VI.GetConnectPath (Pin1);
		CHECK_EQUAL(VI_DISCONNECTED, connect_path);
		connect_mode = VI.GetConnectDZMode (Pin1);
		CHECK_EQUAL(VI_MODE_REMOTE, connect_mode);

		TIME.Wait(0.01);

		// Measure after disconnect
//		DMM.Measure (dvmPin, FloatS(5.0), FloatS(0.0001), measuredVal, 0.0);
//		CHECK_CLOSE (0.0, measuredVal, 0.3);
	}
	RunTime.SetActiveSites (saved_sites);
	VI.Gate (Pin1, VI_GATE_OFF_LOZ);
}

TEST(CALBUSConnection)
{
	// run on tester
	if (isSim())
		return;
  if (isQFVIx())  //
  {

	printf ("\n---  Testing Calibration BUS connection...\n");

	PinM Pin1 ("pin1");
	PinM Pin2 ("pin2");
	PinM Pin3 ("pin3");
	PinM Pin4 ("pin4");

	PinML pinsA("qfvi_group_A");
	CHECK(Pin1.Valid());
	VI.Initialize(pinsA);

	// Setup source:
	PinML vsrcpins = ("pin1 + pin3");
	VI.ForceV (vsrcpins, 0 V);
	VI.SetBandwidth (vsrcpins, 5e3);
	VI.SetAmmeterCompensation (vsrcpins, false);

	VI.SetMeasureIRange (Pin1,  5 mA);
	VI.SetClampsI       (Pin1,  5 mA);
	VI.SetMeasureIRange (Pin3, 50 uA);
	VI.SetClampsI       (Pin3, 50 uA);
	VI.Gate             (vsrcpins, VI_GATE_ON);
	VI.ForceV           (Pin1,  5 V);

	PinML isrcpins = ("pin2 + pin4");
	VI.SetClampsV (isrcpins,  6 V, -2 V);
	VI.ForceI     (Pin2,  1 mA);
	VI.ForceI     (Pin4, 20 uA);
	VI.Gate       (isrcpins, VI_GATE_ON);

	Sites saved_sites = ActiveSites;
	for (SiteIter siter = saved_sites.Begin(); !siter.End(); ++siter)
	{
		RunTime.SetActiveSites (*siter);

		// Cal bus: pin to pin local
		SYS.Connect (Pin1, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL,
					 Pin2, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);
		TIME.Wait( 10 msec );

		VIConnectPathM connect_path = VI.GetConnectPath (Pin1);
		CHECK_EQUAL (VI_TO_ABUS, connect_path);
		VIConnectModeM connect_mode = VI.GetConnectMode (Pin1);
		CHECK_EQUAL (VI_MODE_LOCAL, connect_mode);

		connect_path = VI.GetConnectPath (Pin2);
		CHECK_EQUAL (VI_TO_ABUS, connect_path);
		connect_mode = VI.GetConnectMode (Pin2);
		CHECK_EQUAL (VI_MODE_LOCAL, connect_mode);

		// Do a measure:
		FloatM res;
		VI.StartMeasure (Pin1, VI_MEASURE_I, VI_MEASURE_AVERAGE, 5 mA, 1, 5.04 usec);
		VI.ReadMeasureAverage (Pin1, res, -1 mA);
		CHECK_CLOSE (-1 mA, res, 1 mA * ACC3);
//		IO.Print (IO.Stdout, "  I Exp: %10.6f A, Meas: %10.6f A\n", FloatS(-1 mA), res);

		SYS.Disconnect (Pin1, Pin2);
		connect_path = VI.GetConnectPath (Pin1);
		CHECK_EQUAL (UTL::VI_DISCONNECTED, connect_path);
		connect_path = VI.GetConnectPath (Pin2);
		CHECK_EQUAL (UTL::VI_DISCONNECTED, connect_path);
		VI.ClearMeasurements (Pin1); //~~~

		// Measure disconnected:
		VI.StartMeasure (Pin1, VI_MEASURE_I, VI_MEASURE_AVERAGE, 5 mA, 1, 5.04 usec);
		VI.ReadMeasureAverage (Pin1, res, 0 mA);
		CHECK_CLOSE (0 mA, res, 0.2 mA);
//		IO.Print (IO.Stdout, "  I Exp: %10.6f A, Meas: %10.6f A\n", FloatS(0 mA), res);

		VI.Gate (PinML(Pin1)+Pin2, VI_GATE_OFF_LOZ); // ??

		// ABUS bus: pin to pin local
		SYS.Connect (Pin3, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL,
					 Pin4, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);
		TIME.Wait( 5 msec );

		connect_path = VI.GetConnectPath (Pin3);
		CHECK_EQUAL (VI_TO_ABUS, connect_path);
		connect_mode = VI.GetConnectMode (Pin3);
		CHECK_EQUAL (VI_MODE_LOCAL, connect_mode);

		connect_path = VI.GetConnectPath (Pin4);
		CHECK_EQUAL (VI_TO_ABUS, connect_path);
		connect_mode = VI.GetConnectMode (Pin4);
		CHECK_EQUAL (VI_MODE_LOCAL, connect_mode);

		// Do a measure:
		VI.StartMeasure (Pin3, VI_MEASURE_I, VI_MEASURE_AVERAGE, 50 uA, 1, 5.04 usec);
		VI.ReadMeasureAverage (Pin3, res, -20 uA);
		CHECK_CLOSE (-20 uA, res, 20 uA * ACC4);
//		IO.Print (IO.Stdout, "  I Exp: %10.6f A, Meas: %10.6f A\n", FloatS(-20 uA), res);

		SYS.Disconnect (Pin3, Pin4);
		connect_path = VI.GetConnectPath (Pin3);
		CHECK_EQUAL (UTL::VI_DISCONNECTED, connect_path);
		connect_path = VI.GetConnectPath (Pin4);
		CHECK_EQUAL (UTL::VI_DISCONNECTED, connect_path);

		// Measure disconnected:
		VI.StartMeasure (Pin3, VI_MEASURE_I, VI_MEASURE_AVERAGE, 50 uA, 1, 5.04 usec);
		VI.ReadMeasureAverage (Pin3, res, 0 mA);
		CHECK_CLOSE (0 mA, res, 0.2 mA);
//		IO.Print (IO.Stdout, "  I Exp: %10.6f A, Meas: %10.6f A\n", FloatS(0 mA), res);
	}
	RunTime.SetActiveSites (saved_sites);
	VI.Gate (pinsA, VI_GATE_OFF_LOZ);

	cout << endl;
  }
}

// Test for the get connect path with single pin configuration.
TEST(SPR185274_Simple)
{
  if (!isQFVIx())
  {
    printf("\n   --- Skipping TEST(SPR185274_Simple) ---   \n");
    return;
  }

  printf("\n   --- Connection Path Simple Test ---   \n");

  PinML pin1All("allpathpins1");
  PinML pin1_A("pin_path_1_A_H+pin_path_1_A_L");

  VI.Connect(pin1_A, VI_TO_DUT, VI_MODE_REMOTE);
  CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(pin1_A));
  CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pin1All - pin1_A));
  VI.Disconnect(pin1_A);
  CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(pin1All));
}

// Test for the get connect path cross different port in different channel
TEST(SPR185274_Complex)
{
  if (!isQFVIx())
  {
    printf("\n   --- Skipping TEST(SPR185274_Complex) ---   \n");
    return;
  }

  printf("\n   --- Connection Path Complex Test ---   \n");

  struct ConnectPathTestStruct
  {
    const char* description;
    const PinML& viConnectPins;
    const PinML&  matrixConnectPins;
    const PinML&  matrixDisconnectPins;
    const PinML&  viDisconnectPins;
    const PinML&  connectedExpected;
    const PinML&  disconnectedExpected;
  };

  const PinML Pin1C("pin_path_1_C_H+pin_path_1_C_L");
  const PinML Pin1D("pin_path_1_D_H+pin_path_1_D_L");
  const PinML Pin3C("pin_path_3_C_H+pin_path_3_C_L");
  const PinML Pin3D("pin_path_3_D_H+pin_path_3_D_L");
  const PinML Pin1C3D("pin_path_1C3D_H+pin_path_1C3D_L");
  const PinML Ch1Ch3Pins("allpathpins1+allpathpins3");

  ConnectPathTestStruct testStruct[] =
  {
    // Description              VI.Connect          MATRIX.Connect      MATRIX.Disconnect       VI.Disconenct       Connected       Disconnected
    {"1.a Connect 1C,3D",       Pin1C+Pin3D,        "",                 "",                     "",                 Pin3D+Pin1C,    Ch1Ch3Pins-Pin1C-Pin3D},
    {"1.b Disconnect 1C,3D",    "",                 "",                 "",                     Pin1C+Pin3D,        "",             Ch1Ch3Pins            },
    {"2.a Connect 1C",          Pin1C,              "",                 "",                     "",                 Pin1C,          Ch1Ch3Pins-Pin1C      },
    {"2.b Connect 1D",          Pin1D,              "",                 "",                     "",                 Pin1D,          Ch1Ch3Pins-Pin1D      },
    {"2.c Disconnect 1C",       "",                 "",                 "",                     Pin1C,              "",             Ch1Ch3Pins            },
    {"3.a Connect 1C,3D",       Pin1C+Pin3D,        "",                 "",                     "",                 Pin3D+Pin1C,    Ch1Ch3Pins-Pin3D-Pin1C},
    {"3.b Connect 1D",          Pin1D,              "",                 "",                     "",                 Pin1D+Pin3D,    Ch1Ch3Pins-Pin3D-Pin1D},
    {"3.c Disconnect 1D,3D",    "",                 "",                 "",                     Pin1D+Pin3D,        "",             Ch1Ch3Pins            },
    {"4.a Connect 1D,3D",       Pin1D+Pin3D,        "",                 "",                     "",                 Pin3D+Pin1D,    Ch1Ch3Pins-Pin1D-Pin3D},
    {"4.b Matrix disconnect 1D","",                 "",                 Pin1D,                  "",                 Pin3D,          Ch1Ch3Pins-Pin3D      },
    {"4.c Matrix connect 3C",   "",                 Pin3C,              "",                     "",                 Pin3C+Pin3D,    Ch1Ch3Pins-Pin3C-Pin3D},
    {"4.d Disconnect 3C",       "",                 "",                 "",                     Pin3C,              "",             Ch1Ch3Pins            },
    {"5.a Connect 1C3D",        Pin1C3D,            "",                 "",                     "",                 Pin1C3D,        Ch1Ch3Pins-Pin1C-Pin3D},
    {"5.b Disconnect 1C3D",     "",                 "",                 "",                     Pin1C3D,            "",             Ch1Ch3Pins            },
  };

  for (int idx = 0; idx < (sizeof(testStruct) / sizeof(ConnectPathTestStruct)); ++idx)
  {
    printf("\n   ====== ");
    printf(testStruct[idx].description);
    printf(" ======\n");

    VI.Connect(testStruct[idx].viConnectPins, VI_TO_DUT, VI_MODE_REMOTE);
    MATRIX.Connect(testStruct[idx].matrixConnectPins);
    MATRIX.Disconnect(testStruct[idx].matrixDisconnectPins);
    VI.Disconnect(testStruct[idx].viDisconnectPins);

    CHECK_EQUAL(VI_TO_DUT, VI.GetConnectPath(testStruct[idx].connectedExpected));
    CHECK_EQUAL(VI_DISCONNECTED, VI.GetConnectPath(testStruct[idx].disconnectedExpected));
  }

  printf("\n   ====== 6. Disconnect pin1C and pin3C with instrToMatrix as true. ======\n");
  VI.Connect(Pin1C + Pin3C, VI_TO_DUT, VI_MODE_REMOTE);
  VI.Connect(Pin1D, VI_TO_DUT, VI_MODE_REMOTE);
  VI.Disconnect(Pin1C, true);
  VI.Disconnect(Pin3C, true);
  CHECK_EQUAL(CONNECT_OFF, MATRIX.GetConnectState(Pin1C));
  CHECK_EQUAL(CONNECT_ON, MATRIX.GetConnectState(Pin1D + Pin3C));
  MATRIX.Disconnect(Pin1D + Pin3C);
  CHECK_EQUAL(CONNECT_OFF, MATRIX.GetConnectState(Pin1D + Pin3C));
}

TEST(SPR188025)
{
  // disabled this test since the rail switching timing may be affected by CPU loading and scheduling and causes intermittent failure
  if (true) {
    printf("\n--- Skipping TEST(SPR188025) ---   \n");
    return;
  }

  if (!isQFVIx()) {
    printf("\n--- Skipping TEST(SPR188025) ---   \n");
    return;
  }
  if (!isSim()) {
    printf("\n--- Skipping TEST(SPR188025) ---   \n");
    return;
  }

  // SPR188025 describes an diodes overheating issue on FPVIx,
  // root cause is found that each rail switching causes extra energy on diodes,
  // if accumulated energy is larger than threshold the diodes will be burned out.
  // To avoid burning diodes issue, we have to perform forced wait delay long enough for current switch to not go over threshold.
  //
  // The tests:
  // 1. Overheat test, do enough rail switchings to trigger driver forced delay,
  //    if driver forced delay is triggered, rail switching takes much longer time (extra wait to cooling down diode).
  // 2. Not-overheat test, do rail switchings, when accumulated energy is going to over diodes threshold, do manual wait before
  //    rail switching to avoid driver forced delay so that rail switching not take longer time.
  printf("\n--- Switching Rails Cooling Down Delay Test (New) ---   \n");

  PinML pins("pin1");
  const unsigned numPins(pins.GetNumPins());
  const bool isDebug(false); // true: show debugging message, false: not show debugging message (default).

  // 2 rail switching cases, (B for balanced, P for positive, N for negative)
  //   1. ENERGY_BALANCED, create 0.128 joules to diodes
  //      B to P
  //      B to N
  //      P to B
  //      N to B
  //   2. ENERGY_POS_NEG, create 0.328 joules to diodes
  //      P to N
  //      N to P
  constexpr double ENERGY_COOLING_RATE(3.0); // in [W]atts or [J]oules/[s]econd
  constexpr double ENERGY_LIMITATION(5.0);   // in J, A maximum amount of energy allowed to be in the Zener(s) at any given time.
  constexpr double US_TIME_RESET(ENERGY_LIMITATION / ENERGY_COOLING_RATE * 1.0e6); // required time (us) to wait for diode cooling down from energy threshold to zero (the longest waiting time)
  constexpr unsigned NUM_RUNS(50); // enough rail switchings to trigger driver forced delay
  constexpr unsigned NUM_TRY(3); // how many tries to trigger driver forced delay
  constexpr int SLOW_SCALE(500); // ratio between normal and slow execution time
  constexpr double SLOW_SCALE_TOLERANCE(0.05); // after manual wait, rail switching time is expected to reduced obviously compared to slow execution time

  struct ExecutionTime { // keep beginning and ending time tags for each stable runs
    Cosmos::CpuTickTime begin;
    Cosmos::CpuTickTime end;

    double diff() const { return end.time(begin); } // return second difference between begin to end
  };

  // execute and save timestamp before/after VI.SetRailsV()
  auto runSetRailsV = [] (const PinML &pins, const FloatM1D &vMax, const FloatM1D &vMin, const VIRailsModeM1D &mode, ExecutionTime &time) {
    time.begin.tag();
    VI.SetRailsV(pins, vMax, vMin, mode);
    time.end.tag();
  };

  // prepared variable to avoid copy constructer invocation
  const VIRailsModeM1D modeBalanced(numPins, VI_RAILS_BALANCED);
  const VIRailsModeM1D modePositive(numPins, VI_RAILS_POSITIVE);
  const VIRailsModeM1D modeNegative(numPins, VI_RAILS_NEGATIVE);
  const FloatM1D vBalancedMax2 (numPins,   2.0);
  const FloatM1D vBalancedMin2 (numPins,  -2.0);
  const FloatM1D vBalancedMax1 (numPins,   1.0);
  const FloatM1D vBalancedMin1 (numPins,  -1.0);
  const FloatM1D vBalancedMaxP5(numPins,   0.5);
  const FloatM1D vBalancedMinP5(numPins,  -0.5);
  const FloatM1D vPositiveMax60(numPins,  60.0);
  const FloatM1D vPositiveMax40(numPins,  40.0);
  const FloatM1D vPositiveMin0 (numPins,   0.0);
  const FloatM1D vPositiveMinP5(numPins,  -0.5);
  const FloatM1D vNegativeMax0 (numPins,   0.0);
  const FloatM1D vNegativeMin40(numPins, -40.0);
  const FloatM1D vNegativeMin60(numPins, -60.0);

  printf("\n   --- Simple Test with BALANCED energy ---   \n");
  { // only ENERGY_BALANCED energy created
    ExecutionTime timeDrop;
    unsigned numTotalRuns;
    std::vector<ExecutionTime> timeRuns(NUM_TRY * NUM_RUNS, ExecutionTime());
    unsigned firstSlow; // first time the rail switching takes much slower

    unsigned runLot(0); // consider CPU loading, there are several tries for the test
    bool isOutOfTry(false);
    for (; runLot < NUM_TRY; ++runLot) {
      const unsigned base1Lot = runLot + 1;
      numTotalRuns = base1Lot * NUM_RUNS; // with each lot we try more runs to trigger driver forced delay
      isOutOfTry = (base1Lot == NUM_TRY);

      printf("\n      --- Overheat Test (runLot: %d/%d) ---   \n", base1Lot, NUM_TRY);
      // pre-condition, set rail to VI_RAILS_BALANCED, wait for a long time to reset energy
      runSetRailsV(pins, vBalancedMax1, vBalancedMin1, modeBalanced, timeDrop);
      Cosmos::MicroSecDelay::wait(US_TIME_RESET);

      // switch rail between BALANCED and POS/NEG iteratively
      for (unsigned idx(0); idx < numTotalRuns; ++idx) {
        if (idx % 2) {
          runSetRailsV(pins, vBalancedMax1, vBalancedMin1, modeBalanced, timeRuns[idx]);
        }
        else {
          runSetRailsV(pins, vPositiveMax60, vPositiveMin0, modePositive, timeRuns[idx]);
        }
      }

      double secLastRun(0.0); // execution time of last run (sec)
      firstSlow = 0;
      for (unsigned idx(1); idx < numTotalRuns; ++idx) { // skip first iteration since it may takes longer than normal time
        const ExecutionTime &timeRun(timeRuns[idx]);
        const double secRun = timeRun.diff();

        if (isDebug) {
          std::cout << "         run," << idx << ", usRun," << secRun * 1.0e6 << "\n";
        }

        if ((secLastRun != 0.0) && (secRun > (secLastRun * SLOW_SCALE))) { // much slower
          firstSlow = idx;
        }

        secLastRun = secRun;
      }

      if (firstSlow > 0) {
        break;
      }

      CHECK(isOutOfTry); // cannot trigger driver forced delay, report error and end this test
    }

    double avgNormalRun(0.0); // sec, average normal run time
    double avgSlowRun(0.0); // sec, average slow run time
    for (unsigned idx(0); idx < numTotalRuns; ++idx) {
      const ExecutionTime &timeRun(timeRuns[idx]);

      if (idx < firstSlow) {
        avgNormalRun += timeRun.diff();
      }
      else {
        avgSlowRun += timeRun.diff();
      }
    }

    avgNormalRun /= firstSlow + 1; // average normal run time
    avgSlowRun /= (numTotalRuns - firstSlow) - 1; // average slow run time, rounghly be (driver forced delay + normal run time)

    if (isDebug) {
      std::cout << "         firstSlow," << firstSlow << ", avgNormalRun," << avgNormalRun << ", avgSlowRun," << avgSlowRun << "\n";
    }
    CHECK(avgSlowRun > (avgNormalRun * SLOW_SCALE)); // ensure driver forced delay makes exeution time slower

    printf("\n      --- Not Overheat Test ---   \n");
    const double usWait((avgSlowRun - avgNormalRun) * 1.0e6);
    const double tolerance(avgSlowRun * SLOW_SCALE_TOLERANCE); // after manual wait, the tolerance of rail switching time

    // pre-condition, set rail to VI_RAILS_BALANCED, wait for a long time to reset energy
    runSetRailsV(pins, vBalancedMax1, vBalancedMin1, modeBalanced, timeDrop);
    Cosmos::MicroSecDelay::wait(US_TIME_RESET);

    // switch rail between BALANCED and POS/NEG iteratively
    for (unsigned idx(0); idx < numTotalRuns; ++idx) {
      if (idx >= firstSlow) {
        Cosmos::MicroSecDelay::wait(usWait); // manual wait to avoid driver forced delay
      }

      if (idx % 2) {
        runSetRailsV(pins, vBalancedMax1, vBalancedMin1, modeBalanced, timeRuns[idx]);
      }
      else {
        runSetRailsV(pins, vPositiveMax60, vPositiveMin0, modePositive, timeRuns[idx]);
      }
    }

    for (unsigned idx(1); idx < numTotalRuns; ++idx) { // skip first run since it may takes longer time than others
      const ExecutionTime &timeRun(timeRuns[idx]);
      const double secRun = timeRun.diff();

      if (isDebug) {
        std::cout << "         run," << idx << ", usRun," << secRun * 1.0e6 << ", tolerance," << tolerance << "\n";
      }

      CHECK_CLOSE(avgNormalRun, secRun, tolerance);
    }
  }

  printf("\n   --- Simple Test with POS/NEG energy ---   \n");
  { // only ENERGY_POS_NEG energy created
    ExecutionTime timeDrop;
    unsigned numTotalRuns;
    std::vector<ExecutionTime> timeRuns(NUM_TRY * NUM_RUNS, ExecutionTime());
    unsigned firstSlow; // first time the rail switching takes much slower

    unsigned runLot(0);
    bool isOutOfTry(false);
    for (; runLot < NUM_TRY; ++runLot) {
      const unsigned base1Lot = runLot + 1;
      numTotalRuns = base1Lot * NUM_RUNS; // with each lot we try more runs to trigger driver forced delay
      isOutOfTry = (base1Lot == NUM_TRY);

      printf("\n      --- Overheat Test (runLot: %d/%d) ---   \n", base1Lot, NUM_TRY);
      // pre-condition, set rail to VI_RAILS_NEGATIVE, wait for a long time to reset energy
      runSetRailsV(pins, vNegativeMax0, vNegativeMin40, modeNegative, timeDrop);
      Cosmos::MicroSecDelay::wait(US_TIME_RESET);

      // switch rail between NEGATIVE and POSITIVE iteratively
      for (unsigned idx(0); idx < numTotalRuns; ++idx) {
        if (idx % 2) {
          runSetRailsV(pins, vNegativeMax0, vNegativeMin60, modeNegative, timeRuns[idx]);
        }
        else {
          runSetRailsV(pins, vPositiveMax60, vPositiveMin0, modePositive, timeRuns[idx]);
        }
      }

      double secLastRun(0.0); // execution time of last run (sec)
      firstSlow = 0;
      for (unsigned idx(1); idx < numTotalRuns; ++idx) { // skip first iteration since it may takes longer than normal time
        const ExecutionTime &timeRun(timeRuns[idx]);
        const double secRun = timeRun.diff();

        if (isDebug) {
          std::cout << "         run," << idx << ", usRun," << secRun * 1.0e6 << "\n";
        }

        if ((secLastRun != 0.0) && (secRun > (secLastRun * SLOW_SCALE))) { // much slower
          firstSlow = idx;
        }

        secLastRun = secRun;
      }

      if (firstSlow > 0) {
        break;
      }

      CHECK(isOutOfTry); // cannot trigger driver forced delay, report error and end this test
    }

    double avgNormalRun(0.0); // sec, average normal run time
    double avgSlowRun(0.0); // sec, average slow run time
    for (unsigned idx(0); idx < numTotalRuns; ++idx) {
      const ExecutionTime &timeRun(timeRuns[idx]);

      if (idx < firstSlow) {
        avgNormalRun += timeRun.diff();
      }
      else {
        avgSlowRun += timeRun.diff();
      }
    }

    avgNormalRun /= firstSlow + 1; // average normal run time
    avgSlowRun /= (numTotalRuns - firstSlow) - 1; // average slow run time, rounghly be (driver forced delay + normal run time)

    if (isDebug) {
      std::cout << "         firstSlow," << firstSlow << ", avgNormalRun," << avgNormalRun << ", avgSlowRun," << avgSlowRun << "\n";
    }
    CHECK(avgSlowRun > (avgNormalRun * SLOW_SCALE)); // ensure driver forced delay makes exeution time slower

    printf("\n      --- Not Overheat Test ---   \n");
    const double usWait((avgSlowRun - avgNormalRun) * 1.0e6);
    const double tolerance(avgSlowRun * SLOW_SCALE_TOLERANCE); // after manual wait, the tolerance of rail switching time

    // pre-condition, set rail to VI_RAILS_NEGATIVE, wait for a long time to reset energy
    runSetRailsV(pins, vNegativeMax0, vNegativeMin40, modeNegative, timeDrop);
    Cosmos::MicroSecDelay::wait(US_TIME_RESET);

    // switch rail between NEGATIVE and POSITIVE iteratively
    for (unsigned idx(0); idx < numTotalRuns; ++idx) {
      if (idx >= firstSlow) {
        Cosmos::MicroSecDelay::wait(usWait); // manual wait to avoid driver forced delay
      }

      if (idx % 2) {
        runSetRailsV(pins, vNegativeMax0, vNegativeMin60, modeNegative, timeRuns[idx]);
      }
      else {
        runSetRailsV(pins, vPositiveMax60, vPositiveMin0, modePositive, timeRuns[idx]);
      }
    }

    for (unsigned idx(1); idx < numTotalRuns; ++idx) { // skip first run since it may takes longer time than others
      const ExecutionTime &timeRun(timeRuns[idx]);
      const double secRun = timeRun.diff();

      if (isDebug) {
        std::cout << "         run," << idx << ", usRun," << secRun * 1.0e6 << ", tolerance," << tolerance << "\n";
      }

      CHECK_CLOSE(avgNormalRun, secRun, tolerance);
    }
  }
}

TEST(SPR188025_Complex)
{
  // disabled this test since the rail switching timing may be affected by CPU loading and scheduling and causes intermittent failure
  if (true) {
    printf("\n--- Skipping TEST(SPR188025_Complex) ---   \n");
    return;
  }

  if (!isQFVIx()) {
    printf("\n--- Skipping TEST(SPR188025_Complex) ---   \n");
    return;
  }
  if (!isSim()) {
    printf("\n--- Skipping TEST(SPR188025_Complex) ---   \n");
    return;
  }

  // SPR188025 describes an diodes overheating issue on FPVIx,
  // root cause is found that each rail switching causes extra energy on diodes,
  // if accumulated energy is larger than threshold the diodes will be burned out.
  // To avoid burning diodes issue, we have to perform forced wait delay long enough for current switch to not go over threshold.
  //
  // The tests:
  // 1. Overheat test, do enough rail switchings to trigger driver forced delay,
  //    if driver forced delay is triggered, rail switching takes much longer time (extra wait to cooling down diode).
  // 2. Not-overheat test, do rail switchings, when accumulated energy is going to over diodes threshold, do manual wait before
  //    rail switching to avoid driver forced delay so that rail switching not take longer time.
  printf("\n--- Switching Rails Cooling Down Delay Test (Complex) ---   \n");

  PinML pins("pin1");
  const unsigned numPins(pins.GetNumPins());
  const bool isDebug(false); // true: show debugging message, false: not show debugging message (default).

  // 2 rail switching cases, (B for balanced, P for positive, N for negative)
  //   1. ENERGY_BALANCED, create 0.128 joules to diodes
  //      B to P
  //      B to N
  //      P to B
  //      N to B
  //   2. ENERGY_POS_NEG, create 0.328 joules to diodes
  //      P to N
  //      N to P
  constexpr double ENERGY_COOLING_RATE(3.0); // in [W]atts or [J]oules/[s]econd
  constexpr double ENERGY_LIMITATION(5.0);   // in J, A maximum amount of energy allowed to be in the Zener(s) at any given time.
  constexpr double US_TIME_RESET(ENERGY_LIMITATION / ENERGY_COOLING_RATE * 1.0e6); // required time (us) to wait for diode cooling down from energy threshold to zero (the longest waiting time)
  constexpr unsigned NUM_RUNS(50); // enough rail switchings to trigger driver forced delay
  constexpr unsigned NUM_TRY(3); // how many tries to trigger driver forced delay
  constexpr int SLOW_SCALE(500); // ratio between normal and slow execution time
  constexpr double SLOW_SCALE_TOLERANCE(0.05); // after manual wait, rail switching time is expected to reduced obviously compared to slow execution time

  struct ExecutionTime { // keep beginning and ending time tags for each stable runs
    Cosmos::CpuTickTime begin;
    Cosmos::CpuTickTime end;

    double diff() const { return end.time(begin); } // return second difference between begin to end
  };

  // execute and save timestamp before/after VI.SetRailsV()
  auto runSetRailsV = [] (const PinML &pins, const FloatM1D &vMax, const FloatM1D &vMin, const VIRailsModeM1D &mode, ExecutionTime &time) {
    time.begin.tag();
    VI.SetRailsV(pins, vMax, vMin, mode);
    time.end.tag();
  };

  // prepared variable to avoid copy constructer invocation
  const VIRailsModeM1D modeBalanced(numPins, VI_RAILS_BALANCED);
  const VIRailsModeM1D modePositive(numPins, VI_RAILS_POSITIVE);
  const VIRailsModeM1D modeNegative(numPins, VI_RAILS_NEGATIVE);
  const FloatM1D vBalancedMax2 (numPins,   2.0);
  const FloatM1D vBalancedMin2 (numPins,  -2.0);
  const FloatM1D vBalancedMax1 (numPins,   1.0);
  const FloatM1D vBalancedMin1 (numPins,  -1.0);
  const FloatM1D vBalancedMaxP5(numPins,   0.5);
  const FloatM1D vBalancedMinP5(numPins,  -0.5);
  const FloatM1D vPositiveMax60(numPins,  60.0);
  const FloatM1D vPositiveMax40(numPins,  40.0);
  const FloatM1D vPositiveMin0 (numPins,   0.0);
  const FloatM1D vPositiveMinP5(numPins,  -0.5);
  const FloatM1D vNegativeMax0 (numPins,   0.0);
  const FloatM1D vNegativeMin40(numPins, -40.0);
  const FloatM1D vNegativeMin60(numPins, -60.0);
  constexpr unsigned NUM_CASES(3); // each run contains 3 switching cases

  printf("\n   --- Complex Test with mix of BALANCED and POS/NEG new energy values ---   \n");
  { // only ENERGY_BALANCED energy created
    ExecutionTime timeDrop;
    unsigned numTotalRuns;
    std::vector<ExecutionTime> timeRuns(NUM_TRY * NUM_RUNS, ExecutionTime());
    unsigned firstSlow; // first time the rail switching takes much slower

    unsigned runLot(0); // consider CPU loading, there are several tries for the test
    bool isOutOfTry(false);
    for (; runLot < NUM_TRY; ++runLot) {
      const unsigned base1Lot = runLot + 1;
      numTotalRuns = base1Lot * NUM_RUNS; // with each lot we try more runs to trigger driver forced delay
      isOutOfTry = (base1Lot == NUM_TRY);

      printf("\n      --- Overheat Test (runLot: %d/%d) ---   \n", base1Lot, NUM_TRY);
      // pre-condition, set rail to VI_RAILS_BALANCED, wait for a long time to reset energy
      runSetRailsV(pins, vBalancedMax1, vBalancedMin1, modeBalanced, timeDrop);
      Cosmos::MicroSecDelay::wait(US_TIME_RESET);

      // switch rail between BALANCED and POS/NEG iteratively
      for (unsigned idx(0); idx < numTotalRuns; ++idx) {
        const unsigned idxSwitching(idx % NUM_CASES);
        if (idxSwitching == 0) {
          runSetRailsV(pins, vPositiveMax60, vPositiveMin0, modePositive, timeRuns[idx]);
        }
        else if (idxSwitching == 1) {
          runSetRailsV(pins, vNegativeMax0, vNegativeMin60, modeNegative, timeRuns[idx]);
        }
        else if (idxSwitching == 2) {
          runSetRailsV(pins, vBalancedMax1, vBalancedMin1, modeBalanced, timeRuns[idx]);
        }
      }

      double secLastRun(0.0); // execution time of last run (sec)
      firstSlow = 0;
      for (unsigned idx(1); idx < numTotalRuns; ++idx) { // skip first iteration since it may takes longer than normal time
        const ExecutionTime &timeRun(timeRuns[idx]);
        const double secRun = timeRun.diff();

        if (isDebug) {
          std::cout << "         run," << idx << ", usRun," << secRun * 1.0e6 << "\n";
        }

        if ((secLastRun != 0.0) && (secRun > (secLastRun * SLOW_SCALE))) { // much slower
          firstSlow = idx;
        }

        secLastRun = secRun;
      }

      if (firstSlow > 0) {
        break;
      }

      CHECK(isOutOfTry); // cannot trigger driver forced delay, report error and end this test
    }

    double avgNormalRun(0.0); // sec, average normal run time
    double avgSlowRun(0.0); // sec, average slow run time
    for (unsigned idx(0); idx < numTotalRuns; ++idx) {
      const ExecutionTime &timeRun(timeRuns[idx]);

      if (idx < firstSlow) {
        avgNormalRun += timeRun.diff();
      }
      else {
        avgSlowRun += timeRun.diff();
      }
    }

    avgNormalRun /= firstSlow + 1; // average normal run time
    avgSlowRun /= (numTotalRuns - firstSlow) - 1; // average slow run time, rounghly be (driver forced delay + normal run time)

    if (isDebug) {
      std::cout << "         firstSlow," << firstSlow << ", avgNormalRun," << avgNormalRun << ", avgSlowRun," << avgSlowRun << "\n";
    }
    CHECK(avgSlowRun > (avgNormalRun * SLOW_SCALE)); // ensure driver forced delay makes exeution time slower

    printf("\n      --- Not Overheat Test ---   \n");
    const double usWait((avgSlowRun - avgNormalRun) * 1.0e6);
    const double tolerance(avgSlowRun * SLOW_SCALE_TOLERANCE); // after manual wait, the tolerance of rail switching time

    // pre-condition, set rail to VI_RAILS_BALANCED, wait for a long time to reset energy
    runSetRailsV(pins, vBalancedMax1, vBalancedMin1, modeBalanced, timeDrop);
    Cosmos::MicroSecDelay::wait(US_TIME_RESET);

    // switch rail between BALANCED and POS/NEG iteratively
    for (unsigned idx(0); idx < numTotalRuns; ++idx) {
      const unsigned idxSwitching(idx % NUM_CASES);
      if (idx >= firstSlow) {
        Cosmos::MicroSecDelay::wait(usWait); // manual wait to avoid driver forced delay
      }

      if (idxSwitching == 0) {
        runSetRailsV(pins, vPositiveMax60, vPositiveMin0, modePositive, timeRuns[idx]);
      }
      else if (idxSwitching == 1) {
        runSetRailsV(pins, vNegativeMax0, vNegativeMin60, modeNegative, timeRuns[idx]);
      }
      else if (idxSwitching == 2) {
        runSetRailsV(pins, vBalancedMax1, vBalancedMin1, modeBalanced, timeRuns[idx]);
      }
    }

    for (unsigned idx(1); idx < numTotalRuns; ++idx) { // skip first run since it may takes longer time than others
      const ExecutionTime &timeRun(timeRuns[idx]);
      const double secRun = timeRun.diff();

      if (isDebug) {
        std::cout << "         run," << idx << ", usRun," << secRun * 1.0e6 << ", tolerance," << tolerance << "\n";
      }

      CHECK_CLOSE(avgNormalRun, secRun, tolerance);
    }
  }
}
