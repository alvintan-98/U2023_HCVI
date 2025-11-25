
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
// Module: AT1x_LinDriveLevel.cpp
//
// Purpose: 
//
// History:
//          07/13/2017 Anthony Thongkham  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////
#include <math.h>
#include "support_lib/at1x_config_support/cal_data/AT1xCalData.h"
#include "manager/ThreadInfo.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "AT1x_LinDriveLevel.h"
#include "check/AT1x_Check_TestID_Registry.h"
#include "testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/InstrumentTable.h" // for InstrumentTable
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

static UTL_DELAY_MANAGER*  viDelayManager = UTL_DELAY_MANAGER::GetDelayManager();

bool AT1x_LinDriveLevel::runtest(const utl_IPinML& iPins, DcvMode dcvMode)
{
  bool status(true);
  bool logStatus(true);
  int const tripSize(2);
  int verbose(0);
  int numTestPoints(5);
  int testSwitches(0);  
  double testSwitchHi(0.0);
  double testSwitchLo(0.0);
  double testSwitchTp(0.0);
  int testSwitchIndex(-1);
  int linDrvLevels(2);
  std::vector<double> testPoints;
  std::vector<double> loThs;
  std::vector<double> hiThs;

  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);
  DiagSupportLib::GetCharParameter("TestSwitches", testSwitches);
  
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
  }
  
  
  if (testSwitches){
    DiagSupportLib::GetTaskLimits("TpSwitch", testSwitchTp, testSwitchLo, testSwitchHi, 0.0, 0.0, 0.0);
    testPoints.push_back(testSwitchTp);
    loThs.push_back(testSwitchLo);
    hiThs.push_back(testSwitchHi);
    testSwitchIndex = numTestPoints;//Indicates the end of the transcient test points
    numTestPoints += 1;
  }

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().enableLog();

  PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
  AT1xDcvUtil *dcvUtil(AT1xDcvUtil::getInstance());

  utl_IPinMLIter pinItr;
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  dcvUtil->disconnectAll(iPins);

  DIGITAL.SetRlv(pins, 1000.0); // 1000 ohms
  DIGITAL.SetClv(pins, 1e-9);
  DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RCLOAD);
  DIGITAL.SetVih(pins, 0.0);
  DIGITAL.SetVil(pins, 0.0);
  DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_HIGH);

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

      // force a small positive value to set the range polarity
      VI.ForceV(pinsPerSlot, 0.0);
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(SLMS_FV_RANGE_DELAY * 1e6)).get());

      VI.SetRailsV(pinsPerSlot, UTL_VOID, UTL_VOID, VI_RAILS_POSITIVE);
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(SLMS_FV_RANGE_DELAY * 1e6)).get());

      for (int tpIdx = 0; tpIdx < numTestPoints; ++tpIdx) {
        double const testPoint(testPoints[tpIdx]);
        double const loTh(loThs[tpIdx]);
        double const hiTh(hiThs[tpIdx]);
        int const thctlDlogIncrement((tpIdx+1)*20);
        char tpStr[80];
        sprintf(tpStr, "%g V", testPoint);   

        for (int tripIdx = 0; tripIdx < tripSize; ++tripIdx) {
          double const threshold(tripIdx == 0 ? hiTh : loTh);
          if (testPoint == threshold)
            continue; // skip the test point is the same as the threshold
            
          int tripDlogId( (tpIdx+1) + tripIdx * 1000 + 0 );
          int const attenDlogId((tpIdx+1) + tripIdx * 1000 + 200);
          int const calcDlogId( (tpIdx+1) + tripIdx * 1000 + 400);
          std::stringstream tripDlogMsg;
          int tripExpect(tripIdx);
          
          //Signals the beginning of switch tests 
          bool isSwitchTest(testSwitchIndex == tpIdx);
          
          // S2. set LIN driver Vhigh=4.25V, Vlow=0V, and mode=Force High (wait 1ms before step 4).
          //     Need to undo any 8ch LSB correction.
          // S5. repeat steps 2 to 4 for other voltages and thresholds.  Need to undo any 8ch LSB correction.
          // S6. With LIN drive at 22V, set transient detect threshold to 11V for all channels
          //     (wait 0.11ms before step 7)
          DIGITAL.SetVih(pinsPerSlot, testPoint);
          
          //Perform switch test at the last LIN Force Mode and after all output voltage testpoints
          if (isSwitchTest){
              
            tripExpect = 1;
            tripDlogId = tripIdx*1000 + 500;
                
            //The switch test use same transcient threshold 
            VI.SetTransientLimits(pinsPerSlot, VI_MEASURE_V, VI_TRANSIENT_TRIP_LOW, hiTh, loTh);
            
            if(tripIdx == 0){//HV_Term switch first
            
              tripDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Trip Low @ DAC level " << loTh << " HV_TERM open chk";
              // S8. open HV_Term  (wait 0.65ms before step 9)
              // Open HV_TERM switch, K_AC switch closed
              dcvUtil->connectPhotoRly(iPinsPerSlot, CHSW_HV_TERM, DISCONNECT);
              reg.setRegisterBus( regBus );
              hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());
              if (!dcvUtil->connectMechaRly(iPinsPerSlot, CHSW_K_AC, CONNECT))
                return false;
            }
            else{
              
              tripDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Trip Low @ DAC level " << loTh << " K_AC open chk";
              // S10. open K_AC  (wait 0.65ms before step 11)
              // S11. close HV_Term  (wait 0.65ms before step 12)
              // Open K_AC switch, HV_TERM switch closed
              if (!dcvUtil->connectMechaRly(iPinsPerSlot, CHSW_K_AC, DISCONNECT))
                return false;
              reg.setRegisterBus( regBus );
              hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());
              dcvUtil->connectPhotoRly(iPinsPerSlot, CHSW_HV_TERM, CONNECT);
            }
          }
          else {
            
            // S3. Set transient detect threshold Vth to 2V for all channels (wait 0.11ms before step 4).
            // S5. repeat steps 2 to 4 for other voltages and thresholds.  Need to undo any 8ch LSB correction.
            //     Need to undo any 8ch LSB correction.
            if (tripIdx == 0) { // trig high
              tripDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Trip High @ DAC level " << hiTh << "V & DUT level " << testPoint << "V";
              VI.SetTransientLimits(pinsPerSlot, VI_MEASURE_V, VI_TRANSIENT_TRIP_HIGH, hiTh, loTh);
            } else {
              tripDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Trip Low @ DAC level " << loTh << "V & DUT level " << testPoint << "V";
              VI.SetTransientLimits(pinsPerSlot, VI_MEASURE_V, VI_TRANSIENT_TRIP_LOW, hiTh, loTh);
            }
              
            reg.setRegisterBus( regBus );
            hwc.usDelay().wait(reg.getTag((int)(LIN_VOLTAGE_DELAY * 1e6)).get());

            // S0. Connect K_AC for all channels (wait 0.65ms before step 1)
            if (!dcvUtil->connectMechaRly(iPinsPerSlot, CHSW_K_AC, CONNECT))
              return false;
            reg.setRegisterBus( regBus );
            hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());
 
            // S1. connect transient detects for all channels to LIN Drivers (HV_Term, HV_Term_500,
            //     Transient) (wait 0.65ms before step 4).
            // connect all channels from LIN Drive to Central Cal
            dcvUtil->connectPhotoRly(iPinsPerSlot,
              CHSW_HV_TERM | CHSW_HV_TERM_500,
              CONNECT); 
          }
          // connect all channels from Transient Detect to LIN Drive
          dcvUtil->connectPhotoRly(iPinsPerSlot, CHSW_TRANSIENT, CONNECT);
          reg.setRegisterBus( regBus );
          hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

          if (verbose & SWITCH_STATE_INFO)
            dcvUtil->displayAllRly(iPinsPerSlot, "LinDriveLevel: before read transient");

          // S4. check transient detect levels (TD_TRANSIENT/DBG_DAC_GT_DUT_CURRENT)
          // S5. repeat steps 2 to 4 for other voltages and thresholds.  Need to undo any 8ch LSB correction.
          // S7. check that transient detect levels are high (TD_TRANSIENT/DBG_DAC_GT_DUT_CURRENT)
          // S9. check that transient detect levels are low (TD_TRANSIENT/DBG_DAC_GT_DUT_CURRENT)
          // S12. check that transient detect levels are low (TD_TRANSIENT/DBG_DAC_GT_DUT_CURRENT)
          for (utl_IPinMLIter pinItr = iPinsPerSlot.Begin(); !pinItr.End(); ++pinItr) {
            utl_PinSRec const & pinRec(*pinItr);
            Core::Resource rsrc(pinRec.GetTesterBusResourceItem());
            Core::HWContext::ResourcePusher pushit(hwc, rsrc);
            Core::Register &reg(hwc.getRegister());
            reg.setResource(hwc.getResource()); 
            int const tdTransient(reg.read(TD_TRANSIENT) & TD_TRANSIENT_DBG_DAC_GT_DUT_CURRENT);
            int const chan(pinItr->GetBoardChannel());
            //int const tripExpect(tripIdx);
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

          // Clean up:
          // S13. open photo relays (HV_Term, HV_Term_500, Transient) (wait 0.65ms before step 14).
          // S14. open K_AC (wait 0.65ms before exiting).
          DIGITAL.SetVih(pinsPerSlot, 0.0);
          DIGITAL.SetVil(pinsPerSlot, 0.0);
          dcvUtil->connectPhotoRly(iPinsPerSlot,
            CHSW_HV_TERM     |
            CHSW_HV_TERM_500 |
            CHSW_TRANSIENT,
            DISCONNECT);
          reg.setRegisterBus( regBus );
          hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

          if (!dcvUtil->connectMechaRly(iPinsPerSlot, CHSW_K_AC, DISCONNECT))
            return false;
          reg.setRegisterBus( regBus );
          hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());
        } // for (int tripIdx
      } // for (int tpIdx
    } // for (slotItr = slotPinGrpBySlotMap.begin
  } // for (cageItr = cagePinGrpBy1Map

  DIGITAL.SetVih(pins, 0.0);
  DIGITAL.SetVil(pins, 0.0);
  dcvUtil->disconnectAll(iPins);

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().disableLog();

  return status;
}

/* *************************************************************************
     Implementation of class member functions
 *****************************************************************************
******************************************************************************
Execute method for the LIN Drive Level & Switch checker:
Use transient detect to check LIN drive levels (similar to transient detect checker).
0. Connect K_AC for all channels (wait 0.65ms before step 1)
1. connect transient detects for all channels to LIN Drivers (HV_Term, HV_Term_500,
   Transient) (wait 0.65ms before step 4).
2. set LIN driver Vhigh=4.25V, Vlow=0V, and mode=Force High (wait 1ms before step 4).
   Need to undo any 8ch LSB correction.
3. Set transient detect threshold Vth to 2V for all channels (wait 0.11ms before step 4).
   Need to undo any 8ch LSB correction.
4. check transient detect levels (TD_TRANSIENT/DBG_DAC_GT_DUT_CURRENT)
5. repeat steps 2 to 4 for other voltages and thresholds.  Need to undo any 8ch LSB correction.
6. With LIN drive at 22V, set transient detect threshold to 11V for all channels
   (wait 0.11ms before step 7)
7. check that transient detect levels are high (TD_TRANSIENT/DBG_DAC_GT_DUT_CURRENT)
8. open HV_Term  (wait 0.65ms before step 9)
9. check that transient detect levels are low (TD_TRANSIENT/DBG_DAC_GT_DUT_CURRENT)
10. open K_AC  (wait 0.65ms before step 11)
11. close HV_Term  (wait 0.65ms before step 12)
12. check that transient detect levels are low (TD_TRANSIENT/DBG_DAC_GT_DUT_CURRENT)
Clean up:
13. open photo relays (HV_Term, HV_Term_500, Transient) (wait 0.65ms before step 14).
14. open K_AC (wait 0.65ms before exiting).

LTXC::DCVAPI::DiagStatus AT1x_LinDriveLevel::Execute(const utl_IPinML& iPins)
returns DiagStatus
input : full pin list
*******************************************************************************/
LTXC::DCVAPI::DiagStatus AT1x_LinDriveLevel::Execute(const utl_IPinML& iPins)
{
  int dcvModeInt(0);
  DiagSupportLib::GetTaskParameter("DcvMode", dcvModeInt, 0 /*default*/);
  DcvMode dcvMode((DcvMode)dcvModeInt);
  switch (dcvMode) {
  case checker:
  GenericDlog::useRegistry(AT1x_ck_Registry);
    break;
  default:
    break;
  }

  GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  runtest(iPins, dcvMode);   // pass the full pin list
	
  // Return status does not really matter:  the DCV datalogger controls the
  // status displayed in the diag summary, and stored in the PDB.
  return DCVAPI::DIAGSTATUS_PASS;
}

void AT1x_LinDriveLevel::TaskCleanup(const utl_IPinML& iPins)
{
  AT1xDcvUtil::getInstance()->disconnectAll(iPins);
}
