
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
// Module: AT1x_DutIoCheck.cpp
//
// Purpose: 
//
// History:
//          10/28/2016 Anthony Thongkham  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////
#include <math.h>
#include "support_lib/at1x_config_support/cal_data/AT1xCalData.h"
#include "manager/ThreadInfo.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "AT1x_DutIoCheck.h"
#include "check/AT1x_Check_TestID_Registry.h"
#include "common/AT1x_Cal_Vrf_TestID_Registry.h"    // for AT1x_Cal_Vrf Registry
#include "testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "testerbus/resource/SlotRsrcIter.h"        // for SlotRsrcIter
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

AT1x_DutIoCheck::AT1x_DutIoCheck()
{
  AT1xDcvUtil::getInstance()->getPerBoardFirstSegRsrcMap(perBoardFirstSegRsrcMap);
}

bool AT1x_DutIoCheck::runtest(const utl_IPinML& iPins, DcvMode dcvMode)
{
  bool status(true);
  bool logStatus(true);
  double const res500(500.0); // 500 Ohms

  PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
  AT1xDcvUtil *dcvUtil(AT1xDcvUtil::getInstance());

  int verbose(0);
  int avgCount(10);
  double linDrvForceHi(5.0);
  double linDrvForceLo(0.0);
  double dutResExpect(0.0);
  double dcResExpect(0.0);
  double digResExpect(0.0);
  double dutResBaseLimit(0.0);
  double dcResBaseLimit(0.0);
  double digResBaseLimit(0.0);
  double dutVhighExpect(0.0);
  double dcVhighExpect(0.0);
  double digVhighExpect(0.0);
  double vlowExpect(0.0);
  double vmeasBaseLimit(0.0);

  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("AvgCount", avgCount);
  DiagSupportLib::GetCharParameter("LinDrvForceHi", linDrvForceHi);
  DiagSupportLib::GetCharParameter("LinDrvForceLo", linDrvForceLo);
  DiagSupportLib::GetCharParameter("DutResExpect", dutResExpect);
  DiagSupportLib::GetCharParameter("DcResExpect", dcResExpect);
  DiagSupportLib::GetCharParameter("DigResExpect", digResExpect);
  DiagSupportLib::GetCharParameter("DutResBaseLimit", dutResBaseLimit);
  DiagSupportLib::GetCharParameter("DcResBaseLimit", dcResBaseLimit);
  DiagSupportLib::GetCharParameter("DigResBaseLimit", digResBaseLimit);
  DiagSupportLib::GetCharParameter("DutVhighExpect", dutVhighExpect);
  DiagSupportLib::GetCharParameter("DcVhighExpect", dcVhighExpect);
  DiagSupportLib::GetCharParameter("DigVhighExpect", digVhighExpect);
  DiagSupportLib::GetCharParameter("VlowExpect", vlowExpect);
  DiagSupportLib::GetCharParameter("VmeasBaseLimit", vmeasBaseLimit);

  std::vector<double> vhighExpects;
  vhighExpects.push_back(dutVhighExpect);
  vhighExpects.push_back(dcVhighExpect);
  vhighExpects.push_back(digVhighExpect);

  int const firstChanOf8DutResDlogId(1);
  int const dutResDlogId(firstChanOf8DutResDlogId + 10);
  int const dcResDlogId(dutResDlogId + 10);
  int const digResDlogId(dcResDlogId + 10);
  int const vhighDlogId(digResDlogId + 10);
  int const vlowDlogId(vhighDlogId + 10);

  int const numOfConnectTests(3);
  int mechaConnPaths[numOfConnectTests] = {
    // DUT and Vterm path
    CHSW_K_AC,
    // DC and Vterm path
    CHSW_K_AC | CHSW_K_DC,
    // DIG and Vterm path
    0
  };
  int photoConnPaths[numOfConnectTests] = {
    // DUT and Vterm path
    CHSW_WFMS | CHSW_HV_TERM | CHSW_HV_TERM_500,
    // DC and Vterm path
    CHSW_WFMS | CHSW_VI | CHSW_HV_TERM | CHSW_HV_TERM_500,
    // DIG and Vterm path
    CHSW_WFMS | CHSW_DIG | CHSW_HV_TERM | CHSW_HV_TERM_500
  };

  double resExpects[numOfConnectTests] = {
    dutResExpect,
    dcResExpect,
    digResExpect
  };
  double resBaseLimits[numOfConnectTests] = {
    dutResBaseLimit,
    dcResBaseLimit,
    digResBaseLimit
  };
  int resDlogIds[numOfConnectTests] = {
    dutResDlogId,
    dcResDlogId,
    digResDlogId
  };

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
  // S5. Set LIN Drive Vhigh=5V and Vlow=0V (wait 1ms before step 7)
  DIGITAL.SetVih(pins, linDrvForceHi);
  DIGITAL.SetVil(pins, linDrvForceLo);
  DIGITAL.SetDriveMode(pins, DIGITAL_DRV_MODE_LOW);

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

      // S2. Enable Load Board Clk&Power (reg DBG_CALSW_STATE/LOADBOARD_CLK_PWR_ENA) (wait 2.3ms before step 3)
      dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
        CALSW_LOADBOARD_CLK_PWR_ENA,
        CONNECT);
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(LOADBOARD_CONN_DELAY * 1e6)).get());

      // S3. Disable all except clk output (LB ID EPROM GPIO=0x7E) (wait 2.3ms before step 4)
      dcvUtil->connectLoadboard(iPinsPerSlot, segment, 0x7E);
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(LOADBOARD_CONN_DELAY * 1e6)).get());

      // S4. Enable Clk Force- Low, DUT term gnd, and DC Common Node Gnd; Disable Load Board Dig Term;
      //     Enable Dig Gnd (LB ID EPROM GPIO=0x10) (wait 2.3ms before step 5)
      dcvUtil->connectLoadboard(iPinsPerSlot, segment, 0x10);
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(LOADBOARD_CONN_DELAY * 1e6)).get());

      std::map <int, utl_IPinML> iPinsAcrossSegMap;
      std::map <int, PinML> pinsAcrossSegMap;
      dcvUtil->getPinsAcrossSegMap(iPinsPerSlot, iPinsAcrossSegMap, pinsAcrossSegMap);

      for (int connIdx(0); connIdx < numOfConnectTests; ++connIdx) {
        double const resExpect(resExpects[connIdx]);
        double const resBaseLimit(resBaseLimits[connIdx]);
        double const resLoLimit(resExpect - resBaseLimit);
        double const resHiLimit(resExpect + resBaseLimit);
        double const vhighExpect(vhighExpects[connIdx]);
        double const vhighLoLimit(vhighExpect - vmeasBaseLimit);
        double const vhighHiLimit(vhighExpect + vmeasBaseLimit);
        double const vlowLoLimit(vlowExpect - vmeasBaseLimit);
        double const vlowHiLimit(vlowExpect + vmeasBaseLimit);
        int const resDlogId(resDlogIds[connIdx]);
        std::stringstream resDlogMsg;
        std::stringstream vhighDlogMsg;
        std::stringstream vlowDlogMsg;
        if (connIdx == 0) {
          resDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", DUT Resistance";
          vhighDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", DUT Vhigh";
          vlowDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", DUT Vlow";
        } else if (connIdx == 1) {
          resDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", DC Resistance";
          vhighDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", DC open chk, Vhigh";
          vlowDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", DC Vlow";
        } else {
          resDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Digital Resistance";
          vhighDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Digital Vhigh";
          vlowDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Digital Vlow";
        }

        std::map < int, utl_IPinML >::iterator iPinAcrossSegItr(iPinsAcrossSegMap.begin());
        std::map < int, PinML >::iterator pinAcrossSegItr(pinsAcrossSegMap.begin());
        for (; iPinAcrossSegItr != iPinsAcrossSegMap.end(); ++iPinAcrossSegItr, ++pinAcrossSegItr) {
          utl_IPinML iPinsAcrossSeg((*iPinAcrossSegItr).second);
          PinML pinsAcrossSeg((*pinAcrossSegItr).second);
          std::map <int, double> vhighMap;
          std::map <int, double> vlowMap;

          // S6. close all ch K_AC (wait 0.65ms before step 6a)
          // S6a. On 1st ch of each segment, connect WFMS to DUT pogo with LIN Driver mode = force high @500 ohms
          //     (HV_Term, HV_Term_500, WFMS) (wait 0.65ms before step 7)
          // S11. close all ch K_DC (wait 0.65ms before step 11a)
          // S11a. On 1st ch of each segment, connect WFMS to DC pogo with LIN Driver mode = force high @500 ohms
          //      (VI, HV_Term, HV_Term_500, WFMS) (wait 0.65ms before step 12)
          // S16. On 1st ch of each segment, connect WFMS to Digital pogo with LIN Driver mode = force high @500 ohms
          //      (DIG, HV_Term, HV_Term_500, WFMS) (wait 0.65ms before step 17)
          if (!dcvUtil->connectMechaRly(iPinsAcrossSeg, mechaConnPaths[connIdx], CONNECT))
            return false;
          reg.setRegisterBus( regBus );
          hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

          dcvUtil->connectPhotoRly(iPinsAcrossSeg, photoConnPaths[connIdx], CONNECT);
          reg.setRegisterBus( regBus );
          hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

          // set up for force low (0V) from Lin Drv
          DIGITAL.SetDriveMode(pinsAcrossSeg, DIGITAL_DRV_MODE_LOW);
          reg.setRegisterBus( regBus );
          hwc.usDelay().wait(reg.getTag((int)(LIN_H_L_STATE_DELAY * 1e6)).get());

          if (verbose & SWITCH_STATE_INFO)
            dcvUtil->displayAllRly(iPinsAcrossSeg, "DutIoCheck: before vlowMeas");

          // S7.  MV with WFMS, set LIN Driver mode = force low (wait 0.65ms before step 8)
          // S12. MV with WFMS, set LIN Driver mode = force low (wait 0.65ms before step 13)
          // S17. MV with WFMS, Force Lin Driver mode = force low (wait 0.65ms before step 18)
          MeasDataMap vlowMeasMap;
          dcvUtil->MeasureVSamples(
            iPinsAcrossSeg,
            vlowMeasMap,
            linDrvForceLo,
            avgCount);

          int pinIdx = 0;
          for (utl_IPinMLIter pinItr = iPinsAcrossSeg.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
            int const chan(pinItr->GetBoardChannel());
            MeasData & vlowMeass(vlowMeasMap[pinIdx]);
            double vlowMeasSum(0.0);
            for (int measIdx(0); measIdx < avgCount; ++measIdx) {
              double vlowMeas(vlowMeass[measIdx]);
              if (TesterBusIf::isSimMode())
                vlowMeas = vlowExpect;
              vlowMeasSum += vlowMeas;
              if (verbose & AVG_DATA_SAMPLES) {
                GenericDlog::DLog(
                  /* testID   */ vlowDlogId,
                  /* slot     */ slot,
                  /* chan     */ chan+1,
                  /* value    */ vlowMeas,
                  /* expected */ vlowExpect,
                  /* loLim    */ vlowLoLimit,
                  /* hiLim    */ vlowHiLimit,
                  /* scaling  */ DCV::DLOG_SCALE_AUTO,
                  /* units    */ DCV::DLOG_UNIT_VOLT,
                  /* comment  */ vlowDlogMsg.str().c_str(),
                  /* numDigits*/ DCV::DlogDefaultPrecision,
                  /*          */ DCV::STDF_RATIO_LINEAR);
              }
            }
            double const vlowAvgMeas(vlowMeasSum / avgCount);
            vlowMap[chan] = vlowAvgMeas;
            if (verbose & SUPPORT_INFO) {
              GenericDlog::DLog(
                /* testID   */ vlowDlogId,
                /* slot     */ slot,
                /* chan     */ chan+1,
                /* value    */ vlowAvgMeas,
                /* expected */ vlowExpect,
                /* loLim    */ vlowLoLimit,
                /* hiLim    */ vlowHiLimit,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_VOLT,
                /* comment  */ vlowDlogMsg.str().c_str(),
                /* numDigits*/ DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);
            }
          }

          // set up for force high (5V) from Lin Drv
          DIGITAL.SetDriveMode(pinsAcrossSeg, DIGITAL_DRV_MODE_HIGH);
          reg.setRegisterBus( regBus );
          hwc.usDelay().wait(reg.getTag((int)(LIN_H_L_STATE_DELAY * 1e6)).get());

          if (verbose & SWITCH_STATE_INFO)
            dcvUtil->displayAllRly(iPinsAcrossSeg, "DutIoCheck: before vhighMeas");

          // S8.  MV again and calculate DeltaV (M1-M2)
          // S13. MV again and calculate DeltaV (M1-M2)
          // S18. MV again and calculate DeltaV (M1-M2)
          MeasDataMap vhighMeasMap;
          dcvUtil->MeasureVSamples(
            iPinsAcrossSeg,
            vhighMeasMap,
            linDrvForceHi,
            avgCount);

          pinIdx = 0;
          for (utl_IPinMLIter pinItr = iPinsAcrossSeg.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
            int const chan(pinItr->GetBoardChannel());
            MeasData & vhighMeass(vhighMeasMap[pinIdx]);
            double vhighMeasSum(0.0);
            for (int measIdx(0); measIdx < avgCount; ++measIdx) {
              double vhighMeas(vhighMeass[measIdx]);
              if (TesterBusIf::isSimMode())
                vhighMeas = vhighExpect;
              vhighMeasSum += vhighMeas;
              if (verbose & AVG_DATA_SAMPLES) {
                GenericDlog::DLog(
                  /* testID   */ vhighDlogId,
                  /* slot     */ slot,
                  /* chan     */ chan+1,
                  /* value    */ vhighMeas,
                  /* expected */ vhighExpect,
                  /* loLim    */ vhighLoLimit,
                  /* hiLim    */ vhighHiLimit,
                  /* scaling  */ DCV::DLOG_SCALE_AUTO,
                  /* units    */ DCV::DLOG_UNIT_VOLT,
                  /* comment  */ vhighDlogMsg.str().c_str(),
                  /* numDigits*/ DCV::DlogDefaultPrecision,
                  /*          */ DCV::STDF_RATIO_LINEAR);
              }
            }
            double const vhighAvgMeas(vhighMeasSum / avgCount);
            vhighMap[chan] = vhighAvgMeas;
            if ((verbose & SUPPORT_INFO) || connIdx == 1) {
              GenericDlog::DLog(
                /* testID   */ vhighDlogId,
                /* slot     */ slot,
                /* chan     */ chan+1,
                /* value    */ vhighAvgMeas,
                /* expected */ vhighExpect,
                /* loLim    */ vhighLoLimit,
                /* hiLim    */ vhighHiLimit,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_VOLT,
                /* comment  */ vhighDlogMsg.str().c_str(),
                /* numDigits*/ DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);
            }
          }

          // S9.  Calculate R = (500 * DeltaV)/(5-DeltaV)
          // S14. Calculate R = (500 * DeltaV)/(5-DeltaV)
          // S19. Calculate R = (500 * DeltaV)/(5-DeltaV)
          for (utl_IPinMLIter pinItr = iPinsAcrossSeg.Begin(); !pinItr.End(); ++pinItr) {
            int const chan(pinItr->GetBoardChannel());
            double vdelta(vhighMap[chan] - vlowMap[chan]);
            if (TesterBusIf::isSimMode()) {
              if (connIdx == 0 || connIdx == 2)
                vdelta = 0.4727;
              else
                vdelta = 0.0199;
            }
            if (vdelta != linDrvForceHi) {
              double const resCalc(res500 * vdelta / (linDrvForceHi - vdelta));
              int const dlogId(resDlogId==dutResDlogId && chan%8==0 ? firstChanOf8DutResDlogId : resDlogId);
              logStatus = GenericDlog::DLog(
                /* testID   */ dlogId,
                /* slot     */ slot,
                /* chan     */ chan+1,
                /* value    */ resCalc,
                /* expected */ resExpect,
                /* loLim    */ resLoLimit,
                /* hiLim    */ resHiLimit,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_OHM,
                /* comment  */ resDlogMsg.str().c_str(),
                /* numDigits*/ DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);
              status &= logStatus;
            } else {
              // Error
              std::stringstream errDlogMsg;
              errDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Measurement Error";
              GenericDlog::DLogFailMessage(0, slot, chan+1, errDlogMsg.str().c_str(), "");
            }
          }

          // set up for force low (0V) from Lin Drv
          DIGITAL.SetDriveMode(pinsAcrossSeg, DIGITAL_DRV_MODE_LOW);
          reg.setRegisterBus( regBus );
          hwc.usDelay().wait(reg.getTag((int)(LIN_H_L_STATE_DELAY * 1e6)).get());

          // Clean Up:
          // S21. Disconnect photo relays (DIG, HV_Term, HV_Term_500, WFMS, VI) (wait 0.65ms before step 24)
          // S24. Disconnect K_DC (mechanical relays) (wait 0.65ms before exiting).
          dcvUtil->connectPhotoRly(iPinsAcrossSeg, photoConnPaths[connIdx], DISCONNECT);
          reg.setRegisterBus( regBus );
          hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

          if (!dcvUtil->connectMechaRly(iPinsAcrossSeg, mechaConnPaths[connIdx], DISCONNECT))
            return false;
          reg.setRegisterBus( regBus );
          hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());
        }
        // S10. Repeat steps 6a to 9 for the other 15 pins in segment, one at a time. 
        //      Segments can be done in parallel to decrease test time.
        // S15. Repeat steps 11a to 14 for the other 15 pins in segment, one at a time.
        //      Segments can be done in parallel to decrease test time.
        // S20. Repeat steps 16 to 19 for the other 15 pins in segment, one at a time. 
        //      Segments can be done in parallel to decrease test time.
      }
      // Clean Up:
      // S22. Disable Load Board Clk&Power (reg DBG_CALSW_STATE/LOADBOARD_CLK_PWR_ENA) (wait 0.65ms before step exiting)
      dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
        CALSW_LOADBOARD_CLK_PWR_ENA,
        DISCONNECT);
    } // for (slotItr = slotPinGrpBySlotMap.begin
  } // for (cageItr = cagePinGrpBy1Map

  DIGITAL.SetVih(pins, 0.0);

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().disableLog();

  return status;
}

/* *************************************************************************
     Implementation of class member functions
 *****************************************************************************
******************************************************************************
Execute method for the Dut I/O Connect Check: 
Using LIN driver and WFMS ADC to measure switch and pogo resistances for DUT, VI,
and Digital paths.  For DUT resistance, we are measuring the 50-ohm termination
resistance, and anything higher than that is counted as pogo resistance. The 1st
channel of every 8 channels, however, is driven by the clock fanout chip, which
is also 50 ohms, but not as accurate as the 50-ohm resistor used for the other
channels. We need to use a different test number for the channels terminated by
the clock chip to keep stdev from being increased by having both types in the
same histogram.  This is for acceptable Cpk.

1. Enable Main Street Pwr (through SDU?) (wait standard main street time ~100ms? before step 3)
2. Enable Load Board Clk&Power (reg DBG_CALSW_STATE/LOADBOARD_CLK_PWR_ENA) (wait 2.3ms before step 3)
3. Disable all except clk output (LB ID EPROM GPIO=0x7E) (wait 2.3ms before step 4)
4. Enable Clk Force- Low, DUT term gnd, and DC Common Node Gnd; Disable Load Board Dig Term;
   Enable Dig Gnd (LB ID EPROM GPIO=0x10) (wait 2.3ms before step 5)
5. Set LIN Drive Vhigh=5V and Vlow=0V (wait 1ms before step 7)
6. close all ch K_AC (wait 0.65ms before step 6a)
6a. On 1st ch of each segment, connect WFMS to DUT pogo with LIN Driver mode = force high @500 ohms
    (HV_Term, HV_Term_500, WFMS) (wait 0.65ms before step 7)
7. MV with WFMS, set LIN Driver mode = force low (wait 0.65ms before step 8)
8. MV again and calculate DeltaV (M1-M2)
9. Calculate R = (500 * DeltaV)/(5-DeltaV)
10. Repeat steps 6a to 9 for the other 15 pins in segment, one at a time. Segments can be done
    in parallel to decrease test time.

11. close all ch K_DC (wait 0.65ms before step 11a)
11a. On 1st ch of each segment, connect WFMS to DC pogo with LIN Driver mode = force high @500 ohms
     (VI, HV_Term, HV_Term_500, WFMS) (wait 0.65ms before step 12)
12. MV with WFMS, set LIN Driver mode = force low (wait 0.65ms before step 13)
13. MV again and calculate DeltaV (M1-M2)
14. Calculate R = (500 * DeltaV)/(5-DeltaV)
15. Repeat steps 11a to 14 for the other 15 pins in segment, one at a time. Segments can be done
    in parallel to decrease test time.

16. On 1st ch of each segment, connect WFMS to Digital pogo with LIN Driver mode = force high @500 ohms
    (DIG, HV_Term, HV_Term_500, WFMS) (wait 0.65ms before step 17)
17. MV with WFMS, Force Lin Driver mode = force low (wait 0.65ms before step 18)
18. MV again and calculate DeltaV (M1-M2)
19. Calculate R = (500 * DeltaV)/(5-DeltaV) 
20. Repeat steps 16 to 19 for the other 15 pins in segment, one at a time. Segments can be done
    in parallel to decrease test time.

Clean Up:
21. Disconnect photo relays (DIG, HV_Term, HV_Term_500, WFMS, VI) (wait 0.65ms before step 24)
22. Disable Load Board Clk&Power (reg DBG_CALSW_STATE/LOADBOARD_CLK_PWR_ENA) (wait 0.65ms before step exiting)
23. Disable Main Street Pwr (through SDU?) (wait standard main street time ~100ms? before step exiting)
24. Disconnect K_DC (mechanical relays) (wait 0.65ms before exiting). 

LTXC::DCVAPI::DiagStatus AT1x_DutIoCheck::Execute(const utl_IPinML& iPins)
returns DiagStatus
input : full pin list
*******************************************************************************/
LTXC::DCVAPI::DiagStatus AT1x_DutIoCheck::Execute(const utl_IPinML& iPins)
{
  int dcvModeInt(0);
  DiagSupportLib::GetTaskParameter("DcvMode", dcvModeInt, 0 /*default*/);
  DcvMode dcvMode((DcvMode)dcvModeInt);
  GenericDlog::useRegistry(AT1x_ck_Registry);

  GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  // S1. Enable Main Street Pwr (through SDU?) (wait standard main street time ~100ms? before step 3)
  if ( ! AT1xDcvUtil::getInstance()->checkFingerBoard(iPins)) {
    return DCVAPI::DIAGSTATUS_FAIL;
  }

  // use the real cal for WFMS before DUT I/O checker to improve CPK.
  // The WFMS Cal is always executed in the AT1x config during the restart tester
  // Reasons: We reduced the gain of the WFMS ADC circuit to make sure we have sufficient
  // range. This caused the un-calibrated WFMS measurement to shift, which affects DUT I/O.
  // The WFMS ADC also has some gain variation of its own, which can also affect the measurement.
  // There is no risk of the test failing under worst conditions, but our margin is reduced
  // if nothing is done. Since we already calibrate the WFMS ADC at each power-up, it is easy
  // to just use calibrated data for the WFMS ADC. This would be the most accurate, better
  // than adjusting for the change in circuit gain manually. Cpk increased from 2.3 to 3.7
  // for DUT resistance checker.
  const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
  for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr) {
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    int slotNum(slotItr.getSlotId());
    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotNum));
    AT1x::AT1xCalData &calData(AT1x::AT1xCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
    LTXC::Core::Resource myRsrcsToTest(calData.wfms.mv.getManagedRsrcs());
    LTXC::Core::HWContext::ResourcePusher pushit(hwc,myRsrcsToTest);
    calData.wfms.mv.writeDataToHw(hwc);
  }

  runtest(iPins, dcvMode);   // pass the full pin list

  // restore the default cal for WFMS after the DUT I/O checker
  for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr) {
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    int slotNum(slotItr.getSlotId());
    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotNum));
    AT1x::AT1xCalData &calData(AT1x::AT1xCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
    LTXC::Core::Resource myRsrcsToTest(calData.wfms.mv.getManagedRsrcs());
    LTXC::Core::HWContext::ResourcePusher pushit(hwc,myRsrcsToTest);
    calData.wfms.mv.writeDefaultsToHw(hwc);
  }

  // Clean Up:
  // S23. Disable Main Street Pwr (through SDU?) (wait standard main street time ~100ms? before step exiting)
	
  // Return status does not really matter:  the DCV datalogger controls the
  // status displayed in the diag summary, and stored in the PDB.
  return DCVAPI::DIAGSTATUS_PASS;
}

void AT1x_DutIoCheck::TaskCleanup(const utl_IPinML& iPins)
{
  AT1xDcvUtil::getInstance()->disconnectAll (iPins);
}
