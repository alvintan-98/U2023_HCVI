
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
// Module: AT1x_MeasureVoltage.cpp
//
// Purpose: 
//
// History:
//          03/15/2017 Anthony Thongkham  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////
#include <math.h>
#include "support_lib/at1x_config_support/cal_data/AT1xCalData.h"
#include "libdiags/polyFitCal/polyFitCal.h"
#include "manager/ThreadInfo.h"
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"
#include "AT1x_MeasureVoltage.h"
#include "check/AT1x_Check_TestID_Registry.h"
#include "common/AT1x_Cal_Vrf_TestID_Registry.h"    // for AT1x_Cal_Vrf Registry
#include "testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "testerbus/resource/SlotRsrcIter.h"         // for SlotRsrcIter
#include "DcvPmu.h"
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

// AT1x_HwOffsetPreCal implementation

AT1x_HwOffsetPreCal::AT1x_HwOffsetPreCal()
{
  dcvUtil = AT1xDcvUtil::getInstance();
  dcvUtil->getPerBoardFirstSegRsrcMap(perBoardFirstSegRsrcMap);
  dcvUtil->getPerBoardRsrcMap(perBoardRsrcMap);
}

bool AT1x_HwOffsetPreCal::doWfmsMeasure(
  const utl_IPinML& iPins,
  std::map<int, double> & measMap,
  double measExpect,
  double loLimit,
  double hiLimit,
  int dlogId,
  const std::stringstream & dlogMsg,
  bool needToLog)
{
  bool status(true);

  MeasDataMap measDataMap;
  dcvUtil->MeasureVSamplesUnCal(
    iPins,
    measDataMap,
    measExpect,
    wfmsAvgCount);

  int pinIdx(0);
  for (utl_IPinMLIter pinItr = iPins.Begin(); !pinItr.End(); ++pinItr, ++pinIdx) {
    int const slot(pinItr->GetBoardSlot());
    int const chan(pinItr->GetBoardChannel());
    MeasData & wfmsMeass(measDataMap[pinIdx]);

    double wfmsMeasSum(0.0);
    for (int measIdx(0); measIdx < wfmsAvgCount; ++measIdx) {
      double wfmsMeas(wfmsMeass[measIdx]);
      if (TesterBusIf::isSimMode())
        wfmsMeas = measExpect;
      wfmsMeasSum += wfmsMeas;
      if (verbose & AVG_DATA_SAMPLES)
        status &= GenericDlog::DLog(
          /* testID   */ dlogId,
          /* slot     */ slot,
          /* chan     */ chan+1,
          /* value    */ wfmsMeas,
          /* expected */ measExpect,
          /* loLim    */ loLimit,
          /* hiLim    */ hiLimit,
          /* scaling  */ DCV::DLOG_SCALE_AUTO,
          /* units    */ DCV::DLOG_UNIT_VOLT,
          /* comment  */ dlogMsg.str().c_str(),
          /* numDigits*/ DCV::DlogDefaultPrecision,
          /*          */ DCV::STDF_RATIO_LINEAR);
    }
    double const wfmsAvgMeas(wfmsMeasSum / wfmsAvgCount);
    measMap[chan] = wfmsAvgMeas;
    if (needToLog || (verbose & SUPPORT_INFO))
      status &= GenericDlog::DLog(
        /* testID   */ dlogId,
        /* slot     */ slot,
        /* chan     */ chan+1,
        /* value    */ wfmsAvgMeas,
        /* expected */ measExpect,
        /* loLim    */ loLimit,
        /* hiLim    */ hiLimit,
        /* scaling  */ DCV::DLOG_SCALE_AUTO,
        /* units    */ DCV::DLOG_UNIT_VOLT,
        /* comment  */ dlogMsg.str().c_str(),
        /* numDigits*/ DCV::DlogDefaultPrecision,
        /*          */ DCV::STDF_RATIO_LINEAR);
  }
  return status;
}

bool AT1x_HwOffsetPreCal::runtest(const utl_IPinML& iPins, DcvMode dcvMode)
{
  bool status(true);
  bool logStatus(true);

  double wfmsMvBaseLimit(0.0);
  double vlow(0.0);
  double vhigh(0.0);
  double vlowExpect(0.0);
  double vhighExpect(0.0);
  double const voffsetExpect(0.0);
  double const vcalExpect(0.0);

  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("WfmsAvgCount", wfmsAvgCount);
  DiagSupportLib::GetCharParameter("WfmsMvBaseLimit", wfmsMvBaseLimit);
  DiagSupportLib::GetCharParameter("Vlow", vlow);
  DiagSupportLib::GetCharParameter("Vhigh", vhigh);
  DiagSupportLib::GetCharParameter("VlowExpect", vlowExpect);
  DiagSupportLib::GetCharParameter("VhighExpect", vhighExpect);

  double const vlowLoLimit(vlowExpect - wfmsMvBaseLimit);
  double const vlowHiLimit(vlowExpect + wfmsMvBaseLimit);
  double const vhighLoLimit(vhighExpect - wfmsMvBaseLimit);
  double const vhighHiLimit(vhighExpect + wfmsMvBaseLimit);
  double const voffsetLoLimit(voffsetExpect - wfmsMvBaseLimit);
  double const voffsetHiLimit(voffsetExpect + wfmsMvBaseLimit);
  double const vcalLoLimit(vcalExpect - wfmsMvBaseLimit);
  double const vcalHiLimit(vcalExpect + wfmsMvBaseLimit);

  int const vlowDlogId(10);
  int const vhighDlogId(vlowDlogId + 10);
  int const voffsetDlogId(vhighDlogId + 10);
  int const vcalDlogId(voffsetDlogId + 10);

  std::stringstream vlowDlogMsg;
  vlowDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Vlow";
  std::stringstream vhighDlogMsg;
  vhighDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Vhigh";
  std::stringstream voffsetDlogMsg;
  voffsetDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Voffset";
  std::stringstream vcalDlogMsg;
  vcalDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Vcal";
 
  if (verbose & SIM_TRACE)
    Core::TesterBusIf().enableLog();

  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  dcvUtil->minimizeCrosstalkFromTdComparator(iPins);

  // iterate per cage. S2S aligns the slots within a cage to each others.
  PinGroupFilter filtGrpBy1(iPins, 1 );
  CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
  
  std::set<int> calDataSlots;
  CageIPinMLMap::iterator cageItr;
  for (cageItr = cagePinGrpBy1Map.begin(); cageItr!= cagePinGrpBy1Map.end(); cageItr++) {
    int const cageNum((*cageItr).first);
    const utl_IPinML ThisCagePinML =((*cageItr).second); // this contains all the pins for this cage

    // get per slot PinML 
    PinGroupFilter filtPinsPerSlot(ThisCagePinML, 1); // use pin filter to get all pins per slot for testing.

    SlotIPinMLMap slotPinsGrpBySlotMap(filtPinsPerSlot.SlotPinMLGroupMap());
    SlotIPinMLMap::iterator slotItr;

    // Iterate over slots
    for (slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr) {
      utl_IPinML iPinML((*slotItr).second);
      int const slot((*iPinML.Begin()).GetBoardSlot());
      utl_IPinML iPinsPerSlot;
      PinML pinsPerSlot;
      dcvUtil->ensureMvPreCalPinPairs(iPinML, perBoardRsrcMap[slot], slot, iPinsPerSlot, pinsPerSlot);

      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
      const unsigned int segment(2);  // THC FPGA is in bus seg 2
      Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segment));
      AT1x::AT1xCalData &calData(AT1x::AT1xCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));

      dcvUtil->disconnectAll(iPinsPerSlot);

      DIGITAL.SetRlv(pinsPerSlot, 1000.0); // 1000 ohms
      DIGITAL.SetClv(pinsPerSlot, 1e-9);
      DIGITAL.SetLoadMode(pinsPerSlot, DIGITAL_LD_MODE_RCLOAD);
      // PreCal:
      // S1. For all channels, set cal'ed LIN Vhigh=27.5V, Vlow=0.5V, and Force Vlow (wait 1ms before step 3).
      DIGITAL.SetVih(pinsPerSlot, vhigh);
      DIGITAL.SetVil(pinsPerSlot, vlow);

      // force a small positive value to set the positive range polarity
      VI.ForceV(pinsPerSlot, 0.0);
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(SLMS_FV_RANGE_DELAY * 1e6)).get());

      VI.SetRailsV(pinsPerSlot, UTL_VOID, UTL_VOID, VI_RAILS_POSITIVE);
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(SLMS_FV_RANGE_DELAY * 1e6)).get());

      // PreCal:
      // S2. Connect all channel HV_TERM, HV_TERM_500, HV_TERM_10NF, and WFMS (wait 0.65ms before step 3).
      dcvUtil->connectPhotoRly(iPinsPerSlot,
        CHSW_WFMS        |
        CHSW_HV_TERM     |
        CHSW_HV_TERM_500 |
        CHSW_HV_TERM_10NF,
        CONNECT);

      DIGITAL.SetDriveMode(pinsPerSlot, DIGITAL_DRV_MODE_LOW);
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(LIN_VOLTAGE_DELAY * 1e6)).get());

      if (verbose & SWITCH_STATE_INFO)
        dcvUtil->displayAllRly(iPinsPerSlot, "MeasureVoltagePreCal: before measure Vlow");

      // PreCal:
      // S3. WFMS MV for all channels (avg 64), read uncal'ed 14-bit 2's-compl value at register DBG_WF_SAMP_UNCAL
      std::map<int, double> vlowMeasMap;
      status &= doWfmsMeasure(
        iPinsPerSlot,
        vlowMeasMap,
        vlowExpect,
        vlowLoLimit,
        vlowHiLimit,
        vlowDlogId,
        vlowDlogMsg,
        false);

      // PreCal:
      // S4. Set LIN to Force Vhigh (wait 0.65ms before step 5).
      DIGITAL.SetDriveMode(pinsPerSlot, DIGITAL_DRV_MODE_HIGH);
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(LIN_VOLTAGE_DELAY * 1e6)).get());

      if (verbose & SWITCH_STATE_INFO)
        dcvUtil->displayAllRly(iPinsPerSlot, "MeasureVoltagePreCal: before measure Vhigh");

      // PreCal:
      // S5. WFMS MV for all channels (avg 64) , read uncal'ed 14-bit 2's-compl value at register DBG_WF_SAMP_UNCAL
      std::map<int, double> vhighMeasMap;
      status &= doWfmsMeasure(
        iPinsPerSlot,
        vhighMeasMap,
        vhighExpect,
        vhighLoLimit,
        vhighHiLimit,
        vhighDlogId,
        vhighDlogMsg,
        false);

      // PreCal:
      // S6. offset = -(Vlow+Vhigh)/2. This is the value we would write to the ADC to compensate for the offset.
      // The actual offset is the negative of this.
      std::map<int, double> voffsetMap; 
      for (utl_IPinMLIter pinItr = iPinsPerSlot.Begin(); !pinItr.End(); ++pinItr) {
        int const slot(pinItr->GetBoardSlot());
        int const chan(pinItr->GetBoardChannel());
        double const vlowMeas(vlowMeasMap[chan]);
        double const vhighMeas(vhighMeasMap[chan]);
        double const voffset(-(vlowMeas + vhighMeas)/2);
        voffsetMap[chan] = voffset;
        status &= GenericDlog::DLog(
          /* testID   */ voffsetDlogId,
          /* slot     */ slot,
          /* chan     */ chan+1,
          /* value    */ voffset,
          /* expected */ voffsetExpect,
          /* loLim    */ voffsetLoLimit,
          /* hiLim    */ voffsetHiLimit,
          /* scaling  */ DCV::DLOG_SCALE_AUTO,
          /* units    */ DCV::DLOG_UNIT_VOLT,
          /* comment  */ voffsetDlogMsg.str().c_str(),
          /* numDigits*/ DCV::DlogDefaultPrecision,
          /*          */ DCV::STDF_RATIO_LINEAR);
      }

      // PreCal:
      // S8. For now channel 1 offset needs to be averaged with channel 9 offset and written to both channels.
      // This also goes for channels 2 and 10, channels 3 and 11, channels 4 and 12, ..., channels 8 and 16.
      std::map <int, utl_IPinML> iPinsPerSegMap;
      std::map <int, PinML> pinsPerSegMap;
      dcvUtil->getPinsPerSegMap(iPinsPerSlot, iPinsPerSegMap, pinsPerSegMap);
      for (int segIdx = 0; segIdx < PHX_AT1x::NUM_SEGMENTS; ++segIdx) {
        utl_IPinML iPinsPerSeg(iPinsPerSegMap[segIdx]);
        if (iPinsPerSeg.GetNumPins() == 0)
          continue;
        for (utl_IPinMLIter pinItr = iPinsPerSeg.Begin(); !pinItr.End(); ++pinItr) {
          int const slot(pinItr->GetBoardSlot());
          int const chan(pinItr->GetBoardChannel());
          // find other channel to make a pair
          // (1,9), (2,10), (3,11), (4,12), ... (55,63), (56,64)
          int const numChanPerAdc(MAX_RESOURCES_PER_SEGMENT/2);
          int const halfWayChan(numChanPerAdc + segIdx * MAX_RESOURCES_PER_SEGMENT);
          int pairChan(chan);
          if (chan < halfWayChan) {
            pairChan += numChanPerAdc;
          } else {
            pairChan -= numChanPerAdc;
          }
          // average of two channel pair
          double const vcal((voffsetMap[chan] + voffsetMap[pairChan])/2);
          logStatus = GenericDlog::DLog(
            /* testID   */ vcalDlogId,
            /* slot     */ slot,
            /* chan     */ chan+1,
            /* value    */ vcal,
            /* expected */ vcalExpect,
            /* loLim    */ vcalLoLimit,
            /* hiLim    */ vcalHiLimit,
            /* scaling  */ DCV::DLOG_SCALE_AUTO,
            /* units    */ DCV::DLOG_UNIT_VOLT,
            /* comment  */ vcalDlogMsg.str().c_str(),
            /* numDigits*/ DCV::DlogDefaultPrecision,
            /*          */ DCV::STDF_RATIO_LINEAR);
          status &= logStatus;
          if (logStatus) {
            std::vector<double> coeffs1D;
            coeffs1D.push_back(vcal); 
            coeffs1D.push_back(0.0); // COEFF_C1 - not used
            coeffs1D.push_back(0.0); // COEFF_C2 - not used
            coeffs1D.push_back(0.0); // COEFF_C3 - not used
            Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
            calData.wfmsHwOffset.hwOffset.accessElement()[chan].setDArray(coeffs);
            calDataSlots.insert(slot);
          }
        }
      } 
      dcvUtil->connectPhotoRly(iPinsPerSlot,
        CHSW_WFMS        |
        CHSW_HV_TERM     |
        CHSW_HV_TERM_500 |
        CHSW_HV_TERM_10NF,
        DISCONNECT);

      DIGITAL.SetVil(pinsPerSlot, 0.0);
      DIGITAL.SetVih(pinsPerSlot, 0.0);
      dcvUtil->disconnectAll(iPinsPerSlot);
    }
  }

  // write new real cal to hardware
  for (std::set<int>::iterator slotItr(calDataSlots.begin()); slotItr != calDataSlots.end(); ++slotItr) {
    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(*slotItr));
    AT1x::AT1xCalData &calData(AT1x::AT1xCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    LTXC::Core::Resource myRsrcsToTest(calData.wfms.mv.getManagedRsrcs());
    LTXC::Core::HWContext::ResourcePusher pushit(hwc,myRsrcsToTest);
    calData.wfmsHwOffset.hwOffset.writeDataToHw(hwc);
  }

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().disableLog();

  return status;
}

/* *************************************************************************
     Implementation of class member functions
 *****************************************************************************
******************************************************************************
WFMS MV for PreCal:
Use calibrated LIN voltage to center WFMS MV ADC input range.  All channels can be done in parallel.
1. For all channels, set cal'ed LIN Vhigh=27.5V, Vlow=0.5V, and Force Vlow (wait 1ms before step 3).
2. Connect all channel HV_TERM, HV_TERM_500, HV_TERM_10NF, and WFMS (wait 0.65ms before step 3).
3. WFMS MV for all channels (avg 64), read uncal'ed 14-bit 2's-compl value at register DBG_WF_SAMP_UNCAL
4. Set LIN to Force Vhigh (wait 0.65ms before step 5).
5. WFMS MV for all channels (avg 64) , read uncal'ed 14-bit 2's-compl value at register DBG_WF_SAMP_UNCAL
6. offset = -(Vlow+Vhigh)/2.  This is the value we would write to the ADC to compensate for the offset.
   The actual offset is the negative of this.
7. write channel 1 mask to ADC (0x00 to register 0x04 and 0x01 to register 0x05).
   See ADC write sequence below.  Channel 9 has same mask as channel 1. 
	channel 2 mask is 0x00 to register 0x04 and 0x02 to register 0x05.    Channel 10 has same mask as channel 2.
	channel 3 mask is 0x00 to register 0x04 and 0x04 to register 0x05.    Channel 11 has same mask as channel 3.
	channel 4 mask is 0x00 to register 0x04 and 0x08 to register 0x05.    Channel 12 has same mask as channel 4.
	channel 5 mask is 0x01 to register 0x04 and 0x00 to register 0x05.    Channel 13 has same mask as channel 5.
	channel 6 mask is 0x02 to register 0x04 and 0x00 to register 0x05.    Channel 14 has same mask as channel 6.
	channel 7 mask is 0x04 to register 0x04 and 0x00 to register 0x05.    Channel 15 has same mask as channel 7.
	channel 8 mask is 0x08 to register 0x04 and 0x00 to register 0x05.    Channel 16 has same mask as channel 8.
8. write channel 1 data to ADC (register 0x10, limited to 8-bit 2's cmpl value). For now channel 1 offset needs
   to be averaged with channel 9 offset and written to both channels. This also goes for channels 2 and 10,
   channels 3 and 11, channels 4 and 12, ..., channels 8 and 16.
9. repeat steps 7 and 8 for other channels and also for each segment.

Note: steps 7-9 are implemented in the CalData structure (writing to hardware).

Clean up:
10. write all channel mask to ADC (0x0F to register 0x04 and 0x3F to register 0x05).
11. open all photo relays (HV_TERM, HV_TERM_500, HV_TERM_10NF, and WFMS).

Use following sequence to write to the ADC:
a. write to reg WF_SPI_CSR 0x309D6 (clear error bits, mode 0, output enable, ADC SPI port, 12.5MHz).
   The port selection will need to change once we have individual channel access at the ADC.
b. write to reg WF_SPI_WR 0
c. write to reg WF_SPI_WR 0xFXXYY00 (RD reset, CS, shift=3, XX=8-bit data, YY=register addr, reg addr=0x10, byte0=00)
d. write to reg WF_SPI_WR 0

LTXC::DCVAPI::DiagStatus AT1x_HwOffsetPreCal::Execute(const utl_IPinML& iPins)
returns DiagStatus
input : full pin list
*******************************************************************************/
LTXC::DCVAPI::DiagStatus AT1x_HwOffsetPreCal::Execute(const utl_IPinML& iPins)
{
  int dcvModeInt(0);
  DiagSupportLib::GetTaskParameter("DcvMode", dcvModeInt, 0 /*default*/);
  DcvMode dcvMode((DcvMode)dcvModeInt);
  switch (dcvMode) {
  case calibrate:
    GenericDlog::useRegistry(AT1x_cal_vrf_Registry);
    break;
  }

  const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
  for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr) {
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    int slotNum(slotItr.getSlotId());
    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotNum));
    AT1x::AT1xCalData &calData(AT1x::AT1xCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));

    switch (dcvMode) {
    case calibrate: {
      // use real cal for FV
      LTXC::Core::Resource myRsrcsToTest(calData.ppmu.fv.getManagedRsrcs());
      LTXC::Core::HWContext::ResourcePusher pushit(hwc,myRsrcsToTest);
      calData.ppmu.fv.writeDataToHw(hwc);

      // use real cal for LIN
      LTXC::Core::Resource myRsrcsToTest1(calData.linVTerm.vterm.getManagedRsrcs());
      LTXC::Core::HWContext::ResourcePusher pushit1(hwc,myRsrcsToTest1);
      calData.linVTerm.vterm.writeDataToHw(hwc);

      // use default hwOffset cal for MV
      LTXC::Core::Resource myRsrcsToTest2(calData.wfmsHwOffset.hwOffset.getManagedRsrcs());
      LTXC::Core::HWContext::ResourcePusher pushit2(hwc,myRsrcsToTest2);
      calData.wfmsHwOffset.hwOffset.writeDefaultsToHw(hwc);

      // use default cal for MV
      LTXC::Core::Resource myRsrcsToTest3(calData.wfms.mv.getManagedRsrcs());
      LTXC::Core::HWContext::ResourcePusher pushit3(hwc,myRsrcsToTest3);
      calData.wfms.mv.writeDefaultsToHw(hwc);
      break;
    }
    default:
      break;
    }
  }  // for SlotItr

  GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  runtest(iPins, dcvMode);   // pass the full pin list
	
  // Return status does not really matter:  the DCV datalogger controls the
  // status displayed in the diag summary, and stored in the PDB.
  return DCVAPI::DIAGSTATUS_PASS;
}

void AT1x_HwOffsetPreCal::TaskCleanup(const utl_IPinML& iPins)
{
  PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));
  DIGITAL.SetVil(pins, 0.0);
  DIGITAL.SetVih(pins, 0.0);
  dcvUtil->disconnectAll(iPins);
}

// AT1x_InputVoltagePreCal implementation

AT1x_InputVoltagePreCal::AT1x_InputVoltagePreCal()
{
  dcvUtil = AT1xDcvUtil::getInstance();
  dcvUtil->getPerBoardFirstSegRsrcMap(perBoardFirstSegRsrcMap);
  dcvUtil->getPerBoardRsrcMap(perBoardRsrcMap);
}

bool AT1x_InputVoltagePreCal::runtest(const utl_IPinML& iPins, DcvMode dcvMode)
{
  bool status(true);
  bool logStatus(true);

  std::vector<double> testPoints;
  std::vector<double> thctlMvExpects;
  std::vector<double> thctlMvLoLimits;
  std::vector<double> thctlMvHiLimits;
  std::vector<double> thctlCalcExpects;
  std::vector<double> thctlCalcLoLimits;
  std::vector<double> thctlCalcHiLimits;

  int verbose(0);
  int thctlAvgCount(1);
  int numTestPoints(9);
  double thctlMvBaseLimit(0.0);
  double thctlCalcBaseLimit(0.0);
  double thctlCalcPctLimit(0.0);

  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("ThctlAvgCount", thctlAvgCount);
  DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);
  DiagSupportLib::GetCharParameter("ThctlMvBaseLimit", thctlMvBaseLimit);
  DiagSupportLib::GetCharParameter("ThctlCalcBaseLimit", thctlCalcBaseLimit);
  DiagSupportLib::GetCharParameter("ThctlCalcPctLimit",  thctlCalcPctLimit);

  std::string tpBaseStr("Tp");
  for (int tpIdx = 0; tpIdx < numTestPoints; ++tpIdx) {
    std::stringstream tpNumStr;
    tpNumStr << (tpIdx+1);
    std::string tpStr(tpBaseStr);
    tpStr += tpNumStr.str();
    double tp(0.0);
    DiagSupportLib::GetCharParameter(tpStr.c_str(), tp);
    testPoints.push_back(tp);
    thctlMvExpects.push_back(tp / ATTENUATED_DIVIDER);
    thctlMvLoLimits.push_back(tp / ATTENUATED_DIVIDER - thctlMvBaseLimit);
    thctlMvHiLimits.push_back(tp / ATTENUATED_DIVIDER + thctlMvBaseLimit);
    double const thctlCalcLimit(thctlCalcBaseLimit + fabs(tp) * thctlCalcPctLimit);
    thctlCalcExpects.push_back(tp);
    thctlCalcLoLimits.push_back(tp - thctlCalcLimit);
    thctlCalcHiLimits.push_back(tp + thctlCalcLimit);
  }

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().enableLog();

  PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));

  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  dcvUtil->minimizeCrosstalkFromTdComparator(iPins);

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

    int const firstSlot((*((*slotPinsGrpBySlotMap.begin()).second).Begin()).GetBoardSlot());
    g_pmu->init(firstSlot);
    int thcSlotNum(FIRST_THCTL_SLOT);
    if (cageNum==1)
      thcSlotNum = SECOND_THCTL_SLOT;
    g_pmu->init(thcSlotNum);

    // Iterate over slots
    for (slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr, ++slotIdx) {
      utl_IPinML iPinML((*slotItr).second);
      int const slot((*iPinML.Begin()).GetBoardSlot());
      utl_IPinML iPinsPerSlot;
      PinML pinsPerSlot;
      dcvUtil->ensureOddEvenPinPairs(iPinML, perBoardRsrcMap[slot], slot, iPinsPerSlot, pinsPerSlot, "differential");

      int const firstChan((*iPinsPerSlot.Begin()).GetBoardChannel());
      int const numPinsPerSlot(pinsPerSlot.GetNumPins());
      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
      const unsigned int segment(2);  // THC FPGA is in bus seg 2
      Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segment));

      AT1x::AT1xCalData &calData(AT1x::AT1xCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));

      dcvUtil->disconnectAll(iPinsPerSlot);

      DIGITAL.SetRlv(pinsPerSlot, 1000.0); // 1000 ohms
      DIGITAL.SetClv(pinsPerSlot, 1e-9);
      DIGITAL.SetLoadMode(pinsPerSlot, DIGITAL_LD_MODE_RCLOAD);
      DIGITAL.SetVih(pinsPerSlot, 0.0);
      DIGITAL.SetVil(pinsPerSlot, 0.0);
      DIGITAL.SetDriveMode(pinsPerSlot, DIGITAL_DRV_MODE_LOW);

      // initialize THCTL meter
      g_pmu->gate_off(slot, 1);
      g_pmu->close_relay_cal_bus(slot, 1);
      g_pmu->gate_on(slot, 1);
      g_pmu->set_measure_mode_voltage(slot, 1, 10.0);

      // Chk/Cal/Vrf:
      // S3. Set SLMS FV=10mV for positive range (wait 6ms before step 5). This is needed for the attenuator to work.
      // force a small positive value to set the positive range polarity
      VI.ForceV(pinsPerSlot, 0.0);
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(SLMS_FV_RANGE_DELAY * 1e6)).get());

      VI.SetRailsV(pinsPerSlot, UTL_VOID, UTL_VOID, VI_RAILS_POSITIVE);
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(SLMS_FV_RANGE_DELAY * 1e6)).get());

      for (int tpIdx = 0; tpIdx < numTestPoints; ++tpIdx) {
        double const testPoint(testPoints[tpIdx]);
        int const rangeIdx(testPoint >= 0.0 ? 0 : 1);

        bool const isNoAtten(fabs(testPoint) <= NO_ATTEN_FV_MAX);
        Cosmos::ConstArrayOfDouble const &centralCalCoeff(
          isNoAtten ?
          calData.centralCal.noAttenuator.getElement()[0].getDArray() // one value per board
          :
          calData.centralCal.attenuator.getElement()[rangeIdx].getDArray()
          );

        int const noAttenDlogId((tpIdx+1) + 100);
        int const attenDlogId(  (tpIdx+1) + 200);
        int const calcDlogId(   (tpIdx+1) + 300);

        char tpStr[80];
        sprintf(tpStr, "%g V", testPoint);
        double thctlCalcMeas(0.0);
        double const thctlMvExpect(thctlMvExpects[tpIdx]);
        double const thctlMvLoLimit(thctlMvLoLimits[tpIdx]);
        double const thctlMvHiLimit(thctlMvHiLimits[tpIdx]);
        double const thctlCalcExpect(thctlCalcExpects[tpIdx]);
        double const thctlCalcLoLimit(thctlCalcLoLimits[tpIdx]);
        double const thctlCalcHiLimit(thctlCalcHiLimits[tpIdx]);
        std::stringstream thctlMvAttenDlogMsg;
        thctlMvAttenDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", THCTL MV raw atten " << (tpStr);
        std::stringstream thctlMvAttenDbgDlogMsg;
        thctlMvAttenDbgDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", THCTL MV raw atten dbg " << (tpStr);
        std::stringstream thctlMvNoAttenDlogMsg;
        thctlMvNoAttenDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", THCTL MV raw no atten " << (tpStr);
        std::stringstream thctlMvNoAttenDbgDlogMsg;
        thctlMvNoAttenDbgDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", THCTL MV raw no atten dbg " << (tpStr);
        std::stringstream thctlCalcDlogMsg;
        thctlCalcDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", THCTL MV " << (tpStr);

        // Chk/Cal/Vrf:
        // S4. Set cal'ed ch1 LIN Vlow=0V and Force Vlow (wait 1ms before step 5).
        // S6. Repeat steps 4 to 5 for other set points <8.5V
        // S8. Repeat steps 4 to 6 for w/attenuator set points (>=8.5V).
        DIGITAL.SetVil(pinsPerSlot, testPoint);
        //reg.setRegisterBus( regBus );
        //hwc.usDelay().wait(reg.getTag((int)(LIN_VOLTAGE_DELAY * 1e6)).get());

        for (utl_IPinMLIter pinItr = iPinsPerSlot.Begin(); !pinItr.End(); ++pinItr) {
          int const slot(pinItr->GetBoardSlot());
          int const chan(pinItr->GetBoardChannel());
          PinM pinM(UTL_GetPinMFromPgid((*pinItr).GetPgid()));
          utl_IPinML iPin = UTL_GetInternalPinML(pinM);

          // PreCal:
          // S0. Connect all ch K_AC, all ch K_DC, BHF, and BLF (wait 0.65ms before step 1)
          // S1. Connect ch1 LIN to cal node for all channels no attenuator (ch1 HV_Term, ch1 HV_Term_500,
          //     HV_TERM_10NF, CAL, SEG_CAL, CAL_HF) and THCTL VM (K47 MLF_BLF, K5 MHF_BHF) (wait 0.65ms before step 5).
          // S2. Connect all channel WFMS (wait 0.65ms before step 5).
          dcvUtil->connectMechaRly(iPin, 
            CHSW_K_AC    |
            CHSW_K_DC    |
            CALBUS_BHF,
            CONNECT);
          reg.setRegisterBus( regBus );
          hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());
          dcvUtil->connectPhotoRly(iPin,
            CALBUS_BLF,
            CONNECT);

          // connect the all channels of the segment from LIN to Central Cal
          dcvUtil->connectPhotoRly(iPin,
            CHSW_HV_TERM     |
            CHSW_HV_TERM_500 |
            CHSW_HV_TERM_10NF,
            CONNECT);

          // connect all channels of the segment from WFMS to Central Cal
          if (isNoAtten) {
            // Connect the slot to system cal bus and no attenuator
            // per board
            dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
              CALSW_CAL_HF,
              CONNECT);
          } else {
            // Chk/Cal/Vrf:
            // S7. connect attenuator (CAL_HF off)(CAL_ATTEN_ENA, ATTEN_HF on) (wait 0.65ms before step 5).
            // Connect the slot to system cal bus and switch in attenuator
            // per board
            dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
              CALSW_ATTEN_HF     |
              CALSW_CAL_ATTEN_HS |
              CALSW_CAL_ATTEN_ENA,
              CONNECT);
          }
          // per channel and segment
          dcvUtil->connectPhotoRly(iPin,
            CHSW_CAL           | 
            CALSW_SEG_CAL      | 
            CHSW_WFMS,
            CONNECT);
          reg.setRegisterBus( regBus );
          hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get()); 

          if (verbose & SWITCH_STATE_INFO) {
            std::stringstream msg;
            msg << "MeasureVoltage: before measure"
              << (isNoAtten ? " no atten" : " atten")
              << (rangeIdx == 0 ? " and pos range" : " and neg range");
            dcvUtil->displayAllRly(iPinsPerSlot, msg.str());
          }

          // PreCal:
          // S5. WFMS MV for all channels (avg 256) and THCTL VM (apply THCTL cal)
          // S6. Repeat steps 4 to 5 for other set points <8.5V
          // S8. Repeat steps 4 to 6 for w/attenuator set points (>=8.5V).
          // use THCTL measure voltage;
          double thctlMeasSum(0.0);
          for (int idx(0); idx < thctlAvgCount; ++idx) {
            double vMeas(0.0);
            g_pmu->measure(slot, 1, &vMeas);
            if (TesterBusIf::isSimMode())
              vMeas = isNoAtten ? thctlCalcExpect  : thctlMvExpect; 
            thctlMeasSum += vMeas;
            if (verbose & AVG_DATA_SAMPLES) {
              logStatus = GenericDlog::DLog(
                /* testID   */ isNoAtten ? noAttenDlogId : attenDlogId, 
                /* slot     */ slot,
                /* chan     */ chan+1,
                /* value    */ vMeas,
                /* expected */ isNoAtten ? thctlCalcExpect  : thctlMvExpect,
                /* loLim    */ isNoAtten ? thctlCalcLoLimit : thctlMvLoLimit,
                /* hiLim    */ isNoAtten ? thctlCalcHiLimit : thctlMvHiLimit,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_VOLT,
                /* comment  */ isNoAtten ? thctlMvNoAttenDbgDlogMsg.str().c_str() : thctlMvAttenDbgDlogMsg.str().c_str(),
                /* numDigits*/ DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);
              status &= logStatus;
            }
          }
          double const thctlMeas(thctlMeasSum / thctlAvgCount);

          if (verbose & SUPPORT_INFO) {
            logStatus = GenericDlog::DLog(
              /* testID   */ isNoAtten ? noAttenDlogId : attenDlogId,
              /* slot     */ slot,
              /* chan     */ chan+1,
              /* value    */ thctlMeas,
              /* expected */ isNoAtten ? thctlCalcExpect  : thctlMvExpect,
              /* loLim    */ isNoAtten ? thctlCalcLoLimit : thctlMvLoLimit,
              /* hiLim    */ isNoAtten ? thctlCalcHiLimit : thctlMvHiLimit,
              /* scaling  */ DCV::DLOG_SCALE_AUTO,
              /* units    */ DCV::DLOG_UNIT_VOLT,
              /* comment  */ isNoAtten ? thctlMvNoAttenDlogMsg.str().c_str() : thctlMvAttenDlogMsg.str().c_str(),
              /* numDigits*/ DCV::DlogDefaultPrecision,
              /*          */ DCV::STDF_RATIO_LINEAR);
            status &= logStatus;
          }

          thctlCalcMeas = thctlMeas * centralCalCoeff[Core::InstrCal::COEFF_C1] + centralCalCoeff[Core::InstrCal::COEFF_C0];
#if 0
          std::cout.precision(5);
          std::cout << "thctlMeas=" << thctlMeas
            << ", attenDiv=" << centralCalCoeff[Core::InstrCal::COEFF_C1]
            << ", attenOffset=" << centralCalCoeff[Core::InstrCal::COEFF_C0]
            << ", thctlCalcMeas=" << thctlCalcMeas
            << std::endl;
#endif

          logStatus = GenericDlog::DLog(
            /* testID   */ calcDlogId,
            /* slot     */ slot,
            /* chan     */ chan+1,
            /* value    */ thctlCalcMeas,
            /* expected */ thctlCalcExpect,
            /* loLim    */ thctlCalcLoLimit,
            /* hiLim    */ thctlCalcHiLimit,
            /* scaling  */ DCV::DLOG_SCALE_AUTO,
            /* units    */ DCV::DLOG_UNIT_VOLT,
            /* comment  */ thctlCalcDlogMsg.str().c_str(),
            /* numDigits*/ DCV::DlogDefaultPrecision,
            /*          */ DCV::STDF_RATIO_LINEAR);
          status &= logStatus;

          if (logStatus)
            calData.wfmsInputVoltage.inputVoltage.accessElement()[chan].setD(thctlCalcMeas, tpIdx);

          // PreCal:
          // Clean up:
          // S8. open photo relays (HV_Term, HV_Term_500, HV_TERM_10NF,CAL, SEG_CAL, CAL_HF) also in THCTL (K47 MLF_BLF,
          //     K5 MHF_BHF) (wait 0.65ms before step 10).
          // S9. open K_DC, K_AC, BHF, and BLF (wait 0.65ms before exiting).
          dcvUtil->connectPhotoRly(iPin,
            CHSW_HV_TERM     |
            CHSW_HV_TERM_500 |
            CHSW_HV_TERM_10NF,
            DISCONNECT);
          if (isNoAtten) {
            // Connect the slot to system cal bus and no attenuator
            // per channel and segment
            dcvUtil->connectPhotoRly(iPin,
              CHSW_CAL      | 
              CALSW_SEG_CAL | 
              CHSW_WFMS,
              DISCONNECT);
            // per board
            dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
              CALSW_CAL_HF,
              DISCONNECT);
          } else {
            // Connect the slot to system cal bus and switch in attenuator
            // per channel and segment
            dcvUtil->connectPhotoRly(iPin,
              CHSW_CAL           | 
              CALSW_SEG_CAL      | 
              CHSW_WFMS,
              DISCONNECT);
            // per board
            dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
              CALSW_ATTEN_HF     |
              CALSW_CAL_ATTEN_HS |
              CALSW_CAL_ATTEN_ENA,
              DISCONNECT);
          }
          reg.setRegisterBus( regBus );
          hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

          dcvUtil->connectPhotoRly(iPin, 
            CALBUS_BLF,
            DISCONNECT);
          reg.setRegisterBus( regBus );
          hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

          dcvUtil->connectMechaRly(iPin, 
            CHSW_K_AC    |
            CHSW_K_DC    |
            CALBUS_BHF,
            DISCONNECT);
          reg.setRegisterBus( regBus );
          hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());
        } // for (utl_IPinMLIter pinItr

        DIGITAL.SetVil(pinsPerSlot, 0.0);
      } // for (int tpIdx

      g_pmu->gate_off(slot, 1);
      g_pmu->open_relay_cal_bus(slot, 1);
      baseIdx += numPinsPerSlot;
    } // for (slotItr = slotPinGrpBySlotMap.begin

    g_pmu->init(thcSlotNum);
  } // for (cageItr = cagePinGrpBy1Map

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().disableLog();

  return status;
}

/* *************************************************************************
     Implementation of class member functions
 *****************************************************************************
******************************************************************************
WFMS input offset pre-cal:

Cal:
Use ch1 LIN Vlow to verify WFMS MV for all channels in parallel. THCTL measures the voltage
w/o attenuator for voltages <8.5V and w/attenuator for voltages >=8.5V.
0. Connect all ch K_AC, all ch K_DC, BHF, and BLF (wait 0.65ms before step 1)
1. Connect ch1 LIN to cal node for all channels no attenuator (ch1 HV_Term, ch1 HV_Term_500,
   HV_TERM_10NF, CAL, SEG_CAL, CAL_HF) and THCTL VM (K47 MLF_BLF, K5 MHF_BHF) (wait 0.65ms before step 5).
2. Connect all channel WFMS (wait 0.65ms before step 5).
3. Set SLMS FV=10mV for positive range (wait 6ms before step 5). This is needed for the attenuator to work.
4. Set cal'ed ch1 LIN Vlow=0V and Force Vlow (wait 1ms before step 5).
5. THCTL VM (apply THCTL cal)
6. Repeat steps 4 to 5 for other set points <8.5V
7. connect attenuator (CAL_HF off)(CAL_ATTEN_ENA, ATTEN_HF on) (wait 0.65ms before step 5).
8. Repeat steps 4 to 6 for w/attenuator set points (>=8.5V).
Clean up:
8. open photo relays (HV_Term, HV_Term_500, HV_TERM_10NF,CAL, SEG_CAL, CAL_HF) also in THCTL (K47 MLF_BLF,
   K5 MHF_BHF) (wait 0.65ms before step 10).
9. open K_DC, K_AC, BHF, and BLF (wait 0.65ms before exiting).
------------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus AT1x_InputVoltagePreCal::Execute(const utl_IPinML& iPins)
returns DiagStatus
input : full pin list
*******************************************************************************/
LTXC::DCVAPI::DiagStatus AT1x_InputVoltagePreCal::Execute(const utl_IPinML& iPins)
{
#if 0
  Cosmos::CpuTickTime sT1;
#endif

  int dcvModeInt(0);
  DiagSupportLib::GetTaskParameter("DcvMode", dcvModeInt, 0 /*default*/);
  DcvMode dcvMode((DcvMode)dcvModeInt);
  switch (dcvMode) {
  case calibrate:
    GenericDlog::useRegistry(AT1x_cal_vrf_Registry);
    break;
  }

  const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
  for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr) {
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    int slotNum(slotItr.getSlotId());
    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotNum));
    AT1x::AT1xCalData &calData(AT1x::AT1xCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));

    switch (dcvMode) {
    case calibrate: {
      // use real cal for FV and LIN
      LTXC::Core::Resource myRsrcsToTest(calData.ppmu.fv.getManagedRsrcs());
      LTXC::Core::HWContext::ResourcePusher pushit(hwc,myRsrcsToTest);
      calData.ppmu.fv.writeDataToHw(hwc);

      LTXC::Core::Resource myRsrcsToTest1(calData.linVTerm.vterm.getManagedRsrcs());
      LTXC::Core::HWContext::ResourcePusher pushit1(hwc,myRsrcsToTest1);
      calData.linVTerm.vterm.writeDataToHw(hwc);

      break;
    }
    default:
      break;
    }
  }  // for SlotItr

  GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  runtest(iPins, dcvMode);   // pass the full pin list

#if 0
  Cosmos::CpuTickTime eT1;
  double d1(eT1.time(sT1));
  std::cout << "AT1x_InputVoltagePreCal::Execute: time=" << d1 << std::endl;
#endif
	
  // Return status does not really matter:  the DCV datalogger controls the
  // status displayed in the diag summary, and stored in the PDB.
  return DCVAPI::DIAGSTATUS_PASS;
}

void AT1x_InputVoltagePreCal::TaskCleanup(const utl_IPinML& iPins)
{
  PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));
  DIGITAL.SetVil(pins, 0.0);
  AT1xDcvUtil::getInstance()->disconnectAll(iPins);
}

// AT1x_MeasureVoltage implementation

AT1x_MeasureVoltage::AT1x_MeasureVoltage()
{
  dcvUtil = AT1xDcvUtil::getInstance();
  dcvUtil->getPerBoardFirstSegRsrcMap(perBoardFirstSegRsrcMap);
  dcvUtil->getPerBoardRsrcMap(perBoardRsrcMap);
}

bool AT1x_MeasureVoltage::runtest(const utl_IPinML& iPins, DcvMode dcvMode)
{
  bool status(true);
  bool logStatus(true);

  std::vector<double> testPoints;
  std::vector<double> wfmsMvExpects;
  std::vector<double> wfmsMvLoLimits;
  std::vector<double> wfmsMvHiLimits;
  std::vector<double> thctlMvExpects;
  std::vector<double> thctlMvLoLimits;
  std::vector<double> thctlMvHiLimits;
  std::vector<double> thctlCalcExpects;
  std::vector<double> thctlCalcLoLimits;
  std::vector<double> thctlCalcHiLimits;
  std::vector<double> wfmsAvgErrExpects;
  std::vector<double> wfmsAvgErrLoLimits;
  std::vector<double> wfmsAvgErrHiLimits;
  std::vector<double> wfmsMinMaxErrExpects;
  std::vector<double> wfmsMinMaxErrLoLimits;
  std::vector<double> wfmsMinMaxErrHiLimits;
  std::vector<double> wfmsSdevErrExpects;
  std::vector<double> wfmsSdevErrLoLimits;
  std::vector<double> wfmsSdevErrHiLimits;
  std::vector<double> wfmsAvgDiffExpects;
  std::vector<double> wfmsAvgDiffLoLimits;
  std::vector<double> wfmsAvgDiffHiLimits;
  std::vector<double> wfmsMinMaxDiffExpects;
  std::vector<double> wfmsMinMaxDiffLoLimits;
  std::vector<double> wfmsMinMaxDiffHiLimits;
  std::vector<double> wfmsSdevDiffExpects;
  std::vector<double> wfmsSdevDiffLoLimits;
  std::vector<double> wfmsSdevDiffHiLimits;

  int verbose(0);
  int thctlAvgCount(1);
  int wfmsAvgCount(1);
  int numTestPoints(3);
  double resolution(0.0);
  double wfmsMvBaseLimit(0.0);
  double wfmsMvPctLimit(0.0);
  double thctlMvBaseLimit(0.0);
  double thctlCalcBaseLimit(0.0);
  double thctlCalcPctLimit(0.0);
  double wfmsAvgErrBaseLimit(0.0);
  double wfmsMinMaxErrBaseLimit(0.0);
  double wfmsSdevErrBaseLimit(0.0);
  double wfmsAvgDiffBaseLimit(0.0);
  double wfmsMinMaxDiffBaseLimit(0.0);
  double wfmsSdevDiffBaseLimit(0.0);

  double offsetExpect(0.0);
  double offsetLoLimit(0.0);
  double offsetHiLimit(0.0);
  DiagSupportLib::GetTaskLimits("Offset", offsetExpect, offsetLoLimit, offsetHiLimit, 0.0, 0.0, 0.0);

  double gainExpect(0.0);
  double gainLoLimit(0.0);
  double gainHiLimit(0.0);
  DiagSupportLib::GetTaskLimits("Gain", gainExpect, gainLoLimit, gainHiLimit, 0.0, 0.0, 0.0);

  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("ThctlAvgCount", thctlAvgCount);
  DiagSupportLib::GetCharParameter("WfmsAvgCount", wfmsAvgCount);
  DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);
  DiagSupportLib::GetCharParameter("Resolution", resolution);
  DiagSupportLib::GetCharParameter("WfmsMvBaseLimit", wfmsMvBaseLimit);
  DiagSupportLib::GetCharParameter("WfmsMvPctLimit",  wfmsMvPctLimit);
  DiagSupportLib::GetCharParameter("ThctlMvBaseLimit", thctlMvBaseLimit);
  DiagSupportLib::GetCharParameter("ThctlCalcBaseLimit", thctlCalcBaseLimit);
  DiagSupportLib::GetCharParameter("ThctlCalcPctLimit",  thctlCalcPctLimit);
  DiagSupportLib::GetCharParameter("WfmsAvgErrBaseLimit", wfmsAvgErrBaseLimit);
  DiagSupportLib::GetCharParameter("WfmsMinMaxErrBaseLimit", wfmsMinMaxErrBaseLimit);
  DiagSupportLib::GetCharParameter("WfmsSdevErrBaseLimit", wfmsSdevErrBaseLimit);
  DiagSupportLib::GetCharParameter("WfmsAvgDiffBaseLimit", wfmsAvgDiffBaseLimit);
  DiagSupportLib::GetCharParameter("WfmsMinMaxDiffBaseLimit", wfmsMinMaxDiffBaseLimit);
  DiagSupportLib::GetCharParameter("WfmsSdevDiffBaseLimit", wfmsSdevDiffBaseLimit);

  std::string tpBaseStr("Tp");
  for (int tpIdx = 0; tpIdx < numTestPoints; ++tpIdx) {
    std::stringstream tpNumStr;
    tpNumStr << (tpIdx+1);
    std::string tpStr(tpBaseStr);
    tpStr += tpNumStr.str();
    double tp(0.0);
    DiagSupportLib::GetCharParameter(tpStr.c_str(), tp);
    double const wfmsMvLimit(wfmsMvBaseLimit + fabs(tp) * wfmsMvPctLimit);
    testPoints.push_back(tp);
    wfmsMvExpects.push_back(tp);
    wfmsMvLoLimits.push_back(tp - wfmsMvLimit);
    wfmsMvHiLimits.push_back(tp + wfmsMvLimit);
    if ( dcvMode == verify) {
      thctlMvExpects.push_back(tp / ATTENUATED_DIVIDER);
      thctlMvLoLimits.push_back(tp / ATTENUATED_DIVIDER - thctlMvBaseLimit);
      thctlMvHiLimits.push_back(tp / ATTENUATED_DIVIDER + thctlMvBaseLimit);
      double const thctlCalcLimit(thctlCalcBaseLimit + fabs(tp) * thctlCalcPctLimit);
      thctlCalcExpects.push_back(tp);
      thctlCalcLoLimits.push_back(tp - thctlCalcLimit);
      thctlCalcHiLimits.push_back(tp + thctlCalcLimit);

      wfmsAvgErrExpects.push_back(0.0);
      wfmsAvgErrLoLimits.push_back(-wfmsAvgErrBaseLimit);
      wfmsAvgErrHiLimits.push_back( wfmsAvgErrBaseLimit);

      wfmsMinMaxErrExpects.push_back(0.0);
      wfmsMinMaxErrLoLimits.push_back(-wfmsMinMaxErrBaseLimit);
      wfmsMinMaxErrHiLimits.push_back( wfmsMinMaxErrBaseLimit);

      wfmsSdevErrExpects.push_back(0.0);
      wfmsSdevErrLoLimits.push_back(-wfmsSdevErrBaseLimit);
      wfmsSdevErrHiLimits.push_back( wfmsSdevErrBaseLimit);

      wfmsAvgDiffExpects.push_back(0.0);
      wfmsAvgDiffLoLimits.push_back(-wfmsAvgDiffBaseLimit);
      wfmsAvgDiffHiLimits.push_back( wfmsAvgDiffBaseLimit);

      wfmsMinMaxDiffExpects.push_back(0.0);
      wfmsMinMaxDiffLoLimits.push_back(-wfmsMinMaxDiffBaseLimit);
      wfmsMinMaxDiffHiLimits.push_back( wfmsMinMaxDiffBaseLimit);

      wfmsSdevDiffExpects.push_back(0.0);
      wfmsSdevDiffLoLimits.push_back(-wfmsSdevDiffBaseLimit);
      wfmsSdevDiffHiLimits.push_back( wfmsSdevDiffBaseLimit);
    }
  }

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().enableLog();

  int const totalNumOfPins(dcvUtil->getTotalNumPinsOfCanPinPairs(iPins, perBoardRsrcMap));
  PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));
  
  std::map <int, std::vector<PinInfoStatusData>> pinInfoStatusData1D;// holds all pin data
  pinInfoStatusData1D[AT1x::ADC_SECTION0].assign(totalNumOfPins, PinInfoStatusData());
  pinInfoStatusData1D[AT1x::ADC_SECTION1].assign(totalNumOfPins, PinInfoStatusData());
  pinInfoStatusData1D[AT1x::ADC_SECTION2].assign(totalNumOfPins, PinInfoStatusData());
  pinInfoStatusData1D[AT1x::ADC_SECTION3].assign(totalNumOfPins, PinInfoStatusData());
  pinInfoStatusData1D[AT1x::ADC_SECTION4].assign(totalNumOfPins, PinInfoStatusData());
  pinInfoStatusData1D[AT1x::ADC_SECTION5].assign(totalNumOfPins, PinInfoStatusData());
  pinInfoStatusData1D[AT1x::ADC_SECTION6].assign(totalNumOfPins, PinInfoStatusData());
  pinInfoStatusData1D[AT1x::ADC_SECTION7].assign(totalNumOfPins, PinInfoStatusData());

  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  dcvUtil->minimizeCrosstalkFromTdComparator(iPins);

  const double invalidMeasure(9999.0);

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

    int const firstSlot((*((*slotPinsGrpBySlotMap.begin()).second).Begin()).GetBoardSlot());
    int thcSlotNum(FIRST_THCTL_SLOT);
    if (dcvMode == verify) {
      g_pmu->init(firstSlot);
      if (cageNum==1)
        thcSlotNum = SECOND_THCTL_SLOT;
      g_pmu->init(thcSlotNum);
    }

    // Iterate over slots
    for (slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr, ++slotIdx) {
      utl_IPinML iPinML((*slotItr).second);
      int const slot((*iPinML.Begin()).GetBoardSlot());
      utl_IPinML iPinsPerSlot;
      PinML pinsPerSlot;
      dcvUtil->ensureOddEvenPinPairs(iPinML, perBoardRsrcMap[slot], slot, iPinsPerSlot, pinsPerSlot, "differential");

      int const firstChan((*iPinsPerSlot.Begin()).GetBoardChannel());
      int const numPinsPerSlot(pinsPerSlot.GetNumPins());
      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
      const unsigned int segment(2);  // THC FPGA is in bus seg 2
      Core::RegisterBus &regBus(instr->getRegisterBusByIndex(segment));

      AT1x::AT1xCalData &calData(AT1x::AT1xCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));

      TMU.SetInvalidMeasureValue(pins, invalidMeasure);

      dcvUtil->disconnectAll(iPinsPerSlot);
      TMU.Initialize(pinsPerSlot);
      DIGITAL.SetRlv(pinsPerSlot, 1000.0); // 1000 ohms
      DIGITAL.SetClv(pinsPerSlot, 1e-9);
      DIGITAL.SetLoadMode(pinsPerSlot, DIGITAL_LD_MODE_RCLOAD);
      DIGITAL.SetVih(pinsPerSlot, 0.0);
      DIGITAL.SetVil(pinsPerSlot, 0.0);
      DIGITAL.SetDriveMode(pinsPerSlot, DIGITAL_DRV_MODE_LOW);

      if (dcvMode == verify) {
        // initialize THCTL meter
        g_pmu->gate_off(slot, 1);
        g_pmu->close_relay_cal_bus(slot, 1);
        g_pmu->gate_on(slot, 1);
        g_pmu->set_measure_mode_voltage(slot, 1, 10.0);
      }

      // Chk/Vrf:
      // S3. Set SLMS FV=10mV for positive range (wait 6ms before step 5). This is needed for the attenuator to work.
      // force a small positive value to set the positive range polarity
      if (dcvMode == checker || dcvMode == verify) {
        VI.ForceV(pinsPerSlot, 0.0);
        reg.setRegisterBus( regBus );
        hwc.usDelay().wait(reg.getTag((int)(SLMS_FV_RANGE_DELAY * 1e6)).get());

        VI.SetRailsV(pinsPerSlot, UTL_VOID, UTL_VOID, VI_RAILS_POSITIVE);
        reg.setRegisterBus( regBus );
        hwc.usDelay().wait(reg.getTag((int)(SLMS_FV_RANGE_DELAY * 1e6)).get());
      }

      // Chk/Cal/Vrf:
      // S0. Connect all ch K_AC, all ch K_DC, BHF, and BLF (wait 0.65ms before step 1)
      // S1. Connect ch1 LIN to cal node for all channels no attenuator (ch1 HV_Term, ch1 HV_Term_500,
      //     HV_TERM_10NF, CAL, SEG_CAL, CAL_HF) and THCTL VM (K47 MLF_BLF, K5 MHF_BHF) (wait 0.65ms before step 5).
      // S2. Connect all channel WFMS (wait 0.65ms before step 5).
      if (dcvMode == checker) {
        dcvUtil->connectMechaRly(iPinsPerSlot, 
          CHSW_K_DC | CHSW_K_AC,
          CONNECT);
        reg.setRegisterBus( regBus );
        hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());
      } else if (dcvMode == verify) {
        dcvUtil->connectMechaRly(iPinsPerSlot, 
          CHSW_K_AC    |
          CHSW_K_DC    |
          CALBUS_BHF,
          CONNECT);
        reg.setRegisterBus( regBus );
        hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());
        dcvUtil->connectPhotoRly(iPinsPerSlot,
          CALBUS_BLF,
          CONNECT);
      }

      // connect the all channels of the segment from LIN to Central Cal
      dcvUtil->connectPhotoRly(iPinsPerSlot,
        CHSW_HV_TERM     |
        CHSW_HV_TERM_500 |
        CHSW_HV_TERM_10NF,
        CONNECT);

      for (int tpIdx = 0; tpIdx < numTestPoints; ++tpIdx) {
        double const testPoint(testPoints[tpIdx]);
        double const wfmsMvExpect(wfmsMvExpects[tpIdx]);
        double const wfmsMvLoLimit(wfmsMvLoLimits[tpIdx]);
        double const wfmsMvHiLimit(wfmsMvHiLimits[tpIdx]);
        int const rangeIdx(testPoint >= 0.0 ? 0 : 1);

        bool const isNoAtten(fabs(testPoint) <= NO_ATTEN_FV_MAX);
        Cosmos::ConstArrayOfDouble const &centralCalCoeff(
          dcvMode == checker ?
          (
            isNoAtten ?
            calData.centralCal.noAttenuator.getDefault()
            :
            calData.centralCal.attenuator.getDefault()
          )
          :
          (
            isNoAtten ?
            calData.centralCal.noAttenuator.getElement()[0].getDArray() // one value per board
            :
            calData.centralCal.attenuator.getElement()[rangeIdx].getDArray()
          ));

        int const noAttenDlogId((tpIdx+1) + 100);
        int const attenDlogId(  (tpIdx+1) + 200);
        int const calcDlogId(   (tpIdx+1) + 300);
        int const wfmsDlogId(   (tpIdx+1) + 400);
        int const avgErrDlogId(    (tpIdx+1) + 600);
        int const minErrDlogId(    (tpIdx+1) + 700);
        int const maxErrDlogId(    (tpIdx+1) + 800);
        int const sdevErrDlogId(   (tpIdx+1) + 900);
        int const rangeErrDlogId(  (tpIdx+1) + 1000);
        int const avgDiffDlogId(    (tpIdx+1) + 1100);
        int const minDiffDlogId(    (tpIdx+1) + 1200);
        int const maxDiffDlogId(    (tpIdx+1) + 1300);
        int const sdevDiffDlogId(   (tpIdx+1) + 1400);

        char tpStr[80];
        sprintf(tpStr, "%g V", testPoint);
        std::stringstream wfmsMvDlogMsg;
        wfmsMvDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", WFMS MV " << (tpStr);
        std::stringstream wfmsMvDbgDlogMsg;
        wfmsMvDbgDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", WFMS MV dbg " << (tpStr);

        // Chk/Cal/Vrf:
        // S4. Set cal'ed ch1 LIN Vlow=0V and Force Vlow (wait 1ms before step 5).
        // S6. Repeat steps 4 to 5 for other set points <8.5V
        // S8. Repeat steps 4 to 6 for w/attenuator set points (>=8.5V).
        if (dcvMode == checker || dcvMode == verify)
          DIGITAL.SetVil(pinsPerSlot, testPoint);
        else
          dcvUtil->SetVil(iPinsPerSlot, testPoint);

        int perSlotPinIdx(0);
        utl_IPinMLIter pinItr(iPinsPerSlot.Begin());
          PinM firstPinM(UTL_GetPinMFromPgid(((*pinItr).GetPgid())));
          utl_IPinML firstIPin = UTL_GetInternalPinML(firstPinM);
          int const firstChan(pinItr->GetBoardChannel());

          // Chk/Cal/Vrf:
          // S0. Connect all ch K_AC, all ch K_DC, BHF, and BLF (wait 0.65ms before step 1)
          // S1. Connect ch1 LIN to cal node for all channels no attenuator (ch1 HV_Term, ch1 HV_Term_500,
          //     HV_TERM_10NF, CAL, SEG_CAL, CAL_HF) and THCTL VM (K47 MLF_BLF, K5 MHF_BHF) (wait 0.65ms before step 5).
          // S2. Connect all channel WFMS (wait 0.65ms before step 5).

        if (dcvMode == calibrate) {
          // per channel and segment
          dcvUtil->connectPhotoRly(iPinsPerSlot, CHSW_WFMS, CONNECT);
        } else {
          // connect all channels of the segment from WFMS to Central Cal
          if (isNoAtten) {
            // Connect the slot to system cal bus and no attenuator
            // per board
            dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
              CALSW_CAL_HF,
              CONNECT);
            // per channel and segment
            dcvUtil->connectPhotoRly(iPinsPerSlot,
              CHSW_CAL      | 
              CALSW_SEG_CAL | 
              CHSW_WFMS, 
              CONNECT);
          } else {
            // Chk/Cal/Vrf:
            // S7. connect attenuator (CAL_HF off)(CAL_ATTEN_ENA, ATTEN_HF on) (wait 0.65ms before step 5).
            // Connect the slot to system cal bus and switch in attenuator
            // per board
            dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
              CALSW_ATTEN_HF     |
              CALSW_CAL_ATTEN_HS |
              CALSW_CAL_ATTEN_ENA,
              CONNECT);
            // per channel and segment
            dcvUtil->connectPhotoRly(iPinsPerSlot,
              CHSW_CAL           | 
              CALSW_SEG_CAL      | 
              CHSW_WFMS,
              CONNECT);
          }
        }
        reg.setRegisterBus( regBus );
        hwc.usDelay().wait(reg.getTag((int)(LIN_VOLTAGE_DELAY * 1e6)).get()); 

        if (verbose & SWITCH_STATE_INFO) {
          std::stringstream msg;
          msg << "MeasureVoltage: before measure"
            << (isNoAtten ? " no atten" : " atten")
            << (rangeIdx == 0 ? " and pos range" : " and neg range");
          dcvUtil->displayAllRly(iPinsPerSlot, msg.str());
        }

        double thctlCalcMeas(0.0);

        if (dcvMode == verify) {
          double const thctlMvExpect(thctlMvExpects[tpIdx]);
          double const thctlMvLoLimit(thctlMvLoLimits[tpIdx]);
          double const thctlMvHiLimit(thctlMvHiLimits[tpIdx]);
          double const thctlCalcExpect(thctlCalcExpects[tpIdx]);
          double const thctlCalcLoLimit(thctlCalcLoLimits[tpIdx]);
          double const thctlCalcHiLimit(thctlCalcHiLimits[tpIdx]);
          std::stringstream thctlMvAttenDlogMsg;
          thctlMvAttenDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", THCTL MV raw atten " << (tpStr);
          std::stringstream thctlMvAttenDbgDlogMsg;
          thctlMvAttenDbgDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", THCTL MV raw atten dbg " << (tpStr);
          std::stringstream thctlMvNoAttenDlogMsg;
          thctlMvNoAttenDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", THCTL MV raw no atten " << (tpStr);
          std::stringstream thctlMvNoAttenDbgDlogMsg;
          thctlMvNoAttenDbgDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", THCTL MV raw no atten dbg " << (tpStr);
          std::stringstream thctlCalcDlogMsg;
          thctlCalcDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", THCTL MV " << (tpStr);

          // Chk/Cal/Vrf:
          // S5. WFMS MV for all channels (avg 256) and THCTL VM (apply THCTL cal)
          // S6. Repeat steps 4 to 5 for other set points <8.5V
          // S8. Repeat steps 4 to 6 for w/attenuator set points (>=8.5V).
          // use THCTL measure voltage;
          double thctlMeasSum(0.0);
          for (int idx(0); idx < thctlAvgCount; ++idx) {
            double vMeas(0.0);
            g_pmu->measure(slot, 1, &vMeas);
            if (TesterBusIf::isSimMode())
              vMeas = isNoAtten ? thctlCalcExpect  : thctlMvExpect; 
            thctlMeasSum += vMeas;
            if (verbose & AVG_DATA_SAMPLES) {
              logStatus = GenericDlog::DLog(
              /* testID   */ isNoAtten ? noAttenDlogId : attenDlogId, 
              /* slot     */ slot,
              /* chan     */ firstChan+1,
              /* value    */ vMeas,
              /* expected */ isNoAtten ? thctlCalcExpect  : thctlMvExpect,
              /* loLim    */ isNoAtten ? thctlCalcLoLimit : thctlMvLoLimit,
              /* hiLim    */ isNoAtten ? thctlCalcHiLimit : thctlMvHiLimit,
              /* scaling  */ DCV::DLOG_SCALE_AUTO,
              /* units    */ DCV::DLOG_UNIT_VOLT,
              /* comment  */ isNoAtten ? thctlMvNoAttenDbgDlogMsg.str().c_str() : thctlMvAttenDbgDlogMsg.str().c_str(),
              /* numDigits*/ DCV::DlogDefaultPrecision,
              /*          */ DCV::STDF_RATIO_LINEAR);
            }
          }
          double const thctlMeas(thctlMeasSum / thctlAvgCount);

          if (verbose & SUPPORT_INFO) {
            logStatus = GenericDlog::DLog(
              /* testID   */ isNoAtten ? noAttenDlogId : attenDlogId,
              /* slot     */ slot,
              /* chan     */ firstChan+1,
              /* value    */ thctlMeas,
              /* expected */ isNoAtten ? thctlCalcExpect  : thctlMvExpect,
              /* loLim    */ isNoAtten ? thctlCalcLoLimit : thctlMvLoLimit,
              /* hiLim    */ isNoAtten ? thctlCalcHiLimit : thctlMvHiLimit,
              /* scaling  */ DCV::DLOG_SCALE_AUTO,
              /* units    */ DCV::DLOG_UNIT_VOLT,
              /* comment  */ isNoAtten ? thctlMvNoAttenDlogMsg.str().c_str() : thctlMvAttenDlogMsg.str().c_str(),
              /* numDigits*/ DCV::DlogDefaultPrecision,
              /*          */ DCV::STDF_RATIO_LINEAR);
            status &= logStatus;
          }

          thctlCalcMeas = thctlMeas * centralCalCoeff[Core::InstrCal::COEFF_C1] + centralCalCoeff[Core::InstrCal::COEFF_C0];
#if 0
          std::cout.precision(5);
          std::cout << "thctlMeas=" << thctlMeas
            << ", attenDiv=" << centralCalCoeff[Core::InstrCal::COEFF_C1]
            << ", attenOffset=" << centralCalCoeff[Core::InstrCal::COEFF_C0]
            << ", thctlCalcMeas=" << thctlCalcMeas
            << std::endl;
#endif

          logStatus = GenericDlog::DLog(
            /* testID   */ calcDlogId,
            /* slot     */ slot,
            /* chan     */ firstChan+1,
            /* value    */ thctlCalcMeas,
            /* expected */ thctlCalcExpect,
            /* loLim    */ thctlCalcLoLimit,
            /* hiLim    */ thctlCalcHiLimit,
            /* scaling  */ DCV::DLOG_SCALE_AUTO,
            /* units    */ DCV::DLOG_UNIT_VOLT,
            /* comment  */ thctlCalcDlogMsg.str().c_str(),
            /* numDigits*/ DCV::DlogDefaultPrecision,
            /*          */ DCV::STDF_RATIO_LINEAR);
        }

        double const period(resolution*wfmsAvgCount);
        FloatM2D samplesM2D;
        if (dcvMode == checker || dcvMode == verify) {
          TMULevelStruct zeros(iPinsPerSlot.GetNumPins(), 0.0, 0.0, 0.0);
          TMU.SetupWaveformMeasure(pinsPerSlot, TMU_MEASURE_SE, zeros, zeros, period, resolution, TMU_WAVEFORM_REPETITIVE);
          TMU.Start(pinsPerSlot);
          TMU.Wait(pinsPerSlot);
        
          FloatS rate;
#if 0
          Cosmos::CpuTickTime sT4;
#endif
          TMU.ReadMeasureWaveform(pinsPerSlot, rate, samplesM2D, UTL_VOID);
#if 0
          Cosmos::CpuTickTime eT4;
          double d4(eT4.time(sT4));
          std::cout << "readWf: d4=" << d4 << std::endl;
#endif
        }

        std::map<int, double> wfDataMap;
        if (dcvMode == calibrate) {
#if 0
          Cosmos::CpuTickTime sT4B;
#endif
          dcvUtil->MeasureWaveform(
            iPinsPerSlot,
            0.0, // riseVol
            0.0, // riseVmid
            0.0, // riseVoh
            0.0, // fallVol
            0.0, // fallVmid
            0.0, // fallVoh
            period,
            resolution,
            invalidMeasure,
            1e6, // timeout 1 sec (= 1e6 usec)
            wfDataMap);
#if 0
          Cosmos::CpuTickTime eT4B;
          double d4B(eT4B.time(sT4B));
          std::cout << "readWf: d4B=" << d4B << std::endl;
#endif
        }
  
        int pinIdx(0);
        for (utl_IPinMLIter pinItr = iPinsPerSlot.Begin(); !pinItr.End(); ++pinItr, ++pinIdx, ++perSlotPinIdx) {
            int const chan(pinItr->GetBoardChannel());
            bool const isOddChan(!(chan % 2)); // user point of view: chan starts from 1
            PinM pinM(UTL_GetPinMFromPgid((*pinItr).GetPgid()));
            utl_IPinML iPin = UTL_GetInternalPinML(pinM);
          if (dcvMode == calibrate) {
            Cosmos::ConstArrayOfDouble const &inputVoltageCoeff(
              calData.wfmsInputVoltage.inputVoltage.getElement()[chan].getDArray());
            thctlCalcMeas = inputVoltageCoeff[tpIdx];
          }

          double wfmsAvgMeas(0.0);
          double wfmsAvgDiffMeas(0.0);
          if (dcvMode == checker || dcvMode == verify) {
            double wfmsMeasSum(0.0);
            double wfmsDiffMeasSum(0.0);
            for (int measIdx(0); measIdx < wfmsAvgCount; ++measIdx) {
              double wfmsMeas(samplesM2D[SITE_1][pinIdx][measIdx]);
              if (TesterBusIf::isSimMode())
                wfmsMeas = wfmsMvExpect;
              wfmsMeasSum += wfmsMeas;
              if (verbose & AVG_DATA_SAMPLES) {
                logStatus = GenericDlog::DLog(
                /* testID   */ wfmsDlogId,
                /* slot     */ slot,
                /* chan     */ chan+1,
                /* value    */ wfmsMeas,
                /* expected */ wfmsMvExpect,
                /* loLim    */ wfmsMvLoLimit,
                /* hiLim    */ wfmsMvHiLimit,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_VOLT,
                /* comment  */ wfmsMvDbgDlogMsg.str().c_str(),
                /* numDigits*/ DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);
              }
              if (isOddChan && dcvMode == verify) {
                double wfmsDiffMeas(samplesM2D[SITE_1][pinIdx][measIdx] - samplesM2D[SITE_1][pinIdx+1][measIdx]);
                if (TesterBusIf::isSimMode())
                  wfmsDiffMeas = wfmsMvExpect;
                wfmsDiffMeasSum += wfmsDiffMeas;
              }
            }
            wfmsAvgMeas = wfmsMeasSum / wfmsAvgCount;
            
            if (isOddChan) {
              wfmsAvgDiffMeas = wfmsDiffMeasSum / wfmsAvgCount;
            }
          } else if (dcvMode == calibrate) {
            wfmsAvgMeas = wfDataMap[chan];
            if (TesterBusIf::isSimMode())
              wfmsAvgMeas = wfmsMvExpect;
          }

          logStatus = GenericDlog::DLog(
            /* testID   */ wfmsDlogId,
            /* slot     */ slot,
            /* chan     */ chan+1,
            /* value    */ wfmsAvgMeas,
            /* expected */ wfmsMvExpect,
            /* loLim    */ wfmsMvLoLimit,
            /* hiLim    */ wfmsMvHiLimit,
            /* scaling  */ DCV::DLOG_SCALE_AUTO,
            /* units    */ DCV::DLOG_UNIT_VOLT,
            /* comment  */ wfmsMvDlogMsg.str().c_str(),
            /* numDigits*/ DCV::DlogDefaultPrecision,
            /*          */ DCV::STDF_RATIO_LINEAR);

          status &= logStatus;
          if (dcvMode == calibrate) {

#if 0
            std::cout << "slot = " << slot
              << ", chan=" << (chan+1)
              << ", loLimit=" << wfmsMvLoLimit
              << ", meas=" << wfmsAvgMeas
              << ", expect=" << wfmsMvExpect
              << ", hiLimit=" << wfmsMvHiLimit
              << std::endl;
#endif

              int const dataIdx(baseIdx + perSlotPinIdx);
              /* mapping tpIdx to testPoints and secIdx
                 tpIdx  testPoints  secIdx
                 -----  ----------  ----------------------
                 0      tp1         0
                 1      tp2         0, 1
                 2      tp3            1, 2
                 3      tp4               2, 3
                 4      tp5                  3, 4
                 5      tp6                     4, 5   
                 6      tp7                        5, 6
                 7      tp8                           6, 7
                 8      tp9                              7
              */
              int secIdx(0);
              if (tpIdx == 0 || (tpIdx + 1) == numTestPoints) { // begin and end test points
                secIdx = (tpIdx == 0) ? tpIdx : (tpIdx - 1);
                pinInfoStatusData1D[secIdx][dataIdx].slot = slot;
                pinInfoStatusData1D[secIdx][dataIdx].chNum = chan;
                pinInfoStatusData1D[secIdx][dataIdx].expect1D.push_back(thctlCalcMeas - WFMS_ADDER);
                pinInfoStatusData1D[secIdx][dataIdx].meas1D.push_back(wfmsAvgMeas - WFMS_ADDER);
                pinInfoStatusData1D[secIdx][dataIdx].isPass &= logStatus; 
#if 0 
              std::cout << "secIdx=" << secIdx
                << ", expect=" << (thctlCalcMeas - WFMS_ADDER)
                << ", meas=" << (wfmsAvgMeas - WFMS_ADDER)
                << ", isPass=" << logStatus
                << std::endl;
#endif

              } else { // other test points
                secIdx = tpIdx - 1;
                pinInfoStatusData1D[secIdx][dataIdx].slot = slot;
                pinInfoStatusData1D[secIdx][dataIdx].chNum = chan;
                pinInfoStatusData1D[secIdx][dataIdx].expect1D.push_back(thctlCalcMeas - WFMS_ADDER);
                pinInfoStatusData1D[secIdx][dataIdx].meas1D.push_back(wfmsAvgMeas - WFMS_ADDER);
                pinInfoStatusData1D[secIdx][dataIdx].isPass &= logStatus;
#if 0 
              std::cout << "secIdx=" << secIdx
                << ", expect=" << (thctlCalcMeas - WFMS_ADDER)
                << ", meas=" << (wfmsAvgMeas - WFMS_ADDER)
                << ", isPass=" << logStatus
                << std::endl;
#endif
                secIdx = tpIdx;
                pinInfoStatusData1D[secIdx][dataIdx].slot = slot;
                pinInfoStatusData1D[secIdx][dataIdx].chNum = chan;
                pinInfoStatusData1D[secIdx][dataIdx].expect1D.push_back(thctlCalcMeas - WFMS_ADDER);
                pinInfoStatusData1D[secIdx][dataIdx].meas1D.push_back(wfmsAvgMeas - WFMS_ADDER);
                pinInfoStatusData1D[secIdx][dataIdx].isPass &= logStatus;
#if 0 
              std::cout << "secIdx=" << secIdx
                << ", expect=" << (thctlCalcMeas - WFMS_ADDER)
                << ", meas=" << (wfmsAvgMeas - WFMS_ADDER)
                << ", isPass=" << logStatus
                << std::endl;
#endif
              }

#if 0
              std::cout.precision(5);
              std::cout << "Data, slot=" << slot
                << ", chan=" << (chan+1)
                << ", slot=" << slot
                << ", baseIdx=" << baseIdx
                << ", numPinsPerSlot=" << numPinsPerSlot
                << ", perSlotPinIdx=" << perSlotPinIdx
                << ", dataIdx=" << dataIdx
                << ", wfmsAvgMeas=" << wfmsAvgMeas
                << ", WFMS_ADDER=" << WFMS_ADDER
                << ", expect=" << (thctlCalcMeas - WFMS_ADDER)
                << ", meas=" << (wfmsAvgMeas - WFMS_ADDER)
                << ", logStaus=" << logStatus
                << std::endl;
#endif
            }

            if (dcvMode == verify) {
              double const wfmsAvgErrExpect(wfmsAvgErrExpects[tpIdx]);
              double const wfmsAvgErrLoLimit(wfmsAvgErrLoLimits[tpIdx]);
              double const wfmsAvgErrHiLimit(wfmsAvgErrHiLimits[tpIdx]);
              double const wfmsMinMaxErrExpect(wfmsMinMaxErrExpects[tpIdx]);
              double const wfmsMinMaxErrLoLimit(wfmsMinMaxErrLoLimits[tpIdx]);
              double const wfmsMinMaxErrHiLimit(wfmsMinMaxErrHiLimits[tpIdx]);
              double const wfmsSdevErrExpect(wfmsSdevErrExpects[tpIdx]);
              double const wfmsSdevErrLoLimit(wfmsSdevErrLoLimits[tpIdx]);
              double const wfmsSdevErrHiLimit(wfmsSdevErrHiLimits[tpIdx]);
              double const wfmsRangeErrExpect(wfmsMinMaxErrExpect);
              double const wfmsRangeErrLoLimit(wfmsMinMaxErrLoLimit * 2);
              double const wfmsRangeErrHiLimit(wfmsMinMaxErrHiLimit * 2);
              double const wfmsAvgDiffExpect(wfmsAvgDiffExpects[tpIdx]);
              double const wfmsAvgDiffLoLimit(wfmsAvgDiffLoLimits[tpIdx]);
              double const wfmsAvgDiffHiLimit(wfmsAvgDiffHiLimits[tpIdx]);
              double const wfmsMinMaxDiffExpect(wfmsMinMaxDiffExpects[tpIdx]);
              double const wfmsMinMaxDiffLoLimit(wfmsMinMaxDiffLoLimits[tpIdx]);
              double const wfmsMinMaxDiffHiLimit(wfmsMinMaxDiffHiLimits[tpIdx]);
              double const wfmsSdevDiffExpect(wfmsSdevDiffExpects[tpIdx]);
              double const wfmsSdevDiffLoLimit(wfmsSdevDiffLoLimits[tpIdx]);
              double const wfmsSdevDiffHiLimit(wfmsSdevDiffHiLimits[tpIdx]);

              std::stringstream wfmsAvgErrDlogMsg;
              wfmsAvgErrDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", avg error " << (tpStr);
              std::stringstream wfmsMinErrDlogMsg;
              wfmsMinErrDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", min error " << (tpStr);
              std::stringstream wfmsMaxErrDlogMsg;
              wfmsMaxErrDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", max error " << (tpStr);
              std::stringstream wfmsSdevErrDlogMsg;
              wfmsSdevErrDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", error sdev " << (tpStr);
              std::stringstream wfmsRangeErrDlogMsg;
              wfmsRangeErrDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", error range " << (tpStr);
              std::stringstream wfmsAvgDiffDlogMsg;
              wfmsAvgDiffDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", avg diff offset " << (tpStr);
              std::stringstream wfmsMinDiffDlogMsg;
              wfmsMinDiffDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", min diff offset " << (tpStr);
              std::stringstream wfmsMaxDiffDlogMsg;
              wfmsMaxDiffDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", max diff offset " << (tpStr);
              std::stringstream wfmsSdevDiffDlogMsg;
              wfmsSdevDiffDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", diff offset sdev " << (tpStr);

              // calculate avg, min, max, calculate standard deviation
              bool isFirstMeas(true);
              double wfmsMinMeas(0.0);
              double wfmsMaxMeas(0.0);
              double varianceSum(0.0);
              double wfmsMinDiffMeas(0.0);
              double wfmsMaxDiffMeas(0.0);
              double varianceDiffSum(0.0);
              for (int measIdx(0); measIdx < wfmsAvgCount; ++measIdx) {
                double wfmsMeas(samplesM2D[SITE_1][pinIdx][measIdx]);
                if (TesterBusIf::isSimMode())
                  wfmsMeas = wfmsMvExpect;
                double wfmsDiffMeas(0.0);
                if (isOddChan) {
                  wfmsDiffMeas = samplesM2D[SITE_1][pinIdx][measIdx] - samplesM2D[SITE_1][pinIdx+1][measIdx];
                  if (TesterBusIf::isSimMode())
                    wfmsDiffMeas = wfmsMvExpect;
                }
                if (isFirstMeas) {
                  wfmsMinMeas = wfmsMeas;
                  wfmsMaxMeas = wfmsMeas;
                  if (isOddChan) {
                    wfmsMinDiffMeas = wfmsDiffMeas;
                    wfmsMaxDiffMeas = wfmsDiffMeas;
                  }
                  isFirstMeas = false;
                } else {
                  if (wfmsMeas < wfmsMinMeas)
                    wfmsMinMeas = wfmsMeas;
                  if (wfmsMaxMeas < wfmsMeas)
                    wfmsMaxMeas = wfmsMeas;
                  if (isOddChan) {
                    if (wfmsDiffMeas < wfmsMinDiffMeas)
                      wfmsMinDiffMeas = wfmsDiffMeas;
                    if (wfmsMaxDiffMeas < wfmsDiffMeas)
                      wfmsMaxDiffMeas = wfmsDiffMeas;
                  }
                }
                double const diffVal(wfmsMeas - wfmsAvgMeas);
                varianceSum += diffVal * diffVal;
                if (isOddChan) {
                  double const diffPairDiffVal(wfmsDiffMeas - wfmsAvgDiffMeas);
                  varianceDiffSum += diffPairDiffVal * diffPairDiffVal;
                }
              }
              double wfmsAvgErr(wfmsAvgMeas - thctlCalcMeas);
              double wfmsMinErr(wfmsMinMeas - thctlCalcMeas);
              double wfmsMaxErr(wfmsMaxMeas - thctlCalcMeas);
              // Sample Standard Deviation (N-1)
              double const variance(varianceSum / (wfmsAvgCount-1));
              double wfmsSdevErr(sqrt(variance));
              if (TesterBusIf::isSimMode()) {
                wfmsAvgErr = wfmsAvgErrExpect;
                wfmsMinErr = wfmsMinMaxErrExpect;
                wfmsMaxErr = wfmsMinMaxErrExpect;
                wfmsSdevErr = wfmsSdevErrExpect;
              }
              double const wfmsRangeErr(wfmsMaxErr - wfmsMinErr);

              logStatus = GenericDlog::DLog(
                /* testID   */ avgErrDlogId,
                /* slot     */ slot,
                /* chan     */ chan+1,
                /* value    */ wfmsAvgErr,
                /* expected */ wfmsAvgErrExpect,
                /* loLim    */ wfmsAvgErrLoLimit,
                /* hiLim    */ wfmsAvgErrHiLimit,
                /* scaling  */ DCV::DLOG_SCALE_AUTO,
                /* units    */ DCV::DLOG_UNIT_VOLT,
                /* comment  */ wfmsAvgErrDlogMsg.str().c_str(),
                /* numDigits*/ DCV::DlogDefaultPrecision,
                /*          */ DCV::STDF_RATIO_LINEAR);

              if (verbose & SUPPORT_INFO)
                logStatus = GenericDlog::DLog(
                  /* testID   */ minErrDlogId,
                  /* slot     */ slot,
                  /* chan     */ chan+1,
                  /* value    */ wfmsMinErr,
                  /* expected */ wfmsMinMaxErrExpect,
                  /* loLim    */ wfmsMinMaxErrLoLimit,
                  /* hiLim    */ wfmsMinMaxErrHiLimit,
                  /* scaling  */ DCV::DLOG_SCALE_AUTO,
                  /* units    */ DCV::DLOG_UNIT_VOLT,
                  /* comment  */ wfmsMinErrDlogMsg.str().c_str(),
                  /* numDigits*/ DCV::DlogDefaultPrecision,
                  /*          */ DCV::STDF_RATIO_LINEAR);

              if (verbose & SUPPORT_INFO)
                logStatus = GenericDlog::DLog(
                  /* testID   */ maxErrDlogId,
                  /* slot     */ slot,
                  /* chan     */ chan+1,
                  /* value    */ wfmsMaxErr,
                  /* expected */ wfmsMinMaxErrExpect,
                  /* loLim    */ wfmsMinMaxErrLoLimit,
                  /* hiLim    */ wfmsMinMaxErrHiLimit,
                  /* scaling  */ DCV::DLOG_SCALE_AUTO,
                  /* units    */ DCV::DLOG_UNIT_VOLT,
                  /* comment  */ wfmsMaxErrDlogMsg.str().c_str(),
                  /* numDigits*/ DCV::DlogDefaultPrecision,
                  /*          */ DCV::STDF_RATIO_LINEAR);

              if (verbose & SUPPORT_INFO)
                logStatus = GenericDlog::DLog(
                  /* testID   */ sdevErrDlogId,
                  /* slot     */ slot,
                  /* chan     */ chan+1,
                  /* value    */ wfmsSdevErr,
                  /* expected */ wfmsSdevErrExpect,
                  /* loLim    */ wfmsSdevErrLoLimit,
                  /* hiLim    */ wfmsSdevErrHiLimit,
                  /* scaling  */ DCV::DLOG_SCALE_AUTO,
                  /* units    */ DCV::DLOG_UNIT_VOLT,
                  /* comment  */ wfmsSdevErrDlogMsg.str().c_str(),
                  /* numDigits*/ DCV::DlogDefaultPrecision,
                  /*          */ DCV::STDF_RATIO_LINEAR);

              if (verbose & SUPPORT_INFO)
                logStatus = GenericDlog::DLog(
                  /* testID   */ rangeErrDlogId,
                  /* slot     */ slot,
                  /* chan     */ chan+1,
                  /* value    */ wfmsRangeErr,
                  /* expected */ wfmsRangeErrExpect,
                  /* loLim    */ wfmsRangeErrLoLimit,
                  /* hiLim    */ wfmsRangeErrHiLimit,
                  /* scaling  */ DCV::DLOG_SCALE_AUTO,
                  /* units    */ DCV::DLOG_UNIT_VOLT,
                  /* comment  */ wfmsRangeErrDlogMsg.str().c_str(),
                  /* numDigits*/ DCV::DlogDefaultPrecision,
                  /*          */ DCV::STDF_RATIO_LINEAR);

              if (isOddChan) {
                double wfmsAvgDiff(wfmsAvgDiffMeas);
                double wfmsMinDiff(wfmsMinDiffMeas);
                double wfmsMaxDiff(wfmsMaxDiffMeas);
                // Sample Standard Deviation (N-1)
                double const varianceDiff(varianceDiffSum / (wfmsAvgCount-1));
                double wfmsSdevDiff(sqrt(varianceDiff));
                if (TesterBusIf::isSimMode()) {
                  wfmsAvgDiff  = wfmsAvgDiffExpect;
                  wfmsMinDiff  = wfmsMinMaxDiffExpect;
                  wfmsMaxDiff  = wfmsMinMaxDiffExpect;
                  wfmsSdevDiff = wfmsSdevDiffExpect;
                }

                logStatus = GenericDlog::DLog(
                  /* testID   */ avgDiffDlogId,
                  /* slot     */ slot,
                  /* chan     */ chan+1,
                  /* value    */ wfmsAvgDiff,
                  /* expected */ wfmsAvgDiffExpect,
                  /* loLim    */ wfmsAvgDiffLoLimit,
                  /* hiLim    */ wfmsAvgDiffHiLimit,
                  /* scaling  */ DCV::DLOG_SCALE_AUTO,
                  /* units    */ DCV::DLOG_UNIT_VOLT,
                  /* comment  */ wfmsAvgDiffDlogMsg.str().c_str(),
                  /* numDigits*/ DCV::DlogDefaultPrecision,
                  /*          */ DCV::STDF_RATIO_LINEAR);

                if (verbose & SUPPORT_INFO)
                  logStatus = GenericDlog::DLog(
                    /* testID   */ minDiffDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan+1,
                    /* value    */ wfmsMinDiff,
                    /* expected */ wfmsMinMaxDiffExpect,
                    /* loLim    */ wfmsMinMaxDiffLoLimit,
                    /* hiLim    */ wfmsMinMaxDiffHiLimit,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ wfmsMinDiffDlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);

                if (verbose & SUPPORT_INFO)
                  logStatus = GenericDlog::DLog(
                    /* testID   */ maxDiffDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan+1,
                    /* value    */ wfmsMaxDiff,
                    /* expected */ wfmsMinMaxDiffExpect,
                    /* loLim    */ wfmsMinMaxDiffLoLimit,
                    /* hiLim    */ wfmsMinMaxDiffHiLimit,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ wfmsMaxDiffDlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);

                if (verbose & SUPPORT_INFO)
                  logStatus = GenericDlog::DLog(
                    /* testID   */ sdevDiffDlogId,
                    /* slot     */ slot,
                    /* chan     */ chan+1,
                    /* value    */ wfmsSdevDiff,
                    /* expected */ wfmsSdevDiffExpect,
                    /* loLim    */ wfmsSdevDiffLoLimit,
                    /* hiLim    */ wfmsSdevDiffHiLimit,
                    /* scaling  */ DCV::DLOG_SCALE_AUTO,
                    /* units    */ DCV::DLOG_UNIT_VOLT,
                    /* comment  */ wfmsSdevDiffDlogMsg.str().c_str(),
                    /* numDigits*/ DCV::DlogDefaultPrecision,
                    /*          */ DCV::STDF_RATIO_LINEAR);
              } // if (isOddChan)
            } // if (dcvMode == verify)
          } // for (utl_IPinMLIter pinItr

          // Chk/Cal/Vrf:
          // Clean up:
          // S8. open photo relays (HV_Term, HV_Term_500, HV_TERM_10NF,CAL, SEG_CAL, CAL_HF) also in THCTL (K47 MLF_BLF,
          //     K5 MHF_BHF) (wait 0.65ms before step 10).
          // S9. open K_DC, K_AC, BHF, and BLF (wait 0.65ms before exiting).

        if (dcvMode == calibrate) {
          // per channel and segment
          dcvUtil->connectPhotoRly(iPinsPerSlot, CHSW_WFMS, DISCONNECT);
        } else {
          if (isNoAtten) {
            // Connect the slot to system cal bus and no attenuator
            // per channel and segment
            dcvUtil->connectPhotoRly(iPinsPerSlot,
              CHSW_CAL      | 
              CALSW_SEG_CAL | 
              CHSW_WFMS,
              DISCONNECT);
            // per board
            dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
              CALSW_CAL_HF,
              DISCONNECT);
          } else {
            // Connect the slot to system cal bus and switch in attenuator
            // per channel and segment
            dcvUtil->connectPhotoRly(iPinsPerSlot,
              CHSW_CAL           | 
              CALSW_SEG_CAL      | 
              CHSW_WFMS,
              DISCONNECT);
            // per board
            dcvUtil->connectPerBoardPhotoRly(perBoardFirstSegRsrcMap[slot],
              CALSW_ATTEN_HF     |
              CALSW_CAL_ATTEN_HS |
              CALSW_CAL_ATTEN_ENA,
              DISCONNECT);
          }
        }

        if (dcvMode == checker || dcvMode == verify)
          DIGITAL.SetVil(pinsPerSlot, 0.0);
        else
          dcvUtil->SetVil(iPinsPerSlot, 0.0);
      } // for (int tpIdx

      // Chk/Cal/Vrf:
      // Clean up:
      // S8. open photo relays (HV_Term, HV_Term_500, HV_TERM_10NF,CAL, SEG_CAL, CAL_HF) also in THCTL (K47 MLF_BLF,
      //     K5 MHF_BHF) (wait 0.65ms before step 10).
      // S9. open K_DC, K_AC, BHF, and BLF (wait 0.65ms before exiting).
      dcvUtil->connectPhotoRly(iPinsPerSlot,
        CHSW_HV_TERM     |
        CHSW_HV_TERM_500 |
        CHSW_HV_TERM_10NF,
        DISCONNECT);
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

      if (dcvMode == checker) {
        dcvUtil->connectMechaRly(iPinsPerSlot, 
          CHSW_K_DC | CHSW_K_AC,
          DISCONNECT);
      } else if (dcvMode == verify) {
        dcvUtil->connectPhotoRly(iPinsPerSlot, 
          CALBUS_BLF,
          DISCONNECT);
        reg.setRegisterBus( regBus );
        hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

        dcvUtil->connectMechaRly(iPinsPerSlot, 
          CHSW_K_AC    |
          CHSW_K_DC    |
          CALBUS_BHF,
          DISCONNECT);
      }
      reg.setRegisterBus( regBus );
      hwc.usDelay().wait(reg.getTag((int)(GENERIC_SWITCH_DELAY * 1e6)).get());

      if (dcvMode == verify) {
        g_pmu->gate_off(slot, 1);
        g_pmu->open_relay_cal_bus(slot, 1);
      }
      baseIdx += numPinsPerSlot;
    } // for (slotItr = slotPinGrpBySlotMap.begin

    if (dcvMode == verify)
      g_pmu->init(thcSlotNum);
  } // for (cageItr = cagePinGrpBy1Map

  // Cal:
  // S7. Do linear regression of cal'ed THCTL vs WFMS measurements, extract per pin Gain & Offset, and write
  //     to WF_VCAL_GAIN (14-bit unsigned, 1=2000H) and WF_VCAL_OFFSET (14-bit 2's compl, LSB=1.77mV).
  //     ADC applies Vcal'ed=Vadc*gain+offset.
  // save the cal value
  if (dcvMode == calibrate) {
    std::set<int> calDataSlots;
    for (int secIdx(0); secIdx < AT1x::MAX_ADC_SECTIONS; ++secIdx) {
      int const offsetDlogId(10 + secIdx * 100);
      int const gainDlogId(offsetDlogId + 10);
      std::stringstream offsetDlogMsg;
      offsetDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Section " << secIdx << ", Vcal offset";
      std::stringstream gainDlogMsg;
      gainDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Section " << secIdx << ", Vcal gain";

      //iterate through each pin stored in vector 
      for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D[secIdx].begin(); it != pinInfoStatusData1D[secIdx].end(); ++it) {
#if 0
        std::cout << "slot=" << (*it).slot
          << ", chan=" << ((*it).chNum+1)
          << ", isPass=" << (*it).isPass
          << std::endl;
#endif
        if (!(*it).meas1D.empty() && (*it).isPass) { //if pin passed then calculate coefficients 
          Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument((*it).slot));
          AT1x::AT1xCalData &calData(AT1x::AT1xCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
          double gain(1.0);
          double offset(0.0);
          // compute gain and offset using the linear regression
          if( !ComputeLinearRegression((*it).meas1D, (*it).expect1D, gain, offset) )
            return false;

#if 0
          std::cout.precision(5);
          std::cout << "slot=" << (*it).slot
            << ", chan=" << ((*it).chNum+1)
            << ", isPass=" << (*it).isPass
            << ", offset=" << offset
            << ", gain=" << gain
            << std::endl;
#endif

          bool offsetLogStatus = GenericDlog::DLog(
            /* testID   */ offsetDlogId,
            /* slot     */ (*it).slot,
            /* chan     */ ((*it).chNum+1),
            /* value    */ offset,
            /* expected */ offsetExpect,
            /* loLim    */ offsetLoLimit,
            /* hiLim    */ offsetHiLimit,
            /* scaling  */ DCV::DLOG_SCALE_AUTO,
            /* units    */ DCV::DLOG_UNIT_VOLT,
            /* comment  */ offsetDlogMsg.str().c_str(),
            /* numDigits*/ DCV::DlogDefaultPrecision,
            /*          */ DCV::STDF_RATIO_LINEAR);

          bool gainLogStatus = GenericDlog::DLog(
            /* testID   */ gainDlogId,
            /* slot     */ (*it).slot,
            /* chan     */ ((*it).chNum+1),
            /* value    */ gain,
            /* expected */ gainExpect,
            /* loLim    */ gainLoLimit,
            /* hiLim    */ gainHiLimit,
            /* scaling  */ DCV::DLOG_SCALE_AUTO,
            /* units    */ DCV::DLOG_UNIT_NONE,
            /* comment  */ gainDlogMsg.str().c_str(),
            /* numDigits*/ DCV::DlogDefaultPrecision,
            /*          */ DCV::STDF_RATIO_LINEAR);

          if (offsetLogStatus && gainLogStatus) {
            std::vector<double> coeffs1D;
            coeffs1D.push_back(offset);
            coeffs1D.push_back(gain);
            coeffs1D.push_back(0.0); // COEFF_C2 - not used
            coeffs1D.push_back(0.0); // COEFF_C3 - not used
            Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
            calData.wfms.mv.accessElement()[secIdx][(*it).chNum].setDArray(coeffs);
            calDataSlots.insert((*it).slot);

#if 0
            Cosmos::ConstArrayOfDouble const &mvCoeff(calData.wfms.mv.getElement()[secIdx][(*it).chNum].getDArray());
            std::cout << "MV Cal: chan=" << ((*it).chNum+1) << ", mvOffset=" << mvCoeff[Core::InstrCal::COEFF_C0] << ", mvGain=" << mvCoeff[Core::InstrCal::COEFF_C1] << ", mvC2=" << mvCoeff[Core::InstrCal::COEFF_C2] << ", mvC3=" << mvCoeff[Core::InstrCal::COEFF_C3] << std::endl;
#endif
          }
        } // if (!(*it).meas1D.empty()
      } // for (std::vector
    } // for (int secIdx(0)

    // write new real cal to hardware
    for (std::set<int>::iterator slotItr(calDataSlots.begin()); slotItr != calDataSlots.end(); ++slotItr) {
      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(*slotItr));
      AT1x::AT1xCalData &calData(AT1x::AT1xCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
      Core::HWContext &hwc(Core::HWContext::getCurrentThreadHWContext());
      LTXC::Core::Resource myRsrcsToTest(calData.wfms.mv.getManagedRsrcs());
      LTXC::Core::HWContext::ResourcePusher pushit(hwc,myRsrcsToTest);
      calData.wfms.mv.writeDataToHw(hwc);
    }
  } // if (dcvMode == calibrate)

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().disableLog();

  return status;
}

/* *************************************************************************
     Implementation of class member functions
 *****************************************************************************
******************************************************************************
WFMS MV for check/calibration/verify:
Chk:
Use ch1 LIN Vlow to check WFMS MV functionality for all channels.
0. Connect all ch K_AC and all ch K_DC (wait 0.65ms before step 1)
1. Connect ch1 LIN to cal node for all channels (ch1 HV_Term, ch1 HV_Term_500, CAL, SEG_CAL)
2. Connect all channel WFMS to cal node (WFMS) (wait 0.65ms before step 5)
3. Set SLMS FV=10mV for positive range (wait 6ms before step 5). This is needed for the attenuator to work.
4. Set ch1 LIN Vlow=0V and Force Vlow (wait 1ms before step 5).
5. WFMS MV for all channels
6. Repeat steps 4 to 5 for 14V and 27V
Clean up:
7. open photo relays  (HV_Term, HV_Term_500, CAL, SEG_CAL) (wait 0.65ms before step 8).
8. open K_DC and K_AC (mechanical relays) (wait 0.65ms before exiting).
------------------------------------------------------------------------------
Cal:
Use ch1 LIN Vlow to verify WFMS MV for all channels in parallel. THCTL measures the voltage
w/o attenuator for voltages <8.5V and w/attenuator for voltages >=8.5V.
0. Connect all ch K_AC, all ch K_DC, BHF, and BLF (wait 0.65ms before step 1)
1. Connect ch1 LIN to cal node for all channels no attenuator (ch1 HV_Term, ch1 HV_Term_500,
   HV_TERM_10NF, CAL, SEG_CAL, CAL_HF) and THCTL VM (K47 MLF_BLF, K5 MHF_BHF) (wait 0.65ms before step 5).
2. Connect all channel WFMS (wait 0.65ms before step 5).
3. Set SLMS FV=10mV for positive range (wait 6ms before step 5). This is needed for the attenuator to work.
4. Set cal'ed ch1 LIN Vlow=0V and Force Vlow (wait 1ms before step 5).
5. WFMS MV for all channels (avg 256) and THCTL VM (apply THCTL cal)
6. Repeat steps 4 to 5 for other set points <8.5V
7. connect attenuator (CAL_HF off)(CAL_ATTEN_ENA, ATTEN_HF on) (wait 0.65ms before step 5).
8. Repeat steps 4 to 6 for w/attenuator set points (>=8.5V).
7. Do linear regression of cal'ed THCTL vs WFMS measurements, extract per pin Gain & Offset, and write
   to WF_VCAL_GAIN (14-bit unsigned, 1=2000H) and WF_VCAL_OFFSET (14-bit 2's compl, LSB=1.77mV).
   ADC applies Vcal'ed=Vadc*gain+offset.
Clean up:
8. open photo relays (HV_Term, HV_Term_500, HV_TERM_10NF,CAL, SEG_CAL, CAL_HF) also in THCTL (K47 MLF_BLF,
   K5 MHF_BHF) (wait 0.65ms before step 10).
9. open K_DC, K_AC, BHF, and BLF (wait 0.65ms before exiting).
------------------------------------------------------------------------------
Vrf:
Use ch1 LIN Vlow to verify WFMS MV for all channels in parallel. 
0. Connect all ch K_AC, all ch K_DC, BHF, and BLF (wait 0.65ms before step 1)
1. Connect ch1 LIN to cal node for all channels no attenuator (ch1 HV_Term, ch1 HV_Term_500,
   HV_TERM_10NF, CAL, SEG_CAL, CAL_HF) and THCTL VM (K47 MLF_BLF, K5 MHF_BHF) (wait 0.65ms before step 5).
2. Connect all channel WFMS (wait 0.65ms before step 5).
3. Set SLMS FV=10mV for positive range (wait 6ms before step 5).  This is needed for the attenuator to work.
4. Set ch1 LIN Vlow=0V and Force Vlow (wait 1ms before step 5).
5. WFMS MV for all channels (256 measurements), calculate WFMS error (WFMS - THCTL),
   log avg, max, min, and stdev.  In verbose mode, log all data points.
6. Repeat steps 4 to 5 for other set points <8.5V
7. connect attenuator (CAL_HF off)(CAL_ATTEN_ENA, ATTEN_HF on) (wait 0.65ms)
8. Repeat steps 4 to 6 for w/attenuator set points (>=8.5V).
Clean up:
9. open photo relays (HV_Term, HV_Term_500, HV_TERM_10NF,CAL, SEG_CAL, CAL_HF) also in THCTL (K47 MLF_BLF,
   K5 MHF_BHF) (wait 0.65ms before step 10).
10. open K_DC, K_AC, BHF, and BLF (wait 0.65ms before exiting).

LTXC::DCVAPI::DiagStatus AT1x_MeasureVoltage::Execute(const utl_IPinML& iPins)
returns DiagStatus
input : full pin list
*******************************************************************************/
LTXC::DCVAPI::DiagStatus AT1x_MeasureVoltage::Execute(const utl_IPinML& iPins)
{
#if 0
  Cosmos::CpuTickTime sT1;
#endif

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

  const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
  for (Core::SlotRsrcIter slotItr(groupRsrc); !slotItr.atEnd(); ++slotItr) {
    Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
    int slotNum(slotItr.getSlotId());
    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slotNum));
    AT1x::AT1xCalData &calData(AT1x::AT1xCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));

    switch (dcvMode) {
    case calibrate: {
      // use real cal for FV and LIN
      LTXC::Core::Resource myRsrcsToTest(calData.ppmu.fv.getManagedRsrcs()); 
      LTXC::Core::HWContext::ResourcePusher pushit(hwc, myRsrcsToTest);
       calData.ppmu.fv.writeDataToHw(hwc);

       LTXC::Core::Resource myRsrcsToTest1(calData.linVTerm.vterm.getManagedRsrcs()); 
      LTXC::Core::HWContext::ResourcePusher pushit1(hwc, myRsrcsToTest1);
       calData.linVTerm.vterm.writeDataToHw(hwc);

      // use default cal for MV
      LTXC::Core::Resource myRsrcsToTest2(calData.wfms.mv.getManagedRsrcs()); 
      LTXC::Core::HWContext::ResourcePusher pushit2(hwc, myRsrcsToTest2);
       calData.wfms.mv.writeDefaultsToHw(hwc);
      break;
    }
    default:
      break;
    }
  }  // for SlotItr

  GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  runtest(iPins, dcvMode);   // pass the full pin list

#if 0
  Cosmos::CpuTickTime eT1;
  double d1(eT1.time(sT1));
  std::cout << "AT1x_MeasureVoltage::Execute: d1=" << d1 << std::endl;
#endif
	
  // Return status does not really matter:  the DCV datalogger controls the
  // status displayed in the diag summary, and stored in the PDB.
  return DCVAPI::DIAGSTATUS_PASS;
}

void AT1x_MeasureVoltage::TaskCleanup(const utl_IPinML& iPins)
{
  PinML pins(UTL_GetPinMLFromPgid(iPins.GetPgid()));
  DIGITAL.SetVil(pins, 0.0);
  AT1xDcvUtil::getInstance()->disconnectAll(iPins);
}
