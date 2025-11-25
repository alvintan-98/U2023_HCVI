/*************************************************************************\
* (c) Copyright 2025-2025, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in writing *
*   by Cohu, you have no license to use or exploit this program, and all  *
*   use, disclosure, and/or reproduction is prohibited unless authorized  *
*   in writing by an officer of Cohu.                                     *
*   All Rights Reserved.                                                  *
\*************************************************************************/
//-----------------------------------------------------------------------------
// viHcviHUTLib.cpp
// The HUT is supposed to pass without calibration. All HUT Tests are intentionally bypassing cal.
//-----------------------------------------------------------------------------

#include "../viHcviUT.h"
#include "vi/support/hcvi/idriver/calConnect.h"
#include "vi/support/hcvi/config/hcviConfigSupport.h"
#include "cosmlib/autolog/AutoLog.h"
#include "testerbus/manager/TesterItf.h"  // for SimTraceLogging
#include "XDB/Phoenix/derived/registers/PHX_HCVI.h"
#include "XDB/Phoenix/derived/registers/SDU.h"

using namespace LTXC;
using namespace LTXC::PHX_HCVI::SEG1::HCVI;
using namespace HCVI_VI_UT;

namespace {
  const bool isTrigSeq(boolVar("GenerateSystemTriggersUsingSEQ")); // T=gen systrigs with SEQ recordings; F=gen systrigs with direct SYS

  double measPrecision(0.0);
  int loopNo(0); // shall be modified by the non-skippable test

  const PinM pin1a("pin1a");
  const PinM pin1b("pin1b");
  const PinM pin2a("pin2a");
  const PinM pin2b("pin2b");
  const PinM pin1ab("pin1ab");
  const PinM pin2ab("pin2ab");
  const PinML pinsA("allViA");
  const PinML pinsB("allViB");

  double computeExpectedResult(const VIMeasureTypeS measType, const VIForceTypeS forceType, const double forceValue, const double resistor)
  {
    if (measType == VI_MEASURE_V) {
      return (forceType == VI_FORCE_V) ? forceValue : (forceValue * resistor);
    } else { // VI_MEASURE_I
      return (forceType == VI_FORCE_I) ? forceValue : (forceValue / resistor);
    }
    return 0.0; // should not happen
  }

  // This function is to do the work of GateOff and update Force to 0.0 accordingly.
  void GateOff(const UTL::PinML& pinML, VI_GATE_STATE gateState)
  {
    IMPORT_UT_CONTEXT(); // to use CHECK
    if (VI_GATE_OFF_LOZ == gateState) {
      const FloatM1D forceValueM1D(pinML.GetNumPins(), 0.0);
      const FloatM1D forceRangeM1D = VI.GetForceVRange(pinML);
      const FloatM1D measureRangeM1D = VI.GetMeasureVRange(pinML);

      VI.Gate(pinML, VI_GATE_OFF_LOZ);
      VI.ForceV(pinML, forceValueM1D, forceRangeM1D);
      VI.SetMeasureVRange(pinML, measureRangeM1D);
    }
    else if (VI_GATE_OFF_HIZ == gateState) {
      const FloatM1D forceValueM1D(pinML.GetNumPins(), 0.0);
      const FloatM1D forceRangeM1D = VI.GetForceIRange(pinML);

      VI.Gate(pinML, VI_GATE_OFF_HIZ);
      VI.ForceI(pinML, forceValueM1D, forceRangeM1D);
    }
    else {
      VERBOSE_TEXT(std::cout << "GateOff gateState: " << gateState << " should be VI_GATE_OFF_LOZ or VI_GATE_OFF_HIZ" << std::endl);
      CHECK(false);
    }
  }

  void ClearEvents()
  {
    class KillCout
    {
    public:
      KillCout() { std::cout.setstate(std::ios_base::badbit); }
      ~KillCout() { std::cout.clear(); }
    };

    KillCout kc;
    LTXC::Core::TesterBusIf().displayEvents(std::cout);
  }

  class AutoMarker {
    const std::string Cxt;
  public:
    AutoMarker(std::string const& cxt) : Cxt(cxt) {
      if (Core::TesterBus::TesterItf::isLoggingOn()) {
        Cosmos::AutoLog log;
        log << "HCVITraceMark (Enter): " << Cxt << std::endl;
      }
    }
    ~AutoMarker() {
      if (Core::TesterBus::TesterItf::isLoggingOn()) {
        Cosmos::AutoLog log;
        log << "HCVITraceMark (Exit ): " << Cxt << std::endl;
      }
    }
    void appendMsg(std::string const& msg) {
      if (Core::TesterBus::TesterItf::isLoggingOn()) {
        Cosmos::AutoLog log;
        log << msg << std::endl;
      }
    }
  };
}

//------------------------------------------------------------------------------
// Check AdapterBoard, Must be first test and cannot be by-passed
//------------------------------------------------------------------------------
TEST(AdapterBoardCheck)
{
  PrintTestName(true);

  // TODO: Validate the Loadboard

  UT_LoadBoardInfo(); // display load board info; no pass/fail needed
  measPrecision = floatVar("Measure_Precision");
}

TEST(TestNegative)
{
  PrintTestName(true);

  UnitTestSetupObjects setupObjects("SyncTable1");
  VERBOSE_CHECK(setupObjects.Valid());

  const StringS syncRefStart("syncRefMeasureTrigger1");
  const StringS syncRefStep("syncRefMeasureTrigger1");
  const StringS wf1("wf1");

  //TODO: test LbPresent error for all other properties
  subTestHeader("NegativeLbPresent");
  {
    Core::Resource allSduRsrc("PHX_SDU");
    using namespace SDU::SEG1::SDU;
    LTXC::Core::HWContext &hwc(LTXC::Core::HWContext::getCurrentThreadHWContext());
    LTXC::Core::Register &reg(hwc.getRegister());
    reg.setResource(allSduRsrc.getFirstResourceItem());
    reg.write(LB_CSR, LB_CSR_BP_LB_PRESENT_OVR_WE | LB_CSR_DIAG_MODE_WE | LB_CSR_DIAG_MODE);

    // Test the error of LoadBoard not present.
    const PinML testPins("pin1a");
    NEGATIVE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL));
    NEGATIVE(VI.Gate(testPins, VI_GATE_ON));
    NEGATIVE(VI.Force(testPins, VI_FORCE_I, HCVI_FI_DEF, HCVI_IRANGE_DEF, HCVI_MVRANGE_DEF, HCVI_CV_MAX_DEF, HCVI_CV_MIN_DEF, VI_FORCE_REMOVE));
    NEGATIVE(VI.Force(testPins, VI_FORCE_V, HCVI_FV_DEF, HCVI_FVRANGE_DEF, HCVI_CI_MAX_DEF, HCVI_CI_MIN_DEF));
    NEGATIVE(VI.ForceI(testPins, HCVI_FI_DEF));
    NEGATIVE(VI.ForceI(testPins, HCVI_FI_DEF, HCVI_IRANGE_DEF));
    NEGATIVE(VI.ForceV(testPins, HCVI_FV_DEF));
    NEGATIVE(VI.ForceV(testPins, HCVI_FV_DEF, HCVI_FVRANGE_DEF));
    // NEGATIVE(VI.Initialize (testPins)); // TODO: need review testPins after loadboard ganging configuration is available

    // restore SDU setting
    reg.setResource(allSduRsrc.getFirstResourceItem());
    reg.write(LB_CSR, LB_CSR_DIAG_MODE_WE);

    // Test the error of LoadBoard present error is not cleared.
    NEGATIVE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL));
    NEGATIVE(VI.Gate(testPins, VI_GATE_ON));
    NEGATIVE(VI.Force(testPins, VI_FORCE_I, HCVI_FI_DEF, HCVI_IRANGE_DEF, HCVI_MVRANGE_DEF, HCVI_CV_MAX_DEF, HCVI_CV_MIN_DEF, VI_FORCE_REMOVE));
    NEGATIVE(VI.Force(testPins, VI_FORCE_V, HCVI_FV_DEF, HCVI_FVRANGE_DEF, HCVI_CI_MAX_DEF, HCVI_CI_MIN_DEF));
    NEGATIVE(VI.ForceI(testPins, HCVI_FI_DEF));
    NEGATIVE(VI.ForceI(testPins, HCVI_FI_DEF, HCVI_IRANGE_DEF));
    NEGATIVE(VI.ForceV(testPins, HCVI_FV_DEF));
    NEGATIVE(VI.ForceV(testPins, HCVI_FV_DEF, HCVI_FVRANGE_DEF));
    // NEGATIVE(VI.Initialize (testPins)); // TODO: need review testPins after loadboard ganging configuration is available

    VERBOSE(VI.ReadAlarms(testPins)); // Clear the LB_PRESENT_ERR
  }

  subTestHeader("NegativeWaveformGlitchProtection");
  {
    const PinML testPins("pin1b");

    // set force type and waveform type = VI_FORCE_V
    VERBOSE(VI.Force(testPins, VI_FORCE_V, HCVI_FV_DEF, HCVI_FVRANGE_DEF, HCVI_CI_MAX_DEF, HCVI_CI_MIN_DEF));
    VERBOSE(VI.DefineRampWaveform("RampWaveform", testPins, HCVI_WAVEFORM_RANGE_DEF, -HCVI_WAVEFORM_RANGE_DEF, 10));
    VERBOSE(VI.LoadWaveform("RampWaveform"));
    VERBOSE(VI.SelectWaveform("RampWaveform", testPins));
    VERBOSE(VI.PrepareWaveform());
    VERBOSE(VI.Gate(testPins, VI_GATE_ON));
    VERBOSE(VI.StartWaveform(testPins));                                                                      // Start waveform will mark forceV cache as dirty. Any function that try to update forceV below with with same value will still triggered "cannot change forceV value"
    NEGATIVE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_REMOTE));                                                // Warning: Cannot Connect a pin that is used by an active waveform.
    NEGATIVE(VI.ConnectSourceTrigger(testPins, VI_TRIGGER_START, syncRefStart));                              // Warning: VI.ConnectSourceTrigger() failed because a waveform is currently active.
    NEGATIVE(VI.SetClampsI(testPins, 0.001, -0.001));                                                         // Warning: Cannot change IClamp value on a pin that is used by an active waveform.
    NEGATIVE(VI.ForceI(testPins, HCVI_FI_DEF, HCVI_IRANGE_DEF));                                              // Warning: Cannot change Force type on a pin that is used by an active waveform.
    NEGATIVE(VI.Force(testPins, VI_FORCE_I, HCVI_FI_DEF, HCVI_IRANGE_DEF, HCVI_CV_MAX_DEF, HCVI_CV_MIN_DEF)); // Warning: Cannot change Force type on a pin that is used by an active waveform.
    NEGATIVE(VI.Force(testPins, VI_FORCE_V, 1.0, HCVI_FVRANGE_DEF, HCVI_CI_MAX_DEF, HCVI_CI_MIN_DEF));        // Warning: Cannot change ForceV value on a pin that is used by an active waveform.
    NEGATIVE(VI.Force(testPins, VI_FORCE_V, HCVI_FV_DEF, 5.0, HCVI_CI_MAX_DEF, HCVI_CI_MIN_DEF));             // Warning: Cannot change ForceV value on a pin that is used by an active waveform. (due to cache dirty above)
                                                                                                              // Warning: Cannot change ForceV range on a pin that is used by an active waveform.
    NEGATIVE(VI.Force(testPins, VI_FORCE_V, HCVI_FV_DEF, HCVI_FVRANGE_DEF, 0.004, -0.004));                   // Warning: Cannot change IClamp value on a pin that is used by an active waveform.
                                                                                                              // Warning: Cannot change ForceV value on a pin that is used by an active waveform. (due to cache dirty above)
    NEGATIVE(VI.SetRailsV(testPins, 1.0, -60.0, VI_RAILS_NEGATIVE));                                          // Warning: Cannot change Rail Mode on a pin that is used by an active waveform.
    NEGATIVE(VI.SetRailsV(testPins, 1.0, -1.0));                                                              // Warning: Cannot change Rail value on a pin that is used by an active waveform.
    
    // restore to default
    VERBOSE(VI.StopWaveform(testPins));
    VERBOSE(VI.DeleteWaveform("RampWaveform"));
    VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
    VERBOSE(VI.Force(testPins, VI_FORCE_V, HCVI_FV_DEF, HCVI_FVRANGE_DEF, HCVI_CI_MAX_DEF, HCVI_CI_MIN_DEF));

  
    // set force type and waveform type = VI_FORCE_I
    VERBOSE(VI.Force(testPins, VI_FORCE_I, HCVI_FI_DEF, HCVI_IRANGE_DEF, HCVI_CV_MAX_DEF, HCVI_CV_MIN_DEF));
    VERBOSE(VI.DefineRampWaveform("RampWaveform", testPins, HCVI_IRANGE_DEF, -HCVI_IRANGE_DEF, 10, VI_FORCE_I));
    VERBOSE(VI.LoadWaveform("RampWaveform"));
    VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL));
    VERBOSE(VI.ConnectSourceTrigger(testPins, VI_TRIGGER_START, syncRefStart));
    VERBOSE(VI.SelectWaveform("RampWaveform", testPins));
    VERBOSE(VI.PrepareWaveform());
    VERBOSE(VI.Gate(testPins, VI_GATE_ON));
    VERBOSE(VI.StartWaveform(testPins));                                                                      // Start waveform will mark forceI cache as dirty. Any function that try to update forceI below with with same value will still triggered "cannot change forceI value"
    NEGATIVE(VI.Disconnect(testPins));                                                                        // Warning: Cannot Disconnect a pin that is used by an active waveform.
    NEGATIVE(VI.DisconnectSourceTrigger(testPins, VI_TRIGGER_START));                                         // Warning: VI.DisconnectSourceTrigger() failed because a waveform is currently active.
    NEGATIVE(VI.Gate(testPins, VI_GATE_OFF_LOZ));                                                             // Warning: Cannot change gate state to GATE OFF on a pin that is used by an active waveform. (HCVI/HCVI_PR_GATE_STATE)
    NEGATIVE(VI.SetBandwidth(testPins, 10000));                                                               // Warning: Cannot change bandwidth frequency on a pin that is used by an active waveform (HCVI/HCVI_PR_BANDWIDTH_FREQUENCY)
    NEGATIVE(VI.SetClampsV(testPins, 10.0, -10.0));                                                           // Warning: Cannot change VClamp value on a pin that is used by an active waveform.
    NEGATIVE(VI.ForceV(testPins, HCVI_FV_DEF));                                                               // Warning: Cannot change Force type on a pin that is used by an active waveform. 
    NEGATIVE(VI.Force(testPins, VI_FORCE_V, HCVI_FV_DEF, HCVI_FVRANGE_DEF, HCVI_CI_MAX_DEF, HCVI_CI_MIN_DEF));// Warning: Cannot change Force type on a pin that is used by an active waveform.
    NEGATIVE(VI.Force(testPins, VI_FORCE_I, 0.001, HCVI_IRANGE_DEF, HCVI_CV_MAX_DEF, HCVI_CV_MIN_DEF));       // Warning: Cannot change ForceI value on a pin that is used by an active waveform.
    NEGATIVE(VI.Force(testPins, VI_FORCE_I, HCVI_FI_DEF, 0.5, HCVI_CV_MAX_DEF, HCVI_CV_MIN_DEF));             // Warning: Cannot change ForceI value on a pin that is used by an active waveform. (due to cache dirty above)
                                                                                                              // Warning: Cannot change ForceI range on a pin that is used by an active waveform.
    NEGATIVE(VI.Force(testPins, VI_FORCE_I, HCVI_FI_DEF, HCVI_IRANGE_DEF, 20.0, -20.0));                      // Warning: Cannot change VClamp value on a pin that is used by an active waveform.
                                                                                                              // Warning: Cannot change ForceI value on a pin that is used by an active waveform.
    NEGATIVE(VI.DeleteWaveform("RampWaveform"));                                                              // Warning: Cannot delete a waveform that is an active waveform.
    
    // restore to default
    VERBOSE(VI.StopWaveform(testPins));
    VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
    VERBOSE(VI.Disconnect(testPins));
    VERBOSE(VI.DisconnectSourceTrigger(testPins, VI_TRIGGER_START));
    VERBOSE(VI.Force(testPins, VI_FORCE_V, HCVI_FV_DEF, HCVI_FVRANGE_DEF, HCVI_CI_MAX_DEF, HCVI_CI_MIN_DEF));
    // VERBOSE(VI.DeleteWaveform("RampWaveform"));
    // "RampWaveform" has been deleted by WaveformMgr when calling NEGATIVE(VI.DeleteWaveform("RampWaveform"));
    // If calling VI.DeleteWaveform("RampWaveform") above, then error msg will pop out.
    // In UT, the WaveformMgr will proceed to delete the specify waveform even when it is active
    // However, this will not happen in user test program, deleting active waveform will triggered an exception and stop the test execution
  }

  subTestHeader("Negative test of changing trigger connection attributes during the measure type change");
  {
    const PinML &pins("allViA + allViB");
    const PinML measPin1("pin1b");
    const PinML measPin2("pin2a");
    const PinML measPin3("pin3b");
    const PinML measPins(measPin1 + measPin2 + measPin3);
    const PinML freePins(pins - measPins); // non-measurement pins
    const VITriggerTypeS testTrigTypeSet[] = {VI_TRIGGER_START, VI_TRIGGER_STEP};

    for (const auto& trigType : testTrigTypeSet) {
      const StringS expSyncRef(trigType == VI_TRIGGER_STEP ? syncRefStep : syncRefStart);
      const StringS oppositeSyncRef(trigType == VI_TRIGGER_STEP ? syncRefStart : syncRefStep);
      const auto diffType((trigType == VI_TRIGGER_STEP) ? VI_TRIGGER_START : VI_TRIGGER_STEP);

      VERBOSE(VI.ConnectMeasureTrigger(measPins, trigType, expSyncRef));
      VERBOSE(VI.ClearMeasurements(measPins));
      VERBOSE(VI.StartMeasure(measPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, HCVI_MEASURE_VRANGE_DEF, HCVI_MEASURE_SAMPLES_MAX, HCVI_MEASURE_DELAY_DEF));

      // FAIL
      NEGATIVE(VI.ConnectMeasureTrigger(measPins, diffType, oppositeSyncRef));            // Warning: VI.ConnectMeasureTrigger() failed because a measurement is currently active.
      NEGATIVE(VI.DisconnectMeasureTrigger(measPins, trigType));                          // Warning: VI.DisconnectMeasureTrigger() failed because a measurement is currently active.
      NEGATIVE(VI.DisconnectMeasureTrigger(measPin1, trigType));                          // Warning: VI.DisconnectMeasureTrigger() failed because a measurement is currently active.
      NEGATIVE(VI.DisconnectMeasureTrigger(measPins - measPin2, trigType));               // Warning: VI.DisconnectMeasureTrigger() failed because a measurement is currently active.
      NEGATIVE(VI.ConnectMeasureTrigger(freePins + measPin3, diffType, oppositeSyncRef)); // Warning: VI.ConnectMeasureTrigger() failed because a measurement is currently active.
      NEGATIVE(VI.DisconnectMeasureTrigger(freePins + measPin3, trigType));               // Warning: VI.DisconnectMeasureTrigger() failed because a measurement is currently active.
      // restore to default
      VERBOSE(VI.InitializeMeasure(measPins));
      VERBOSE(VI.DisconnectMeasureTrigger(measPins, trigType));
    }
  }
}

TEST(TestGrossForceV)
{
  PrintTestName(true);

  subTestHeader("VI.ForceV(Pins, Vforce, Vrange)");
  {
    struct TestStructFV {
      std::string id;
      PinML testPins;
      VI_FORCE_TYPE forceType;
      double forceValue;
      double forceRange;
    };
    std::vector<TestStructFV> const tests {
      // id                                  | testPins | forceType  | forceValue | forceRange |
      {  "Test VI_MODE_LOCAL"                , pin1a    , VI_FORCE_V,  2.0        , 2.5        },
    };

    unsigned idx(0);
    for (auto const &test: tests) {
      std::ostringstream stm;
      stm << "Subtest " << (++idx) << " of " << tests.size() << ", " << test.id
          << ", testPins: " << test.testPins
          << ", forceValue: " << test.forceValue
          << ", forceRange: " << test.forceRange;
      subTestHeader(stm.str(), 3);

      PinML const &testPins(test.testPins);
      unsigned const samples(100);

      VERBOSE(VI.EnableAutomaticRails(testPins));
      VERBOSE(VI.SetMeasureSamples(testPins, samples));
      VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL));
      VERBOSE(VI.SetMeasureVRange(testPins, HCVI_MVRANGE_DEF));
      VERBOSE(VI.Gate(testPins, VI_GATE_ON));
      VERBOSE(VI.ForceV(testPins, test.forceValue, test.forceRange));
      FloatM2D measSamplesM2D;
      VERBOSE(VI.MeasureVSamples(testPins, measSamplesM2D, test.forceValue));
      VERBOSE_CHECK_CLOSE(testPins, test.forceValue, measSamplesM2D, test.forceValue * (isSim() ? PRECISION : measPrecision));
      VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ)); // gate off before disconnect to prevent hot switching
      // disconnect
      VERBOSE(VI.Disconnect(testPins));
      VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
    }
  }

  struct FVMVTest {
    std::string id;
    const VIForceControlS forceControl;
    const double forceValue;
    const double fRange;
    const double mvRange;
    const double expectedMv;
  };
  std::vector<FVMVTest> const forceVTests {
    // id                       | forceControl    | forceValue | fRange | mvRange | expectedMv
    { "FV with VI_FORCE_APPLY",   VI_FORCE_APPLY,    1.3,	       1.3, 	  2.5,	     1.3 },
    { "FV with VI_FORCE_REMOVE",  VI_FORCE_REMOVE,  -2.6,       -2.6,     5.0,	     0.0 },
    { "FV with VI_FORCE_CONNECT", VI_FORCE_CONNECT,  6.0,        6.0,     10.0,      0.0 },
    { "FV with VI_FORCE_ENABLE",  VI_FORCE_ENABLE, -24.9,      -24.9,     25.0,    -24.9 },
    { "FV with VI_FORCE_DISABLE", VI_FORCE_DISABLE, 25.0,       25.0,     60.0,      0.0 },
    { "FV with UTL_VOID",         UTL_VOID,        -12.5,      -12.5,     25.0,      0.0 },
  };

  const double RAILS_V(25.0); // rails voltage for forceV tests
  unsigned numSamples(50);
  subTestHeader("Gross ForceV with force control scalar");
  {
    unsigned idx(0);
    bool isPortA(true);
    for (auto const &test : forceVTests) {
      const bool isNeedUpdateMV(test.mvRange > RAILS_V);

      std::ostringstream stm;
      stm << "Subtest " << (++idx) << " of " << forceVTests.size() << ", " << test.id
          << ", valFV: " << test.forceValue
          << ", rngFV: " << test.fRange;
      if (isNeedUpdateMV) {
        stm << ", rngMV: " << test.mvRange;
      }
      stm << ", expectedMV: " << test.expectedMv;
      subTestHeader(stm.str(), 3);

      const PinML &testPins(isPortA ? pinsA : pinsB);
      isPortA = !isPortA; // toggle between port A and B

      VERBOSE(VI.SetRailsV(testPins, RAILS_V, -RAILS_V));
      VERBOSE_CHECK_EQUAL(testPins, false, VI.Wait(testPins)); // wait for RDAC busy
      if (isNeedUpdateMV) {
        VERBOSE(VI.SetMeasureVRange(testPins, test.mvRange));
      }
      VERBOSE(VI.Force(testPins, VI_FORCE_V, test.forceValue, test.fRange, 5e-6, 5e-6, -5e-6, test.forceControl));
      VERBOSE(VI.SetMeasureSamples(testPins, numSamples));
      FloatM2D measVM2D;
      VERBOSE(VI.MeasureVSamples(testPins, measVM2D, test.expectedMv));
      VERBOSE_CHECK_CLOSE(testPins, test.expectedMv, measVM2D, (test.expectedMv == 0.0 ? 1.0 : test.expectedMv) * (isSim() ? PRECISION : measPrecision)); // if expected Mv is 0, the tolerance should be offset from 0
      // FV=0V, gate off loz, disconnected
      VERBOSE(VI.Force(testPins, VI_FORCE_V, HCVI_FV_DEF, HCVI_FVRANGE_DEF, HCVI_IRANGE_DEF, -HCVI_CI_MIN_DEF, HCVI_CI_MIN_DEF, VI_FORCE_REMOVE));
      VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
      VERBOSE(VI.Disconnect(testPins));
      VERBOSE(VI.SetMeasureVRange(testPins, RAILS_V));
    }
  }

  subTestHeader("Gross ForceV with force control non-scalar");
  {
    bool isPortA(true);
    int numTests(forceVTests.size());
    for (int numTest(0); numTest < numTests; ++numTest) {
      const PinML &testPins(isPortA ? pinsA : pinsB);
      isPortA = !isPortA; // toggle between port A and B
      const int numPins(testPins.GetNumPins());
      FloatM1D forceValueM1D(numPins);
      FloatM1D fRangeM1D(numPins);
      FloatM1D mvRangeM1D(numPins, RAILS_V); // default to RAILS_V
      FloatM2D expectedMvM2D(numPins, numSamples);
      const VIForceControlS forceControl(forceVTests[numTest].forceControl);
      const bool isGateedOff(forceControl == VI_FORCE_REMOVE || forceControl == VI_FORCE_DISABLE || forceControl == VI_FORCE_CONNECT || forceControl == UTL_VOID);
      int idx(0);
      for (SiteIter siteItr(ActiveSites.Begin()); !siteItr.End(); ++siteItr) {
        SITE site(siteItr.GetValue());
        for (int numPin(0); numPin < numPins; ++numPin, ++idx) {
          forceValueM1D[site][numPin] = forceVTests[idx % numTests].forceValue;
          fRangeM1D[site][numPin] = forceVTests[idx % numTests].fRange;
          const double mvRange = forceVTests[idx % numTests].mvRange;
          if (mvRange > RAILS_V) {
            mvRangeM1D[site][numPin] = mvRange;
          }
          // since the force control is non-scalar, the expected MV is based on the gate state and cannot be the expectedMv respectively.
          expectedMvM2D[site][numPin] = FloatS1D(numSamples, isGateedOff ? 0.0 : forceVTests[idx % numTests].forceValue);
        } 
      }
        
      std::ostringstream stm;
      stm << "Subtest " << (numTest + 1) << " of " << forceVTests.size() << ", " << forceVTests[numTest].id
          << ", valFV: " << forceValueM1D
          << ", rngFV: " << fRangeM1D
          << ", rngMV: " << mvRangeM1D
          << ", expectedMV: " << expectedMvM2D;
      subTestHeader(stm.str(), 3);

      VERBOSE(VI.SetRailsV(testPins, RAILS_V, -RAILS_V));
      VERBOSE_CHECK_EQUAL(testPins, false, VI.Wait(testPins)); // wait for RDAC busy
      VERBOSE(VI.SetMeasureVRange(testPins, mvRangeM1D));
      VERBOSE(VI.Force(testPins, VI_FORCE_V, forceValueM1D, fRangeM1D, FloatM1D(numPins, 5e-6), FloatM1D(numPins, 5e-6), FloatM1D(numPins, -5e-6), forceControl));
      VERBOSE(VI.SetMeasureSamples(testPins, numSamples));
      FloatM2D measVM2D;
      VERBOSE(VI.MeasureVSamples(testPins, measVM2D, expectedMvM2D));
      VERBOSE_CHECK_CLOSE(testPins, expectedMvM2D, measVM2D, expectedMvM2D * (isSim() ? PRECISION : measPrecision));
      
      VERBOSE(VI.Force(testPins, VI_FORCE_V, 0.0, HCVI_FVRANGE_DEF, HCVI_IRANGE_DEF, -HCVI_CI_MIN_DEF, HCVI_CI_MIN_DEF, VI_FORCE_REMOVE));
      VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
      VERBOSE(VI.Disconnect(testPins));
    }
  }
}

TEST(TestGrossForceI)
{
  PrintTestName(true);

  struct FIMITest {
    std::string id;
    VI_FORCE_CONTROL forceControl;
    double iValue;
    double iRange;
    double mvRange;
    double resistor; // cal resistor
    double expMi;
  };
  std::vector<FIMITest> const tests {
    // id                       | forceControl    | iValue | iRange | mvRange | resistor | expMi |
    { "FI with VI_FORCE_APPLY",   VI_FORCE_APPLY  , 2.0e-3 , 5.0e-3 , 25.0     , 1.0e3    , 2.0e-3}, // gate on, connected
    { "FI with VI_FORCE_REMOVE",  VI_FORCE_REMOVE , 2.0e-3 , 5.0e-3 , 25.0     , 1.0e3    , 0     }, // gate off, disconnected
    { "FI with VI_FORCE_CONNECT", VI_FORCE_CONNECT, 2.0e-3 , 5.0e-3 , 25.0     , 1.0e3    , 0     }, // connect only
    { "FI with VI_FORCE_ENABLE",  VI_FORCE_ENABLE , 2.0e-3 , 5.0e-3 , 25.0     , 1.0e3    , 2.0e-3}, // gate on only
    { "FI with VI_FORCE_DISABLE", VI_FORCE_DISABLE, 2.0e-3 , 5.0e-3 , 25.0     , 1.0e3    , 0     }, // gate off only
  };

  const unsigned samples(100);
  subTestHeader("Gross ForceI with force control scalar");
  {
    using PHX_HCVI::CalConnect;

    const PinML testPins(pin1a);
    const int numPins(testPins.GetNumPins());
    const utl_IPinML iPins = UTL_GetInternalPinML(testPins);

    VERBOSE(VI.SetMeasureSamples(testPins, samples));

    { // connect the cal relays
      CalConnect::connectBoardGndCalRelay(iPins);
      CalConnect::connectChanHsLsRelays(iPins, CalConnect::HS_CAL | CalConnect::LS_CAL | CalConnect::GND_COMM);
      CalConnect::connectChanHfLfRelays(iPins, CalConnect::HF_CAL | CalConnect::LF_CAL);
      CalConnect::disconnectChanHsLsRelays(iPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS | CalConnect::HS_LS); // Disconnect Local Kelvin relays for B
    }

    const int numTests(tests.size());
    int numTest(0);
    for (auto const &test : tests) {
      std::ostringstream stm;
      stm << "Subtest " << (++numTest) << " of " << numTests << ", " << test.id
          << ", iValue: " << test.iValue
          << ", iRange: " << test.iRange
          << ", rngMV: " << test.mvRange
          << ", resistor: " << test.resistor
          << ", expectedMi: " << test.expMi;
      subTestHeader(stm.str(), 3);

      VERBOSE(PHX_HCVI::CalConnect::connectBoardCalResistor(iPins, test.resistor));
      VERBOSE(VI.SetRailsV(testPins, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN));
      VERBOSE(VI.SetClampsI(testPins, test.iRange, -test.iRange));
      VERBOSE(VI.SetMeasureIRange(testPins, test.iRange));
      // force control updates gate state and connection
      VERBOSE(VI.Force(testPins, VI_FORCE_I, test.iValue, test.iRange, test.mvRange, HCVI_CV_MAX_DEF, HCVI_CV_MIN_DEF, test.forceControl));
      VERBOSE(TIME.Wait(3_msec)); // forceI settling

      FloatM2D measIM2D;
      const double tolerance((test.expMi == 0.0 ? test.iValue : test.expMi) * (isSim() ? PRECISION : measPrecision));
      VERBOSE(VI.MeasureISamples(testPins, measIM2D, test.expMi));
      VERBOSE_CHECK_CLOSE(testPins, test.expMi, measIM2D, tolerance);

      VERBOSE(VI.ClearMeasurements(testPins));
      VERBOSE(VI.Force(testPins, VI_FORCE_I, HCVI_FI_DEF, HCVI_IRANGE_DEF, HCVI_MEASURE_VRANGE_DEF, HCVI_CV_MAX_DEF, HCVI_CV_MIN_DEF, VI_FORCE_REMOVE));
      VERBOSE(VI.Gate(testPins, VI_GATE_OFF_HIZ));
      VERBOSE(CalConnect::disconnectBoardCalResistor(iPins, test.resistor));
      VERBOSE(TIME.Wait(5_msec)); // TODO workaround for cal relay settling in emulator
    }

    { // disconnect the cal relays
      CalConnect::connectChanHsLsRelays(iPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS | CalConnect::HS_LS);
      CalConnect::disconnectChanHfLfRelays(iPins, CalConnect::HF_CAL | CalConnect::LF_CAL);
      CalConnect::disconnectChanHsLsRelays(iPins, CalConnect::HS_CAL | CalConnect::LS_CAL);
    }
  }
}

TEST(TestMeasureTrigger)
{
  PrintTestName(true);

  struct MeasureTriggerTestStruct {
    bool isPortA;
    VI_TRIGGER_TYPE triggerType;
    VI_MEASURE_MODE measureMode;
    VI_FORCE_TYPE   forceType;
    VI_MEASURE_TYPE measureType;
    double          resistance; // for FI, MI cases
    double          forceValue;
    double          expMeasValue;
    double          forceRange;
    double          measureRange;
    unsigned        measureAvgCount;
    unsigned        measureSamples;
    double          measureDelay;
  };

  std::vector<MeasureTriggerTestStruct> measureTriggerTestStructs = {
    // isPortA   triggerType        measureMode          forceType    measureType    resistance  forceValue  expMeasValue  forceRange   meaureRange  measureAvgCount   measureSamples  measureDelay
    {  true   ,  VI_TRIGGER_START,  VI_MEASURE_AVERAGE,  VI_FORCE_V,  VI_MEASURE_V,  1e3,        2.0      ,  2.0      ,    2.5       ,  2.5       ,  1              ,  8            ,  100e-6},
    {  false  ,  VI_TRIGGER_STEP ,  VI_MEASURE_SAMPLES,  VI_FORCE_I,  VI_MEASURE_I,  1e3,        45e-6    ,  45e-6    ,    50e-6     ,  50e-6     ,  1              ,  8            ,  100e-6},
    {  true   ,  VI_TRIGGER_START,  VI_MEASURE_AVERAGE,  VI_FORCE_V,  VI_MEASURE_V,  1e3,        4        ,  4        ,    5         ,  5         ,  1              ,  8            ,  100e-6},
    {  false  ,  VI_TRIGGER_STEP ,  VI_MEASURE_SAMPLES,  VI_FORCE_I,  VI_MEASURE_V,  1e3,        4e-3     ,  4        ,    5e-3      ,  5         ,  1              ,  8            ,  100e-6},
    {  true   ,  VI_TRIGGER_START,  VI_MEASURE_AVERAGE,  VI_FORCE_V,  VI_MEASURE_I,  100e3,      6        ,  6e-5     ,    10        ,  500e-6    ,  1              ,  8            ,  100e-6},
    {  false  ,  VI_TRIGGER_STEP,   VI_MEASURE_AVERAGE,  VI_FORCE_V,  VI_MEASURE_V,  100e3,      22.0     ,  22.0     ,    25        ,  25        ,  1              ,  8            ,  100e-6},
  };

  const double TRIG_STEP_VAL_ADJ_FACTOR(0.9);
  auto genAvgResult = [] (bool isStep, const unsigned count, const double sample, const double factor) -> double {
    if (isStep) {
      const unsigned numHalf1(count / 2);
      const unsigned numHalf2(count - count / 2);
      return (sample / count) * numHalf1 + (sample / count * factor) * numHalf2;
    }
    return sample;
  };

  constexpr double unsetMeasureResultValue(-1.0);
  constexpr double invalidMeasureValue(888.77e-3);

  // Load the Sync Table in preparation for Trigger API testing (no errors expected from the loading of this table)
  UnitTestSetupObjects setupObjects("SyncTable1");
  VERBOSE_CHECK(setupObjects.Valid());
  StringS const syncRefName("syncRefMeasureTrigger1");
  StringS const syncRefSrc("syncRefMeasureTrigger2");
  PinML trigpin("sysTrigOutMeasure1");
  PinML trigPinSrc("sysTrigOutMeasure2");

  unsigned subTestIdx(0);
  for (const auto& testCase : measureTriggerTestStructs) {
    // only test pin1a for FI or MI cases
    const bool isFIorMICase(testCase.forceType == VI_FORCE_I || testCase.measureType == VI_MEASURE_I);
    const PinML& testPins(isFIorMICase ? pin1a : (testCase.isPortA ? pinsA : pinsB));
    const PinML pins(isFIorMICase ? "pin1a+pin1b" : "allViA + allViB");
    const unsigned numTestPins(testPins.GetNumPins());
    const utl_IPinML iPins(UTL_GetInternalPinML(testPins));

    std::ostringstream stm;
    stm << "Subtest " << (++subTestIdx) << " of " << measureTriggerTestStructs.size()
        << ", testPins: " << testPins
        << ", triggerType: " << (testCase.triggerType == VI_TRIGGER_START ? "VI_TRIGGER_START" : "VI_TRIGGER_STEP")
        << ", measureMode: " << (testCase.measureMode == VI_MEASURE_AVERAGE ? "VI_MEASURE_AVERAGE" : "VI_MEASURE_SAMPLES")
        << ", forceType: " << (testCase.forceType == VI_FORCE_V ? "VI_FORCE_V" : "VI_FORCE_I")
        << ", measureType: " << (testCase.measureType == VI_MEASURE_V ? "VI_MEASURE_V" : "VI_MEASURE_I")
        << ", forceValue: " << testCase.forceValue
        << ", forceRange: " << testCase.forceRange
        << ", resistance: " << testCase.resistance
        << ", measureRange: " << testCase.measureRange;
    subTestHeader(stm.str(), 3);

    if (isFIorMICase) {
      // connect the cal relays
      CalConnect::connectBoardGndCalRelay(iPins);
      CalConnect::connectChanHsLsRelays(iPins, CalConnect::HS_CAL | CalConnect::LS_CAL | CalConnect::GND_COMM);
      CalConnect::connectChanHfLfRelays(iPins, CalConnect::HF_CAL | CalConnect::LF_CAL);
      CalConnect::disconnectChanHsLsRelays(iPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS | CalConnect::HS_LS); // Disconnect Local Kelvin relays for B
      PHX_HCVI::CalConnect::connectBoardCalResistor(iPins, testCase.resistance);
    }

    double tolerance(isSim() ? 0.0 : fabs(testCase.expMeasValue) * measPrecision);
    if (tolerance < PRECISION) {
        tolerance = testCase.measureRange * measPrecision;
    }

    // expect trigger step measure result would be different between the first half and second half
    const bool isStep(testCase.triggerType == VI_TRIGGER_STEP); // step trigger has different samples filled
    FloatM1D expDataM1D(testCase.measureSamples, testCase.expMeasValue);
    if (isStep && (testCase.measureSamples > 1)) {
        for (unsigned idx(testCase.measureSamples / 2); idx < testCase.measureSamples; ++idx) {
            expDataM1D.SetValue(idx, testCase.expMeasValue * TRIG_STEP_VAL_ADJ_FACTOR);
        }
    }

    const FloatM1D expAvgResultsM1D(numTestPins, genAvgResult(isStep, testCase.measureSamples, testCase.expMeasValue, TRIG_STEP_VAL_ADJ_FACTOR));
    FloatM2D expSampleResultsM2D(numTestPins, testCase.measureSamples);
    for (int i = 0; i < numTestPins; ++i)
      expSampleResultsM2D.SetValue(i, expDataM1D);
    const FloatM2D toleranceM2D(numTestPins, testCase.measureSamples, tolerance);
    FloatM1D actAvgResultsM1D(numTestPins, unsetMeasureResultValue);
    FloatM2D actSampleResultsM2D(numTestPins, testCase.measureSamples, unsetMeasureResultValue);

    VERBOSE(VI.ClearMeasurements(testPins)); // disarm and clear any trig err from previous run if it failed
    VERBOSE(VI.ConnectMeasureTrigger(testPins, testCase.triggerType, syncRefName));
    if (testCase.forceType == VI_FORCE_V)
      VERBOSE(VI.ForceV(testPins, testCase.forceValue));
    else
      VERBOSE(VI.ForceI(testPins, testCase.forceValue));
    VERBOSE(VI.Gate(testPins, VI_GATE_ON));
    if (testCase.forceType == VI_FORCE_I) {
      VERBOSE(usleep(3000));
    }
    VERBOSE(VI.SetInvalidMeasureValue(testPins, invalidMeasureValue));
    // timeout is from entry of ReadMeasureXxx() or Wait().
    // Thus for start and cpu trigger, timeoutStart > measureSamples * (measureDelay + avgInterval)
    // Thus for step trigger, timeoutStep > measureAvgCount * avgInterval
    // set the timeoutStart here for simplification (timeoutStart > timeoutStep)
    VERBOSE(VI.SetTimeout(GetAcqTime(testCase.measureSamples, testCase.measureAvgCount, testCase.measureDelay, false)));

    if (testCase.measureType == VI_MEASURE_V)
      VERBOSE(VI.SetClampsV(testPins, testCase.measureRange, -testCase.measureRange)); // make sure vclamps within mvrange
    else
      VERBOSE(VI.SetClampsI(testPins, testCase.measureRange, -testCase.measureRange)); // make sure iclamps within mirange
    VERBOSE(VI.ClearMeasurements(testPins));
    VERBOSE(VI.StartMeasure(testPins, testCase.measureType, testCase.measureMode, testCase.measureRange, testCase.measureSamples, testCase.measureDelay, testCase.measureAvgCount));

    // check measurement not yet happened until trigger generated
    UnsignedM1D count;
    VERBOSE(VI.ReadMeasureCount(pins, count, 0));
    VERBOSE_CHECK(checkEqual(pins, 0, count));
    VERBOSE_CHECK(checkRegister(testPins, DIG_CSR_REG_NAME, DIG_CSR, {{DIG_CSR_ARM, DIG_CSR_ARM_OFFSET, 1}}));

    PinML pinsTrigDebug(UTL_VOID);
    if (verboseLevel() >= 4) pinsTrigDebug = pins; // dump EVRDBG ITRG_CSR for trigger event debug
    // Generate trigger
    using namespace LTXC::PHX_HCVI::SEG1::CPIN;
    if (testCase.triggerType == VI_TRIGGER_START) {
      TriggerGenerator trigGen(trigpin, trigPinSrc, 0, 0.0, syncRefName, syncRefSrc);
      if (verboseLevel() >= 4) VERBOSE(readSegmentRegister(pinsTrigDebug, EVRDBG));
      VERBOSE(trigGen.run(VI_TRIGGER_START, isTrigSeq, pinsTrigDebug));
    }
    else {
      if (testCase.measureSamples <= 1) {
        TriggerGenerator trigGen(trigpin, trigPinSrc, testCase.measureSamples, testCase.measureDelay, syncRefName, syncRefSrc);
        if (verboseLevel() >= 4) VERBOSE(readSegmentRegister(pinsTrigDebug, EVRDBG));
        VERBOSE(trigGen.run(VI_TRIGGER_STEP, isTrigSeq, pinsTrigDebug));
      }
      else {
        // To test TriggerStep, only generate the trigger for the first half samples at the first time
        {
          TriggerGenerator trigGen(trigpin, trigPinSrc, testCase.measureSamples>>1, testCase.measureDelay, syncRefName, syncRefSrc);
          if (verboseLevel() >= 4) VERBOSE(readSegmentRegister(pinsTrigDebug, EVRDBG));
          VERBOSE(trigGen.run(VI_TRIGGER_STEP, isTrigSeq, pinsTrigDebug));
        }

        // Force another value to validate
        if (testCase.forceType == VI_FORCE_V)
          VERBOSE(VI.ForceV(testPins, (testCase.forceValue)*TRIG_STEP_VAL_ADJ_FACTOR));
        else
          VERBOSE(VI.ForceI(testPins, (testCase.forceValue)*TRIG_STEP_VAL_ADJ_FACTOR));

        // generate the trigger for the remaining half samples
        {
          unsigned roundUp(0);
          if (testCase.measureSamples % 2 != 0)
            roundUp = 1;
          TriggerGenerator trigGen(trigpin, trigPinSrc, (testCase.measureSamples>>1) + roundUp, testCase.measureDelay, syncRefName, syncRefSrc);
          if (verboseLevel() >= 4) VERBOSE(readSegmentRegister(pinsTrigDebug, EVRDBG));
          VERBOSE(trigGen.run(VI_TRIGGER_STEP, isTrigSeq, pinsTrigDebug));
        }
      }
    } // end of generate trigger

    if (verboseLevel() >= 4) {
      VERBOSE(readSegmentRegister(pinsTrigDebug, EVRDBG));
      DisplayEventConfig(__LINE__);
      DisplayEvents(__LINE__);
    }

    VERBOSE(VI.ReadMeasureAverage(testPins, actAvgResultsM1D, expAvgResultsM1D));
    VERBOSE(VI.ReadMeasureSamples(testPins, actSampleResultsM2D, expSampleResultsM2D));
    VERBOSE_CHECK(checkClose(testPins, expAvgResultsM1D, actAvgResultsM1D, tolerance));
    VERBOSE_CHECK(checkClose(testPins, expSampleResultsM2D, actSampleResultsM2D, toleranceM2D));

    VERBOSE(VI.ReadMeasureCount(testPins, count, 0));
    VERBOSE_CHECK(checkEqual(testPins, isSim() ? 0 : testCase.measureSamples, count));

    VERBOSE(VI.ClearMeasurements(testPins));
    VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
    VERBOSE(VI.DisconnectMeasureTrigger(testPins, testCase.triggerType));

    if (isFIorMICase) {
      // disconnect the cal relays
      VERBOSE(CalConnect::disconnectBoardCalResistor(iPins, testCase.resistance));
      CalConnect::connectChanHsLsRelays(iPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS | CalConnect::HS_LS);
      CalConnect::disconnectChanHfLfRelays(iPins, CalConnect::HF_CAL | CalConnect::LF_CAL);
      CalConnect::disconnectChanHsLsRelays(iPins, CalConnect::HS_CAL | CalConnect::LS_CAL);
    }

    subTestHeader("Restore Defaults");
    {
      VERBOSE(VI.SetTimeout(HCVI_TIMEOUT_DEF));
      VERBOSE(VI.ForceV(testPins, HCVI_FV_DEF, HCVI_FVRANGE_DEF));
      VERBOSE(VI.SetMeasureVRange(testPins, HCVI_MVRANGE_DEF)); // Reset measureVRange value to default
      VERBOSE(VI.SetClampsV(testPins, HCVI_CV_MAX_DEF, HCVI_CV_MIN_DEF));
      VERBOSE(VI.SetMeasureIRange(testPins, HCVI_IRANGE_DEF)); // Reset IRange value to default
      VERBOSE(VI.SetClampsI(testPins, HCVI_IRANGE_DEF)); // Reset clamp value to default
      VERBOSE_CHECK_EQUAL(testPins, false, VI.Wait(testPins));
      VERBOSE(VI.SetRailsV(testPins, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED));
      VERBOSE(VI.EnableAutomaticRails(testPins));
      VERBOSE_CHECK_EQUAL(testPins, false, VI.Wait(testPins));
    }
  }  // end of measureTriggerTestStructs loop
}

TEST(TestReadMeasureAverage)
{
  PrintTestName(true);
  using PHX_HCVI::CalConnect;

  subTestHeader("StartMeasure with VI_MEASURE_V and VI_MEASURE_I");
  {
    constexpr double resistor(1.0e3); // 1kOhm, cal resistor
    constexpr double rangeP1V(0.1);
    constexpr double mvRangeP1V(rangeP1V);
    constexpr double miRangeP1V(500.0e-6); // expected MI = 0.1V / 1K = 100.0uA, MIrange = 500.0uA
    constexpr double cvRangeP1V(rangeP1V);
    constexpr double ciRangeP1V(miRangeP1V);
    constexpr double range5MA(5.0e-3);
    constexpr double mvRange5MA(5.0); // expected MV = 5.0mA * 1K = 5.0V, MVrange = 5.0V
    constexpr double miRange5MA(range5MA);
    constexpr double cvRange5MA(mvRange5MA);
    constexpr double ciRange5MA(miRange5MA);

    struct TestStruct {
      std::string id;
      VIForceTypeS forceType;
      double forceRange;
      VIMeasureTypeS measType;
      double measRange;
      double ciRange;
      double cvRange;
      double delay;
      double avgCount;
    };
    std::vector<TestStruct> const tests {
      // id   | ForceType | forceRange | measType    | measRange | ciRange   | cvRange   | delay   | avgCount |
      { "FVMV", VI_FORCE_V, rangeP1V   , VI_MEASURE_V, mvRangeP1V, ciRangeP1V, cvRangeP1V, 500.0e-9,        1 },
      { "FVMI", VI_FORCE_V, rangeP1V   , VI_MEASURE_I, miRangeP1V, ciRangeP1V, cvRangeP1V, 500.0e-6,     1000 },
      { "FIMV", VI_FORCE_I, range5MA   , VI_MEASURE_V, mvRange5MA, ciRange5MA, cvRange5MA, 2.048e-3,     4096 },
      { "FIMI", VI_FORCE_I, range5MA   , VI_MEASURE_I, miRange5MA, ciRange5MA, cvRange5MA, 500.0e-9,        1 },
    };

    struct ForceValues {
      std::vector<double> values;

      ForceValues(const double range) {
        values.push_back(range); // positive value
        values.push_back(-range); // negative value
        values.push_back(0.0); // zero
      }
    };

    constexpr unsigned samples(100);
    const PinML testPins(pin1a);
    const int numPins(testPins.GetNumPins());
    const utl_IPinML iPins = UTL_GetInternalPinML(testPins);

    VERBOSE(VI.SetMeasureSamples(testPins, samples));

    { // connect the cal relays
      CalConnect::connectBoardGndCalRelay(iPins);
      CalConnect::connectChanHsLsRelays(iPins, CalConnect::HS_CAL | CalConnect::LS_CAL | CalConnect::GND_COMM);
      CalConnect::connectChanHfLfRelays(iPins, CalConnect::HF_CAL | CalConnect::LF_CAL);
      CalConnect::disconnectChanHsLsRelays(iPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS | CalConnect::HS_LS); // Disconnect Local Kelvin relays for B
      CalConnect::connectBoardCalResistor(iPins, resistor);
    }

    const int numCases(tests.size() * 3); // values = {range, 0, -range} for each cases
    for (auto const &test : tests) {
      VERBOSE(VI.SetTimeout(HCVI_TIMEOUT_DEF));
      const ForceValues forceValues(test.forceRange);
      for (double const forceValue : forceValues.values) {
        std::ostringstream stm;
        stm << "Subtest, " << test.id
            << ", testPins: " << testPins
            << ", forceType: " << test.forceType
            << ", forceValue: " << forceValue
            << ", forceRange: " << test.forceRange
            << ", measType: " << test.measType
            << ", measRange: " << test.measRange
            << ", delay: " << test.delay
            << ", avgCount: " << test.avgCount;
        subTestHeader(stm.str(), 3);

        VERBOSE(VI.Gate(testPins, VI_GATE_ON));
        if (test.forceType == VI_FORCE_V) {
          VERBOSE(VI.ForceV(testPins, forceValue));
        } else {
          VERBOSE(VI.ForceI(testPins, forceValue, test.forceRange)); // FI=0 with a specific range
          VERBOSE(TIME.Wait(3_msec)); // force settling
        }
        VERBOSE(VI.SetClampsV(testPins, test.cvRange, -test.cvRange));
        VERBOSE(VI.SetClampsI(testPins, test.ciRange, -test.ciRange));
        VERBOSE(VI.ClearMeasurements(testPins));
        VERBOSE(VI.StartMeasure(testPins, test.measType, VI_MEASURE_AVERAGE, test.measRange, samples, test.delay, test.avgCount));
        VERBOSE_CHECK_EQUAL(testPins, false, VI.Wait(testPins));

        const double expResult(computeExpectedResult(test.measType, test.forceType, forceValue, resistor));
        const FloatM1D expResultM1D(numPins, expResult);
        FloatM1D measResultM1D(numPins);
        VERBOSE(VI.ReadMeasureAverage(testPins, measResultM1D, expResultM1D));

        const double precision(isSim() ? PRECISION : measPrecision);
        const double tolerance((expResult != 0.0) ? expResult * precision : precision); // if expResult is zero, use precision as tolerance
        VERBOSE_CHECK_CLOSE(testPins, expResultM1D, measResultM1D, tolerance);
        VERBOSE(VI.SetMeasureIRange(testPins, HCVI_IRANGE_DEF));
        VERBOSE(VI.SetMeasureVRange(testPins, HCVI_MVRANGE_DEF));
        // FV=0V, gate off loz, disconnected
        VERBOSE(VI.Force(testPins, VI_FORCE_V, HCVI_FV_DEF, HCVI_FVRANGE_DEF, HCVI_IRANGE_DEF, HCVI_CI_MAX_DEF, HCVI_CI_MIN_DEF, VI_FORCE_REMOVE));
      }
    }

    { // disconnect the cal relays
      CalConnect::disconnectBoardCalResistor(iPins, resistor);
      CalConnect::connectChanHsLsRelays(iPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS | CalConnect::HS_LS);
      CalConnect::disconnectChanHfLfRelays(iPins, CalConnect::HF_CAL | CalConnect::LF_CAL);
      CalConnect::disconnectChanHsLsRelays(iPins, CalConnect::HS_CAL | CalConnect::LS_CAL);
    }
  }

  subTestHeader("StartMeasure with VI_MEASURE_V and VI_MEASURE_I, Ganged");
  {
    // TODO
  }

  subTestHeader("StartMeasure with VI_MEASURE_V_I");
  {
    constexpr double resistor(1.0e3); // 1kOhm, cal resistor
    constexpr unsigned samples(10);
    constexpr unsigned avgCount(10);
    constexpr double delay(10.0e-6); // 500.0e-9 * avgCount * 2, where 2 for (MV + MI)
    struct TestStruct {
      std::string id;
      VIForceTypeS forceType;
      double forceValue;
      double forceRange;
      double mvRange;
      double miRange;
      double expResult; // expected result = avgMV * avgMI
    };
    std::vector<TestStruct> const tests {
      // id    | ForceType | forceValue | forceRange | mvRange | miRange | expResult |
      { "FVMVI", VI_FORCE_V,         1.0,         1.0,     1.0 , 5.0e-3  , 1.0e-3    },
      { "FIMVI", VI_FORCE_I,      2.0e-3,      5.0e-3,     5.0 , 5.0e-3  , 4.0e-3    },
    };

    const PinML testPins(pin1a);
    const int numPins(testPins.GetNumPins());
    const utl_IPinML iPins = UTL_GetInternalPinML(testPins);

    VERBOSE(VI.SetMeasureSamples(testPins, samples));
    VERBOSE(VI.SetTimeout(HCVI_TIMEOUT_DEF));
    { // connect the cal relays
      CalConnect::connectBoardGndCalRelay(iPins);
      CalConnect::connectChanHsLsRelays(iPins, CalConnect::HS_CAL | CalConnect::LS_CAL | CalConnect::GND_COMM);
      CalConnect::connectChanHfLfRelays(iPins, CalConnect::HF_CAL | CalConnect::LF_CAL);
      CalConnect::disconnectChanHsLsRelays(iPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS | CalConnect::HS_LS); // Disconnect Local Kelvin relays for B
      CalConnect::connectBoardCalResistor(iPins, resistor);
    }

    for (auto const &test : tests) {
      std::ostringstream stm;
      stm << "Subtest, " << test.id
          << ", testPins: " << testPins
          << ", forceType: " << test.forceType
          << ", forceValue: " << test.forceValue
          << ", forceRange: " << test.forceRange
          << ", mvRange: " << test.mvRange
          << ", miRange: " << test.miRange
          << ", expResult: " << test.expResult
          << ", delay: " << delay
          << ", samples: " << samples;
      subTestHeader(stm.str(), 3);

      VERBOSE(VI.Gate(testPins, VI_GATE_ON));
      if (test.forceType == VI_FORCE_V) {
        VERBOSE(VI.Force(testPins, VI_FORCE_V, test.forceValue, test.forceRange, test.miRange, test.miRange, -test.miRange, UTL_VOID));
      } else {
        VERBOSE(VI.Force(testPins, VI_FORCE_I, test.forceValue, test.forceRange, test.mvRange, test.mvRange, -test.mvRange, UTL_VOID));
      }
      VERBOSE(VI.ClearMeasurements(testPins));
      VERBOSE(VI.StartMeasure(testPins, VI_MEASURE_V_I, VI_MEASURE_AVERAGE, test.mvRange, samples, delay, avgCount));
      VERBOSE_CHECK_EQUAL(testPins, false, VI.Wait(testPins));

      // verify measured MVI results with tolerances
      FloatM1D measResultM1D(numPins);
      VERBOSE(VI.ReadMeasureAverage(testPins, measResultM1D, test.expResult));
      VERBOSE_CHECK_CLOSE(testPins, test.expResult, measResultM1D, test.expResult * (isSim() ? PRECISION : measPrecision));
      VERBOSE(VI.ClearMeasurements(testPins));

      VERBOSE(VI.Force(testPins, VI_FORCE_V, HCVI_FV_DEF, HCVI_FVRANGE_DEF, HCVI_IRANGE_DEF, HCVI_CI_MAX_DEF, HCVI_CI_MIN_DEF, VI_FORCE_REMOVE));
    }

    { // disconnect the cal relays
      CalConnect::disconnectBoardCalResistor(iPins, resistor);
      CalConnect::connectChanHsLsRelays(iPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS | CalConnect::HS_LS);
      CalConnect::disconnectChanHfLfRelays(iPins, CalConnect::HF_CAL | CalConnect::LF_CAL);
      CalConnect::disconnectChanHsLsRelays(iPins, CalConnect::HS_CAL | CalConnect::LS_CAL);
    }
  }

  subTestHeader("StartMeasure with VI_MEASURE_V_I, Ganged");
  {
    // TODO
  }

  subTestHeader("Restore Defaults");
  {
    const PinML testPins(pin1a);
    VERBOSE(VI.ForceV(testPins, HCVI_FV_DEF, HCVI_FVRANGE_DEF));
    VERBOSE(VI.SetMeasureVRange(testPins, HCVI_MVRANGE_DEF)); // Reset measureVRange value to default
    VERBOSE(VI.SetClampsV(testPins, HCVI_CV_MAX_DEF, HCVI_CV_MIN_DEF));
    VERBOSE(VI.SetMeasureIRange(testPins, HCVI_IRANGE_DEF)); // Reset IRange value to default
    VERBOSE(VI.SetClampsI(testPins, HCVI_IRANGE_DEF)); // Reset clamp value to default
  }
}

TEST(TestReadMeasureSamples)
{
  PrintTestName(true);
  using PHX_HCVI::CalConnect;

  constexpr double invalidValue(123.4); // invalid value for measured samples

  subTestHeader("StartMeasure with VI_MEASURE_V");
  {
    constexpr double resistor(1.0e3); // 1kOhm, cal resistor
    struct TestStruct {
      std::string id;
      VIForceTypeS forceType;
      double forceRange;
      double mvRange;
      double ciRange;
      double cvRange;
      int samples;
      double delay; // in seconds
      double timeout; // in seconds
    };
    std::vector<TestStruct> const tests {
      // id   | ForceType | forceRange | mvRange  | ciRange | cvRange | samples | delay     | timeout  |
      { "FVMV", VI_FORCE_V,      0.1   ,      0.1 , 100.0e-6,      0.1,        1,   10.0e-6 ,  100.0e-3 },
      { "FIMV", VI_FORCE_I,      5.0e-3,      5.0 ,   5.0e-3,      5.0,  4/*0x40000*/,  500.0e-9 , 1.0 }, // 0 for 0x40000=262144 samples, TODO: put 4 for early integration to avoid enormous error message, replace this value when the integration is ready.
    };

    struct ForceValues {
      std::vector<double> values;

      ForceValues(const double range) {
        values.push_back(range); // positive value
        values.push_back(-range); // negative value
        values.push_back(0.0); // zero
      }
    };

    const PinML testPins(pin1a);
    const int numPins(testPins.GetNumPins());
    const utl_IPinML iPins = UTL_GetInternalPinML(testPins);

    { // connect the cal relays
      CalConnect::connectBoardGndCalRelay(iPins);
      CalConnect::connectChanHsLsRelays(iPins, CalConnect::HS_CAL | CalConnect::LS_CAL | CalConnect::GND_COMM);
      CalConnect::connectChanHfLfRelays(iPins, CalConnect::HF_CAL | CalConnect::LF_CAL);
      CalConnect::disconnectChanHsLsRelays(iPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS | CalConnect::HS_LS); // Disconnect Local Kelvin relays for B
      CalConnect::connectBoardCalResistor(iPins, resistor);
    }

    const int numCases(tests.size() * 3); // values = {range, 0, -range} for each cases
    for (auto const &test : tests) {
      VERBOSE(VI.SetTimeout(test.timeout));

      const ForceValues forceValues(test.forceRange);
      for (double const forceValue : forceValues.values) {
        std::ostringstream stm;
        stm << "Subtest, " << test.id
            << ", testPins: " << testPins
            << ", forceType: " << test.forceType
            << ", forceValue: " << forceValue
            << ", forceRange: " << test.forceRange
            << ", mvRange: " << test.mvRange
            << ", delay: " << test.delay
            << ", samples: " << test.samples;
        subTestHeader(stm.str(), 3);

        VERBOSE(VI.Gate(testPins, VI_GATE_ON));
        if (test.forceType == VI_FORCE_V) {
          VERBOSE(VI.SetMeasureVRange(testPins, test.mvRange));
          VERBOSE(VI.SetClampsI(testPins, test.ciRange, -test.ciRange));
          VERBOSE(VI.ForceV(testPins, forceValue));
        } else {
          VERBOSE(VI.SetClampsV(testPins, test.cvRange, -test.cvRange));
          VERBOSE(VI.SetMeasureIRange(testPins, test.forceRange));
          VERBOSE(VI.SetMeasureVRange(testPins, test.mvRange));
          VERBOSE(VI.ForceI(testPins, forceValue, test.forceRange)); // FI=0 with a specific range
          VERBOSE(TIME.Wait(3_msec)); // forceI settling
        }
        VERBOSE(VI.ClearMeasurements(testPins));
        VERBOSE(VI.StartMeasure(testPins, VI_MEASURE_V, VI_MEASURE_SAMPLES, test.mvRange, test.samples, test.delay));
        VERBOSE_CHECK_EQUAL(testPins, false, VI.Wait(testPins));

        const double expResult(computeExpectedResult(VI_MEASURE_V, test.forceType, forceValue, resistor));
        const FloatM2D expResultM2D(numPins, test.samples, expResult);
        FloatM2D measResultM2D(numPins, test.samples, invalidValue);
        VERBOSE(VI.ReadMeasureSamples(testPins, measResultM2D, expResultM2D));

        const double precision(isSim() ? PRECISION : measPrecision);
        const FloatM2D toleranceM2D(numPins, test.samples, (expResult != 0.0) ? expResult * precision : precision); // if expResult is zero, use precision as tolerance
        VERBOSE_CHECK_CLOSE(testPins, expResultM2D, measResultM2D, toleranceM2D);
        VERBOSE(VI.Force(testPins, VI_FORCE_V, HCVI_FV_DEF, HCVI_FVRANGE_DEF, HCVI_IRANGE_DEF, HCVI_CI_MAX_DEF, HCVI_CI_MIN_DEF, VI_FORCE_REMOVE));
        VERBOSE(VI.SetMeasureVRange(testPins, HCVI_MVRANGE_DEF));
      }
    }

    { // disconnect the cal relays
      CalConnect::disconnectBoardCalResistor(iPins, resistor);
      CalConnect::connectChanHsLsRelays(iPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS | CalConnect::HS_LS);
      CalConnect::disconnectChanHfLfRelays(iPins, CalConnect::HF_CAL | CalConnect::LF_CAL);
      CalConnect::disconnectChanHsLsRelays(iPins, CalConnect::HS_CAL | CalConnect::LS_CAL);
    }
  }

  auto fillMVIResultsM2D = [](FloatM2D &resultM2D, int startPins, int endPins, const std::pair<double, double> &values) {
    const double &mvValue(values.first);
    const double &miValue(values.second);
    const unsigned samples(resultM2D.GetSize(1));
    FloatM1D valuesM1D(samples, miValue);
    for (int idxSamples(0); idxSamples < samples; idxSamples += 2) {
      valuesM1D.SetValue(idxSamples, mvValue); // fill MV/MI values alternatively
    }

    for (int idxPins(startPins); idxPins < endPins; ++idxPins) {
      resultM2D.SetValue(idxPins, valuesM1D);
    }
  };

  subTestHeader("StartMeasure with VI_MEASURE_V_I");
  {
    constexpr double resistor(1.0e3); // 1kOhm, cal resistor
    constexpr unsigned samples(100);
    constexpr double delay(10.0e-6);
    struct TestStruct {
      std::string id;
      VIForceTypeS forceType;
      double forceRange;
      double mvRange;
      double miRange;
    };
    std::vector<TestStruct> const tests {
      // id    | ForceType | forceRange | mvRange | miRange |
      { "FVMVI", VI_FORCE_V,      1.0   ,     1.0 , 1.0e-3  },
      { "FIMVI", VI_FORCE_I,      5.0e-3,     5.0 , 5.0e-3  },
    };

    struct ForceValues {
      std::vector<double> values;

      ForceValues(const double range) {
        values.push_back(range); // positive value
        values.push_back(-range); // negative value
        values.push_back(0.0); // zero
      }
    };

    const PinML testPins(pin1a);
    const int numPins(testPins.GetNumPins());
    const utl_IPinML iPins = UTL_GetInternalPinML(testPins);

    VERBOSE(VI.SetTimeout(HCVI_TIMEOUT_DEF));
    { // connect the cal relays
      CalConnect::connectBoardGndCalRelay(iPins);
      CalConnect::connectChanHsLsRelays(iPins, CalConnect::HS_CAL | CalConnect::LS_CAL | CalConnect::GND_COMM);
      CalConnect::connectChanHfLfRelays(iPins, CalConnect::HF_CAL | CalConnect::LF_CAL);
      CalConnect::disconnectChanHsLsRelays(iPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS | CalConnect::HS_LS); // Disconnect Local Kelvin relays for B
      CalConnect::connectBoardCalResistor(iPins, resistor);
    }

    const int numCases(tests.size() * 3); // values = {range, 0, -range} for each cases
    for (auto const &test : tests) {
      const ForceValues forceValues(test.forceRange);
      for (double const forceValue : forceValues.values) {
        std::ostringstream stm;
        stm << "Subtest, " << test.id
            << ", testPins: " << testPins
            << ", forceType: " << test.forceType
            << ", forceValue: " << forceValue
            << ", forceRange: " << test.forceRange
            << ", mvRange: " << test.mvRange
            << ", miRange: " << test.miRange
            << ", delay: " << delay
            << ", samples: " << samples;
        subTestHeader(stm.str(), 3);

        VERBOSE(VI.Gate(testPins, VI_GATE_ON));
        if (test.forceType == VI_FORCE_V) {
          VERBOSE(VI.Force(testPins, VI_FORCE_V, forceValue, test.forceRange, test.miRange, test.miRange, -test.miRange, UTL_VOID));
        } else {
          VERBOSE(VI.Force(testPins, VI_FORCE_I, forceValue, test.forceRange, test.mvRange, test.mvRange, -test.mvRange, UTL_VOID));
          VERBOSE(TIME.Wait(3_msec)); // forceI settling
        }
        VERBOSE(VI.ClearMeasurements(testPins));
        VERBOSE(VI.StartMeasure(testPins, VI_MEASURE_V_I, VI_MEASURE_SAMPLES, test.mvRange, samples, delay));
        VERBOSE_CHECK_EQUAL(testPins, false, VI.Wait(testPins));

        const double expMV(computeExpectedResult(VI_MEASURE_V, test.forceType, forceValue, resistor));
        const double expMI(computeExpectedResult(VI_MEASURE_I, test.forceType, forceValue, resistor));
        FloatM2D expResultM2D(numPins, samples*2, invalidValue);
        fillMVIResultsM2D(expResultM2D, 0, numPins, {expMV, expMI});
        const double precision(isSim() ? PRECISION : measPrecision);
        const double expMVTolerance((expMV != 0.0) ? expMV * precision : precision);
        const double expMITolerance((expMI != 0.0) ? expMI * precision : precision);
        FloatM2D toleranceM2D(numPins, samples*2, 0.0); // if expResult is zero, use precision as tolerance
        fillMVIResultsM2D(toleranceM2D, 0, numPins, {expMVTolerance, expMITolerance});
        // verify measured MVI results with tolerances
        FloatM2D measResultM2D(numPins, samples*2, invalidValue);
        VERBOSE(VI.ReadMeasureSamples(testPins, measResultM2D, expResultM2D));
        VERBOSE_CHECK_CLOSE(testPins, expResultM2D, measResultM2D, toleranceM2D);
        if (test.forceType == VI_FORCE_V) {
          VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
        }
        else {
          VERBOSE(VI.Gate(testPins, VI_GATE_OFF_HIZ));
        }
        VERBOSE(VI.Force(testPins, VI_FORCE_V, HCVI_FV_DEF, HCVI_FVRANGE_DEF, HCVI_IRANGE_DEF, HCVI_CI_MAX_DEF, HCVI_CI_MIN_DEF, VI_FORCE_REMOVE));
      }
      VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
    }

    { // disconnect the cal relays
      CalConnect::disconnectBoardCalResistor(iPins, resistor);
      CalConnect::connectChanHsLsRelays(iPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS | CalConnect::HS_LS);
      CalConnect::disconnectChanHfLfRelays(iPins, CalConnect::HF_CAL | CalConnect::LF_CAL);
      CalConnect::disconnectChanHsLsRelays(iPins, CalConnect::HS_CAL | CalConnect::LS_CAL);
    }
  }

  subTestHeader("StartMeasure with VI_MEASURE_V_I, Ganged");
  {
    // TODO
  }

  subTestHeader("Restore Defaults");
  {
    const PinML testPins(pin1a);
    VERBOSE(VI.ForceV(testPins, HCVI_FV_DEF, HCVI_FVRANGE_DEF));
    VERBOSE(VI.SetMeasureVRange(testPins, HCVI_MVRANGE_DEF)); // Reset measureVRange value to default
    VERBOSE(VI.SetClampsV(testPins, HCVI_CV_MAX_DEF, HCVI_CV_MIN_DEF));
    VERBOSE(VI.SetMeasureIRange(testPins, HCVI_IRANGE_DEF)); // Reset IRange value to default
    VERBOSE(VI.SetClampsI(testPins, HCVI_IRANGE_DEF)); // Reset clamp value to default
  }
}

TEST(TestWaveform)
{
  PrintTestName(true);
  constexpr double INVALID_MEASURE_VALUE(987.65);
  std::ostringstream stm;

  UnitTestSetupObjects setupObjects("SyncTable1");
  VERBOSE_CHECK(setupObjects.Valid());
  bool isScoping(false);
  const PinML trigpinSrc("sysTrigOutMeasure1");
  const PinML trigpinMeas(isScoping ? PinML() : PinML("sysTrigOutMeasure2"));
  StringS const SyncRefTrigOutShared1ToallVi("syncRefMeasureTrigger1");
  StringS const SyncRefTrigOutShared2ToallVi("syncRefMeasureTrigger2");

  struct testWaveformStruct {
    std::shared_ptr<Waveform> wf;
    int rngIndex;
    unsigned measSamples;
  };

  auto genArbWfData = [](double start, double end, unsigned samples) -> ArbitraryWaveform::WFData {
    std::vector<double> vals;
    vals.reserve(samples);
    const double step((end - start) / samples);
    double wfVal(start);
    double minVal(start);
    double maxVal(start);
    vals.push_back(wfVal);
    for (unsigned i(1); i < samples; ++i) {
      wfVal += (i % 6 == 0) ? -(step * 3) : step;
      vals.push_back(wfVal);
      minVal = std::min(wfVal, minVal);
      maxVal = std::max(wfVal, maxVal);
    }
    return ArbitraryWaveform::WFData{vals, minVal, maxVal};
  };

  std::vector<testWaveformStruct> testWaveforms {

    // wfName,     pins,     start,      stop,    samples,   loopCount,   forceValue,     range,  sampleRate,     forceType   , rngIndex, measSamples
    { std::make_shared<RampWaveform>(RampWaveform(
      "ramp1",    pin1a,       1.0,      -0.5,         12,           0,          1.2,       2.5,        4000,     VI_FORCE_V)),        0,       240 },
    { std::make_shared<RampWaveform>(RampWaveform(
      "ramp2",    pin1a,       9.0,       6.0,        100,        2000,         10.0,      10.0,        6000,     VI_FORCE_V)),        2,       600 },
    { std::make_shared<RampWaveform>(RampWaveform(
      "ramp3",    pin1a,      45.0,       2.0,       8192,           3,         44.0,      50.0,        9000,     VI_FORCE_V)),        4,      8192 },
    { std::make_shared<RampWaveform>(RampWaveform(
      "ramp4",    pin1a,     40e-6,     30e-6,        100,        2000,        50e-6,     50e-6,       10000,     VI_FORCE_I)),        6,       200 },
    { std::make_shared<RampWaveform>(RampWaveform(
      "ramp5",    pin1a,      1e-3,     -1e-3,         10,      262144,       0.9e-3,      5e-3,       10000,     VI_FORCE_I)),        8,       300 },
    { std::make_shared<RampWaveform>(RampWaveform(
      "ramp6",    pin1a,     45e-3,      5e-3,        100,           0,        44e-3,    500e-3,        2500,     VI_FORCE_I)),       10,       300 },
    //      wfName, pins,                           wfData, samples, loopCount, forceValue,   range, sampleRate, forceType   , rngIndex, measSamples
    { std::make_shared<ArbitraryWaveform>(ArbitraryWaveform(
      "arbitrary1", pin1a, genArbWfData( -5.0,   5.0,   60),     60,         2,      -4.0,     5.0,       9000, VI_FORCE_V)),        1,          60 },
    { std::make_shared<ArbitraryWaveform>(ArbitraryWaveform(
      "arbitrary2", pin1a, genArbWfData( 45.0,   2.0, 4096),   4096,         3,      44.0,    50.0,      10000, VI_FORCE_V)),        4,        4096 },
    { std::make_shared<ArbitraryWaveform>(ArbitraryWaveform(
      "arbitrary3", pin1a, genArbWfData(-5e-6, -2e-6,   12),     12,         0,     -4e-6,    5e-6,      30000, VI_FORCE_I)),        5,          12 },
    { std::make_shared<ArbitraryWaveform>(ArbitraryWaveform(
      "arbitrary4", pin1a, genArbWfData(45e-6, 35e-6,  300),    300,      5000,     43e-6,  500e-6,      60000, VI_FORCE_I)),        7,         300 },
    { std::make_shared<ArbitraryWaveform>(ArbitraryWaveform(
      "arbitrary5", pin1a, genArbWfData(20e-3, 40e-3, 4096),   4096,       500,     19e-3,   50e-3,      40000, VI_FORCE_I)),        9,        4096 },
    { std::make_shared<ArbitraryWaveform>(ArbitraryWaveform(
      "arbitrary6", pin1a, genArbWfData( 0.08,  0.09,  300),    300,         0,     0.081,     5.0,      10000, VI_FORCE_I)),       11,         600 },
  };

  // connect the cal relays
  constexpr double resistor(1.0e3); // 1kOhm, cal resistor
  const utl_IPinML iPins = UTL_GetInternalPinML(pin1a);
  {
    CalConnect::connectBoardGndCalRelay(iPins);
    CalConnect::connectChanHsLsRelays(iPins, CalConnect::HS_CAL | CalConnect::LS_CAL | CalConnect::GND_COMM);
    CalConnect::connectChanHfLfRelays(iPins, CalConnect::HF_CAL | CalConnect::LF_CAL);
    CalConnect::disconnectChanHsLsRelays(iPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS | CalConnect::HS_LS); // Disconnect Local Kelvin relays for 
    CalConnect::connectBoardCalResistor(iPins, resistor);
  }

  std::vector<VITriggerTypeS> testTriggers { static_cast<VI_TRIGGER_TYPE>(-1), VI_TRIGGER_START, VI_TRIGGER_STEP };
  const unsigned numTriggers(testTriggers.size());
  unsigned idxTrigger(0);

  unsigned const cntMax(testWaveforms.size());
  unsigned cnt(0);
  for (auto& testWf : testWaveforms) {
    const VITriggerTypeS trigger(testTriggers[idxTrigger % numTriggers]);
    ++idxTrigger;

    const PinML& testPins(testWf.wf->getPins());
    stm.str(""); stm.clear();
    stm << "Subtest " << (++cnt) << "/" << cntMax << ", pins, " << testPins.GetName() << ", ";
    if (trigger == -1) {
      stm << "VI_TRIGGER_TYPE::VI_TRIGGER_CPU";
    }
    else {
      stm << trigger;
    }
    stm << ", " << testWf.wf->print();
    subTestHeader(stm.str(), 3);

    if ((trigger != VI_TRIGGER_START) && (trigger != VI_TRIGGER_STEP)) {
      // for CPU trigger test
      //   1. avoid high frequency waveform since measured value may not be stable yet.
      //   2. avoid small step value since cannot distinguish ripple and waveform value.
      if (testWf.wf->getSamples() > 1000) { // consider test cases, skip waveforms with large samples.
        stm.str(""); stm.clear();
        stm << "skip";
        subTestHeader(stm.str(), 3);
        continue;
      }
    }

    VERBOSE(VI.InitializeMeasure(testPins));
    VERBOSE(VI.SetInvalidMeasureValue(testPins, INVALID_MEASURE_VALUE));

    testWf.wf->setup(); // waveform definition.
    testWf.wf->select();

    // VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_REMOTE));
    VERBOSE(VI.Gate(testPins, VI_GATE_ON));
    if (testWf.wf->getForceType() == VI_FORCE_V) {
      VERBOSE(VI.SetMeasureIRange(testPins, HCVI_IRANGE_DEF));
      VERBOSE(VI.SetClampsI(testPins, HCVI_CI_MAX_DEF, HCVI_CI_MIN_DEF));
      VERBOSE(VI.ForceV(testPins, testWf.wf->getForceValue(), testWf.wf->getRange()));
      VERBOSE(VI.SetMeasureVRange(testPins, testWf.wf->getRange()));
    }
    else {
      VERBOSE(VI.SetMeasureVRange(testPins, HCVI_MVRANGE_DEF));
      VERBOSE(VI.SetClampsV(testPins, HCVI_CV_MAX_DEF, HCVI_CV_MIN_DEF));
      VERBOSE(VI.ForceI(testPins, testWf.wf->getForceValue(), testWf.wf->getRange()));
      VERBOSE(TIME.Wait(3_msec)); // forceI settling
    }

    if (trigger == VI_TRIGGER_START || trigger == VI_TRIGGER_STEP) {
      VERBOSE(VI.ConnectSourceTrigger(testPins, trigger, SyncRefTrigOutShared1ToallVi));
      VERBOSE(VI.ConnectMeasureTrigger(testPins, trigger, SyncRefTrigOutShared2ToallVi));
    }

    VERBOSE(VI.PrepareWaveform());

    const unsigned samples(testWf.measSamples);
    const double sampleRate(testWf.wf->getSampleRate());
    const double measDelay(1.0 / sampleRate);
    VERBOSE(VI.SetMeasureDelay(testPins, measDelay));
    VERBOSE(VI.SetTimeout(measDelay * samples + 1));
    VERBOSE(VI.SetBandwidth(testPins, 160_kHz));
    if (testWf.wf->getForceType() == VI_FORCE_V) {
      VERBOSE(VI.SetMeasureVRange(testPins, testWf.wf->getRange()));
    }
    else {
      VERBOSE(VI.SetMeasureIRange(testPins, testWf.wf->getRange()));
    }

    if (isScoping) {
      if (trigger == VI_TRIGGER_START || trigger == VI_TRIGGER_STEP) VERBOSE(VI.DisconnectMeasureTrigger(testPins, trigger));
      VI_MEASURE_TYPE scopeType(testWf.wf->getForceType() == VI_FORCE_V ? VI_MEASURE_V : VI_MEASURE_I);
      unsigned scopeSamples(samples * 6);
      scopeSamples = (scopeSamples > HCVI_MEASURE_SAMPLES_MAX) ? HCVI_MEASURE_SAMPLES_MAX : scopeSamples;
      double scopeMeasDelay((measDelay / 3 < HCVI_MEASURE_DELAY_MIN) ? HCVI_MEASURE_DELAY_MIN : measDelay / 3);
      VERBOSE(VI.StartMeasure(testPins, scopeType, VI_MEASURE_SAMPLES, testWf.wf->getRange(), scopeSamples, scopeMeasDelay));
    }

    // measure setup for CPU trigger.
    double expVal(testWf.wf->getAvgVal());
    double tolerence(expVal * PRECISION);
    const double lsb(getRangeInfo(testWf.wf->getRange(), 1.0, testWf.wf->getForceType()).lsb);
    FloatM1D wfData(testWf.wf->generateData());
    SITE activeSite(ActiveSites.Begin().GetValue());

    VI_MEASURE_TYPE measType(testWf.wf->getForceType() == VI_FORCE_V ? VI_MEASURE_V : VI_MEASURE_I);
    if (trigger != VI_TRIGGER_START && trigger != VI_TRIGGER_STEP) { // CPU trigger
      if (!isScoping) {
        VERBOSE(VI.StartMeasure(testPins, measType, VI_MEASURE_SAMPLES, testWf.wf->getRange(), samples, measDelay));
      }
    }

    testWf.wf->start();

    if (trigger == VI_TRIGGER_STEP) {
      FloatM2D firstResultM2D;
      double expVal(wfData[0][activeSite]);
      FloatM2D expTriStepResultM2D(testPins.GetNumPins(), samples - 1, 0);
      FloatM2D tolerenceM2D(testPins.GetNumPins(), samples - 1, PRECISION);
      if (!isScoping) {
        VERBOSE(VI.SetMeasureSamples(testPins, 1));
        if (measType == VI_MEASURE_V) {
          VERBOSE(VI.MeasureVSamples(testPins, firstResultM2D, expVal));
        }
        else {
          VERBOSE(VI.MeasureISamples(testPins, firstResultM2D, expVal));
        }
        VERBOSE_CHECK_CLOSE(testPins, expVal, firstResultM2D, testWf.wf->getTolerence(expVal, lsb));

        for (int i(0); i < testPins.GetNumPins(); ++i) {
          for (int j(0); j < samples - 1; ++j) {
            expVal = wfData[j % testWf.wf->getSamples()][activeSite];
            tolerence = testWf.wf->getTolerence(expVal, lsb);
            expTriStepResultM2D.SetValue(i, j, wfData[j % testWf.wf->getSamples()]);
            tolerenceM2D.SetValue(i, j, tolerence);
          }
        }
        VERBOSE(VI.ClearMeasurements(testPins));
        VERBOSE(VI.StartMeasure(testPins, measType, VI_MEASURE_SAMPLES, testWf.wf->getRange(), samples - 1, measDelay));
      }

      TriggerGenerator trigGen(trigpinMeas, trigpinSrc, samples - 1, measDelay, SyncRefTrigOutShared2ToallVi, SyncRefTrigOutShared1ToallVi);
      VERBOSE(trigGen.run(trigger));

      if (!isScoping) {
        FloatM2D resultM2D;
        VERBOSE(VI.ReadMeasureSamples(testPins, resultM2D, expTriStepResultM2D));
        VERBOSE_CHECK_CLOSE(testPins, expTriStepResultM2D, resultM2D, tolerenceM2D);
      }
    }
    else if (trigger == VI_TRIGGER_START) {
      FloatM2D expTriStartResultM2D(testPins.GetNumPins(), samples, 0);
      FloatM2D tolerenceM2D(testPins.GetNumPins(), samples, PRECISION);
      if (!isScoping) {
        for (int i(0); i < testPins.GetNumPins(); ++i) {
          expVal = wfData[0][activeSite];
          tolerence = testWf.wf->getTolerence(expVal, lsb);
          expTriStartResultM2D.SetValue(i, 0, wfData[0]);
          tolerenceM2D.SetValue(i, 0, tolerence);
          for (int j(1); j < samples; ++j) {
            expVal = wfData[(j - 1) % testWf.wf->getSamples()][activeSite];
            tolerence = testWf.wf->getTolerence(expVal, lsb);
            expTriStartResultM2D.SetValue(i, j, wfData[(j - 1) % testWf.wf->getSamples()]);
            tolerenceM2D.SetValue(i, j, tolerence);
          }
        }
        VERBOSE(VI.ClearMeasurements(testPins));
        VERBOSE(VI.StartMeasure(testPins, measType, VI_MEASURE_SAMPLES, testWf.wf->getRange(), samples, measDelay));
      }

      TriggerGenerator trigGen(trigpinMeas, trigpinSrc, 0, 0.0, SyncRefTrigOutShared2ToallVi, SyncRefTrigOutShared1ToallVi);
      VERBOSE(trigGen.run(trigger));

      if (!isScoping) {
        FloatM2D resultM2D;
        VERBOSE(VI.ReadMeasureSamples(testPins, resultM2D, expTriStartResultM2D));
        VERBOSE_CHECK_CLOSE(testPins, expTriStartResultM2D, resultM2D, tolerenceM2D);
      }
    }
    else {
      if (!isScoping) {
        const FloatM2D simResultM2D = [&] () -> FloatM2D {
          if (isSim()) {
            FloatM2D resultM2D(testPins.GetNumPins(), samples);
            for (int i(0); i < testPins.GetNumPins(); ++i) {
              for (int j(0); j < samples; ++j) {
                resultM2D.SetValue(i, j, wfData[j % testWf.wf->getSamples()]);
              }
            }
            return resultM2D;
          }
          return FloatM2D(testPins.GetNumPins(), samples, expVal);
        } ();

        FloatM2D resultM2D;
        VERBOSE(VI.ReadMeasureSamples(testPins, resultM2D, simResultM2D));
        testWf.wf->checkCpuTriggerResult(resultM2D, lsb);
      }
    }

    if (isScoping) VERBOSE(TIME.Wait(measDelay * samples * 1.6));

    testWf.wf->stop();
    testWf.wf->deleteWf();

    if (isScoping) {
      VERBOSE(VI.Wait(testPins));
      FloatM2D resultM2D;
      VERBOSE(VI.ReadMeasureSamples(testPins, resultM2D, 0));
      DUMP(testPins, resultM2D);
    }

    if (trigger == VI_TRIGGER_START || trigger == VI_TRIGGER_STEP) {
      VERBOSE(VI.DisconnectSourceTrigger(testPins, trigger));
      VERBOSE(VI.DisconnectMeasureTrigger(testPins, trigger));
    }
    VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
    
    // VERBOSE(VI.Disconnect(testPins));
    VERBOSE(VI.SetInvalidMeasureValue(testPins, UTL_FAIL_VALUE));
    VERBOSE(VI.SetMeasureVRange(testPins, HCVI_MVRANGE_DEF));
    VERBOSE(VI.SetMeasureIRange(testPins, HCVI_IRANGE_DEF));
    VERBOSE(VI.SetMeasureSamples(testPins, HCVI_MEASURE_SAMPLES_DEF));
    VERBOSE(VI.ClearMeasurements(testPins));
    VERBOSE(VI.SetRailsV(testPins, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN));
    VERBOSE(VI.EnableAutomaticRails(testPins));
    VERBOSE(VI.Wait(testPins));

    { // disconnect the cal relays
      CalConnect::disconnectBoardCalResistor(iPins, resistor);
      CalConnect::connectChanHsLsRelays(iPins, CalConnect::LOCAL_HS | CalConnect::LOCAL_LS | CalConnect::HS_LS);
      CalConnect::disconnectChanHfLfRelays(iPins, CalConnect::HF_CAL | CalConnect::LF_CAL);
      CalConnect::disconnectChanHsLsRelays(iPins, CalConnect::HS_CAL | CalConnect::LS_CAL);
    }
  }

  subTestHeader("Restore Defaults");
  {
    VERBOSE(VI.ForceV(pin1a, HCVI_FV_DEF, HCVI_FVRANGE_DEF));
    VERBOSE(VI.SetMeasureVRange(pin1a, HCVI_MVRANGE_DEF)); // Reset measureVRange value to default
    VERBOSE(VI.SetClampsV(pin1a, HCVI_CV_MAX_DEF, HCVI_CV_MIN_DEF));
    VERBOSE(VI.SetMeasureIRange(pin1a, HCVI_IRANGE_DEF)); // Reset IRange value to default
    VERBOSE(VI.SetClampsI(pin1a, HCVI_IRANGE_DEF)); // Reset clamp value to default
  }
}

//------------------------------------------------------------------------------
// Test SYS.Connect functionality
//------------------------------------------------------------------------------
TEST(TestSysConnect)
{
  PrintTestName(true);

  const double force0V(0.0);
  const double forceV(2.0);
  const double forceVRange(2.5);
  const FloatM tolerance(0.1 * forceVRange);
  const double dmmRange (10); // 10V
  const double dmmResolution(100e-6); // 100uV
  const double simValue (888.777);
  const PinM dmmPin("dmmPin");
  CHECK(dmmPin.Valid());
  std::stringstream ss;

  const Sites savedSites(ActiveSites);
  RunTime.SetActiveSites(SITE_1); // only enable single site (SITE_1)

  struct SysConTestStruct {
    std::string id;
    SYS_CONNECT_PATH path;
    SYS_CONNECT_MODE mode;
  };

  std::vector<SysConTestStruct> const tests {
    // id                | path                       | mode
    { "SysConnect SE",     SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_SE     },
    // { "SysConnect Local",  SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_LOCAL  },
    // { "SysConnect Remote", SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_REMOTE },
    // { "SysConnect VM",     SYS_PATH_INSTRUMENT_REPLACE, SYS_VI_MODE_VM     },
  };

  // Configure DMM
  subTestHeader("Configure DMM", 4);
  {
    DMM.Initialize       (dmmPin);
    DMM.SetMeasureMode   (dmmPin, DMM_MODE_MEASURE_V);
    DMM.SetMeasureSamples(dmmPin, 10);
  }

  subTestHeader("Verify SYS.Connect connection with DMM");
  {
    FloatM expectedVal(0);
    FloatM measuredVal(0);
    const PinML testPin(pin1b);

    for (auto const &test : tests) {
      for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
        const SITE site(sItr.GetValue());
        SiteSetRestore siteSetRestore(site);

        ss.str(""); ss.clear();
        ss << test.id << "Site: " << site << " Pin: " << testPin << " DMM Pin: " << dmmPin << " Mode: " << test.mode;
        subTestHeader(ss.str(), 4);

        VERBOSE(SYS.Connect(
          testPin, test.path,           test.mode,
          dmmPin,  SYS_PATH_INSTRUMENT, SYS_DMM_MODE_MEASURE_V));

        // Setup ForceV on testPin
        ss.str(""); ss.clear();
        ss << "ForceV " << forceV << " ForceVRange " << forceVRange;
        subTestHeader(ss.str(), 4);
        VERBOSE(VI.ForceV(testPin, forceV, forceVRange));
        VERBOSE(VI.Gate(testPin, VI_GATE_ON));

        // Measure on dmmPin
        expectedVal = (!isSim() ? forceV : simValue);
        VERBOSE(DMM.Measure(dmmPin, FloatS(dmmRange), FloatS(dmmResolution), measuredVal, simValue));
        VERBOSE_CHECK(checkClose(expectedVal, measuredVal, tolerance));

        VERBOSE(VI.ForceV(testPin, force0V));
        VERBOSE(VI.Gate(testPin, VI_GATE_OFF_LOZ));

        // Disconnect testPin and DMM
        VERBOSE(SYS.Disconnect(testPin, dmmPin));

        // Restore Defaults
        VI.ForceV(testPin, HCVI_FV_DEF);
      }
      VERBOSE(SYS.DisconnectAll());
    }
  }

  RunTime.SetActiveSites(savedSites); // Restore active sites
}

TEST(TestMeasureClearInit)
{
  PrintTestName(true);

  const Sites savedSites(ActiveSites);
  SITE activeSite(savedSites.Begin().GetValue());
  const PinML testPins(pinsA);
  const int numPins(testPins.GetNumPins());

  UnitTestSetupObjects setupObjects("SyncTable1");
  VERBOSE_CHECK(setupObjects.Valid());

  const StringS syncRefStart("syncRefMeasureTrigger1");
  IntM1D syncRefLineM1D(numPins, 0);
  VERBOSE(UTL_GetSyncRefDestinationLine(syncRefStart, testPins, syncRefLineM1D));
  const unsigned syncRefLine(syncRefLineM1D[activeSite][0]);

  subTestHeader("Test for ClearMeasurements");
  {
    // Expected register values (non-default)
    UnsignedM1D expDigCsrArmM1D(numPins, 1);
    UnsignedM1D expDigCsrEnM1D(numPins, 1);
    UnsignedM1D expDigCsrTreM1D(numPins, 1);
    IntM1D expDigCsrTrM1D(numPins, syncRefLine);

    // Set up measurement for all pins using the non-default parameters
    subTestHeader("Set up measurement for all pins using the non-default parameters", 3);
    VERBOSE(VI.ClearMeasurements(testPins));
    VERBOSE(VI.ConnectMeasureTrigger(testPins, VI_TRIGGER_START, syncRefStart));
    VERBOSE(VI.StartMeasure(testPins, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 8192, 1.1e-3, 2048));

    // Check register values before ClearMeasurements
    CHECK_REGISTER(testPins, DIG_CSR, DIG_CSR_ARM, DIG_CSR_ARM_OFFSET, expDigCsrArmM1D);
    CHECK_REGISTER(testPins, DIG_CSR, DIG_CSR_EN,  DIG_CSR_EN_OFFSET,  expDigCsrEnM1D);
    CHECK_REGISTER(testPins, DIG_CSR, DIG_CSR_TRE, DIG_CSR_TRE_OFFSET, expDigCsrTreM1D);
    CHECK_REGISTER(testPins, DIG_CSR, DIG_CSR_TR,  DIG_CSR_TR_OFFSET,  expDigCsrTrM1D);

    // Site-loop
    for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
      SITE site(*sItr);

      // Enable this site only
      RunTime.SetActiveSites(site);

      // Expected register values (default)
      expDigCsrArmM1D[site] = DIG_CSR_ARM_RESET;
      expDigCsrEnM1D [site] = DIG_CSR_EN_RESET;
      expDigCsrTreM1D[site] = DIG_CSR_TRE_RESET;
      expDigCsrTrM1D [site] = DIG_CSR_TR_RESET;

      VERBOSE(VI.ClearMeasurements(testPins));
      if (isSim()) {
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());
        const utl_IPinML ipins(UTL_GetInternalPinML(testPins));
        for (utl_IPinMLIter pinIter(ipins.Begin()); !pinIter.End(); ++pinIter) {
          const Core::ResourceItem &rsrcItem((*pinIter).GetTesterBusResourceItem());
          reg.setResource(rsrcItem);
          reg.write(DIG_CSR, DIG_CSR_ARM_WE | DIG_CSR_EN_WE | DIG_CSR_TR_WE);
        }
      }

      // Enable all sites
      RunTime.SetActiveSites(savedSites);

      // Check register values all sites
      CHECK_REGISTER(testPins, DIG_CSR, DIG_CSR_ARM, DIG_CSR_ARM_OFFSET, expDigCsrArmM1D);
      CHECK_REGISTER(testPins, DIG_CSR, DIG_CSR_EN,  DIG_CSR_EN_OFFSET,  expDigCsrEnM1D);
      CHECK_REGISTER(testPins, DIG_CSR, DIG_CSR_TRE, DIG_CSR_TRE_OFFSET, expDigCsrTreM1D);
      CHECK_REGISTER(testPins, DIG_CSR, DIG_CSR_TR,  DIG_CSR_TR_OFFSET,  expDigCsrTrM1D);
    }
    VERBOSE(VI.DisconnectMeasureTrigger(testPins, VI_TRIGGER_START));
  }

  subTestHeader("Test for InitializeMeasure");
  {
    // Expected register values (non-default)
    UnsignedM1D expDigCsrArmM1D(numPins, 1);
    UnsignedM1D expDigCsrEnM1D(numPins, 1);
    UnsignedM1D expDigCsrTreM1D(numPins, 1);
    UnsignedM1D expDigCsrTrM1D(numPins, syncRefLine);

    // Set up measurement for all pins using the non-default parameters
    subTestHeader("Set up measurement for all pins using the non-default parameters", 3);
    VERBOSE(VI.ClearMeasurements(testPins));
    VERBOSE(VI.ConnectMeasureTrigger(testPins, VI_TRIGGER_START, syncRefStart));
    VERBOSE(VI.StartMeasure(testPins, VI_MEASURE_I, VI_MEASURE_SAMPLES, 5.0, 8192, 1.1e-3, 2048));

    // Site-loop Test
    for (SiteIter sItr(savedSites.Begin()); !sItr.End(); ++sItr) {
      SITE site(*sItr);

      // Enable current site
      RunTime.SetActiveSites(site);

      // Expected register values (default)
      expDigCsrArmM1D[site] = DIG_CSR_ARM_RESET;
      expDigCsrEnM1D [site] = DIG_CSR_EN_RESET;
      expDigCsrTreM1D[site] = DIG_CSR_TRE_RESET;
      expDigCsrTrM1D [site] = DIG_CSR_TR_RESET;

      VERBOSE(VI.InitializeMeasure(testPins));
      if (isSim()) {
        Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
        Core::Register &reg(hwc.getRegister());
        const utl_IPinML ipins(UTL_GetInternalPinML(testPins));
        for (utl_IPinMLIter pinIter(ipins.Begin()); !pinIter.End(); ++pinIter) {
          const Core::ResourceItem &rsrcItem((*pinIter).GetTesterBusResourceItem());
          reg.setResource(rsrcItem);
          reg.write(DIG_CSR, DIG_CSR_ARM_WE | DIG_CSR_EN_WE | DIG_CSR_TR_WE);
        }
      }

      // Enable all sites
      RunTime.SetActiveSites(savedSites);

      // Check register values all sites
      CHECK_REGISTER(testPins, DIG_CSR, DIG_CSR_ARM, DIG_CSR_ARM_OFFSET, expDigCsrArmM1D);
      CHECK_REGISTER(testPins, DIG_CSR, DIG_CSR_EN,  DIG_CSR_EN_OFFSET,  expDigCsrEnM1D);
      CHECK_REGISTER(testPins, DIG_CSR, DIG_CSR_TRE, DIG_CSR_TRE_OFFSET, expDigCsrTreM1D);
      CHECK_REGISTER(testPins, DIG_CSR, DIG_CSR_TR,  DIG_CSR_TR_OFFSET,  expDigCsrTrM1D);
    }
    VERBOSE(VI.DisconnectMeasureTrigger(testPins, VI_TRIGGER_START));
  }
}

// TODO: enable after VI.ReadAlarms is implemented
// TEST(TestReadAlarms)
// {
//   PrintTestName(true);
//   std::ostringstream stm;

//   const PinML pinsA("pin1a+pin2a+pin3a+pin4a");
//   const PinML pinsB("pin1b+pin2b");
//   const PinML testedPinsA("pin1a+pin3a+pin4a");
//   const PinML testedPinsB("pin1b");
//   const PinML untestedPinsA("pin2a");
//   const PinML untestedPinsB("pin2b");
//   const unsigned numPinsA(pinsA.GetNumPins());
//   const unsigned numPinsB(pinsB.GetNumPins());
//   const unsigned numTestedPinsA(testedPinsA.GetNumPins());
//   const unsigned numTestedPinsB(testedPinsB.GetNumPins());
//   const unsigned numUntestedPinsA(untestedPinsA.GetNumPins());
//   const unsigned numUntestedPinsB(untestedPinsB.GetNumPins());
//   constexpr unsigned CH_CSR1_CLAMP_ERR_MAX(0x1);
//   constexpr unsigned CH_CSR1_CLAMP_ERR_MIN(0x2);
//   constexpr unsigned CH_CSR1_WDOG_GATE_ERR(0x1);
//   constexpr unsigned CH_CSR1_WDOG_SM_GATE_ON(0x1);
//   constexpr unsigned CH_CSR1_WDOG_SM_GATE_ERR(0x3);
//   constexpr unsigned ALARM_MASK(VI_ALARM_CLAMP_MAX + VI_ALARM_CLAMP_MIN + VI_ALARM_CLAMP + VI_ALARM_DUTY_CYCLE + VI_ALARM_GATE + VI_ALARM_TRANSIENT_HIGHLIMIT + VI_ALARM_TRANSIENT_LOWLIMIT + VI_ALARM_NONE);

//   IntM1D expDutyCycleGateAlarmStatus(numPinsA, (VI_ALARM_DUTY_CYCLE | VI_ALARM_GATE));
//   for (int i(0); i < numPinsA; ++i) {
//     if (pinsA[i] == "pin2a") {
//       expDutyCycleGateAlarmStatus.SetValue(i, VI_ALARM_NONE);
//     }
//   }

//   IntM1D expMaxClampAlarmStatus(numPinsB, (VI_ALARM_CLAMP_MAX | VI_ALARM_CLAMP));
//   IntM1D expMinClampAlarmStatus(numPinsB, (VI_ALARM_CLAMP_MIN | VI_ALARM_CLAMP));
//   for (int i(0); i < numPinsB; ++i) {
//     if (pinsB[i] == "pin2b") {
//       expMaxClampAlarmStatus.SetValue(i, VI_ALARM_NONE);
//       expMinClampAlarmStatus.SetValue(i, VI_ALARM_NONE);
//     }
//   }

//   // ReadAlarms to test: 
//   // VI_ALARM_CLAMP_MAX           (   1) - Max clamps activated
//   // VI_ALARM_CLAMP_MIN           (   2) - Min clamps activated
//   // VI_ALARM_CLAMP               (   4) - Either clamp min/max activated
//   // VI_ALARM_DUTY_CYCLE          (   8) - Not used in HCVI // TODO: need confirmation
//   // VI_ALARM_GATE                (  16) - Pulse power supply exceeded max time while gated on
//   // VI_ALARM_TRANSIENT_HIGHLIMIT ( 512) - Transient upper limit detected
//   // VI_ALARM_TRANSIENT_LOWLIMIT  (1024) - Transient lower limit detected
//   // VI_ALARM_NONE                (   0) - No alarms latched

//   subTestHeader("VI_ALARM_CLAMP_MAX/MIN");
//   {
//     // First force a small voltage with large clamps and let the signal settle, then update clamps and read alarm.
//     // Remember to clear alarms after force value has settled and check again if they persist. The pin1b pins (1kOhms cal resistor)
//     // will be connected using a voltage of 0.5V, at 500uA (0.5V / 1kOhm), so set clamps to 5mA and verify that no alarms
//     // are latched. Then set clamps to 50uA and verify max clamp alarm is latched. Then repeat for minimum clamps using -2V.
//     // Leave out a single pin, pin2b, to verify ReadAlarms works on a per-channel basis.

//     // Set up connection
//     VERBOSE(VI.SetMeasureIRange(testedPinsB, 500.0e-3));
//     VERBOSE(VI.SetClampsI(testedPinsB, 500.0e-3, -500.0e-3));
//     VERBOSE(VI.ForceV(testedPinsB, HCVI_FV_DEF));
//     // TODO: connect 1K cal resistor to pin1b
//     // VERBOSE(VI.Connect(testedPinsB, VI_TO_DUT, VI_MODE_LOCAL));
//     VERBOSE(VI.Gate(testedPinsB, VI_GATE_ON));

//     // Force 0.5V at 500uA for testedPinsB and test the 500mA clamps do not raise an alarm
//     VERBOSE(VI.ForceV(testedPinsB, 0.5, 1.0));
//     VERBOSE(TIME.Wait(10.0e-3));
//     VERBOSE(VI.ReadAlarms(testedPinsB)); // clear alarms after voltage settles
//     VERBOSE_CHECK_EQUAL(testedPinsB, VI_ALARM_NONE, (ALARM_MASK & VI.ReadAlarms(testedPinsB, 0)));
//     CHECK_REGISTER(testedPinsB, CH_CSR1, CH_CSR1_CLAMP_ERR, CH_CSR1_CLAMP_ERR_OFFSET, 0);

//     // Change clamps to 50uA to latch the max clamp alarm for vibTestPins, verify untestedPin is unlatched
//     VERBOSE(VI.SetClampsI(testedPinsB, 50.0e-6, -50.0e-6));
//     VERBOSE(TIME.Wait(10.0e-3));
//     VERBOSE(VI.ReadAlarms(testedPinsB));
//     VERBOSE_CHECK_EQUAL(testedPinsB, expMaxClampAlarmStatus, (ALARM_MASK & VI.ReadAlarms(testedPinsB, 0)));
//     CHECK_REGISTER(testedPinsB, CH_CSR1, CH_CSR1_CLAMP_ERR, CH_CSR1_CLAMP_ERR_OFFSET, CH_CSR1_CLAMP_ERR_MAX);
//     CHECK_REGISTER(untestedPinsB, CH_CSR1, CH_CSR1_CLAMP_ERR, CH_CSR1_CLAMP_ERR_OFFSET, 0);

//     // Repeat test for VI_ALARM_CLAMP_MIN
//     VERBOSE(VI.SetClampsI(testedPinsB, 500.0e-3, -500.0e-3));
//     VERBOSE(VI.ForceV(testedPinsB, -0.5, 2.5));
//     VERBOSE(TIME.Wait(10.0e-3));
//     VERBOSE(VI.ReadAlarms(testedPinsB)); // clear alarms after voltage settles
//     VERBOSE_CHECK_EQUAL(testedPinsB, VI_ALARM_NONE, (ALARM_MASK & VI.ReadAlarms(testedPinsB, 0)));
//     CHECK_REGISTER(testedPinsB, CH_CSR1, CH_CSR1_CLAMP_ERR, CH_CSR1_CLAMP_ERR_OFFSET, 0);

//     // Change clamps to -50uA to latch the min clamp alarm for testedPinsB, verify untestedPin is unlatched
//     VERBOSE(VI.SetClampsI(testedPinsB, 50.0e-6, -50.0e-6));
//     VERBOSE(TIME.Wait(10.0e-3));
//     VERBOSE(VI.ReadAlarms(testedPinsB)); // clear alarms after voltage settles
//     VERBOSE_CHECK_EQUAL(testedPinsB, expMinClampAlarmStatus, (ALARM_MASK & VI.ReadAlarms(testedPinsB, 0)));
//     CHECK_REGISTER(testedPinsB, CH_CSR1, CH_CSR1_CLAMP_ERR, CH_CSR1_CLAMP_ERR_OFFSET, CH_CSR1_CLAMP_ERR_MIN);
//     CHECK_REGISTER(untestedPinsB, CH_CSR1, CH_CSR1_CLAMP_ERR, CH_CSR1_CLAMP_ERR_OFFSET, 0);

//     // Restore default conditions
//     VERBOSE(VI.Initialize(testedPinsB));
//     // TODO: disconnect 1K cal resistor from pin1b
//   }

//   subTestHeader("VI_ALARM_DUTY_CYCLE/GATE");
//   {
//     // The Gate on error flag is set when the Power Region Detector increments the thermal shutdown counter and it 
//     // reaches a value over 200, which causes a thermal shutdown of the board. The duty cycle error bit is not used 
//     // in HCVI (like in FPVIx and FPVI), but if there is a gate on alarm, the ReadAlarms() API will return both gate on
//     // and duty cycle alarms as latched, so test the gate on bit is latched on the register and that the driver returns both.

//     // The thermal shutdown counter uses a look-up table for counting up and down depending on the voltage/current.
//     // The testedPinsA pins (10 Ohms cal resistor) will be used and the current must be over 250mA, so choose
//     // Region_3[3] at 1.25A and 12.5V (1.25A * 10Ohm) which should take 80ms at pulsing current to reach the
//     // thermal shutdown state (see the Functional Specification section "Gate Credit and Thermal Shutdown" and Table
//     // "Count-Up Rate Look-up Table").

//     // Force 1.25A in 10ms increments and verify the gate/duty cycle alarms are not set. Then, wait another 10ms to
//     // ensure enough time has passed for the CPLD to increment the counter over 200, gate off, and set the error flag.
//     // Leave out a single pin, pin2ah, to verify ReadAlarms works on a per-channel basis.

//     // Set up connection
//     VERBOSE(VI.SetClampsV(testedPinsA, 25.0, -25.0));
//     VERBOSE(VI.ForceI(testedPinsA, HCVI_FV_DEF));
//     // TODO: connect 10 Ohm cal resistor to testedPinsA
//     // VERBOSE(VI.Connect(testedPinsA, VI_TO_DUT, VI_MODE_LOCAL));
//     VERBOSE(VI.Gate(testedPinsA, VI_GATE_ON));
//     VERBOSE(VI.SetRailsV(testedPinsA, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN));
//     VERBOSE(VI.Wait(testedPinsA));

//     // Force 1.25mA to put the board in region_3[3]
//     VERBOSE(VI.SetMeasureVRange(testedPinsA, 60.0));
//     VERBOSE(VI.ForceI(testedPinsA, 1.25, 5.0));
    
//     // Wait in 10mS increments up to 70mS and verify no alarms have been latched for all pins
//     for (int i(0); i < 7; ++i) {
//       VERBOSE(TIME.Wait(10.0e-3));
//       VERBOSE(VI.ReadAlarms(testedPinsA));
//       VERBOSE_CHECK_EQUAL(testedPinsA, VI_ALARM_NONE, (ALARM_MASK & VI.ReadAlarms(testedPinsA, 0)));
//       CHECK_REGISTER(testedPinsA, CH_CSR1, CH_CSR1_WDOG_SM, CH_CSR1_WDOG_SM_OFFSET, CH_CSR1_WDOG_SM_GATE_ON);
//       CHECK_REGISTER(testedPinsA, CH_CSR1, CH_CSR1_WDOG_ERR, CH_CSR1_WDOG_ERR_OFFSET, 0);
//     }

//     // Wait an extra 10mS and verify both duty cycle and gate error alarms are returned from the driver for testPins and
//     // that untestedPin is unchanged. Then check that only the gate error register bit is high (duty cycle bit not used).
//     VERBOSE(TIME.Wait(10.0e-3));
//     VERBOSE_CHECK_EQUAL(testedPinsA, expDutyCycleGateAlarmStatus, (ALARM_MASK & VI.ReadAlarms(testedPinsA, 0)));
//     CHECK_REGISTER(testedPinsA, CH_CSR1, CH_CSR1_WDOG_SM, CH_CSR1_WDOG_SM_OFFSET, CH_CSR1_WDOG_SM_GATE_ERR);
//     CHECK_REGISTER(testedPinsA, CH_CSR1, CH_CSR1_WDOG_ERR, CH_CSR1_WDOG_ERR_OFFSET, CH_CSR1_WDOG_GATE_ERR);
//     CHECK_REGISTER(untestedPinsA, CH_CSR1, CH_CSR1_WDOG_SM, CH_CSR1_WDOG_SM_OFFSET, CH_CSR1_WDOG_SM_GATE_ON);
//     CHECK_REGISTER(untestedPinsA, CH_CSR1, CH_CSR1_WDOG_ERR, CH_CSR1_WDOG_ERR_OFFSET, 0);
//     // Restore default conditions
//     VERBOSE(VI.Initialize(pinsA)); // needed to reset thermal shutdown; also resets rails, clamps, force, gate, disconnects
//     VERBOSE(VI.SetRailsV(pinsA, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN));
//     VERBOSE(VI.EnableAutomaticRails(pinsA));
//   }

//   // subTestHeader("VI_ALARM_TRANSIENT_HIGHLIMIT/LOWLIMIT");
//   // TODO: not implemented yet
//   // This test is performed in the TestTransientDetectAlarms test above to verify Transient Detect behavior. No need to retest here.
// }

TEST(TestWait)
{
  PrintTestName(true);
  if (isSim()) {
    subTestHeader("   Skipped"); // skip in simulation
    return;
  }

  subTestHeader("Wait for Rails tests");
  {
    const PinML testPins("pin1a");
    VERBOSE(VI.SetTimeout(HCVI_TIMEOUT_DEF));
    VERBOSE(VI.SetRailsV(testPins, HCVI_RAILSV_POS_MAX, HCVI_RAILSV_POS_MIN, VI_RAILS_POSITIVE));
    CHECK_REGISTER(testPins, STATUS, STATUS_RAIL_DAC_BUSY, STATUS_RAIL_DAC_BUSY_OFFSET, 1);
    VERBOSE_CHECK_EQUAL(testPins, false, VI.Wait(testPins));
    CHECK_REGISTER(testPins, STATUS, STATUS_RAIL_DAC_BUSY, STATUS_RAIL_DAC_BUSY_OFFSET, 0);

    // Restore to defaults
    VERBOSE(VI.SetRailsV(testPins, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED));
    VERBOSE(VI.EnableAutomaticRails(testPins));
  }

  subTestHeader("Wait for Rails Busy Bits (Rail DAC)");
  {
    const PinML testPins("pin1a");
    // Wait within Timeout (using default timeout)
    VERBOSE(VI.SetRailsV(testPins, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED));
    VERBOSE_CHECK_EQUAL(testPins, false, VI.Wait(testPins));
    // Wait exceeds Timeout (using very short timeout)
    VERBOSE(VI.SetTimeout(1.0e-6));
    VERBOSE(VI.SetRailsV(testPins, HCVI_RAILSV_HC_MAX, HCVI_RAILSV_HC_MIN));
    if (!isSim()) { // simulation does not have timeout
      VERBOSE_CHECK_EQUAL(testPins, true, VI.Wait(testPins));
    }
    // Restore default timeout
    VERBOSE(VI.SetTimeout(HCVI_TIMEOUT_DEF));
  }

  constexpr int usNoTimeoutValue(100001);  // 100ms + 1us default
  constexpr int usCauseTimeoutValue(40000);  // 100ms - 40ms default
  subTestHeader("Wait Test for normal CPU trigger run Wait returns false, no timeout");
  {
    constexpr double timeout(usNoTimeoutValue * 1.0e-6);
    const VI_MEASURE_MODE expMeasureMode(VI_MEASURE_AVERAGE);
    const VI_MEASURE_TYPE expMeasureType(VI_MEASURE_V);
    const unsigned numAvgSamples(HCVI_SAMPLES_AVG_COUNT_DEF);
    const unsigned measureSamples(1000);
    const double measureVRange(1.0);
    const double measureDelay(100.0e-6);
    const PinML testPins("pin1a");
    const unsigned numTestPins(testPins.GetNumPins());

    VI.SetTimeout(timeout);
    VERBOSE(VI.ClearMeasurements(testPins));
    VERBOSE(VI.StartMeasure(testPins, expMeasureType, expMeasureMode, measureVRange, measureSamples, measureDelay, numAvgSamples));
    BoolM1D actWaitVal(VI.Wait(testPins));
    BoolM1D expWaitVal(numTestPins, false);
    VERBOSE_TEXT(std::cout << "timeout: " << timeout << std::endl);
    VERBOSE_CHECK(checkEqual(testPins, expWaitVal, actWaitVal));
  }

  subTestHeader("Wait Test for CPU trigger capture timeout");
  {
    constexpr double timeout(usCauseTimeoutValue * 1.0e-6);
    const VI_MEASURE_MODE expMeasureMode(VI_MEASURE_AVERAGE);
    const VI_MEASURE_TYPE expMeasureType(VI_MEASURE_V);
    const unsigned numAvgSamples(HCVI_SAMPLES_AVG_COUNT_DEF);
    const unsigned measureSamples(1000);
    const double measureVRange(1.0);
    const double measureDelay(100.0e-6);
    const PinML testPins("pin1a");
    const unsigned numTestPins(testPins.GetNumPins());

    VI.SetTimeout(timeout);
    VERBOSE(VI.ClearMeasurements(testPins));
    VERBOSE(VI.StartMeasure(testPins, expMeasureType, expMeasureMode, measureVRange, measureSamples, measureDelay, numAvgSamples));
    // LTXC::Cosmos::CpuTickTime startTime;  // start timer only across wait to see how long wait takes.
    BoolM1D actWaitVal(VI.Wait(testPins));
    // double deltaTime = LTXC::Cosmos::CpuTickTime().time(startTime);

    BoolM1D expWaitVal(numTestPins, isSim() ? false : true);
    // VERBOSE_TEXT(std::cout << "timeout: " << timeout << " deltaTime: " << deltaTime << " isSim(): " << isSim() << std::endl);
    VERBOSE_CHECK(checkEqual(testPins, expWaitVal, actWaitVal));

    if (!isSim()) {
      // Wait again and this time the capture should have completed.
      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      hwc.usDelay().wait(60000);  // add delay so Wait will not timeout.
      BoolM1D actWaitVal2(VI.Wait(testPins));
      BoolM1D expWaitVal2(numTestPins, false);
      bool checkResult(true);
      VERBOSE_CHECK(checkResult = checkEqual(testPins, expWaitVal2, actWaitVal2));
      if (checkResult == false) {
        BREAKPOINT("FailTest", "Wait CPU Trigger 2nd wait fail", 1);
      }
    }
    VERBOSE(VI.ClearMeasurements(testPins));
  }

  subTestHeader("Wait for Waveform tests");
  {
    const PinML testPins("pin1a");
    const StringS wfName("testWf");
    constexpr unsigned samples(512);
    constexpr double sampleRate(30e3);
    VERBOSE(VI.SetTimeout(HCVI_TIMEOUT_DEF));
    VERBOSE(VI.ForceV(testPins, HCVI_FV_DEF, HCVI_FVRANGE_DEF));
    VERBOSE(VI.DefineRampWaveform(wfName, testPins, 0.0, HCVI_FVRANGE_DEF, samples));
    VERBOSE(VI.SetWaveformRange(wfName, HCVI_FVRANGE_DEF));
    VERBOSE(VI.SetWaveformSampleRate(wfName, sampleRate));
    VERBOSE(VI.SetWaveformLoopCount(wfName, 1));
    VERBOSE(VI.LoadWaveform(wfName));
    VERBOSE(VI.SelectWaveform(wfName, testPins));
    VERBOSE(VI.PrepareWaveform());
    VERBOSE(VI.Gate(testPins, VI_GATE_ON));
    VERBOSE(VI.StartWaveform(testPins));
    TIME.StartTimer();
    CHECK_REGISTER(testPins, STATUS, STATUS_AWG_CTL_BUSY, STATUS_AWG_CTL_BUSY_OFFSET, 1);
    VERBOSE_CHECK_EQUAL(testPins, false, VI.Wait(testPins));
    VERBOSE_CHECK(TIME.StopTimer() > (samples / sampleRate));
    CHECK_REGISTER(testPins, STATUS, STATUS_AWG_CTL_BUSY, STATUS_AWG_CTL_BUSY_OFFSET, 0);
    VERBOSE(VI.StopWaveform(testPins));
    VERBOSE(VI.DeleteAllWaveforms());
    VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
  }

  subTestHeader("Wait for StartMeasure tests with shorter timeout");
  {
    const PinML testPins("pin1a+pin2b");
    constexpr unsigned samples(8192);
    constexpr double timeout((samples / 2) * AWG_TRG_TIMER_VAL_MIN);
    VERBOSE(VI.SetTimeout(timeout));
    VERBOSE(VI.ClearMeasurements(testPins));
    VERBOSE(VI.Gate(testPins, VI_GATE_ON)); // avoid validate error: Instrument HCVI should be gated on before starting the measurement.
    VERBOSE(VI.StartMeasure(testPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, HCVI_MVRANGE_DEF, samples, AWG_TRG_TIMER_VAL_MIN));
    TIME.StartTimer();
    CHECK_REGISTER(testPins, STATUS, STATUS_CAPTURE_BSY, STATUS_CAPTURE_BSY_OFFSET, 0x3);
    VERBOSE_CHECK_EQUAL(testPins, true, VI.Wait(testPins));
    const double timeDuration(TIME.StopTimer());
    VERBOSE_CHECK((timeDuration > timeout) && (timeDuration < samples * AWG_TRG_TIMER_VAL_MIN));
    CHECK_REGISTER(testPins, STATUS, STATUS_CAPTURE_BSY, STATUS_CAPTURE_BSY_OFFSET, 0x3);
    VERBOSE_CHECK_EQUAL(testPins, false, VI.Wait(testPins));
    CHECK_REGISTER(testPins, STATUS, STATUS_CAPTURE_BSY, STATUS_CAPTURE_BSY_OFFSET, 0);
    VERBOSE(VI.SetTimeout(HCVI_TIMEOUT_DEF));
    //restore
    VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
  }

  subTestHeader("Non-scalar tests for Wait");
  {
    const PinML testPins("pin1b+pin2b");
    const PinML nonBusyPins("pin2b");
    BoolM1D expResult(testPins.GetNumPins(), true);
    expResult.SetValue(1, false);

    VERBOSE(VI.SetTimeout(10e-6));

#if NDEBUG // DO NOT run in debug
    subTestHeader("Non-scalar test for Rail DAC busy", 3);
    {
      VERBOSE(VI.SetRailsV(testPins - nonBusyPins, HCVI_RAILSV_POS_MAX, HCVI_RAILSV_POS_MIN, VI_RAILS_POSITIVE));
      VERBOSE_CHECK_EQUAL(testPins, expResult, VI.Wait(testPins)); // TODO: This check is expected to fail if the HUT is run with a debug build

      // Restore to defaults
      VERBOSE(VI.SetTimeout(HCVI_TIMEOUT_DEF));
      VERBOSE(VI.SetRailsV(testPins, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED));
      VERBOSE(VI.EnableAutomaticRails(testPins));
    }
#endif

    VERBOSE(VI.SetTimeout(50e-6)); //Timeout after measurement has begun and before it finishes
    subTestHeader("Non-scalar test for ADC busy", 3);
    {
      constexpr unsigned samples(512);
      VERBOSE(VI.ClearMeasurements(testPins));
      VERBOSE(VI.Gate(testPins, VI_GATE_ON)); // avoid validate error: Instrument HCVI should be gated on before starting the measurement.
      VERBOSE(VI.StartMeasure(testPins - nonBusyPins, VI_MEASURE_V, VI_MEASURE_AVERAGE, HCVI_MVRANGE_DEF, samples, UTL_VOID));
      VERBOSE_CHECK_EQUAL(testPins, expResult, VI.Wait(testPins));

      //restore
      VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
    }

    subTestHeader("Non-scalar test for AWG busy", 3);
    {
      const StringS wfName("testWf");
      constexpr unsigned samples(512);
      constexpr double sampleRate(30e3);
      VERBOSE(VI.ForceV(testPins, HCVI_FV_DEF, HCVI_FVRANGE_DEF));
      VERBOSE(VI.DefineRampWaveform(wfName, testPins, 0.0, HCVI_FVRANGE_DEF, samples));
      VERBOSE(VI.SetWaveformRange(wfName, HCVI_FVRANGE_DEF));
      VERBOSE(VI.SetWaveformSampleRate(wfName, sampleRate));
      VERBOSE(VI.SetWaveformLoopCount(wfName, 1));
      VERBOSE(VI.LoadWaveform(wfName));
      VERBOSE(VI.SelectWaveform(wfName, testPins));
      VERBOSE(VI.PrepareWaveform());
      VERBOSE(VI.Gate(testPins, VI_GATE_ON));
      VERBOSE(VI.StartWaveform(testPins - nonBusyPins));
      VERBOSE_CHECK_EQUAL(testPins, expResult, VI.Wait(testPins));
      VERBOSE(VI.StopWaveform(testPins));
      VERBOSE(VI.DeleteAllWaveforms());
      VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ));
    }

    VERBOSE(VI.SetTimeout(HCVI_TIMEOUT_DEF));
  }

  // Note: Source trigger and measure trigger are tested separately.
  subTestHeader("STEP_TRIGGER not armed and no trigger issued and short timeout, Wait returns false");
  {
    const PinML& testPins(pinsA); // port A
    const StringS syncRefName("syncRefMeasureTrigger1");
    const PinML trigpin("sysTrigOutMeasure1");
    UnitTestSetupObjects setupObjects("SyncTable1");
    VERBOSE_CHECK(setupObjects.Valid());

    // Short timeout
    VERBOSE(VI.SetTimeout(1.0e-6));

    // Connect, test, and then disconnect source trigger
    VERBOSE(VI.ConnectSourceTrigger(testPins, VI_TRIGGER_STEP, syncRefName));
    VERBOSE_CHECK(checkEqual(testPins, false, VI.Wait(testPins)));
    VERBOSE(VI.DisconnectSourceTrigger(testPins, VI_TRIGGER_STEP));

    // Connect, test, and then disconnect measure trigger
    VERBOSE(VI.ConnectMeasureTrigger(testPins, VI_TRIGGER_STEP, syncRefName));
    VERBOSE_CHECK(checkEqual(testPins, false, VI.Wait(testPins)));
    VERBOSE(VI.DisconnectMeasureTrigger(testPins, VI_TRIGGER_STEP));
  }

  // Note: Source trigger and measure trigger are tested separately.
  subTestHeader("STEP_TRIGGER armed and no trigger issued and long timeout, Wait returns true");
  {
    const PinML& testPins(pinsB); // port B
    const utl_IPinML& iPins(UTL_GetInternalPinML(testPins));
    const Core::Resource& rsrcPins(iPins.GetFilteredTesterBusResource());
    const StringS waveform("MyWaveform");
    const StringS syncRefName("syncRefMeasureTrigger1");
    const PinML trigpin("sysTrigOutMeasure1");
    UnitTestSetupObjects setupObjects("SyncTable1");
    VERBOSE_CHECK(setupObjects.Valid());

    // Long timeout
    VERBOSE(VI.SetTimeout(500.0e-3));

    // Connect, test, and then disconnect source trigger
    constexpr double waveformStartLevel(0.0);
    constexpr double waveformStopLevel(0.05);
    constexpr double waveformSampleRate(HCVI_WAVEFORM_SAMPLE_RATE_MAX);
    constexpr unsigned waveformSamples(HCVI_WF_SAMPLE_POINTS_MIN);
    constexpr unsigned waveformLoopCount(1);
    VERBOSE(VI.ForceV(testPins, HCVI_FV_DEF, HCVI_FVRANGE_DEF));
    VERBOSE(VI.ConnectSourceTrigger(testPins, VI_TRIGGER_STEP, syncRefName));
    VERBOSE(VI.DefineRampWaveform(waveform, testPins, waveformStartLevel, waveformStopLevel, waveformSamples, VI_FORCE_V));
    VERBOSE(VI.SetWaveformLoopCount(waveform, waveformLoopCount));
    VERBOSE(VI.SetWaveformRange(waveform, HCVI_WAVEFORM_RANGE_DEF));
    VERBOSE(VI.SetWaveformSampleRate(waveform, waveformSampleRate));
    VERBOSE(VI.LoadWaveform(waveform));
    VERBOSE(VI.SelectWaveform(waveform, testPins));
    VERBOSE(VI.PrepareWaveform());
    VERBOSE(VI.Gate(testPins, VI_GATE_ON));

    VERBOSE_CHECK(checkEqual(testPins, false, VI.Wait(testPins)));
    VERBOSE(VI.StartWaveform(testPins));
    VERBOSE_CHECK(checkEqual(testPins, true, VI.Wait(testPins)));
    VERBOSE(VI.StopWaveform(testPins));

    GateOff(testPins, VI_GATE_OFF_LOZ);

    VERBOSE(VI.DeleteWaveform(waveform));
    VERBOSE(VI.DisconnectSourceTrigger(testPins, VI_TRIGGER_STEP));

    // Connect, test, and then disconnect measure trigger
    constexpr unsigned measureSamples(10);
    constexpr unsigned measureAvgCount(1);
    constexpr double measureRange(1.25);
    constexpr double measureDelay(1.0e-6);
    VERBOSE(VI.ConnectMeasureTrigger(testPins, VI_TRIGGER_STEP, syncRefName));
    VERBOSE(VI.ClearMeasurements(testPins));
    VERBOSE(VI.StartMeasure(testPins, VI_MEASURE_V, VI_MEASURE_SAMPLES, measureRange, measureSamples, measureDelay, measureAvgCount));
    VERBOSE_CHECK(checkEqual(testPins, true, VI.Wait(testPins)));
    VERBOSE(VI.ClearMeasurements(testPins));
    VERBOSE(VI.DisconnectMeasureTrigger(testPins, VI_TRIGGER_STEP));
  }

  // Note: Source trigger and measure trigger are tested separately.
  subTestHeader("STEP_TRIGGER armed with some but not all trigger issued and long timeout, Wait returns true");
  {
    // pin1a: will have timeout
    // pin2a: will not have timeout
    const PinML testPins(pin1a + pin2a);
    const StringS waveform("MyWaveform");
    const StringS syncRefName("syncRefMeasureTrigger1");
    const PinML trigpin("sysTrigOutMeasure1");
    const StringS syncRefName2("syncRefMeasureTrigger2");
    const PinML trigpin2("sysTrigOutMeasure2");
    UnitTestSetupObjects setupObjects("SyncTable1");
    VERBOSE_CHECK(setupObjects.Valid());
    if (verboseLevel() >= 5) {
      VERBOSE(ClearEvents());
    }

    BoolM1D pin1aTimeout(testPins.GetNumPins(), false);
    BoolM1D pin2aTimeout(testPins.GetNumPins(), false);
    const utl_IPinML ipins(UTL_GetInternalPinML(testPins));
    for (utl_IPinMLIter pinIter = ipins.Begin(); !pinIter.End(); ++pinIter) {
      const utl_PinSRec& pinSRec(*pinIter);
      const SITE site(pinSRec.GetSite());
      const int pinIndex(pinSRec.GetPinIndex());
      const int chan = rsrcItem2RelativeChannel(pinSRec.GetTesterBusResourceItem()); // 0-based channel index
      const bool isPin1a(chan == 0); // true for channel 1, false for channel 2
      pin1aTimeout[site][pinIndex] = isPin1a;
      pin2aTimeout[site][pinIndex] = !isPin1a;
    }

    // Long timeout
    VERBOSE(VI.SetTimeout(500.0e-3));

    // Connect, test, and then disconnect source trigger
    constexpr double waveformStartLevel(0.0);
    constexpr double waveformStopLevel(0.5);
    constexpr double waveformSampleRate(HCVI_WF_SRATE_DEF);
    constexpr unsigned waveformSamples(5);
    constexpr unsigned waveformLoopCount(1);
    constexpr double interval(100.0 / HCVI_WF_SRATE_DEF); // Needs to be in the 100us area so data sequencer can handle it.
    TriggerGenerator srcTrigGen(UTL_VOID, trigpin, waveformSamples * waveformLoopCount, interval, UTL_VOID, syncRefName);
    VERBOSE(VI.ConnectSourceTrigger(pin1a, VI_TRIGGER_STEP, syncRefName));
    VERBOSE(VI.ConnectSourceTrigger(pin2a, VI_TRIGGER_STEP, syncRefName2)); // connect to source trigger but not trigger
    VERBOSE(VI.DefineRampWaveform(waveform, testPins, waveformStartLevel, waveformStopLevel, waveformSamples, VI_FORCE_V));
    VERBOSE(VI.SetWaveformLoopCount(waveform, waveformLoopCount));
    VERBOSE(VI.SetWaveformRange(waveform, HCVI_WAVEFORM_RANGE_DEF));
    VERBOSE(VI.SetWaveformSampleRate(waveform, waveformSampleRate));
    VERBOSE(VI.LoadWaveform(waveform));
    VERBOSE(VI.SelectWaveform(waveform, testPins));
    VERBOSE(VI.PrepareWaveform());
    VERBOSE(VI.Gate(testPins, VI_GATE_ON));

    VERBOSE_CHECK(checkEqual(testPins, false, VI.Wait(testPins)));
    VERBOSE(VI.StartWaveform(testPins));
    // TODO: can we use EVRDBG?
    // using LTXC::PHX_HCVI::SEG1::CPIN::EVRDBG;
    // if (verboseLevel() >= 5)
    //     VERBOSE(readSegmentRegister(testPins, EVRDBG));
    srcTrigGen.run(VI_TRIGGER_STEP, isTrigSeq, testPins);
    if (verboseLevel() >= 5) {
      // VERBOSE(readSegmentRegister(testPins, EVRDBG));
      DisplayEventConfig(__LINE__);
      DisplayEvents(__LINE__);
    }
    VERBOSE_CHECK(checkEqual(testPins, pin2aTimeout, VI.Wait(testPins)));
    BREAKPOINT("AfterTrigger", "Wait after srcTrigGen.run", 1);
    // if (!isSim()) {
    //     checkAwgBusy(testPins, 1);
    //     using namespace LTXC::PHX_HCVI::SEG1::HCVI;
    //     VERBOSE_CHECK(checkRegister(testPins, AWG_CSR_REG_NAME,        AWG_CSR,        {
    //         { AWG_CSR_TR_SRC,       AWG_CSR_TR_SRC_OFFSET,        2                     }
    //     }));
    // }
    VERBOSE(VI.StopWaveform(testPins));

    GateOff(testPins, VI_GATE_OFF_LOZ);
    VERBOSE(VI.DeleteWaveform(waveform));
    VERBOSE(VI.DisconnectSourceTrigger(testPins, VI_TRIGGER_STEP));

    // Connect, test, and then disconnect measure trigger
    constexpr unsigned measureSamples(5);
    constexpr unsigned measureAvgCount(1);
    constexpr double measureRange(1.25);
    constexpr double measureDelay(20.0e-6);
    TriggerGenerator measTrigGen(trigpin, UTL_VOID, measureSamples, measureDelay, syncRefName, UTL_VOID);
    VERBOSE(VI.ConnectMeasureTrigger(pin1a, VI_TRIGGER_STEP, syncRefName));
    VERBOSE(VI.ConnectMeasureTrigger(pin2a, VI_TRIGGER_STEP, syncRefName2)); // connect to measure trigger but not trigger
    VERBOSE(VI.ClearMeasurements(testPins));
    VERBOSE(VI.StartMeasure(testPins, VI_MEASURE_V, VI_MEASURE_SAMPLES, measureRange, measureSamples, measureDelay, measureAvgCount));
    measTrigGen.run(VI_TRIGGER_STEP);
    if (verboseLevel() >= 5) {
      DisplayEventConfig(__LINE__);
      DisplayEvents(__LINE__);
    }
    VERBOSE_CHECK(checkEqual(testPins, pin2aTimeout, VI.Wait(testPins)));
    VERBOSE(VI.ClearMeasurements(testPins));
    VERBOSE(VI.DisconnectMeasureTrigger(testPins, VI_TRIGGER_STEP));
  }

  // Note: Source trigger and measure trigger are tested separately.
  subTestHeader("START_TRIGGER not armed and no trigger issued and short timeout, Wait returns false");
  {
    const PinML testPins(pin1b); // port B
    const StringS syncRefName("syncRefMeasureTrigger1");
    const PinML trigpin("sysTrigOutMeasure1");
    UnitTestSetupObjects setupObjects("SyncTable1");
    VERBOSE_CHECK(setupObjects.Valid());

    // Short timeout
    VERBOSE(VI.SetTimeout(1.0e-6));

    // Connect, test, and then disconnect source trigger
    VERBOSE(VI.ConnectSourceTrigger(testPins, VI_TRIGGER_START, syncRefName));
    VERBOSE_CHECK(checkEqual(testPins, false, VI.Wait(testPins)));
    VERBOSE(VI.DisconnectSourceTrigger(testPins, VI_TRIGGER_START));

    // Connect, test, and then disconnect measure trigger
    VERBOSE(VI.ConnectMeasureTrigger(testPins, VI_TRIGGER_START, syncRefName));
    VERBOSE_CHECK(checkEqual(testPins, false, VI.Wait(testPins)));
    VERBOSE(VI.DisconnectMeasureTrigger(testPins, VI_TRIGGER_START));
  }

  // Note: Source trigger and measure trigger are tested separately.
  subTestHeader("START_TRIGGER armed and no trigger issued and long timeout, Wait returns true");
  {
    const PinML testPins(pin1a); // port A
    const utl_IPinML& iPins(UTL_GetInternalPinML(testPins));
    const Core::Resource& rsrcPins(iPins.GetFilteredTesterBusResource());
    const StringS waveform("MyWaveform");
    const StringS syncRefName("syncRefMeasureTrigger1");
    const PinML trigpin("sysTrigOutMeasure1");
    UnitTestSetupObjects setupObjects("SyncTable1");
    VERBOSE_CHECK(setupObjects.Valid());

    // Long timeout
    VERBOSE(VI.SetTimeout(500.0e-3));

    // Connect, test, and then disconnect source trigger
    constexpr double waveformStartLevel(0.0);
    constexpr double waveformStopLevel(0.05);
    constexpr double waveformSampleRate(HCVI_WAVEFORM_SAMPLE_RATE_MAX);
    constexpr unsigned waveformSamples(HCVI_WF_SAMPLE_POINTS_MIN);
    constexpr unsigned waveformLoopCount(1);
    VERBOSE(VI.ConnectSourceTrigger(testPins, VI_TRIGGER_START, syncRefName));
    VERBOSE(VI.DefineRampWaveform(waveform, testPins, waveformStartLevel, waveformStopLevel, waveformSamples, VI_FORCE_V));
    VERBOSE(VI.SetWaveformLoopCount(waveform, waveformLoopCount));
    VERBOSE(VI.SetWaveformRange(waveform, HCVI_WAVEFORM_RANGE_DEF));
    VERBOSE(VI.SetWaveformSampleRate(waveform, waveformSampleRate));
    VERBOSE(VI.LoadWaveform(waveform));
    VERBOSE(VI.SelectWaveform(waveform, testPins));
    VERBOSE(VI.PrepareWaveform());
    VERBOSE(VI.Gate(testPins, VI_GATE_ON));

    VERBOSE_CHECK(checkEqual(testPins, false, VI.Wait(testPins)));
    VERBOSE(VI.StartWaveform(testPins));
    VERBOSE_CHECK(checkEqual(testPins, true, VI.Wait(testPins)));
    VERBOSE(VI.StopWaveform(testPins));

    GateOff(testPins, VI_GATE_OFF_LOZ);
    VERBOSE(VI.DeleteWaveform(waveform));
    VERBOSE(VI.DisconnectSourceTrigger(testPins, VI_TRIGGER_START));

    // Connect, test, and then disconnect measure trigger
    constexpr unsigned measureSamples(10);
    constexpr unsigned measureAvgCount(1);
    constexpr double measureRange(1.25);
    constexpr double measureDelay(2.0e-6);
    VERBOSE(VI.ConnectMeasureTrigger(testPins, VI_TRIGGER_START, syncRefName));
    VERBOSE(VI.ClearMeasurements(testPins));
    VERBOSE(VI.StartMeasure(testPins, VI_MEASURE_V, VI_MEASURE_SAMPLES, measureRange, measureSamples, measureDelay, measureAvgCount));
    VERBOSE_CHECK(checkEqual(testPins, true, VI.Wait(testPins)));
    VERBOSE(VI.ClearMeasurements(testPins));
    VERBOSE(VI.DisconnectMeasureTrigger(testPins, VI_TRIGGER_START));
  }

  // Note: Source trigger and measure trigger are tested separately.
  subTestHeader("START_TRIGGER armed and trigger issued and short timeout, Wait returns false");
  {
    const PinML testPins(pin1b); // port B
    const StringS waveform("MyWaveform");
    const StringS syncRefName("syncRefMeasureTrigger1");
    const PinML trigpin("sysTrigOutMeasure1");
    TriggerGenerator srcTrigGen(UTL_VOID, trigpin, 0, 0.0, UTL_VOID, syncRefName);
    UnitTestSetupObjects setupObjects("SyncTable1");
    VERBOSE_CHECK(setupObjects.Valid());

    // Connect, test, and then disconnect source trigger
    constexpr double waveformStartLevel(0.0);
    constexpr double waveformStopLevel(0.05);
    constexpr double waveformSampleRate(HCVI_WAVEFORM_SAMPLE_RATE_MAX);
    constexpr unsigned waveformSamples(HCVI_WF_SAMPLE_POINTS_MIN);
    constexpr unsigned waveformLoopCount(1);
    VERBOSE(VI.ConnectSourceTrigger(testPins, VI_TRIGGER_START, syncRefName));
    VERBOSE(VI.DefineRampWaveform(waveform, testPins, waveformStartLevel, waveformStopLevel, waveformSamples, VI_FORCE_V));
    VERBOSE(VI.SetWaveformLoopCount(waveform, waveformLoopCount));
    VERBOSE(VI.SetWaveformRange(waveform, HCVI_WAVEFORM_RANGE_DEF));
    VERBOSE(VI.SetWaveformSampleRate(waveform, waveformSampleRate));
    VERBOSE(VI.LoadWaveform(waveform));
    VERBOSE(VI.SelectWaveform(waveform, testPins));
    VERBOSE(VI.PrepareWaveform());
    VERBOSE(VI.Gate(testPins, VI_GATE_ON));

    VERBOSE_CHECK(checkEqual(testPins, false, VI.Wait(testPins)));
    VERBOSE(VI.StartWaveform(testPins));
    srcTrigGen.run(VI_TRIGGER_START);
    if (verboseLevel() >= 5) {
      DisplayEventConfig(__LINE__);
      DisplayEvents(__LINE__);
    }
    if (!isSim()) {
      usleep(1e6 * (waveformSamples * waveformLoopCount - 1) / waveformSampleRate);
    }

    // Short timeout
    // Need to allow sufficient time for the active settle (that happens after the last waveform sample is sourced) to complete.
    VERBOSE(VI.SetTimeout(3.0e-3));
    VERBOSE_CHECK(checkEqual(testPins, false, VI.Wait(testPins)));
    VERBOSE(VI.StopWaveform(testPins));
#ifdef ACTIVE_SETTLE_CONTROL_ENABLED
    GateOff(testPins, VI_GATE_OFF_LOZ, fv_delay_us);
#else
    GateOff(testPins, VI_GATE_OFF_LOZ);
#endif
    VERBOSE(VI.DeleteWaveform(waveform));
    VERBOSE(VI.DisconnectSourceTrigger(testPins, VI_TRIGGER_START));

    // Connect, test, and then disconnect measure trigger
    constexpr unsigned measureSamples (10);
    constexpr unsigned measureAvgCount(1);
    constexpr double measureRange(1.25);
    constexpr double measureDelay(1.0e-6);
    TriggerGenerator measTrigGen(trigpin, UTL_VOID, measureSamples, measureDelay, syncRefName, UTL_VOID);
    VERBOSE(VI.ConnectMeasureTrigger(testPins, VI_TRIGGER_START, syncRefName));
    VERBOSE(VI.ClearMeasurements(testPins));
    VERBOSE(VI.StartMeasure(testPins, VI_MEASURE_V, VI_MEASURE_SAMPLES, measureRange, measureSamples, measureDelay, measureAvgCount));
    measTrigGen.run(VI_TRIGGER_START);
    if (verboseLevel() >= 5) {
      DisplayEventConfig(__LINE__);
      DisplayEvents(__LINE__);
    }
    // Short timeout
    VERBOSE(VI.SetTimeout(100.0e-6));
    VERBOSE_CHECK(checkEqual(testPins, false, VI.Wait(testPins)));
    VERBOSE(VI.ClearMeasurements(testPins));
    VERBOSE(VI.DisconnectMeasureTrigger(testPins, VI_TRIGGER_START));
  }

  // restore
  VERBOSE(VI.SetTimeout(HCVI_TIMEOUT_DEF));
  VERBOSE(VI.Force(pinsA, VI_FORCE_V, 0.0, HCVI_FVRANGE_DEF, HCVI_IRANGE_DEF, -HCVI_CI_MIN_DEF, HCVI_CI_MIN_DEF, VI_FORCE_REMOVE));
  VERBOSE(VI.Gate(pinsA, VI_GATE_OFF_LOZ));
  VERBOSE(VI.Disconnect(pinsA));
  VERBOSE(VI.SetRailsV(pinsA, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED));
  VERBOSE(VI.EnableAutomaticRails(pinsA));
}

// TODO: enable after VI.WaitForCharge is implemented
// TEST(TestWaitForCharge)
// {
//   PrintTestName(true);

//   const PinML testPins(pin1a);
//   const StringS seqName("WaitForChargeSeq");

//   VERBOSE(VI.Connect(testPins, VI_TO_DUT, VI_MODE_LOCAL));
//   VERBOSE(VI.Gate(testPins, VI_GATE_ON));
//   VERBOSE_CHECK_CLOSE(testPins, 1.0, VI.ReadDutyCycleCredit(testPins), 0.0);
//   VERBOSE(VI.SetRailsV(testPins, HCVI_RAILSV_POS_MAX, HCVI_RAILSV_POS_MIN, VI_RAILS_POSITIVE)); // Need to set manual rail mode to be able to use sequencer

//   VERBOSE(SEQ.BeginRecording(seqName)); // Using sequencer here to increase stability when using a debug build
//   VERBOSE(VI.ForceV(testPins, 5.0)); // the resistor is 10 and the gate on counter is counting when current > 250mA
//   VERBOSE(TIME.Wait(100e-3));
//   VERBOSE(SEQ.EndRecording());

//   VERBOSE(SEQ.Start(seqName));
//   if (SEQ.Wait()) {
//     VERBOSE(SEQ.Stop()); //sequencer timed out
//   }
//   VERBOSE(VI.Gate(testPins, VI_GATE_OFF_LOZ)); //gate off pins to stop the force from affecting the DutyCycleCredit
//   VERBOSE_CHECK_EQUAL(testPins, true, VI.ReadDutyCycleCredit(testPins).Less(1.0));
//   BoolM1D isTimeout(VI.WaitForCharge(testPins));
//   VERBOSE_CHECK_CLOSE(testPins, 1.0, VI.ReadDutyCycleCredit(testPins), 0.0);
//   VERBOSE_CHECK_EQUAL(testPins, false, isTimeout);

//   // Restore to defaults
//   VERBOSE(VI.SetRailsV(testPins, HCVI_RAILSV_BAL_MAX, HCVI_RAILSV_BAL_MIN, VI_RAILS_BALANCED));
//   VERBOSE(VI.EnableAutomaticRails(testPins));
//   VERBOSE(VI.ForceV(testPins, HCVI_FV_DEF, HCVI_FVRANGE_DEF));
//   VERBOSE(VI.Disconnect(testPins));
// }