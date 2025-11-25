
/*************************************************************************\
* (c) Copyright 2015, Xcerra Corporation                                  *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: MPT_DutIoTest.cpp
//
// Purpose: Contains MPT DUT IO Test definition.
//
//
//////////////////////////////////////////////////////////////////////////

#include "MPT_DutIoTest.h"                // class definition.
#include "MPT_Check_TestID_Registry.h"    // for MPT_ck_Registry
#include "MPT_CheckerSupport.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "libdiags/phx_DcvUtil/phx_digitalUtils.h"
#include "common/MptPpmuTestSupport.h"
#include "UnisonDiagnosticDrivers.h"
#include "testerbus/resource/SegmentRsrcIter.h"

using namespace UTL;
using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;    // for DLOG
using namespace Core;
using namespace LTXC::PHX_MP1::SEG1;
using namespace LTXC::PHX_MP1::SEG1::PAT;

namespace {
    // return true is on simulator
    bool isSim() {
        static bool isSim = TesterBusIf::isSimMode();
        return isSim;
    }

    double _shift_HI_exp = 0;
    double _shift_HI_hiLim = 0;
    double _shift_HI_loLim = 0;
    double _shift_LO_exp = 0;
    double _shift_LO_hiLim = 0;
    double _shift_LO_loLim = 0;
}

ChkUtils DutIoTest;

//*************************************************************************
// Show additional information in the dataviewer window,
// if the environment variable is set to non-zero
//*************************************************************************
static bool debugPrint() {
  // static causes local variable to be "set on first call".
  // After first call, change this variable in the debugger
  static bool debug_enable = (getenv("DIAG_DEBUG") != 0);
  return debug_enable;
}

//*************************************************************************
// InitParams is intended for initializing task data, such as
// characterization parameters.  It is called once per session.
//*************************************************************************
void MPT_DutIoTest::InitParams(const utl_IPinML& iPins) {
  if (debugPrint()) std::cout << "MPT_DutIoTest::InitParams(const utl_IPinML& iPins)" << std::endl;
  DCVAPI::DiagSupportAPI::GetTaskParameter("Verbose", verbose, 0);
}

//*************************************************************************
// GetParams is intended for retrieving task data, such as characterization
// parameters from the SMC gui.
//*************************************************************************
void MPT_DutIoTest::GetParams() {
  if (debugPrint()) std::cout << "MPT_DutIoTest::GetParams()" << std::endl;
  DCVAPI::DiagSupportAPI::GetCharParameter("Verbose", verbose);
}

//*************************************************************************
// Setup is intended for initializing hardware.
// It is called once per task execution.
//*************************************************************************
void MPT_DutIoTest::TaskSetup(const utl_IPinML& iPins) {
  if (debugPrint()) std::cout << "MPT_DutIoTest::TaskSetup(const utl_IPinML& iPins)" << std::endl;
}

//*************************************************************************
// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
//*************************************************************************
void MPT_DutIoTest::TaskCleanup(const utl_IPinML& iPins) {
  if (debugPrint()) std::cout << "MPT_DutIoTest::TaskCleanup(const utl_IPinML& iPins)" << std::endl;
}

//*************************************************************************
// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
//*************************************************************************
void MPT_DutIoTest::UpdateCharParams(const utl_IPinML& iPins) {
   if (debugPrint()) std::cout << "MPT_DutIoTest::UpdateCharParams(const utl_IPinML& iPins)" <<
                     std::endl;
}

//*************************************************************************
// DUT IO Test
//*************************************************************************

// Connect tight loop (set FB bit to 0 on PMU_CTL).
void connectPPMUTightLoop(const utl_IPinML& iPins)
{
  Resource thisSlotRsrc;
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register  &reg(hwc.getRegister());

  //loop on all resources (segnum=1, regFmt=1)
  for (SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    HWContext::ResourcePusher pushit(hwc, *rItr);
    thisSlotRsrc = hwc.getResource();
    reg.setResource(thisSlotRsrc);
    reg.write(PE_CH_PMU_CTL, PE_CH_PMU_CTL_SEL_PMU_FB_WE);
  }
}

//*************************************************************************
// RunDutIoTest(): using VIDIAG.ForceDCV
//*************************************************************************
static bool RunDutIoTestUsingViDriver(const utl_IPinML& iPins,
                                      double AllPinsForceVal,
                                      double TestPinForceVal,
                                      double pollingExptVal,
                                      double loLimit,
                                      double hiLimit,
                                      int testNum)
{
  bool   status=true;
  char   dlogMsg[256];
  double resolutionV = 0.50; // 50% of expected value
  double exptVal;
  const unsigned int numSamples = 100;

  //===================================================================
  // Force All Pins to AllPinsForceVal
  //===================================================================
  // Convert an IPinML to PinML.
  PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());


  DIGITAL.SetVih (pins, TestPinForceVal);
  DIGITAL.SetVil (pins, AllPinsForceVal);
  DIGITAL.SetVref(pins, 0.0);

  // connect PPMU to DUT
  VIDIAG.ConnectDCV(pins, VI_TO_DUT, VI_MODE_VM);

  DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_LOW);
  DIGITAL.Connect(pins, DIGITAL_DCL_TO_DUT);
  TIME.Wait(0.2e-3);

  // Initializing the measurement must me done before setting range.
  VI.InitializeMeasure(pins);

  FloatM1D iMeasRange(VI.GetMeasureIRange(pins));
  // set current measure range to 40mA for better accuracy on voltage measure
  VI.SetMeasureIRange(pins, MAX_IRANGE);

// connect tight loop  (set FB bit to 0 on PMU_CTL)
  connectPPMUTightLoop(iPins);

  //==================================================================
  // Force Test Pins to TestPinForceVal
  //==================================================================
  // Select the first pins from each of 7 PEs (ie: 0,12,24,36,...,72),
  // force these pins to 2V, then measure the currents. After done
  // the measurement, set these pins back to 1V. Then select the
  // next 7 pins from each of PEs (ie: 1,13,25,37,...,73), and do
  // the same measurement. Repeat above steps till the last
  // pins are selected (ie: 11,23,35,47,...,83)
  for (int pinIdxPerPe=0; pinIdxPerPe<MPT_MAX_PINS_PER_PE; pinIdxPerPe++)
  {
    // filter the pins with group of 12 (ie: 0,12,24,36,..)
    PinGroupFilter filtPerPe(iPins, 12, pinIdxPerPe);
    utl_IPinML testPins_iPinML(filtPerPe.PinMLGroup());
    if (testPins_iPinML.GetNumPins() <= 0)
      continue;
    // Convert an IPinML to PinML.
    PinML testPins_PinML = UTL_GetPinMLFromPgid(testPins_iPinML.GetPgid());

    FloatM1D noPollingResults; // no pulling voltage (2 V or 0 V) on test pin
    FloatM1D withPollingResults; // with pulling voltage (2 V or 0 V) on test pin
    UTL::FloatM simVal = AllPinsForceVal;

    TIME.Wait(0.5e-3);
    // Measure voltage with PPMU
    VI.StartMeasure(testPins_PinML,       //PinML
		    VI_MEASURE_V,
		    VI_MEASURE_AVERAGE,
		    MAX_VFORCE_RANGE,     //voltage force range
		    numSamples,           //number of samples averaged
		    0.5);                 //delay

    VI.Wait(testPins_PinML); // wait for all the settling to happen
    VI.ReadMeasureAverage(testPins_PinML, noPollingResults, simVal);

    // Check measurements
    exptVal = AllPinsForceVal;
    snprintf(dlogMsg, sizeof(dlogMsg), "FV_MV (%0.1fV) with all pins forcing same level", AllPinsForceVal);
    status &= DutIoTest.CheckMeasures(testNum, testPins_iPinML, dlogMsg, exptVal,
                                      noPollingResults, resolutionV, U_V);

    // Force the test pins
    DIGITAL.SetDriveMode(testPins_PinML, DIGITAL_DRV_MODE_HIGH);

    TIME.Wait(0.5e-3);
    // Measure voltage with PPMU
    VI.StartMeasure(testPins_PinML,       //PinML
                    VI_MEASURE_V,
                    VI_MEASURE_AVERAGE,
                    MAX_VFORCE_RANGE,     //voltage force range
                    numSamples,           //number of samples averaged
                    0.5);                 //delay

    VI.Wait(testPins_PinML); // wait for all the settling to happen

    VI.ReadMeasureAverage(testPins_PinML, withPollingResults, simVal);
    // Check measurements
    exptVal = AllPinsForceVal;
    snprintf(dlogMsg, sizeof(dlogMsg), "FV_MV Raw (%0.1fV) with single pin forcing different level", TestPinForceVal);
    status &= DutIoTest.CheckMeasures(testNum + 50, testPins_iPinML, dlogMsg, exptVal,
                                      withPollingResults, resolutionV, U_V);

    // Check measurements
    exptVal = pollingExptVal;
    snprintf(dlogMsg, sizeof(dlogMsg), "FV_MV Diff (%0.1fV) with single pin forcing different level", TestPinForceVal);
    status &= DutIoTest.CheckMeasures(testNum + 100, testPins_iPinML, dlogMsg, exptVal,
                                      (withPollingResults - noPollingResults),
                                       loLimit, hiLimit, U_V);

    // Force the test pins back to low voltage
    DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_LOW);
  }

  //=========================================================
  // Clean up
  //=========================================================

  // restore the current measure range
  VI.SetMeasureIRange(pins, iMeasRange);
  DIGITAL.Disconnect(pins, DIGITAL_DCL_TO_DUT);
  // disconnect pins from DUT
  VIDIAG.DisconnectDCV(pins);

  return status;
}

//*************************************************************************
// Check Finger board
//*************************************************************************
bool CheckFingerBoard(const utl_IPinML& iPins)
{
  bool status=true;
  string fbName  = "LTXC_FB_MP1";

  if (isSim()) {
    return status;
  }

  // Get Slot of the board being tested
  std::vector<int> vSlot;
  std::map<int, std::string> fbsInstalled;

  DiagSupportLib::GetTargetLocation(vSlot);
  if (vSlot.size() < 1) {
    GenericDlog::DLogFailMessage(-1,0,0,"No slot found","");
    return false;
  }

  LTXC::Core::TesterBus::UserSystemTranslator const &translator(LTXC::Core::TesterBusIf().getUserSystemTranslator());
  // Loop on all slots of the board being tested
  for (int i=0; i<vSlot.size(); ++i) {
    int iSlot = vSlot[i];
    int module;
    translator.systemSlot2physicalCageSlot(iSlot, module);
    //DIAG_DEBUG("Slot", iSlot);

    if (Phx_digitalUtils::rightFingerBoard(Phx_digitalUtils::
        getMainStreet(module), iSlot, fbName) == false)
    {
      GenericDlog::DLogFailMessage(iSlot, 0, 0, "Finger board does not "
            "match what the test expects", fbName.c_str());
      return false;
    }
  }

  return status;
}

//*************************************************************************
// MPT_DutIoTest::Execute()
//*************************************************************************
LTXC::DCVAPI::DiagStatus MPT_DutIoTest::Execute(const utl_IPinML& iPins)
{
    bool status=true;
    double vForceAllPins=0.0;
    double vForceTestPin=0.0;

    GenericDlog::useRegistry(MPT_ck_Registry);
    GenericDlog::DLogTestTitle("Dut IO");

    //=====================================================
    // Init and Setup
    //=====================================================
    GetParams();

    // Check Finger board
    status &= CheckFingerBoard(iPins);
    if (!status) {
      return DCVAPI::DIAGSTATUS_FAIL;
    }

    DiagSupportLib::GetTaskLimits("Shift_HI_Limits", _shift_HI_exp, _shift_HI_hiLim, _shift_HI_loLim, 0, 0, 0);
    DiagSupportLib::GetTaskLimits("Shift_LO_Limits", _shift_LO_exp, _shift_LO_hiLim, _shift_LO_loLim, 0, 0, 0);

    //=====================================================
    // Run test: Using VI Driver
    //=====================================================
    // Set all pins to 1.0v and test point to 2.0v
    status &= RunDutIoTestUsingViDriver(iPins,
                                        vForceAllPins=1.0,
                                        vForceTestPin=2.0,
                                        _shift_HI_exp,
                                        _shift_HI_hiLim,
                                        _shift_HI_loLim,
                                        0);

    // Set all pins to 1.0v and test point to 0.0v
    status &= RunDutIoTestUsingViDriver(iPins,
                                        vForceAllPins=1.0,
                                        vForceTestPin=0.0,
                                        _shift_LO_exp,
                                        _shift_LO_hiLim,
                                        _shift_LO_loLim,
                                        10000);

    if (!status) {
      return DCVAPI::DIAGSTATUS_FAIL;
    }

    return DCVAPI::DIAGSTATUS_PASS;
}

