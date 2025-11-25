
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
// Module: AT1x_TransientDetect.cpp
//
// Purpose: 
//
// History:
//          04/28/2017 Anthony Thongkham  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////
#include <math.h>
#include "support_lib/at1x_config_support/cal_data/AT1xCalData.h"
#include "manager/ThreadInfo.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "AT1x_TransientDetect.h"
#include "check/AT1x_Check_TestID_Registry.h"
#include "common/AT1x_Cal_Vrf_TestID_Registry.h"    // for AT1x_Cal_Vrf Registry
#include "testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter
#include "UnisonDlog.h"
#include "UTLDelayManager.h"
#include "dev/UTLPropertyManager.h"                             // for UTL_PROPERTY_MANAGER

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

bool AT1x_TransientDetect::runtest(const utl_IPinML& iPins, DcvMode dcvMode)
{
  bool status(true);
  bool logStatus(true);
  int const tripSize(2);
  int dbgVerbose(0);
    
  int testSwitches(0);  
  double testSwitchHi(0.0);
  double testSwitchLo(0.0);
  double testSwitchTp(0.0);
  int testSwitchIndex(-1);
  
  double searchBaseLimit(0.0);
  double searchPctLimit(0.0);
  double errBaseLimit(0.0);
  double errPctLimit(0.0);
  int tdReadAvgCount(1);
  int numTestPoints(5);
  std::vector<double> testPoints;
  std::vector<double> loThs;
  std::vector<double> hiThs;
  std::vector<double> searchExpects;
  std::vector<double> searchLoLimits;
  std::vector<double> searchHiLimits;
  std::vector<double> errExpects;
  std::vector<double> errLoLimits;
  std::vector<double> errHiLimits;

  DiagSupportLib::GetCharParameter("Verbose", dbgVerbose);
  DiagSupportLib::GetCharParameter("TdReadAvgCount", tdReadAvgCount);
  DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);
  DiagSupportLib::GetCharParameter("TestSwitches", testSwitches); 
  
  if (dcvMode == verify) {
    DiagSupportLib::GetCharParameter("SearchBaseLimit", searchBaseLimit);
    DiagSupportLib::GetCharParameter("SearchPctLimit", searchPctLimit);
    DiagSupportLib::GetCharParameter("ErrBaseLimit", errBaseLimit);
    DiagSupportLib::GetCharParameter("ErrPctLimit", errPctLimit);
  }

  std::string tpBaseStr("Tp");
  for (int tpIdx = 0; tpIdx < numTestPoints; ++tpIdx) {
    std::stringstream tpNumStr;
    tpNumStr << (tpIdx+1);
    std::string tpStr(tpBaseStr);
    tpStr += tpNumStr.str();
    double tp(0.0);
    double lo(0.0);
    double hi(0.0);
    DiagSupportLib::GetCharParameter(tpStr.c_str(), tp);
    DiagSupportLib::GetTaskLimits(tpStr.c_str(), tp, lo, hi, 0.0, 0.0, 0.0);
    testPoints.push_back(tp);
    loThs.push_back(lo);
    hiThs.push_back(hi);
    if (dcvMode == verify) {
      double const searchLimit(searchBaseLimit + fabs(tp) * searchPctLimit);
      double const errLimit(errBaseLimit + fabs(tp) * errPctLimit);
      searchExpects.push_back(tp);
      double searchLoLimit(tp - searchLimit);
      if (fabs(searchLoLimit) > 100.0 && fabs(searchLoLimit) > fabs(hi))
        searchLoLimit = hi;
      double searchHiLimit(tp + searchLimit);
      if (fabs(searchHiLimit) > 100.0 && fabs(searchHiLimit) > fabs(lo))
        searchHiLimit = lo;
      searchLoLimits.push_back(searchLoLimit);
      searchHiLimits.push_back(searchHiLimit);
      errExpects.push_back(0.0);
      errLoLimits.push_back(-errLimit);
      errHiLimits.push_back(errLimit);
    }
  }
  
  //Add additional testpoints for Switch test at the end of the transcient test points vectors
  if (testSwitches && dcvMode == checker){
    DiagSupportLib::GetTaskLimits("TpSwitch", testSwitchTp, testSwitchLo, testSwitchHi, 0.0, 0.0, 0.0);
    testPoints.push_back(testSwitchTp);
    loThs.push_back(testSwitchLo);
    hiThs.push_back(testSwitchHi);
    testSwitchIndex = numTestPoints;//Indicates the end of the transcient test points
    numTestPoints += 1;
  }
  verbose = dbgVerbose;

  UTL_DRIVER_MANAGER *drvMgr = UTL_DRIVER_MANAGER::GetDriverManager();
  // to be able to call the driver with higher levels in HS mode.
  drvMgr->GetDriver("vi")->GetPropertyManager()->SetPropertyValidation(false); 
  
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

      for (int tpIdx = 0; tpIdx < numTestPoints; ++tpIdx) {
        double const testPoint(testPoints[tpIdx]);
        double const loTh(loThs[tpIdx]);
        double const hiTh(hiThs[tpIdx]);
        int const rangeIdx(testPoint >= 0.0 ? 0 : 1); // 0 for pos range and 1 for neg range
        int const thctlDlogIncrement((tpIdx+1)*20);

        // Chk/Vrf:
        // S2. Set all SLMS FV=10mV for positive range (wait 6ms before step 5)
        // S7. Set SLMS FV=-10mV for negative range (wait 6ms before step 5)
        // initialize the range to correct polarity
        VI.ForceV(pinsPerSlot, 0.0);
        reg.setRegisterBus( regBus );
        hwc.usDelay().wait(reg.getTag((int)(SLMS_FV_RANGE_DELAY * 1e6)).get());

        VI.SetRailsV(pinsPerSlot, UTL_VOID, UTL_VOID, rangeIdx == 0 ? VI_RAILS_POSITIVE : VI_RAILS_NEGATIVE);

        // Chk/Vrf:
        // S3. Set all SLMS FV=0V (wait 0.16ms before step 5)
        // S9. With last data point (SLMS=-90V, Vth=-83.5V), check that SLMS and Transient Detect switches
        //     can open.  Open SLMS, check that transient detect output goes low. Then close SLMS and open
        //     Transient Detect switch and check that transient detect output is still low.
        VI.ForceV(pinsPerSlot, testPoint);
        reg.setRegisterBus( regBus );
        hwc.usDelay().wait(reg.getTag((int)(SLMS_FV_RANGE_DELAY * 1e6)).get());

        for (int tripIdx = 0; tripIdx < tripSize; ++tripIdx) {
          double const threshold(tripIdx == 0 ? hiTh : loTh);
          if (testPoint == threshold)
            continue; // skip the test point is the same as the threshold

          int tripDlogId( (tpIdx+1) + tripIdx * 1000 + 0  );
          int const attenDlogId((tpIdx+1) + tripIdx * 1000 + 200);
          int const calcDlogId( (tpIdx+1) + tripIdx * 1000 + 400);

          if (dcvMode == checker) {

            // Signals the end oftranscient detect test points and the beginning of switch tests 
            bool isSwitchTest(testSwitchIndex == tpIdx); 
              
            std::stringstream tripDlogMsg;
            int tripExpect(tripIdx);
            
            if (isSwitchTest) {

              tripExpect = 0;
              tripDlogId = tripIdx*1000 + 500;
                
              // Chk:
              // S4. Set transient detect threshold Vth to -2V for all channels (wait 0.11ms before step 5).
              //     Setting delta from SLMS setting to transient threshold as 2V and 5%. Need to undo 8ch
              //     transient detect threshold LSB correction for 64ch board.
              // The switch test use same transcient threshold 
              VI.SetTransientLimits(pinsPerSlot, VI_MEASURE_V, VI_TRANSIENT_TRIP_LOW, hiTh, loTh);
            
              // Chk:
              // S0. Connect SLMS_LV for all channels (wait 0.65ms before step 1)
              // S1. Connect SLMS and transient detects for all channels.  (SLMS & Transient)
              //     (wait 1.75ms before step 5).  64-ch SLMS needs 1.75ms; all other switches are 0.65ms.

              if (tripIdx == 0) { //SLMS switch first
              
                tripDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Trip Low @ DAC level " << loTh << " SLMS Switch Open";
                // Open SLMS switch, Transient switch closed
                dcvUtil->connectSlmsRly(iPinsPerSlot, SLMS_LV, DISCONNECT);
                reg.setRegisterBus( regBus );
                hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());

                dcvUtil->connectPhotoRly(iPinsPerSlot, CHSW_TRANSIENT, CONNECT);
              } else { //Trancient switch second
              
                tripDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Trip Low @ DAC level " << loTh << " Transient Switch Open";
                // Open Transient switch, SLMS switch closed
                dcvUtil->connectSlmsRly(iPinsPerSlot, SLMS_HV, CONNECT);
                reg.setRegisterBus( regBus );
                hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());

                dcvUtil->connectPhotoRly(iPinsPerSlot, CHSW_TRANSIENT, DISCONNECT);
              }   
            } else {
          
              if (tripIdx == 0) { // trig high
                tripDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Trip High @ DAC level " << hiTh << "V & DUT level " << testPoint << "V";
                VI.SetTransientLimits(pinsPerSlot, VI_MEASURE_V, VI_TRANSIENT_TRIP_HIGH, hiTh, loTh);
              } 
              else {
                tripDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Trip Low @ DAC level " << loTh << "V & DUT level " << testPoint << "V";
                VI.SetTransientLimits(pinsPerSlot, VI_MEASURE_V, VI_TRANSIENT_TRIP_LOW, hiTh, loTh);
              }

              //connect SLMS switches for all channels of the segment
              dcvUtil->connectSlmsRly(iPinsPerSlot, SLMS_HV, CONNECT);
              reg.setRegisterBus( regBus );
              hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());

              //connect Transient switches for all channels of the segment
              dcvUtil->connectPhotoRly(iPinsPerSlot, CHSW_TRANSIENT, CONNECT);
            }
            
            reg.setRegisterBus( regBus );
            hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

            if (verbose & SWITCH_STATE_INFO) {
              std::stringstream msg;
              msg << "TransientDetect: before read transint"
                << (rangeIdx == 0 ? " on pos range" : " on neg range");
              dcvUtil->displayAllRly(iPinsPerSlot, msg.str());
            }

            // Chk:
            // S5. check transient detect output (TD_TRANSIENT/DBG_DAC_GT_DUT_CURRENT)
            for (utl_IPinMLIter pinItr = iPinsPerSlot.Begin(); !pinItr.End(); ++pinItr) {
              utl_PinSRec const & pinRec(*pinItr);
              Core::Resource rsrc(pinRec.GetTesterBusResourceItem());
              Core::HWContext::ResourcePusher pushit(hwc, rsrc);
              Core::Register &reg(hwc.getRegister());
              reg.setResource(hwc.getResource()); 
              int const tdTransient(reg.read(TD_TRANSIENT) & TD_TRANSIENT_DBG_DAC_GT_DUT_CURRENT);
              int const chan(pinItr->GetBoardChannel());
              int tripStatus(tdTransient == 0 ? 0 : 1);
              if (TesterBusIf::isSimMode())
                tripStatus = tripExpect;
              status &= GenericDlog::DLog(
                /* testID   */ tripDlogId,
                /* slot     */ slot,
                /* chan     */ chan+1,
                /* value    */ tripStatus,
                /* expected */ tripExpect,
                /* loLim    */ tripExpect,
                /* hiLim    */ tripExpect,
                /* scaling  */ DCV::DLOG_SCALE_NONE,
                /* units    */ DCV::DLOG_UNIT_INT,
                /* comment  */ tripDlogMsg.str().c_str());
            } //  for (utl_IPinMLIter pinItr
          } else if (dcvMode == verify) {
            double searchExpect(searchExpects[tpIdx]);
            double searchLoLimit(searchLoLimits[tpIdx]);
            double searchHiLimit(searchHiLimits[tpIdx]);
            double errExpect(errExpects[tpIdx]);
            double errLoLimit(errLoLimits[tpIdx]);
            double errHiLimit(errHiLimits[tpIdx]);
 
            ThresholdStep searchStep(
              iPinsPerSlot,
              HOT_ZONE_TESTING,
              SEARCH_SAMPLE_COUNT,
              NUM_OF_LSB * TD_DAC_REF_VAL_LSB);

#           if (DISPLAY_VTHRESHOLD_VALUE)
              std::cout << "DUT ref=" << testPoint << std::endl;
#           endif

            searchStep.SetTripTarget(tripIdx); // trip target
            searchStep.SetTdReadAvgCount(tdReadAvgCount);
            searchStep.SetIsTdTest(true);
            int const searchStart(((tripIdx == 0 ? searchHiLimit : searchLoLimit)) / (NUM_OF_LSB * TD_DAC_REF_VAL_LSB) + 0.5);
            int const searchStop (((tripIdx == 0 ? searchLoLimit : searchHiLimit)) / (NUM_OF_LSB * TD_DAC_REF_VAL_LSB) + 0.5);

            UTL::IntS1D bottomResult;
            UTL::IntS1D topResult;
            UTL::FloatS1D pinResult;

            // Vrf:
            // S5. Search transient detect threshold for all channels (wait 0.11ms for each Vth setting)
            //     (Need to undo any LSB correction done for 8ch board.)
            bool searchStatus = DcvSearchFindZoneBoundaries(
              searchStep,
              searchStart,
              searchStop,
              1,
              SEARCH_SAMPLE_COUNT,
              bottomResult,
              topResult);

#           if (DISPLAY_HOT_ZONE)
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
#           endif  // DISPLAY_HOT_ZONE

            searchStatus = DcvLinearSearch(
              searchStep,
              bottomResult,
              topResult,
              VRF_LINEAR_SEARCH_STEP,
              SEARCH_SAMPLE_COUNT,
              pinResult);

            if (verbose & SWITCH_STATE_INFO) {
              std::stringstream msg;
              msg << "TransientDetect: after linearSearch"
                << (rangeIdx == 0 ? " on pos range" : " on neg range");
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
              char testPointStr[256];
              sprintf(testPointStr, "%g V", testPoint);
              std::string tripStr(tripIdx == 0 ? ", Trip High" : ", Trip Low");
              std::stringstream vThSearchDlogMsg;
              vThSearchDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName()
                << tripStr << ", VTH Search @ " << (testPointStr);
              std::stringstream vThErrDlogMsg;
              vThErrDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName()
                << tripStr << ", VTH Error @ " << (testPointStr);

              int pinIdx(0);
              for (utl_IPinMLIter pinIter(iPinsPerSlot.Begin()); !pinIter.End(); ++pinIter, ++pinIdx) {
                int const slotId(pinIter->GetBoardSlot());
                int const chanId(pinIter->GetBoardChannel());
                bool check;

                status &= GenericDlog::DLog(
                  1000 + tpIdx * 5 + tripIdx,
                  slotId,
                  chanId+1,
                  pinResult[pinIdx],
                  searchExpect,
                  hiTh,
                  loTh,
                  DCV::DLOG_SCALE_AUTO,
                  DCV::DLOG_UNIT_VOLT,
                  vThSearchDlogMsg.str().c_str());

                status &= GenericDlog::DLog(
                  4000 + tpIdx * 5 + tripIdx,
                  slotId,
                  chanId+1,
                  pinResult[pinIdx] - searchExpect,
                  errExpect,
                  errLoLimit,
                  errHiLimit,
                  DCV::DLOG_SCALE_AUTO,
                  DCV::DLOG_UNIT_VOLT,
                  vThErrDlogMsg.str().c_str());
              }
            }
          }
        }
        VI.ForceV(pinsPerSlot, 0.0); // reset to 0
        
        // Chk/Vrf:
        // Clean up:
        // S10. open SLMS and Transient (wait 1.75ms before step 11).
        // S11. open SLMS_LV (wait 0.65ms before exiting).
        dcvUtil->connectSlmsRly(iPinsPerSlot, SLMS_LV, DISCONNECT);
        dcvUtil->connectPhotoRly(iPinsPerSlot, CHSW_TRANSIENT, DISCONNECT);
        reg.setRegisterBus( regBus );
        hwc.usDelay().wait(reg.getTag((int)(SLMS_DELAY * 1e6)).get());

        // Chk/Vrf:
        // S6. repeat steps 3 to 5 for other voltages and thresholds in positive range
        // S8. repeat steps 2 to 5 for negative range voltages and thresholds
      } // for (int tpIdx
    } // for (slotItr = slotPinGrpBySlotMap.begin
  } // for (cageItr = cagePinGrpBy1Map

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().disableLog();

  // renable the constraints
  drvMgr->GetDriver("vi")->GetPropertyManager()->SetPropertyValidation(true);

  return status;
}

/* *************************************************************************
     Implementation of class member functions
 *****************************************************************************
******************************************************************************
Execute method for the SLMS Transient Detect (TD) checker.
Chk:
Use SLMS FV to set DUT voltage and check for Vth above and below set voltage.
0. Connect SLMS_LV for all channels (wait 0.65ms before step 1)
1. Connect SLMS and transient detects for all channels.  (SLMS & Transient)
   (wait 1.75ms before step 5).  64-ch SLMS needs 1.75ms; all other switches are 0.65ms.
2. Set all SLMS FV=10mV for positive range (wait 6ms before step 5)
3. Set all SLMS FV=0V (wait 0.16ms before step 5)
4. Set transient detect threshold Vth to -2V for all channels (wait 0.11ms before step 5).
   Setting delta from SLMS setting to transient threshold as 2V and 5%. Need to undo 8ch
   transient detect threshold LSB correction for 64ch board.
5. check transient detect output (TD_TRANSIENT/DBG_DAC_GT_DUT_CURRENT)
6. repeat steps 3 to 5 for other voltages and thresholds in positive range
7. Set SLMS FV=-10mV for negative range (wait 6ms before step 5)
8. repeat steps 2 to 5 for negative range voltages and thresholds
9. With last data point (SLMS=-90V, Vth=-83.5V), check that SLMS and Transient Detect switches
   can open.  Open SLMS, check that transient detect output goes low. Then close SLMS and open
   Transient Detect switch and check that transient detect output is still low.
Clean up:
10. open SLMS and Transient (wait 1.75ms before step 11).
11. open SLMS_LV (wait 0.65ms before exiting).
------------------------------------------------------------------------------
Vrf:
Transient Detect Verify:
Verify transient detect threshold by doing a search on Vth. Each SLMS FV sets DUT voltage
for one channel in its group at a time, and then go through other channels in the group.
1. Connect transient detects for all channels to cal node and 1st ch group SLMS_LV.
   (All channels transient detect can be connected at same time, but not all channels will
   have input signal.) (Transient) (wait 0.65ms before step 5).
2. Connect each SLMS to cal node of 1st channel in its channel group (e.g. ch 1 & 5 are
   a group) (SLMS) (wait 1.75ms before step 5).
3. Set all SLMS FV=10mV for positive range (wait 6ms before step 5).
4. Set all SLMS FV=0V (wait 0.16ms before step 5).
5. Search transient detect threshold for all channels (wait 0.11ms for each Vth setting)
   (Need to undo any LSB correction done for 8ch board.)
6. repeat steps 4 to 5 for 50V and 100V.
7. Set SLMS FV=-10mV for negative range (wait 6ms before step 5).
8. repeat steps 4 to 6 for negative range -50V and -100V
Clean up:
9. open photo relays except SLMS_LV (SLMS) (wait 1.75ms before step 10).
10. open SLMS_LV (wait 0.65ms before exiting).

LTXC::DCVAPI::DiagStatus AT1x_TransientDetect::Execute(const utl_IPinML& iPins)
returns DiagStatus
input : full pin list
*******************************************************************************/
LTXC::DCVAPI::DiagStatus AT1x_TransientDetect::Execute(const utl_IPinML& iPins)
{
  int dcvModeInt(0);
  DiagSupportLib::GetTaskParameter("DcvMode", dcvModeInt, 0 /*default*/);
  DcvMode dcvMode((DcvMode)dcvModeInt);
  switch (dcvMode) {
  case checker:
  GenericDlog::useRegistry(AT1x_ck_Registry);
    break;
  case calibrate:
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

void AT1x_TransientDetect::TaskCleanup(const utl_IPinML& iPins)
{
  AT1xDcvUtil::getInstance()->disconnectAll(iPins);
}
