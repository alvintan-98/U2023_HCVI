
/*************************************************************************
* (c) Copyright 2017-2018, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: AT1x_Leakage.cpp
//
// Purpose: 
//
// History:
//          8/15/2017 Anthony Thongkham  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////
#include <math.h>
#include "support_lib/at1x_config_support/cal_data/AT1xCalData.h"
#include "manager/ThreadInfo.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "AT1x_Leakage.h"
#include "check/AT1x_Check_TestID_Registry.h"
#include "common/AT1x_Cal_Vrf_TestID_Registry.h"    // for AT1x_Cal_Vrf Registry
#include "testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter
#include "UnisonDlog.h"
#include "UTLDelayManager.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::AT1x;
using namespace LTXC::PHX_AT1x;
using namespace LTXC::PHX_AT1x::SEG1::CHEZ;
using LTXC::Cosmos::MicroSecDelay;

static int verbose  = 0;

static UTL_DELAY_MANAGER*  viDelayManager = UTL_DELAY_MANAGER::GetDelayManager();

bool AT1x_Leakage::runtest(const utl_IPinML& iPins, DcvMode dcvMode)
{
  bool status(true);
  bool logStatus(true);
  int const tripSize(2);
  int dbgVerbose(0);
  int tdReadAvgCount(1);
  double tdSwitchOpenExpect(0.0);
  double tdSwitchOpenLoLimit(0.0);
  double tdSwitchOpenHiLimit(0.0);
  double slmsSwitchOpenExpect(0.0);
  double slmsSwitchOpenLoLimit(0.0);
  double slmsSwitchOpenHiLimit(0.0);
  double slmsSwitchOpenPosForce(0.0);
  double slmsSwitchOpenNegForce(0.0);
  double linearSearchPctLimit(0.0);
  int numTestPoints(3);
  std::vector<double> testPoints;
  std::vector<double> resultExpects;
  std::vector<double> resultLoLimits;
  std::vector<double> resultHiLimits;
  std::vector<std::string> dlogStrs;
  std::vector<int> dlogIds;

  double searchBaseLimit(0.0);
  double searchPctLimit(0.0);
  //double searchExpect;
  double searchLoLimit;
  double searchHiLimit;

  DiagSupportLib::GetCharParameter("Verbose", dbgVerbose);
  DiagSupportLib::GetCharParameter("TdReadAvgCount", tdReadAvgCount);
  DiagSupportLib::GetCharParameter("SearchBaseLimit", searchBaseLimit);
  DiagSupportLib::GetCharParameter("SearchPctLimit", searchPctLimit);
  DiagSupportLib::GetTaskLimits("TdSwitchOpenLimit", tdSwitchOpenExpect, tdSwitchOpenLoLimit, tdSwitchOpenHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("SlmsSwitchOpenLimit", slmsSwitchOpenExpect, slmsSwitchOpenLoLimit, slmsSwitchOpenHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetCharParameter("SlmsSwitchOpenPosForce", slmsSwitchOpenPosForce);
  DiagSupportLib::GetCharParameter("SlmsSwitchOpenNegForce", slmsSwitchOpenNegForce);
  DiagSupportLib::GetCharParameter("LinearSearchPctLimit", linearSearchPctLimit);

  double const searchLimit(searchBaseLimit + tdSwitchOpenExpect * searchPctLimit);
  //searchExpect = tdSwitchOpenExpect;
  searchLoLimit = tdSwitchOpenExpect - searchLimit;
  searchHiLimit = tdSwitchOpenExpect + searchLimit;
  testPoints.push_back(tdSwitchOpenExpect);
  testPoints.push_back(slmsSwitchOpenPosForce);
  testPoints.push_back(slmsSwitchOpenNegForce);
  resultExpects.push_back(tdSwitchOpenExpect);
  resultExpects.push_back(slmsSwitchOpenExpect);
  resultExpects.push_back(slmsSwitchOpenExpect);
  resultLoLimits.push_back(tdSwitchOpenHiLimit);
  resultLoLimits.push_back(slmsSwitchOpenLoLimit);
  resultLoLimits.push_back(slmsSwitchOpenLoLimit);
  resultHiLimits.push_back(tdSwitchOpenLoLimit);
  resultHiLimits.push_back(slmsSwitchOpenHiLimit);
  resultHiLimits.push_back(slmsSwitchOpenHiLimit);
  dlogStrs.push_back(", Transient open, Vtran");
  dlogStrs.push_back(", SLMS open 100V, Vtran delta");
  dlogStrs.push_back(", SLMS open -100V, Vtran delta");
  dlogIds.push_back( 0 );
  dlogIds.push_back( 10 );
  dlogIds.push_back( 20 );
  verbose = dbgVerbose;

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().enableLog();

  PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
  AT1xDcvUtil *dcvUtil(AT1xDcvUtil::getInstance());

  utl_IPinMLIter pinItr;
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  dcvUtil->disconnectAll(iPins);

  // iterate per cage. S2S aligns the slots within a cage to each others.
  PinGroupFilter filtGrpBy1(iPins, 1 );
  CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
  
  CageIPinMLMap::iterator cageItr;
  int slotIdx = 0;
  for (cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {
    int const cageNum((*cageItr).first);
    const utl_IPinML ThisCagePinML =((*cageItr).second); // this contains all the pins for this cage

    // get per slot PinML 
    PinGroupFilter filtPinsPerSlot(ThisCagePinML, 1); // use pin filter to get all pins per slot for testing.

    SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;

    // Iterate over slots
    for (slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr, ++slotIdx) {
      utl_IPinML iPinsPerSlot =((*slotItr).second); // this contains all the pins for this slot 
      PinML pinsPerSlot = UTL_GetPinMLFromPgid(iPinsPerSlot.GetPgid());
      int const slot((*iPinsPerSlot.Begin()).GetBoardSlot());


      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
      const unsigned int segment(2);  // THC FPGA is in bus seg 2
      Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segment));

      ThresholdStep searchStep(
        iPinsPerSlot,
        HOT_ZONE_TESTING,
        SEARCH_SAMPLE_COUNT,
        NUM_OF_LSB * TD_DAC_REF_VAL_LSB);

      searchStep.SetTripTarget(0); // trip target
      searchStep.SetTdReadAvgCount(tdReadAvgCount);
      int const searchStart(searchHiLimit / (NUM_OF_LSB * TD_DAC_REF_VAL_LSB) + 0.5);
      int const searchStop (searchLoLimit / (NUM_OF_LSB * TD_DAC_REF_VAL_LSB) + 0.5);

      UTL::FloatS1D refResult;
      for (int tpIdx(0); tpIdx < numTestPoints; ++tpIdx) {
        double const testPoint(testPoints[tpIdx]);
        if (tpIdx == 0) {
          searchStep.SetIsLeakageTestRef(true);
          searchStep.SetIsLeakageTestSlms(false);
        } else {
          searchStep.SetIsLeakageTestRef(false);
          searchStep.SetIsLeakageTestSlms(true);
        }

#       if (DISPLAY_VTHRESHOLD_VALUE)
          std::cout << "DUT ref=" << testPoint << std::endl;
#       endif

        // Vrf:
        // S2. Set all SLMS FV=10mV for positive range (wait 6ms before step 4)
        // S8. Set all SLMS FV=-10mV for positive range (wait 6ms before step 10)
        // initialize the range to correct polarity
        VI.ForceV(pinsPerSlot, 0.0);
        reg.setRegisterBus( regBus );
        hwc.usDelay().wait(reg.getTag((int)(SLMS_FV_RANGE_DELAY * 1e6)).get());

        VI.SetRailsV(pinsPerSlot, UTL_VOID, UTL_VOID, testPoint >= 0.0 ? VI_RAILS_POSITIVE : VI_RAILS_NEGATIVE);

        // Vrf:
        // S3. Set all SLMS FV=0V (wait 0.16ms before step 4)
        // S6. Set all SLMS FV=100V (wait 0.16ms before step 7)
        // S9. Set all SLMS FV=-100V (wait 0.16ms before step 10)
        VI.ForceV(pinsPerSlot, testPoint);
        reg.setRegisterBus( regBus );
        hwc.usDelay().wait(reg.getTag((int)(SLMS_FV_RANGE_DELAY * 1e6)).get());

        UTL::IntS1D bottomResult;
        UTL::IntS1D topResult;
        UTL::FloatS1D pinResult;

        // Vrf:
        // S0. Connect all ch SLMS_LV in ThresholdStep::SetupStep (wait 0.65ms before step 1)
        // S1. Connect SLMS for all channels to DUT (SLMS) in ThresholdStep::SetupStep.
        //     (wait 1.75ms before step 4)
        // S4. Search transient detect threshold for all channels (use averaging to reduce measurement
        //     noise), use this result as the 0 reference (wait 0.11ms for each Vth setting)
        // S5. Connect transient detect and open SLMS (wait 1.75ms before step 7) in ThresholdStep::SetupStep
        //     We can leave SLMS_LV closed since we are checking leakage on SLMS.
        // S7. Search transient detect threshold for all channels (use averaging to reduce measurement
        //     noise), log ?V from step 4 (wait 0.11ms for each Vth setting).
        // S10. Repeat step 7 for negative voltage
        bool searchStatus = DcvSearchFindZoneBoundaries(
          searchStep,
          searchStart,
          searchStop,
          1,
          SEARCH_SAMPLE_COUNT,
          bottomResult,
          topResult);

#       if (DISPLAY_HOT_ZONE)
        {
          if (HOT_ZONE_TESTING == 0) {
            printf("top=%d bottom=%d diff=%d\n",  topResult[0], bottomResult[0], topResult[0] - bottomResult[0]);
          } else {
            int index = 0;
            const Core::Resource slotrsrc(iPinsPerSlot.GetFilteredTesterBusResource());
            for (Core::SlotRsrcIter slotItr(slotrsrc); !slotItr.atEnd(); ++slotItr) {
              int slot = slotItr.getSlotId();
              printf("slot=%d top=%d bottom=%d diff=%d\n", slot, topResult[index], bottomResult[index], topResult[index] - bottomResult[index]);
              index++;
            }
          }
        }
#       endif  // DISPLAY_HOT_ZONE

        searchStatus = DcvLinearSearch(
          searchStep,
          bottomResult,
          topResult,
          VRF_LINEAR_SEARCH_STEP,
          SEARCH_SAMPLE_COUNT,
          (tpIdx == 0 ? refResult : pinResult));

        if (verbose & SWITCH_STATE_INFO) {
          std::stringstream msg;
          msg << "Leakage: after linearSearch"
            << (testPoint >= 0.0 ? " on pos range" : " on neg range");
          dcvUtil->displayAllRly(iPinsPerSlot, msg.str());
        }

        if (searchStatus == false) {
          const Core::Resource slotrsrc(iPinsPerSlot.GetFilteredTesterBusResource());
          for (Core::SlotRsrcIter slotItr(slotrsrc); !slotItr.atEnd(); ++slotItr) {
            int slot = slotItr.getSlotId();
            char errMessage[128];
            sprintf(errMessage, "Transient detect threshold searching failed on (%g V)", testPoint);
            GenericDlog::DLogFailMessage(slot, 0, -1, errMessage, "");
          }
        } else {
          char tpStr[80];
          sprintf(tpStr, "%g V", testPoint);
          std::stringstream dlogMsg;
          dlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << dlogStrs[tpIdx].c_str();

          int pinIdx(0);
          for (utl_IPinMLIter pinIter(iPinsPerSlot.Begin()); !pinIter.End(); ++pinIter, ++pinIdx) {
            int const slot(pinIter->GetBoardSlot());
            int const chan(pinIter->GetBoardChannel());

            status &= GenericDlog::DLog(
              dlogIds[tpIdx],
              slot,
              chan+1,
              (tpIdx == 0 ? refResult[pinIdx] : (pinResult[pinIdx] - refResult[pinIdx])),
              resultExpects[tpIdx],
              resultLoLimits[tpIdx],
              resultHiLimits[tpIdx],
              DCV::DLOG_SCALE_AUTO,
              DCV::DLOG_UNIT_VOLT,
              dlogMsg.str().c_str());
          }
        }
        VI.ForceV(pinsPerSlot, 0.0); // reset to 0

        // Vrf:
        // Clean up:
        // S11. open SLMS_LV (wait 0.65ms before exiting).
        // Note: SLMS, SLMS_LV, and TRANSIENT were closed in the search callback function
        dcvUtil->connectSlmsRly(iPinsPerSlot, SLMS_LV, DISCONNECT);
        dcvUtil->connectPhotoRly(iPinsPerSlot, CHSW_TRANSIENT, DISCONNECT);
        reg.setRegisterBus( regBus );
        hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());
      }
    } // for (slotItr = slotPinGrpBySlotMap.begin
  } // for (cageItr = cagePinGrpBy1Map

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().disableLog();

  return status;
}

/* *************************************************************************
     Implementation of class member functions
 *****************************************************************************
******************************************************************************
SLMS Leakage verify (engineering mode only):
Use Transient detect to check leakage of SLMS photo relay because the leakage spec of
that part is 1uA although typically, it is only 0.1nA.  All channels are checked in parallel.
0. Connect all ch SLMS_LV (wait 0.65ms before step 1)
1. Connect SLMS for all channels to DUT (SLMS) (wait 1.75ms before step 4)
2. Set all SLMS FV=10mV for positive range (wait 6ms before step 4)
3. Set all SLMS FV=0V (wait 0.16ms before step 4)
4. Search transient detect threshold for all channels (use averaging to reduce measurement
   noise), use this result as the 0 reference (wait 0.11ms for each Vth setting)
5. Connect transient detect and open SLMS (wait 1.75ms before step 7)  We can leave
   SLMS_LV closed since we are checking leakage on SLMS.
6. Set all SLMS FV=100V (wait 0.16ms before step 7)
7. Search transient detect threshold for all channels (use averaging to reduce measurement
   noise), log ?V from step 4 (wait 0.11ms for each Vth setting).
8. Set all SLMS FV=-10mV for positive range (wait 6ms before step 10)
9. Set all SLMS FV=-100V (wait 0.16ms before step 10)
10. Repeat step 7 for negative voltage
Clean up:
11. open SLMS_LV (wait 0.65ms before exiting).

LTXC::DCVAPI::DiagStatus AT1x_Leakage::Execute(const utl_IPinML& iPins)
returns DiagStatus
input : full pin list
*******************************************************************************/
LTXC::DCVAPI::DiagStatus AT1x_Leakage::Execute(const utl_IPinML& iPins)
{
  int dcvModeInt(0);
  DiagSupportLib::GetTaskParameter("DcvMode", dcvModeInt, 0 /*default*/);
  DcvMode dcvMode((DcvMode)dcvModeInt);
  switch (dcvMode) {
  case verify:
    GenericDlog::useRegistry(AT1x_cal_vrf_Registry);
    break;
  }

  GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  runtest(iPins, dcvMode);   // pass the full pin list
	
  // Return status does not really matter:  the DCV datalogger controls the
  // status displayed in the diag summary, and stored in the PDB.
  return DCVAPI::DIAGSTATUS_PASS;
}

void AT1x_Leakage::TaskCleanup(const utl_IPinML& iPins)
{
  AT1xDcvUtil::getInstance()->disconnectAll(iPins);
}
