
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
// Module: AT1x_SpecialLinSupplyStep.cpp
//
// Purpose: 
//
// History:
//          10/20/2017 Anthony Thongkham  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////
#include <math.h>
#include "support_lib/at1x_config_support/cal_data/AT1xCalData.h"
#include "manager/ThreadInfo.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "AT1x_SpecialLinSupplyStep.h"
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
using LTXC::Cosmos::MicroSecDelay;

static UTL_DELAY_MANAGER*  viDelayManager = UTL_DELAY_MANAGER::GetDelayManager();

AT1x_SpecialLinSupplyStep::AT1x_SpecialLinSupplyStep()
{
  AT1xDcvUtil::getInstance()->getPerBoardFirstSegRsrcMap(perBoardFirstSegRsrcMap);
}

bool AT1x_SpecialLinSupplyStep::runtest(const utl_IPinML& iPins, DcvMode dcvMode)
{
  bool status(true);
  bool logStatus(true);

  PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
  AT1xDcvUtil *dcvUtil(AT1xDcvUtil::getInstance());

  int verbose(0);
  double linDrvForceHi(0.0);
  double linDrvForceLo(0.0);

  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("LinDrvForceHi", linDrvForceHi);
  DiagSupportLib::GetCharParameter("LinDrvForceLo", linDrvForceLo);

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().enableLog();

  const unsigned seg1(1);
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  int segment(1);
  if (LTXC::Core::TesterBusIf().getSystemTypeName() == "VTAP")
    segment = 2;

  dcvUtil->disconnectAll(iPins);

  DIGITAL.SetRlv(pins, 1000.0); // 1000 ohms
  DIGITAL.SetClv(pins, 1e-9);
  DIGITAL.SetLoadMode(pins, DIGITAL_LD_MODE_RCLOAD);
  //DIGITAL.SetVih(pins, linDrvForceHi);
  //DIGITAL.SetVil(pins, linDrvForceLo);
  //DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_HIGH);

  // iterate per cage. S2S aligns the slots within a cage to each others.
  PinGroupFilter filtGrpBy1(iPins, 1 );
  CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
  
  CageIPinMLMap::iterator cageItr;
  int slotIdx(0);
  int baseIdx(0);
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
      int const firstChan((*iPinsPerSlot.Begin()).GetBoardChannel());
      int const numPinsPerSlot(pinsPerSlot.GetNumPins());
      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
      Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg1));

      // 2.  Enable Load Board Clk&Power (reg DBG_CALSW_STATE/LOADBOARD_CLK_PWR_ENA) (wait 2.3ms before step 3)
      dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
        CALSW_LOADBOARD_CLK_PWR_ENA,
        CONNECT);
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(LOADBOARD_CONN_DELAY * 1e6)).get());

      // 3. Disable all except clk output (LB ID EPROM GPIO=0x7E) (wait 2.3ms before step 4)
      dcvUtil->connectLoadboard(iPinsPerSlot, segment, 0x7E);
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(LOADBOARD_CONN_DELAY * 1e6)).get());

      // 4. Enable Clk Force- Low, DUT term gnd, and DC Common Node Gnd; Disable Load Board Dig Term;
      //    Enable Dig Gnd (LB ID EPROM GPIO=0x10) (wait 2.3ms before step 5)
      dcvUtil->connectLoadboard(iPinsPerSlot, segment, 0x10);
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(LOADBOARD_CONN_DELAY * 1e6)).get());

      // 5. Set LIN Drive Vhigh=28V and Vlow=0V (wait 1ms before step 7)
      DIGITAL.SetVih(pinsPerSlot, linDrvForceHi);
      DIGITAL.SetVil(pinsPerSlot, linDrvForceLo);

      // 6. close all ch K_AC and K_DC (wait 0.65ms before step 6a)
      if (!dcvUtil->connectMechaRly(iPinsPerSlot, CHSW_K_AC | CHSW_K_DC, CONNECT))
        return false;
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

      // 6a. All channels connect VI and set LIN Driver mode = force high (VI)(wait 0.65ms before step 7)
      dcvUtil->connectPhotoRly(iPinsPerSlot, CHSW_VI, CONNECT);
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());
      // set up for force high from Lin Drv
      DIGITAL.SetDriveMode(pinsPerSlot, DIGITAL_DRV_MODE_HIGH);
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(LIN_VOLTAGE_DELAY * 1e6)).get());

      // 7. All channel connect HV_TERM (wait 10ms before step 8). Do not connect HV_TERM_500. That will
      //    drive twice as much current.
      dcvUtil->connectPhotoRly(iPinsPerSlot, CHSW_HV_TERM, CONNECT);
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(THCTL_BIG_FORCE_DELAY * 1e6)).get());

      // 8. All channel disconnect HV_TERM (wait 0.65ms before step 21)
      dcvUtil->connectPhotoRly(iPinsPerSlot,CHSW_HV_TERM, DISCONNECT);
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

      // Clean Up:
      // 9. Disconnect photo relays (VI) (wait 0.65ms before step 12) 
      dcvUtil->connectPhotoRly(iPinsPerSlot,CHSW_VI, DISCONNECT);

      // 10. Disable Load Board Clk&Power (reg DBG_CALSW_STATE/LOADBOARD_CLK_PWR_ENA) (wait 0.65ms before step exiting)
      dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
        CALSW_LOADBOARD_CLK_PWR_ENA,
        DISCONNECT);

      if (!dcvUtil->connectMechaRly(iPinsPerSlot, CHSW_K_AC | CHSW_K_DC, DISCONNECT))
        return false;
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

      DIGITAL.SetVih(pinsPerSlot, 0.0);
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
Execute method for the Special LIN supply step Check: 
Using DUT I/O check through VI pogos to check LIN driver supply stability by checking its step response.
The DUT I/O VI gnd switch can handle 2A for 100ms.  This test will drive 1.8A for 10ms.
1.  Enable Main Street Pwr (through SDU?) (wait standard main street time ~100ms? before step 3)
2.  Enable Load Board Clk&Power (reg DBG_CALSW_STATE/LOADBOARD_CLK_PWR_ENA) (wait 2.3ms before step 3)
3.  Disable all except clk output (LB ID EPROM GPIO=0x7E) (wait 2.3ms before step 4)
4.  Enable Clk Force- Low, DUT term gnd, and DC Common Node Gnd; Disable Load Board Dig Term;
    Enable Dig Gnd (LB ID EPROM GPIO=0x10) (wait 2.3ms before step 5)
5.  Set LIN Drive Vhigh=28V and Vlow=0V (wait 1ms before step 7)
6.  close all ch K_AC and K_DC (wait 0.65ms before step 6a)
6a. All channels connect VI and set LIN Driver mode = force high (VI)(wait 0.65ms before step 7)
7.  All channel connect HV_TERM (wait 10ms before step 8). Do not connect HV_TERM_500. That will
    drive twice as much current.
8.  All channel disconnect HV_TERM (wait 0.65ms before step 21)

Clean Up:
9.  Disconnect photo relays (HV_Term, VI) (wait 0.65ms before step 12)
10. Disable Load Board Clk&Power (reg DBG_CALSW_STATE/LOADBOARD_CLK_PWR_ENA) (wait 0.65ms before step exiting)
11. Disable Main Street Pwr (through SDU?) (wait standard main street time ~100ms? before step exiting)
12. Disconnect K_DC (mechanical relays) (wait 0.65ms before exiting). 

LTXC::DCVAPI::DiagStatus AT1x_SpecialLinSupplyStep::Execute(const utl_IPinML& iPins)
returns DiagStatus
input : full pin list
*******************************************************************************/
LTXC::DCVAPI::DiagStatus AT1x_SpecialLinSupplyStep::Execute(const utl_IPinML& iPins)
{
  int dcvModeInt(0);
  DiagSupportLib::GetTaskParameter("DcvMode", dcvModeInt, 0 /*default*/);
  DcvMode dcvMode((DcvMode)dcvModeInt);
  GenericDlog::useRegistry(AT1x_ck_Registry);

  GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  // 1.  Enable Main Street Pwr (through SDU?) (wait standard main street time ~100ms? before step 3)
  //     Check Finger board
  if ( ! AT1xDcvUtil::getInstance()->checkFingerBoard(iPins)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  runtest(iPins, dcvMode);   // pass the full pin list
	
  // Return status does not really matter:  the DCV datalogger controls the
  // status displayed in the diag summary, and stored in the PDB.
  return DCVAPI::DIAGSTATUS_PASS;
}

void AT1x_SpecialLinSupplyStep::TaskCleanup(const utl_IPinML& iPins)
{
  AT1xDcvUtil::getInstance()->disconnectAll(iPins);
}
