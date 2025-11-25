
/*************************************************************************
* (c) Copyright 2018-2019, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
*************************************************************************/
//////////////////////////////////////////////////////////////////////////
//
// Module: SD_PpmuRrefVlow.cpp
//
// Purpose: 
//
// History:
//          10/14/2018 Anthony Thongkham  Rev. 1.0  Created
//
//////////////////////////////////////////////////////////////////////////
#include <math.h>
#include <algorithm>
#include <SYSTEMDiag.h>  //for UTL_SYSTEMDIAG access
#include "PinSupport.h"
#include "support_lib/hsix/cal_data/HSI1xCalData.h"
#include "libdiags/polyFitCal/polyFitCal.h"
#include "dev/PinGroupFilter.h"
#include "instrument_generic/generic/Instrument.h" // LTXC::Core::Resource::Instrument
#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "UnisonDiag.h"

#include "check/SD1_Check_TestID_Registry.h"  // for SD1_ck_Registry
#include "instrument_generic/generic/Instrument.h" // for Instrument
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"        // for SlotRsrcIter
#include "testerbus/resource/RsrcItemIter.h"
#include "core/testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "testerbus/manager/ThreadInfo.h"
#include "XDB/Phoenix/derived/registers/PHX_HSI2x.h"
#include "DcvPmu.h"
#include "UnisonDlog.h"
#include "UTLDelayManager.h"

#include "config/phx_hsi1x/SV3D_RegDefinition.h"
#include "common/SD1_DiagUtil.h"
#include "common/SD_PpmuUtil.h"
#include "SD_PpmuRrefVlow.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::PHX_HSI2x::SEG1::HS2;

SD_PpmuRrefVlow::SD_PpmuRrefVlow()
{
}

double SD_PpmuRrefVlow::readMeasure(Core::HWContext & hwc, double measExpect, int adcAvgCount)
{
  Core::Resource rsrc(hwc.getResource());
  Core::Register &reg(hwc.getRegister());
  reg.setResource(rsrc);

  // setup for measure voltage
  reg.write(PMU_CFG, (PMU_CFG_MVMI_WE | 0));
  // set measure samples
  reg.write(ADC_CSR, (ADC_CSR_SMPL_WE | ((adcAvgCount - 1) << ADC_CSR_SMPL_OFFSET)));
  // reset the measure register
  reg.write(ADC_ACCUM, (ADC_ACCUM_TRIGGERED | ADC_ACCUM_ADC_READ_WE));

  // Chk5. Set Aux Monitor for each PMU chip to measure the EF and ES ports by setting SEL_AUX_MON_P
  //    and SEL_AUX_MON_N to 6 (reg PE_CH_MON_CTL) and select 1st channel of each PMU chip.
  //    (wait 1us before step 6)
  reg.write(PE_CH_MON_CTL,
    PE_CH_MON_CTL_SEL_MON_P_WE     |
    PE_CH_MON_CTL_SEL_AUX_MON_P_WE | (0x6 << PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET) | // 110:MonP - Int-EF
    PE_CH_MON_CTL_SEL_AUX_MON_N_WE | (0x6 << PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET));

  // check for busy status
  {
    Core::RegisterBus &regBus(rsrc.getRegisterBus());
    Core::HwStatus::ItemPtr adcBusyStatus(regBus.getStatusItem("LVLBSY").get());
    Core::HwStatus::TagPtr adcTag(reg.getTag(0)); // Get tag and add ADC Busy == 0, with 1 sec timeout.
    if (!hwc.isSimMode())
      adcTag->append(Core::HwStatus::Event(adcBusyStatus, Core::HwStatus::IsClear), 1000000);
      reg.waitForTag(adcTag);
  }
 
  // start ADC measurement
  reg.write(ADC_CSR, ADC_CSR_GO);

  {
    Core::RegisterBus &regBus(rsrc.getRegisterBus());
    Core::HwStatus::ItemPtr adcBusyStatus(regBus.getStatusItem("LVLBSY").get());
    Core::HwStatus::TagPtr adcTag(reg.getTag(0)); // Get tag and add ADC Busy == 0, with 10ms timeout.
    if (!hwc.isSimMode())
      adcTag->append(Core::HwStatus::Event(adcBusyStatus, Core::HwStatus::IsClear), 1000000);
    reg.waitForTag(adcTag);
  }

  // Read ADC_ACCUM value
  unsigned int rdData(reg.read(ADC_ACCUM) & ADC_ACCUM_ADC_READ);

  double const measSum(SD1DcvUtil::convertSignInt2Double(rdData, ADC_ACCUM_ADC_READ_LSB, ADC_ACCUM_ADC_READ));
  // Do the calculation (avarage)
  double const pmuMeas(TesterBusIf::isSimMode() ? measExpect : measSum / adcAvgCount);

  return pmuMeas;
}

bool SD_PpmuRrefVlow::runtest(const utl_IPinML& iPins)
{
  bool status(true);
  bool logStatus(true);
  double const vRange(3.5);
  double const iClamp(30e-3);

  PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
  utl_IPinMLIter pinItr;

  int verbose(0);
  int adcAvgCount(1);

  double meas0VExpect(0.0);
  double meas0VLoLimit(0.0);
  double meas0VHiLimit(0.0);

  double measVlow2p375VExpect(0.0);
  double measVlow2p375VLoLimit(0.0);
  double measVlow2p375VHiLimit(0.0);

  double calcVlow2p375VExpect(0.0);
  double calcVlow2p375VLoLimit(0.0);
  double calcVlow2p375VHiLimit(0.0);

  double measVlowN1p125VExpect(0.0);
  double measVlowN1p125VLoLimit(0.0);
  double measVlowN1p125VHiLimit(0.0);

  double calcVlowN1p125VExpect(0.0);
  double calcVlowN1p125VLoLimit(0.0);
  double calcVlowN1p125VHiLimit(0.0);

  DiagSupportLib::GetCharParameter("Verbose", verbose);
    DiagSupportLib::GetCharParameter("AdcAvgCount", adcAvgCount);

  DiagSupportLib::GetTaskLimits("Meas0V", meas0VExpect, meas0VLoLimit, meas0VHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("MeasVlow2p375V", measVlow2p375VExpect, measVlow2p375VLoLimit, measVlow2p375VHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("CalcVlow2p375V", calcVlow2p375VExpect, calcVlow2p375VLoLimit, calcVlow2p375VHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("MeasVlowN1p125V", measVlowN1p125VExpect, measVlowN1p125VLoLimit, measVlowN1p125VHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("CalcVlowN1p125V", calcVlowN1p125VExpect, calcVlowN1p125VLoLimit, calcVlowN1p125VHiLimit, 0.0, 0.0, 0.0);

  int const meas0VDlogId(10);
  int const measVlow2p375VDlogId(meas0VDlogId + 10);
  int const calcVlow2p375VDlogId(measVlow2p375VDlogId + 10);
  int const measVlowN1p125VDlogId(calcVlow2p375VDlogId + 10);
  int const calcVlowN1p125VDlogId(measVlowN1p125VDlogId + 10);

  std::stringstream meas0VDlogMsg;
  meas0VDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Meas @ 0V";
  std::stringstream measVlow2p375VDlogMsg;
  measVlow2p375VDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Meas Vlow @ 2.375V raw";
  std::stringstream calcVlow2p375VDlogMsg;
  calcVlow2p375VDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Calculate Vlow @ 2.375V";
  std::stringstream measVlowN1p125VDlogMsg;
  measVlowN1p125VDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Meas Vlow @ 1.125V raw";
  std::stringstream calcVlowN1p125VDlogMsg;
  calcVlowN1p125VDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Calculate Vlow @ 1.125V";

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().enableLog();

  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  VI.Initialize(pins);
  VI.Gate(pins, VI_GATE_OFF_LOZ);
  VIDIAG.ConnectDCV(pins, VI_TO_DUT, VI_MODE_VM);
  VI.Gate(pins, VI_GATE_ON);
  VI.SetMeasureSamples(pins, adcAvgCount);
  VI.Force(pins, VI_FORCE_V, 0.0, vRange, iClamp);

  // iterate per cage. S2S aligns the slots within a cage to each others.
  PinGroupFilter filtGrpBy1(iPins, 1 );
  CageIPinMLMap cagePinGrpBy1Map(filtGrpBy1.CagePinMLGroupMap());
  
  CageIPinMLMap::iterator cageItr;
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
    for (slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr) {
      utl_IPinML iPinsPerSlot =((*slotItr).second); // this contains all the pins for this slot 
      PinML pinsPerSlot = UTL_GetPinMLFromPgid(iPinsPerSlot.GetPgid());
      int const slot((*iPinsPerSlot.Begin()).GetBoardSlot());

      // initialize THCTL meter
      g_pmu->gate_off(slot, 1);
      g_pmu->close_relay_cal_bus(slot, 1);
      g_pmu->gate_on(slot, 1);
      
      UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "VHS_VHF_N", true);   // K10
      UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "VHF_BHF", true);     // K11
      UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_VLS_VLF_N", true); // K12
      UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_VLF_BLF", true);   // K14

      // Chk1. Set THCTL to drive 0V on HF/LF lines. Close appropriate switches and relays on THCTL and
      //    main boards. (wait 500us before step 6)
      g_pmu->force(slot, 1, 0.0, 16.0, 10.0e-3, 10.0e-3, DcvPmu::ForceVoltage);
      SD1DcvUtil::connectCalBusToBackplane(iPinsPerSlot, HF | LF, CONNECT);

      std::vector <int> pmuList;
      SD1DcvUtil::getChanListofPmuChan(0, pmuList);
      PinGroupFilter pmuListPinFilter(iPinsPerSlot, pmuList);
      utl_IPinML iPinsAllPmu(pmuListPinFilter.PinMLGroup());
      PinML pinsAllPmu = UTL_GetPinMLFromPgid(iPinsAllPmu.GetPgid());

      // Chk2. Close VLOW_GND and open VLOW_2V375 and VLOW_NEG1V125 switches (reg CAL_RLY_CAL_1B).
      //    (wait 1us before step 6). This should be default.
      SD1DcvUtil::connectSwitchtoCalbus(iPinsAllPmu, VLOW_GND, OTHER_TYPE, CONNECT);
      SD1DcvUtil::connectSwitchtoCalbus(iPinsAllPmu, VLOW_2V375 | VLOW_NEG1V125, OTHER_TYPE, DISCONNECT); 

      // Chk3. Close EF1_F to EF10_F switches (reg CAL_RLY_CAL_0).  (wait 1us before step 6)
      SD1DcvUtil::connectSwitchtoCalbus(iPinsAllPmu, EF1|EF2|EF3|EF4|EF5|EF6|EF7|EF8|EF9|EF10, FORCE, CONNECT);

      const Core::Resource groupRsrc(iPinsAllPmu.GetFilteredTesterBusResource());
      Core::HWContext::ResourcePusher slotPush(hwc, groupRsrc);
      reg.setResource(hwc.getResource());

      // Chk4. Connect Int-EF/ES to EF/ES ports (reg PE_CEN_MON_CTL). (wait 1us before step 6)
      reg.write(PE_CEN_MON_CTL,
        PE_CEN_MON_CTL_CON_INT_EF_EF_WE | PE_CEN_MON_CTL_CON_INT_EF_EF |
        PE_CEN_MON_CTL_CON_INT_ES_ES_WE | PE_CEN_MON_CTL_CON_INT_ES_ES);

      // Chk6. MV for each PMU chip and save as PMUx_0V, where x is the PMU number. (wait 5us+100us before MV)
      //    Can also use channel number instead of PMUx for the name.
      // read measure
      std::vector<double> meas0Vs;
      for (RsrcItemIter rItr(groupRsrc); !rItr.atEnd(); ++rItr) {
        // Push resource into the context for access.
        HWContext::ResourcePusher pushit(hwc, *rItr);
        reg.setResource(hwc.getResource());
        int const chan (rItr.getInstrRelativeId());
        int const pmuChan(SD1DcvUtil::getPpmuChan(chan));

        reg.write(PE_CEN_MON_CTL, PE_CEN_MON_CTL_SEL_AUX_MON_WE | (pmuChan << PE_CEN_MON_CTL_SEL_AUX_MON_OFFSET));

        double const meas0V(readMeasure(hwc, meas0VExpect, adcAvgCount));
        meas0Vs.push_back(meas0V);

        if (verbose & SUPPORT_INFO) {
          logStatus = GenericDlog::DLog(
            /* testID   */ meas0VDlogId,
            /* slot     */ slot,
            /* chan     */ (chan+1),
            /* value    */ meas0V,
            /* expected */ meas0VExpect,
            /* loLim    */ meas0VLoLimit,
            /* hiLim    */ meas0VHiLimit,
            /* scaling  */ DCV::DLOG_SCALE_AUTO,
            /* units    */ DCV::DLOG_UNIT_VOLT,
            /* comment  */ meas0VDlogMsg.str().c_str(),
            /* numDigits*/ DCV::DlogDefaultPrecision,
            /*          */ DCV::STDF_RATIO_LINEAR);
          status &= logStatus;
        }
      }

      // Chk7. Open VLOW_GND and close VLOW_2V375 switches (reg CAL_RLY_CAL_1B). (wait 1us before step 8)
      SD1DcvUtil::connectSwitchtoCalbus(iPinsAllPmu, VLOW_GND, OTHER_TYPE, DISCONNECT);
      SD1DcvUtil::connectSwitchtoCalbus(iPinsAllPmu, VLOW_2V375, OTHER_TYPE, CONNECT);

      // Chk8. MV for each PMU chip and save as PMUx_Vlow_2.375Vraw, and
      //    calculate PMUx_Vlow_2.375V=PMUx_Vlow_2.375Vraw-PMUx_0V. (wait 5us+100us before MV)

      int measIdx(0);
      for (RsrcItemIter rItr(groupRsrc); !rItr.atEnd(); ++rItr, ++measIdx) {
        // Push resource into the context for access.
        HWContext::ResourcePusher pushit(hwc, *rItr);
        reg.setResource(hwc.getResource());
        int const chan (rItr.getInstrRelativeId());
        int const pmuChan(SD1DcvUtil::getPpmuChan(chan));

        reg.write(PE_CEN_MON_CTL, PE_CEN_MON_CTL_SEL_AUX_MON_WE | (pmuChan << PE_CEN_MON_CTL_SEL_AUX_MON_OFFSET));

        double const measVlow2p375V(readMeasure(hwc, measVlow2p375VExpect, adcAvgCount));

        if (verbose & SUPPORT_INFO) {
          logStatus = GenericDlog::DLog(
            /* testID   */ measVlow2p375VDlogId,
            /* slot     */ slot,
            /* chan     */ (chan+1),
            /* value    */ measVlow2p375V,
            /* expected */ measVlow2p375VExpect,
            /* loLim    */ measVlow2p375VLoLimit,
            /* hiLim    */ measVlow2p375VHiLimit,
            /* scaling  */ DCV::DLOG_SCALE_AUTO,
            /* units    */ DCV::DLOG_UNIT_VOLT,
            /* comment  */ measVlow2p375VDlogMsg.str().c_str(),
            /* numDigits*/ DCV::DlogDefaultPrecision,
            /*          */ DCV::STDF_RATIO_LINEAR);
          status &= logStatus;
        }

        double const calcVlow2p375V(measVlow2p375V - meas0Vs[measIdx]);
        logStatus = GenericDlog::DLog(
          /* testID   */ calcVlow2p375VDlogId,
          /* slot     */ slot,
          /* chan     */ (chan+1),
          /* value    */ calcVlow2p375V,
          /* expected */ calcVlow2p375VExpect,
          /* loLim    */ calcVlow2p375VLoLimit,
          /* hiLim    */ calcVlow2p375VHiLimit,
          /* scaling  */ DCV::DLOG_SCALE_AUTO,
          /* units    */ DCV::DLOG_UNIT_VOLT,
          /* comment  */ calcVlow2p375VDlogMsg.str().c_str(),
          /* numDigits*/ DCV::DlogDefaultPrecision,
          /*          */ DCV::STDF_RATIO_LINEAR);
        status &= logStatus;
      }

      // Chk9. Open VLOW_2V375 and close VLOW_NEG1V125 switches (reg CAL_RLY_CAL_1B). (wait 1us before step 10)
      SD1DcvUtil::connectSwitchtoCalbus(iPinsAllPmu, VLOW_2V375, OTHER_TYPE, DISCONNECT);
      SD1DcvUtil::connectSwitchtoCalbus(iPinsAllPmu, VLOW_NEG1V125, OTHER_TYPE, CONNECT);

      // Chk10. MV for each PMU chip and save as PMUx_Vlow_-1.125Vraw, and
      //    calculate PMUx_Vlow_-1.125V=PMUx_Vlow_-1.125Vraw-PMUx_0V. (wait 5us+100us before MV)

      for (RsrcItemIter rItr(groupRsrc); !rItr.atEnd(); ++rItr) {
        // Push resource into the context for access.
        HWContext::ResourcePusher pushit(hwc, *rItr);
        reg.setResource(hwc.getResource());
        int const chan (rItr.getInstrRelativeId());
        int const pmuChan(SD1DcvUtil::getPpmuChan(chan));

        reg.write(PE_CEN_MON_CTL, PE_CEN_MON_CTL_SEL_AUX_MON_WE | (pmuChan << PE_CEN_MON_CTL_SEL_AUX_MON_OFFSET));

        double const measVlowN1p125V(readMeasure(hwc, measVlowN1p125VExpect, adcAvgCount));

        if (verbose & SUPPORT_INFO) {
          logStatus = GenericDlog::DLog(
            /* testID   */ measVlowN1p125VDlogId,
            /* slot     */ slot,
            /* chan     */ (chan+1),
            /* value    */ measVlowN1p125V,
            /* expected */ measVlowN1p125VExpect,
            /* loLim    */ measVlowN1p125VLoLimit,
            /* hiLim    */ measVlowN1p125VHiLimit,
            /* scaling  */ DCV::DLOG_SCALE_AUTO,
            /* units    */ DCV::DLOG_UNIT_VOLT,
            /* comment  */ measVlowN1p125VDlogMsg.str().c_str(),
            /* numDigits*/ DCV::DlogDefaultPrecision,
            /*          */ DCV::STDF_RATIO_LINEAR);
          status &= logStatus;
        }

        double const calcVlowN1p125V(measVlowN1p125V - meas0Vs[measIdx]);
        logStatus = GenericDlog::DLog(
          /* testID   */ calcVlowN1p125VDlogId,
          /* slot     */ slot,
          /* chan     */ (chan+1),
          /* value    */ calcVlowN1p125V,
          /* expected */ calcVlowN1p125VExpect,
          /* loLim    */ calcVlowN1p125VLoLimit,
          /* hiLim    */ calcVlowN1p125VHiLimit,
          /* scaling  */ DCV::DLOG_SCALE_AUTO,
          /* units    */ DCV::DLOG_UNIT_VOLT,
          /* comment  */ calcVlowN1p125VDlogMsg.str().c_str(),
          /* numDigits*/ DCV::DlogDefaultPrecision,
          /*          */ DCV::STDF_RATIO_LINEAR);
        status &= logStatus;
      }

      // Chk11. Close VLOW_GND and open VLOW_2V375, VLOW_NEG1V125, and  EF1_F to EF10_F switches.
      SD1DcvUtil::connectSwitchtoCalbus(iPinsAllPmu, VLOW_GND | VLOW_2V375 | VLOW_NEG1V125, OTHER_TYPE, DISCONNECT);
      SD1DcvUtil::connectSwitchtoCalbus(iPinsAllPmu, EF1|EF2|EF3|EF4|EF5|EF6|EF7|EF8|EF9|EF10, FORCE, DISCONNECT);

      reg.setResource(hwc.getResource());

      // Chk12. Disconnect EF/ES ports in PMUs. Can also create a routine to put PMUs and cal switches
      //    in a non-cal state.
      reg.write(PE_CEN_MON_CTL, PE_CEN_MON_CTL_CON_INT_EF_EF_WE | PE_CEN_MON_CTL_CON_INT_ES_ES_WE);
      reg.write(PE_CH_MON_CTL, PE_CH_MON_CTL_SEL_AUX_MON_N_WE | PE_CH_MON_CTL_SEL_AUX_MON_P_WE);

      UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "VHS_VHF_N", false);   // K10
      UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "VHF_BHF", false);     // K11
      UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_VLS_VLF_N", false); // K12
      UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_VLF_BLF", false);   // K14

      g_pmu->gate_off(slot, 1);
      g_pmu->open_relay_cal_bus(slot, 1);

      SD1DcvUtil::connectCalBusToBackplane(iPinsPerSlot, HF | LF, DISCONNECT);
    } // for (slotItr = slotPinGrpBySlotMap.begin
    g_pmu->init(thcSlotNum);
  } // for (cageItr = cagePinGrpBy1Map

  VIDIAG.DisconnectDCV(pins);

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().disableLog();

  return status;
}

/* *************************************************************************
     Implementation of class member functions
 *****************************************************************************
******************************************************************************
Execute method for the PPMU ADC and MV for Calibration/Verify:
------------------------------------------------------------------------------
Rref Vlow checker
THCTL drives 0V through HF/LF and R Vlow switches set low side voltage for PMU MV through
EF/EF ports. All PMUs can measure in parallel, but since we are checking per-chip switches
and ports, we only need to do 1 measurement for each PMU chip. MEM switches are not used
in this measurement. The reference resistor values are not calculated here because the 
measurements are not calibrated and will be imprecise. Connectivity is checked. Their
resistor values will be measured more precisely at cal.
1. Set THCTL to drive 0V on HF/LF lines. Close appropriate switches and relays on THCTL and
   main boards. (wait 500us before step 6)
2. Close VLOW_GND and open VLOW_2V375 and VLOW_NEG1V125 switches (reg CAL_RLY_CAL_1B).
   (wait 1us before step 6). This should be default.
3. Close EF1_F to EF10_F switches (reg CAL_RLY_CAL_0). (wait 1us before step 6)
4. Connect Int-EF/ES to EF/ES ports (reg PE_CEN_MON_CTL). (wait 1us before step 6)
5. Set Aux Monitor for each PMU chip to measure the EF and ES ports by setting SEL_AUX_MON_P
   and SEL_AUX_MON_N to 6 (reg PE_CH_MON_CTL) and select 1st channel of each PMU chip.
   (wait 1us before step 6)
6. MV for each PMU chip and save as PMUx_0V, where x is the PMU number. (wait 5us+100us before MV)
   Can also use channel number instead of PMUx for the name.
7. Open VLOW_GND and close VLOW_2V375 switches (reg CAL_RLY_CAL_1B). (wait 1us before step 8)
8. MV for each PMU chip and save as PMUx_Vlow_2.375Vraw, and
   calculate PMUx_Vlow_2.375V=PMUx_Vlow_2.375Vraw-PMUx_0V. (wait 5us+100us before MV)
9. Open VLOW_2V375 and close VLOW_NEG1V125 switches (reg CAL_RLY_CAL_1B). (wait 1us before step 10)
10. MV for each PMU chip and save as PMUx_Vlow_-1.125Vraw, and
   calculate PMUx_Vlow_-1.125V=PMUx_Vlow_-1.125Vraw-PMUx_0V. (wait 5us+100us before MV)

Clean Up:
11. Close VLOW_GND and open VLOW_2V375, VLOW_NEG1V125, and  EF1_F to EF10_F switches.
12. Disconnect EF ports in PMUs. Can also create a routine to put PMUs and cal switches
   in a non-cal state.
------------------------------------------------------------------------------
LTXC::DCVAPI::DiagStatus SD_PpmuRrefVlow::Execute(const utl_IPinML& iPins)
returns DiagStatus
input : full pin list
*******************************************************************************/
LTXC::DCVAPI::DiagStatus SD_PpmuRrefVlow::Execute(const utl_IPinML& iPins)
{
  GenericDlog::useRegistry(SD1_ck_Registry);

  GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  runtest(iPins);   // pass the full pin list
	
  // Return status does not really matter:  the DCV datalogger controls the
  // status displayed in the diag summary, and stored in the PDB.
  return DCVAPI::DIAGSTATUS_PASS;
}

void SD_PpmuRrefVlow::TaskSetup(const utl_IPinML& iPins)
{
  PpmuDcvUtil::getInstance()->setDutsafe(iPins, false);
}

void SD_PpmuRrefVlow::TaskCleanup(const utl_IPinML& iPins)
{
  PpmuDcvUtil::getInstance()->setDutsafe(iPins, true);
}
