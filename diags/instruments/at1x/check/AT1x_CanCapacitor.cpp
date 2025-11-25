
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
// Module: AT1x_CanCapacitor.cpp
//
// Purpose: 
//
// History:
//          08/22/2017 Anthony Thongkham  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////
#include <math.h>
#include "support_lib/at1x_config_support/cal_data/AT1xCalData.h"
#include "manager/ThreadInfo.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "AT1x_CanCapacitor.h"
#include "check/AT1x_Check_TestID_Registry.h"
#include "common/AT1x_Cal_Vrf_TestID_Registry.h"    // for AT1x_Cal_Vrf Registry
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

AT1x_CanCapacitor::AT1x_CanCapacitor()
{
  AT1xDcvUtil::getInstance()->getPerBoardRsrcMap(perBoardRsrcMap);
}

bool AT1x_CanCapacitor::runtest(const utl_IPinML& iPins, DcvMode dcvMode)
{
  bool status(true);
  bool logStatus(true);
  int const tripSize(2);
  int verbose(0);
  double linDrvVhigh(0.0);
  double linDrvVlow(0.0);
  double threshold(0.0);

  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("LinDrvVhigh", linDrvVhigh);
  DiagSupportLib::GetCharParameter("LinDrvVlow", linDrvVlow);
  DiagSupportLib::GetCharParameter("Threshold", threshold);

  int const noCapDlogId(0);
  int const capDlogId(noCapDlogId + 10);
  std::string const noCapDlogMsg(", CAN capacitor not connected");
  std::string const capDlogMsg(", CAN capacitor connected");

  int const numTestPoints(2);

  std::vector <int> tripExpects;
  tripExpects.push_back(0);
  tripExpects.push_back(1);

  std::vector <AT1xSwitchState> canCapConnStates;
  canCapConnStates.push_back(DISCONNECT);
  canCapConnStates.push_back(CONNECT);

  std::vector <int> dlogIds;
  dlogIds.push_back(noCapDlogId);
  dlogIds.push_back(capDlogId);

  std::vector <std::string> dlogStrs;
  dlogStrs.push_back(noCapDlogMsg);
  dlogStrs.push_back(capDlogMsg);

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().enableLog();

  PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
  AT1xDcvUtil *dcvUtil(AT1xDcvUtil::getInstance());

  utl_IPinMLIter pinItr;
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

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
      //utl_IPinML iPinsPerSlot = ((*slotItr).second); // this contains all the pins for this slot 
      utl_IPinML iPinML((*slotItr).second);
      int const slot((*iPinML.Begin()).GetBoardSlot());
      utl_IPinML iPinsPerSlot;
      PinML pinsPerSlot;
      dcvUtil->ensureOddEvenPinPairs(iPinML, perBoardRsrcMap[slot], slot, iPinsPerSlot, pinsPerSlot, "CAN");

      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
      const unsigned int segment(2);  // THC FPGA is in bus seg 2
      Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segment));

      PinGroupFilter filtByEvenPins(iPinsPerSlot, 2, 0);
      PinGroupFilter filtByOddPins(iPinsPerSlot, 2, 1);
      utl_IPinML iOddPins(filtByEvenPins.PinMLGroup());
      utl_IPinML iEvenPins(filtByOddPins.PinMLGroup());
      PinML oddPins(UTL_GetPinMLFromPgid(iOddPins.GetPgid()));
      PinML evenPins(UTL_GetPinMLFromPgid(iEvenPins.GetPgid()));

      dcvUtil->disconnectAll(iPinsPerSlot);

      DIGITAL.SetRlv(pinsPerSlot, 1000.0); // 1000 ohms
      DIGITAL.SetClv(pinsPerSlot, 1e-9);
      DIGITAL.SetLoadMode(pinsPerSlot, DIGITAL_LD_MODE_RCLOAD);
      // S2. Set all channel LIN Drive Vhigh=28V and Vlow=0V (wait 1ms before step 6)
      DIGITAL.SetVih(pinsPerSlot, linDrvVhigh);
      DIGITAL.SetVil(pinsPerSlot, linDrvVlow);
      DIGITAL.SetDriveMode(pinsPerSlot, DIGITAL_DRV_MODE_HIGH);

      for (int tpIdx = 0; tpIdx < numTestPoints; ++tpIdx) {
        int const tripExpect(tripExpects[tpIdx]);
        AT1xSwitchState const canCapConnState(canCapConnStates[tpIdx]);
        int const dlogId(dlogIds[tpIdx]);
        std::string const dlogStr(dlogStrs[tpIdx]);
        std::stringstream dlogMsg;
        dlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << dlogStr.c_str();

        // S3. Set all channel LIN driver mode to Force Low (wait 0.65ms before step 6)
        // S9. Reset all channel LIN driver mode to Force Low (wait 0.65ms before step 11)
        DIGITAL.SetDriveMode(pinsPerSlot, DIGITAL_DRV_MODE_LOW);
        reg.setRegisterBus( regBus );
        hwc.usDelay().wait(reg.getTag((int)(LIN_H_L_STATE_DELAY * 1e6)).get());

        // S5. Connect Transient for odd channels (Transient) (wait 0.65ms before step 6)
        // S6. Set up odd channel transient detect to look for positive transient at 3V threshold (wait 0.11ms before step 7)
        VI.SetTransientLimits(oddPins, VI_MEASURE_V, VI_TRANSIENT_TRIP_HIGH, threshold, threshold);

        // S1. Connect K_AC for all channels (K_AC) (wait 0.65ms before step 4)
        if (!dcvUtil->connectMechaRly(iPinsPerSlot, CHSW_K_AC, CONNECT))
          return false;
        reg.setRegisterBus( regBus );
        hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());
        dcvUtil->connectPhotoRly(iOddPins, CHSW_TRANSIENT, CONNECT);

        // connect/disconnect calls must be done after VI.SetTransientLimits since it connect back WFMS and LIN HV_TERM
        dcvUtil->connectPhotoRly(iOddPins,
          CHSW_HV_TERM |
          CHSW_HV_TERM_500,
          DISCONNECT);
        // S4. Connect LIN for even channels (HV_Term, HV_Term_500) (wait 0.65ms before step 6)
        dcvUtil->connectPhotoRly(iEvenPins,
          CHSW_HV_TERM |
          CHSW_HV_TERM_500,
          CONNECT);
        dcvUtil->connectPhotoRly(iPinsPerSlot, CHSW_WFMS, DISCONNECT);
        // S10. Connect CAN capacitor (100C_DIFF) (wait 0.65ms before step 11)
        dcvUtil->connectPhotoRly(iPinsPerSlot, CHSW_100C_DIFF, canCapConnState);

        reg.setRegisterBus( regBus );
        hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

        // S7. Clear transient detect latch, then switch even channel LIN Drive to Force High (wait 0.65ms before step 8)
        // S11. Clear transient detect latch, then repeat steps 5 to 7 (wait 0.65ms before step 12)
        // read alarm to make sure to clear any previous alarm
        VI.ReadAlarms(oddPins);
        DIGITAL.SetDriveMode(evenPins, DIGITAL_DRV_MODE_HIGH);
        reg.setRegisterBus( regBus );
        hwc.usDelay().wait(reg.getTag((int)(LIN_H_L_STATE_DELAY * 1e6)).get());

        if (verbose & SWITCH_STATE_INFO)
          dcvUtil->displayAllRly(iPinsPerSlot, "CanCapacitanceSwitches: before read transient");

        // S8. Check that odd channels did not detect a transient.
        // S12. Check that odd channels detected a transient.
        int pinIdx(0);
        for (utl_IPinMLIter pinItr = iOddPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
          int const chan(pinItr->GetBoardChannel());
          utl_PinSRec const & pinRec(*pinItr);
          Core::Resource rsrc(pinRec.GetTesterBusResourceItem());
          Core::HWContext::ResourcePusher pushit(hwc, rsrc);
          Core::Register &reg(hwc.getRegister());
          reg.setResource(hwc.getResource()); 
          int const tdTransient(reg.read(TD_TRANSIENT) & TD_TRANSIENT_DBG_TRANS_HI_OCCURRED);
          int tripStatus(tdTransient == 0 ? 0 : 1);
          if (TesterBusIf::isSimMode())
            tripStatus = tripExpect;
          status &= GenericDlog::DLog(
            /* testID   */ dlogId,
            /* slot     */ slot,
            /* chan     */ chan+1,
            /* value    */ tripStatus,
            /* expected */ tripExpect,
            /* loLim    */ tripExpect,
            /* hiLim    */ tripExpect,
            /* scaling  */ DCV::DLOG_SCALE_NONE,
            /* units    */ DCV::DLOG_UNIT_INT,
            /* comment  */ dlogMsg.str().c_str());
        } //  for (utl_IPinMLIter pinItr

        // read alarm to make sure to clear all alarms
        VI.ReadAlarms(pinsPerSlot);

        // Clean up:
        // S13. Open HV_Term, HV_Term_500, WFMS before K_AC. (Can be generic clean up routine.)
        dcvUtil->connectPhotoRly(iPinsPerSlot, CHSW_100C_DIFF, DISCONNECT);
        dcvUtil->connectPhotoRly(iOddPins, CHSW_TRANSIENT, DISCONNECT);
        dcvUtil->connectPhotoRly(iEvenPins,
          CHSW_HV_TERM |
          CHSW_HV_TERM_500,
          DISCONNECT);
        reg.setRegisterBus( regBus );
        hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

        if (!dcvUtil->connectMechaRly(iPinsPerSlot, CHSW_K_AC, DISCONNECT))
          return false;
        reg.setRegisterBus( regBus );
        hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());
      } // for (int tpIdx

      DIGITAL.SetVih(pinsPerSlot, 0.0);
      DIGITAL.SetVil(pinsPerSlot, 0.0);
      DIGITAL.SetDriveMode(pinsPerSlot, DIGITAL_DRV_MODE_HIGH);

      dcvUtil->disconnectAll(iPinsPerSlot);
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
Execute method for the CAN Capacitance and switch checker:
Measures CAN capacitance by generating a step using the LIN high/low switch in
even channels while looking for a coupled step with the transient detect in odd
channels. It first checks that there is no transient detected without the CAN 
capacitor, and then a transient is detected with the CAN capacitor. All channel
pairs should run in parallel.
1.  Connect K_AC for all channels (K_AC) (wait 0.65ms before step 4)
2.  Set all channel LIN Drive Vhigh=28V and Vlow=0V (wait 1ms before step 6)
3.  Set all channel LIN driver mode to Force Low (wait 0.65ms before step 6)
4.  Connect LIN for even channels (HV_Term, HV_Term_500, WFMS) (wait 0.65ms before step 6)
5.  Connect Transient for odd channels (Transient) (wait 0.65ms before step 6)
6.  Set odd channel transient detect to look for positive transient at 3V threshold (wait 0.11ms before step 7)
7.  Switch even channel LIN Drive to Force High (wait 0.65ms before step 8)
8.  Check that odd channels did not detect a transient.
9.  Reset all channel LIN driver mode to Force Low (wait 0.65ms before step 11)
10. Connect CAN capacitor (100C_DIFF) (wait 0.65ms before step 11)
11. Switch even channel LIN Drive to Force High (wait 0.65ms before step 12)
12. Check that odd channels detected a transient.
Clean up:
13. Open HV_Term, HV_Term_500, WFMS before K_AC. (Can be generic clean up routine.)

LTXC::DCVAPI::DiagStatus AT1x_CanCapacitor::Execute(const utl_IPinML& iPins)
returns DiagStatus
input : full pin list
*******************************************************************************/
LTXC::DCVAPI::DiagStatus AT1x_CanCapacitor::Execute(const utl_IPinML& iPins)
{
  int dcvModeInt(0);
  DiagSupportLib::GetTaskParameter("DcvMode", dcvModeInt, 0 /*default*/);
  DcvMode dcvMode((DcvMode)dcvModeInt);
  switch (dcvMode) {
  case checker:
    GenericDlog::useRegistry(AT1x_ck_Registry);
    break;
  }

  GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  runtest(iPins, dcvMode);   // pass the full pin list
	
  // Return status does not really matter:  the DCV datalogger controls the
  // status displayed in the diag summary, and stored in the PDB.
  return DCVAPI::DIAGSTATUS_PASS;
}

void AT1x_CanCapacitor::TaskCleanup(const utl_IPinML& iPins)
{
  AT1xDcvUtil *dcvUtil(AT1xDcvUtil::getInstance());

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
      utl_IPinML iPinML((*slotItr).second);
      int const slot((*iPinML.Begin()).GetBoardSlot());
      utl_IPinML iPinsPerSlot;
      PinML pinsPerSlot;
      dcvUtil->ensureOddEvenPinPairs(iPinML, perBoardRsrcMap[slot], slot, iPinsPerSlot, pinsPerSlot, "CAN", false);

      dcvUtil->disconnectAll(iPinsPerSlot);
    }
  }
}
