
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
// Module: SD_PpmuAdcMv.cpp
//
// Purpose: 
//
// History:
//          10/07/2018 Anthony Thongkham  Rev. 1.0  Created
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

#include "cal/SD1_Cal_TestID_Registry.h"  // for SD1_cal_Registry
#include "verify/SD1_Verify_TestID_Registry.h"    // for SD1_vrf_Registry
#include "instrument_generic/generic/Instrument.h" // for Instrument
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/SlotRsrcIter.h"        // for SlotRsrcIter
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "core/testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "testerbus/manager/ThreadInfo.h"
#include "XDB/Phoenix/derived/registers/PHX_HSI2x.h"
#include "DcvPmu.h"
#include "UnisonDlog.h"
#include "UTLDelayManager.h"

#include "config/phx_hsi1x/SV3D_RegDefinition.h"
#include "SD1_DiagUtil.h"
#include "SD_PpmuUtil.h"
#include "SD_PpmuAdcMv.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::PHX_HSI2x::SEG1::HS2;

SD_PpmuAdcMv::SD_PpmuAdcMv()
{
}

void SD_PpmuAdcMv::startMeasure(
  const utl_IPinML& iPins,
  int dcvMode,
  int testType,
  int adcAvgCount,
  double settlingDelay,
  double measDelay)
{
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());
  const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    Core::HWContext::ResourcePusher pushit(hwc, *sItr);
    reg.setResource(hwc.getResource());

    // setup for measure voltage
    reg.write(PMU_CFG, (PMU_CFG_MVMI_WE | 0));
    // set measure samples
    reg.write(ADC_CSR, (ADC_CSR_SMPL_WE | ((adcAvgCount - 1) << ADC_CSR_SMPL_OFFSET)));
    // reset the measure register
    reg.write(ADC_ACCUM, (ADC_ACCUM_TRIGGERED | ADC_ACCUM_ADC_READ_WE));

    // load default cal for ADC measure (cal and verify) or MV measure (cal)
    if (testType == 1 /*|| dcvMode == CALIBRATE && testType == 2*/) {
      // disable the MV calfactor use in the FPGA
      reg.write(ADC_CAL_MODE,
        ADC_CAL_MODE_ADC_CAL_INH_WE    | ADC_CAL_MODE_ADC_CAL_INH   |
        ADC_CAL_MODE_ADC_CAL_CM_INH_WE | ADC_CAL_MODE_ADC_CAL_CM_INH);
    }

    if (testType == 1) { // ADC measure
      // ADC test type
      // Cal5/Vrf4. Set all PMU channels to MV Int-EF/Int-ES (reg PE_CH_MON_CTL) and connect Int-EF/Int-ES to
      //    EF and ES ports (reg PE_CH_CEN_MON). This is a per ADC channel and PMU chip cal; therefore,
      //    it does not matter which channel of the PMU chip is used.
      reg.write(PE_CH_MON_CTL,
        PE_CH_MON_CTL_SEL_AUX_MON_P_WE | (0x6 << PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET) | // 110: Mon-P-Int-EF
        PE_CH_MON_CTL_SEL_AUX_MON_N_WE | (0x6 << PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET)); // 110: Mon-N-Int-ES
      reg.write(PE_CEN_MON_CTL,
        PE_CEN_MON_CTL_CON_INT_EF_EF_WE | PE_CEN_MON_CTL_CON_INT_EF_EF |
        PE_CEN_MON_CTL_CON_INT_ES_ES_WE | PE_CEN_MON_CTL_CON_INT_ES_ES);
    } else if (testType == 2) { // MV measure
      // MV test type
      // Cal4. Set all PMU channels to MV Int-EF/DG (reg PE_CH_MON_CTL) and connect Int-EF to EF ports
      // (reg PE_CEN_MON_CTL).
      reg.write(PE_CH_MON_CTL,
        PE_CH_MON_CTL_SEL_AUX_MON_P_WE | (0x6 << PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET) | // 110: Mon-P-Int-EF
        PE_CH_MON_CTL_SEL_AUX_MON_N_WE | (0x0 << PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET)); // 000: Mon-N-DG
      reg.write(PE_CEN_MON_CTL, PE_CEN_MON_CTL_CON_INT_EF_EF_WE | PE_CEN_MON_CTL_CON_INT_EF_EF);
    }

    // check for busy status
    {
      Core::RegisterBus &regBus(rsrc.getRegisterBus());
      Core::HwStatus::ItemPtr adcBusyStatus(regBus.getStatusItem("LVLBSY").get());
      int  delayTimeInUSec(settlingDelay* 1000000);
      Core::HwStatus::TagPtr adcTag(reg.getTag(delayTimeInUSec)); // Get tag and add ADC Busy == 0, with 1 sec timeout.
      if (!hwc.isSimMode())
        adcTag->append(Core::HwStatus::Event(adcBusyStatus, Core::HwStatus::IsClear), 1000000);
      reg.waitForTag(adcTag);
    }
 
    // start ADC measurement
    reg.write(ADC_CSR, ADC_CSR_GO);

    {
      Core::RegisterBus &regBus(rsrc.getRegisterBus());
      Core::HwStatus::ItemPtr adcBusy(regBus.getStatusItem("LVLBSY").get());
      int  delayTimeInUSec(measDelay* 1000000);
      Core::HwStatus::TagPtr adcTag(reg.getTag(delayTimeInUSec)); // Get tag and add ADC Busy == 0, with 1sec timeout.
      if (!hwc.isSimMode())
        adcTag->append(Core::HwStatus::Event(adcBusy, Core::HwStatus::IsClear), 1000000);
      reg.waitForTag(adcTag);

      if (adcBusy->isSet()) {
        reg.write(ADC_CSR, ADC_CSR_ABORT);
        reg.read(ADC_CSR);
        hwc.usDelay().wait(reg.getTag(10000).get()); // 10 msec
      } else {
        bool const accumTrigged(reg.read(ADC_ACCUM) & ADC_ACCUM_TRIGGERED);
        if (!accumTrigged) {
          //if (!hwc.isSimMode())
          //  timeoutStatus = true;
          reg.write(ADC_CSR, ADC_CSR_ABORT);
          reg.read(ADC_CSR);
          hwc.usDelay().wait(reg.getTag(10000).get()); // 10 msec
        }
      }
    }
    // restore cal for ADC measure (cal and verify) or MV measure (cal)
    if (testType == 1 /*|| dcvMode == CALIBRATE && testType == 2*/) {
      // enable the MV calfactor use in the FPGA
      reg.write(ADC_CAL_MODE, ADC_CAL_MODE_ADC_CAL_INH_WE | ADC_CAL_MODE_ADC_CAL_CM_INH_WE);
    }
  }
}

double SD_PpmuAdcMv::readMeasure(Core::HWContext & hwc, int testType, double measExpect, int adcAvgCount)
{
  Core::Resource rsrc(hwc.getResource());
  Core::Register &reg(hwc.getRegister());
  reg.setResource(rsrc);

  // Read ADC_ACCUM value
  unsigned int rdData(reg.read(ADC_ACCUM) & ADC_ACCUM_ADC_READ);

  double const measSum(SD1DcvUtil::convertSignInt2Double(rdData, ADC_ACCUM_ADC_READ_LSB, ADC_ACCUM_ADC_READ));
  // Do the calculation (avarage)
  double const pmuMeas(TesterBusIf::isSimMode() ? measExpect : measSum / adcAvgCount);

  return pmuMeas;
}

bool SD_PpmuAdcMv::runtest(const utl_IPinML& iPins, int dcvMode, int testType)
{
  bool status(true);
  bool logStatus(true);

  PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());

  utl_IPinMLIter pinItr;
  std::vector<PinInfoStatusData> pinInfoStatusData1D;// holds all pin data
  pinInfoStatusData1D.assign(iPins.GetNumPins(), PinInfoStatusData());

  std::vector<double> testPoints;
  std::vector<double> mvExpects;
  std::vector<double> mvLoLimits;
  std::vector<double> mvHiLimits;

  int verbose(0);
  int numTestPoints(5);
  int adcAvgCount(1);
  double tpFvLow(0.0);
  double tpFvHigh(0.0);
  double mvBaseLimit(0.0);
  double settlingDelay(0.0);
  double measDelay(0.0);

  double offsetExpect(0.0);
  double offsetLoLimit(0.0);
  double offsetHiLimit(0.0);
  double gainExpect(0.0);
  double gainLoLimit(0.0);
  double gainHiLimit(0.0);
  double errorExpect(0.0);
  double errorLoLimit(0.0);
  double errorHiLimit(0.0);
  double c2Expect(0.0);
  double c2LoLimit(0.0);
  double c2HiLimit(0.0);
  double c3Expect(0.0);
  double c3LoLimit(0.0);
  double c3HiLimit(0.0);

  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);
  DiagSupportLib::GetCharParameter("AdcAvgCount", adcAvgCount);
  DiagSupportLib::GetCharParameter("TpFvLow",  tpFvLow);
  DiagSupportLib::GetCharParameter("TpFvHigh", tpFvHigh);
  DiagSupportLib::GetCharParameter("MvBaseLimit", mvBaseLimit);
  DiagSupportLib::GetCharParameter("SettlingDelay", settlingDelay);
  DiagSupportLib::GetCharParameter("MeasDelay", measDelay);

  if (dcvMode == CALIBRATE) {
    DiagSupportLib::GetTaskLimits("Offset", offsetExpect, offsetLoLimit, offsetHiLimit, 0.0, 0.0, 0.0);
    DiagSupportLib::GetTaskLimits("Gain", gainExpect, gainLoLimit, gainHiLimit, 0.0, 0.0, 0.0);
    if (testType == 2) {
      DiagSupportLib::GetTaskLimits("C2", c2Expect, c2LoLimit, c2HiLimit, 0.0, 0.0, 0.0);
      DiagSupportLib::GetTaskLimits("C3", c3Expect, c3LoLimit, c3HiLimit, 0.0, 0.0, 0.0);
    }
  } else {
    DiagSupportLib::GetTaskLimits("Error", errorExpect, errorLoLimit, errorHiLimit, 0.0, 0.0, 0.0);
  }

  double const step((tpFvHigh - tpFvLow) / (numTestPoints-1));
  for (int idx = 0; idx < numTestPoints; ++idx) {
    double tp(tpFvLow + idx * step);
    testPoints.push_back(tp);
    mvExpects.push_back(tp);
    mvLoLimits.push_back(tp - mvBaseLimit);
    mvHiLimits.push_back(tp + mvBaseLimit);
  }

  int const pmuDlogIdBase(10);
  int const dmmCalDlogIdBase(100);
  int const refVrfDlogIdBase(100);
  int const errVrfDlogIdBase(200);
  int const offsetDlogId(1000);
  int const gainDlogId(offsetDlogId + 10);
  int const c2DlogId(gainDlogId + 10);
  int const c3DlogId(c2DlogId + 10);

  std::stringstream offsetDlogMsg;
  offsetDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Offset";
  std::stringstream gainDlogMsg;
  gainDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Gain";
  std::stringstream c2DlogMsg;
  c2DlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", 2nd order coeff (C2)";
  std::stringstream c3DlogMsg;
  c3DlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", 3rd order coeff (C3)";

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().enableLog();

  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  VIDIAG.ConnectDCV(pins,VI_TO_DUT, VI_MODE_REMOTE);
  VI.SetMeasureIRange(pins, 25.0e-3);
  VIDIAG.ForceDCV(
    pins,
    VI_FORCE_I,
    0.0,     // force value
    25.0e-3, // current force range
    3.65,    // max clamp
    -1.5);   // min clamp
  VI.Gate(pins, VI_GATE_OFF_LOZ); //this is a no-op. connect is where it all happens
  VIDIAG.DisconnectDCV(pins);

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

    int const firstSlot((*((*slotPinsGrpBySlotMap.begin()).second).Begin()).GetBoardSlot());
    g_pmu->init(firstSlot);
    int thcSlotNum(FIRST_THCTL_SLOT);
    if (cageNum==1)
      thcSlotNum = SECOND_THCTL_SLOT;
    g_pmu->init(thcSlotNum);

    // Iterate over slots
    for (slotItr = slotPinsGrpBySlotMap.begin(); slotItr!= slotPinsGrpBySlotMap.end(); ++slotItr, ++slotIdx) {
      utl_IPinML iPinsPerSlot =((*slotItr).second); // this contains all the pins for this slot 
      PinML pinsPerSlot = UTL_GetPinMLFromPgid(iPinsPerSlot.GetPgid());
      int const slot((*iPinsPerSlot.Begin()).GetBoardSlot());
      int const numPinsPerSlot(pinsPerSlot.GetNumPins());
      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
      Helios::HSI2xCalData &calData(Helios::HSI2xCalData::reference(instr->getInstrInfo()));

      // initialize THCTL meter
      g_pmu->gate_off(slot, 1);
      g_pmu->close_relay_cal_bus(slot, 1);
      g_pmu->gate_on(slot, 1);
      
      UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "VHS_VHF_N", true);   // K10
      UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "VHF_BHF", true);     // K11
      UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_VLS_VLF_N", true); // K12
      UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_VLF_BLF", true);   // K14

      if (dcvMode == CALIBRATE && testType == 2) {
        // set default cal for MV cal
        Core::Resource const & rsrc(calData.factoryCal.mv.getManagedRsrcs());
        Core::HWContext::ResourcePusher pusher(hwc, rsrc);
        calData.factoryCal.mv.writeDefaultsToHw(hwc, true);
      }

      if (testType == 1) {
        // ADC test type
        // Cal1/Vrf1. Close VLOW_GND and open VLOW_2V375 and VLOW_NEG1V125 switches (reg CAL_RLY_CAL_1B).
        //    (wait 1us before step ). This should be default.
        SD1DcvUtil::connectSwitchtoCalbus(iPinsPerSlot, VLOW_GND, OTHER_TYPE, CONNECT);
        SD1DcvUtil::connectSwitchtoCalbus(iPinsPerSlot, VLOW_2V375 | VLOW_NEG1V125, OTHER_TYPE, DISCONNECT);
      }

      // Cal2/Vrf2. Set THCTL FV to 0V and connect to HF and LF.
      g_pmu->force(slot, 1, 0.0, 16.0, 10.0e-3, 10.0e-3, DcvPmu::ForceVoltage);
      SD1DcvUtil::connectCalBusToBackplane(iPinsPerSlot, HF | LF, CONNECT);

      // Cal3. Connect DMM to HS and LS.
      if (dcvMode == CALIBRATE) {
        g_dcv_meter->set_meter_config(DcvMeter::DCVM_VOLTS_DC, DcvMeter::DCVM_10_V,
                                      DcvMeter::DCVM_FAST_RATE, 0.0001);
        // Program DMM input resistance to 10 GOhms
        g_dcv_meter->SetInputResistance(10.0E+09);
        g_dcv_meter->ConnectDVMVoltage(thcSlotNum, false);  // Using photo MOS to connect
      }

      if (dcvMode == CALIBRATE) {
        // Cal4. Close EF1_F to EF10_F (reg CAL_RLY_CAL_0) and EF1_S to EF10_S (reg CAL_RLY_CAL_1A) switches.
        SD1DcvUtil::connectSwitchtoCalbus(iPinsPerSlot, EF1|EF2|EF3|EF4|EF5|EF6|EF7|EF8|EF9|EF10, FORCE, CONNECT);
        SD1DcvUtil::connectSwitchtoCalbus(iPinsPerSlot, EF1|EF2|EF3|EF4|EF5|EF6|EF7|EF8|EF9|EF10, SENSE, CONNECT);
      } else {
        // Vrf3. Close EF1_F to EF10_F (reg CAL_RLY_CAL_0) switches.
        SD1DcvUtil::connectSwitchtoCalbus(iPinsPerSlot, EF1|EF2|EF3|EF4|EF5|EF6|EF7|EF8|EF9|EF10, FORCE, CONNECT);
      }

      int pmuDlogId(pmuDlogIdBase);
      int dmmCalDlogId(dmmCalDlogIdBase);
      int refVrfDlogId(refVrfDlogIdBase);
      int errVrfDlogId(errVrfDlogIdBase);
 
      for (int idx = 0; idx < numTestPoints; ++idx) {
        double const testPoint(testPoints[idx]);
        double const mvExpect(mvExpects[idx]);
        double const loLimit(mvLoLimits[idx]);
        double const hiLimit(mvHiLimits[idx]);

        pmuDlogId += 10;
        dmmCalDlogId += 10;
        refVrfDlogId += 10;
        errVrfDlogId += 10;

        char tpStr[80];
        sprintf(tpStr, " @ TP %g V", testPoint);
        std::stringstream dmmCalDlogMsg;
        dmmCalDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", DMM Measure" << (tpStr);
        std::stringstream pmuDlogMsg;
        pmuDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", PMU Measure" << (tpStr);
        std::stringstream refVrfDlogMsg;
        refVrfDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Reference" << (tpStr);
        std::stringstream errVrfDlogMsg;
        errVrfDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Error" << (tpStr); 

        // Cal6. Set THCTL FV=-0.95V (first data point). Should have parameters to set starting, ending,
        //    and step size for data points.
        // Vrf5. Set THCTL FV=-1V (first data point). Should have parameters to set starting, ending,
        //    and step size for data points.
        g_pmu->force(slot, 1, testPoint, 16.0, 10.0e-3, 10.0e-3, DcvPmu::ForceVoltage);

        int  delayTimeInUSec(settlingDelay* 1000000);
        hwc.usDelay().wait(reg.getTag(delayTimeInUSec).get());

        // Cal7. MV on all ADC channels (avg=64). Verbose bit<1> only works for the last channel measured
        //    for each ADC channel because of FPGA memory limit.
        // Vrf6.  MV on all channels (avg=64). Verbose bit<1> only works for the last channel measured
        //    for each ADC channel because of FPGA memory limit. We should not make the limits too
        //    loose or bad data points may get into the calculation of the reference.

        // Cal8. MV on DMM.
        double dmmMeas(0.0);
        if (dcvMode == CALIBRATE) {
          g_dcv_meter->stable_meter_reading(dmmMeas, 1.0e-6, DcvMeter::DCVM_RELATIVE,  mvExpect);
          if (TesterBusIf::isSimMode())
            dmmMeas = mvExpect;
          status &= GenericDlog::DLog(
            /* testID   */ dmmCalDlogId,
            /* slot     */ slot,
            /* chan     */ 0,
            /* value    */ dmmMeas,
            /* expected */ mvExpect,
            /* loLim    */ loLimit,
            /* hiLim    */ hiLimit,
            /* scaling  */ DCV::DLOG_SCALE_AUTO,
            /* units    */ DCV::DLOG_UNIT_VOLT,
            /* comment  */ dmmCalDlogMsg.str().c_str(),
            /* numDigits*/ DCV::DlogDefaultPrecision,
            /*          */ DCV::STDF_RATIO_LINEAR);
        }

        startMeasure(iPinsPerSlot, dcvMode, testType, adcAvgCount, settlingDelay, measDelay);

        int pinIdx(0);
        double pmuMeasSum(0.0);
        int actualNumPinsPerSlot(0);
        std::vector <double> pmuMeasVec;
        const Core::Resource rsrc(iPinsPerSlot.GetFilteredTesterBusResource());
        for (RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr, ++pinIdx) {
          // Push resource into the context for access.
          HWContext::ResourcePusher pushit(hwc, *rItr);
          int const chan(rItr.getInstrRelativeId());

          double pmuMeas(readMeasure(hwc, testType, mvExpect, adcAvgCount));

          if (dcvMode == VERIFY && testType == 1) {
            // apply ADC cal coefficient for the ADC test type in verify
            Cosmos::ConstArrayOfDouble const &adcCoeff(calData.factoryCal.adc.getElement()[chan].getDArray());
            double const offset(adcCoeff[Core::InstrCal::COEFF_C0]);
            double const gain(adcCoeff[Core::InstrCal::COEFF_C1]);
            pmuMeas = pmuMeas * gain + offset;
          }
          pmuMeasVec.push_back(pmuMeas);

          logStatus = GenericDlog::DLog(
            /* testID   */ pmuDlogId,
            /* slot     */ slot,
            /* chan     */ (chan+1),
            /* value    */ pmuMeas,
            /* expected */ mvExpect,
            /* loLim    */ loLimit,
            /* hiLim    */ hiLimit,
            /* scaling  */ DCV::DLOG_SCALE_AUTO,
            /* units    */ DCV::DLOG_UNIT_VOLT,
            /* comment  */ pmuDlogMsg.str().c_str(),
            /* numDigits*/ DCV::DlogDefaultPrecision,
            /*          */ DCV::STDF_RATIO_LINEAR);
          status &= logStatus;

          // Vrf7. Throw out measurements that failed their measurement limits, and calculate avg of
          //    remaining measurements and use that as reference. Calculate error = measurement - reference.
          if (dcvMode == VERIFY && logStatus) {
            pmuMeasSum += pmuMeas;
            ++actualNumPinsPerSlot;
          }

          if (dcvMode == CALIBRATE) {
            int const dataIdx(slotIdx * numPinsPerSlot + pinIdx);
            pinInfoStatusData1D[dataIdx].slot = slot;
            pinInfoStatusData1D[dataIdx].chNum = chan;
            pinInfoStatusData1D[dataIdx].expect1D.push_back(dmmMeas);
            pinInfoStatusData1D[dataIdx].meas1D.push_back(pmuMeas);
            pinInfoStatusData1D[dataIdx].isPass = logStatus;
          }
        }
        if (dcvMode == VERIFY && actualNumPinsPerSlot) {
          double const reference(pmuMeasSum / actualNumPinsPerSlot);
          if (verbose & SUPPORT_INFO) {
            logStatus = GenericDlog::DLog(
              /* testID   */ refVrfDlogId,
              /* slot     */ slot,
              /* chan     */ 0,
              /* value    */ reference,
              /* expected */ mvExpect,
              /* loLim    */ loLimit,
              /* hiLim    */ hiLimit,
              /* scaling  */ DCV::DLOG_SCALE_AUTO,
              /* units    */ DCV::DLOG_UNIT_VOLT,
              /* comment  */ refVrfDlogMsg.str().c_str(),
              /* numDigits*/ DCV::DlogDefaultPrecision,
              /*          */ DCV::STDF_RATIO_LINEAR);
          }
          int measIdx(0);
          for (utl_IPinMLIter pinItr = iPinsPerSlot.Begin(); !pinItr.End(); ++measIdx, ++pinItr) {
            int const chan(pinItr->GetTesterBusResourceItem().getInstrRelativeId());
            // Calculate error = measurement - reference
            double const error(TesterBusIf::isSimMode() ? errorExpect : (pmuMeasVec[measIdx] - reference));

            logStatus = GenericDlog::DLog(
              /* testID   */ errVrfDlogId,
              /* slot     */ slot,
              /* chan     */ (chan+1),
              /* value    */ error,
              /* expected */ errorExpect,
              /* loLim    */ errorLoLimit,
              /* hiLim    */ errorHiLimit,
              /* scaling  */ DCV::DLOG_SCALE_AUTO,
              /* units    */ DCV::DLOG_UNIT_VOLT,
              /* comment  */ errVrfDlogMsg.str().c_str(),
              /* numDigits*/ DCV::DlogDefaultPrecision,
              /*          */ DCV::STDF_RATIO_LINEAR);
            status &= logStatus;
          }
        }

        // Cal9. Repeat steps 6 to 8 for other voltage points.
        // Vrf8. Repeat steps 5 to 7 for other voltage points.
      }

      if (dcvMode == CALIBRATE) {
        // Cal11. Open EF1_F to EF10_F (reg CAL_RLY_CAL_0) and EF1_S to EF10_S (reg CAL_RLY_CAL_1A) switches.
        SD1DcvUtil::connectSwitchtoCalbus(iPinsPerSlot, EF1|EF2|EF3|EF4|EF5|EF6|EF7|EF8|EF9|EF10, FORCE, DISCONNECT);
        SD1DcvUtil::connectSwitchtoCalbus(iPinsPerSlot, EF1|EF2|EF3|EF4|EF5|EF6|EF7|EF8|EF9|EF10, SENSE, DISCONNECT);
      } else {
        // Vrf9.  Open EF1_F to EF10_F (reg CAL_RLY_CAL_0) switches.
        SD1DcvUtil::connectSwitchtoCalbus(iPinsPerSlot, EF1|EF2|EF3|EF4|EF5|EF6|EF7|EF8|EF9|EF10, FORCE, DISCONNECT);
      }

      reg.setResource(hwc.getResource());

      // Cal12. Disconnect Int-EF and Int-ES from EF and ES ports (reg PE_CEN_MON_CTL).
      // Vrf10. Disconnect Int-EF and Int-ES from EF and ES ports (reg PE_CEN_MON_CTL).
      reg.write(PE_CH_MON_CTL,
        PE_CH_MON_CTL_SEL_AUX_MON_P_WE | 0x0 |  // 110: Mon-P-Int-EF
        PE_CH_MON_CTL_SEL_AUX_MON_N_WE | 0x0 ); // 110: Mon-N-Int-ES
      reg.write(PE_CEN_MON_CTL,
        PE_CEN_MON_CTL_CON_INT_EF_EF_WE | 0 |
        PE_CEN_MON_CTL_CON_INT_ES_ES_WE | 0);

      // Cal13. Disconnect THCTL and DMM.
      // Vrf11. Disconnect THCTL.
      g_pmu->gate_off(slot, 1);
      g_pmu->open_relay_cal_bus(slot, 1);

      SD1DcvUtil::connectCalBusToBackplane(iPinsPerSlot, HF | LF, DISCONNECT);
    } // for (slotItr = slotPinGrpBySlotMap.begin
    g_pmu->init(thcSlotNum);
    if (dcvMode == CALIBRATE)
      g_dcv_meter->DisconnectDVM(thcSlotNum); // disconnect meter
  } // for (cageItr = cagePinGrpBy1Map

  VIDIAG.DisconnectDCV(pins);

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().disableLog();

  // Cal10. Calculate gain and offset cal coefficients and save for use in MI and FI cal and verify.
  //     Equation for applying the cal is Vdmm = gain * Vadc + Voffset. Gain and offset should be
  //     calculated for this equation. These coefficients are used only in DCV and are not
  //     processed by the FPGA.
  if (dcvMode == CALIBRATE) {
    std::set<int> calDataSlots;
    int prevSlot = 0;
    //iterate through each pin stored in vector 
    for (std::vector<PinInfoStatusData>::iterator it = pinInfoStatusData1D.begin(); it != pinInfoStatusData1D.end(); ++it) {
      if (!(*it).meas1D.empty() && (*it).isPass) { //if pin passed then calculate coefficients 
        Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument((*it).slot));
        Helios::HSI2xCalData &calData(Helios::HSI2xCalData::reference(instr->getInstrInfo()));
        if (testType == 1) {
          // ADC test type
          double gain(1.0);
          double offset(0.0);
          // compute gain and offset using the linear regression
          if( !ComputeLinearRegression((*it).meas1D, (*it).expect1D, gain, offset) )
            return false;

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
            calData.factoryCal.adc.accessElement()[(*it).chNum].setDArray(coeffs);

            //Write default cal to unused channel in software cal
            if (prevSlot != (*it).slot) {
              Cosmos::ArrayOfDouble valDefaultArr;
              valDefaultArr = calData.factoryCal.adc.getDefault();
              for (int chIdx = 0; chIdx < NUM_UNUSED_CHANNELS; chIdx++) {
                int chUnused = UNUSED_CHANNELS[chIdx];
                calData.factoryCal.adc.accessElement()[chUnused].setDArray(valDefaultArr);
              }
              prevSlot = (*it).slot;
            }

#if 0
            Cosmos::ConstArrayOfDouble const &adcCoeff(calData.factoryCal.adc.getElement()[(*it).chNum].getDArray());
            std::cout << "ADC Cal: chan=" << ((*it).chNum+1) << ", Offset=" << adcCoeff[Core::InstrCal::COEFF_C0] << ", Gain=" << adcCoeff[Core::InstrCal::COEFF_C1] << std::endl;
#endif
          }
        } else if (testType == 2) {
          // MV test type
          //calculate 3rd order polynomial calfactors
          std::vector<double> coeffs1D;
          if( !CalculatePolyCoef((*it).expect1D, (*it).meas1D, coeffs1D) )
            return false;

          double const offset(coeffs1D[0]);
          double const gain(coeffs1D[1]);
          double const c2(coeffs1D[2]); // 2nd order coefficient
          double const c3(coeffs1D[3]); // 3rd order coefficient

          bool accLogStatus(true);
          logStatus = GenericDlog::DLog(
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
          accLogStatus &= logStatus;

          logStatus = GenericDlog::DLog(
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
          accLogStatus &= logStatus;

          logStatus = GenericDlog::DLog(
            /* testID   */ c2DlogId,
            /* slot     */ (*it).slot,
            /* chan     */ ((*it).chNum+1),
            /* value    */ c2,
            /* expected */ c2Expect,
            /* loLim    */ c2LoLimit,
            /* hiLim    */ c2HiLimit,
            /* scaling  */ DCV::DLOG_SCALE_AUTO,
            /* units    */ DCV::DLOG_UNIT_NONE,
            /* comment  */ c2DlogMsg.str().c_str(),
            /* numDigits*/ DCV::DlogDefaultPrecision,
            /*          */ DCV::STDF_RATIO_LINEAR);
          accLogStatus &= logStatus;

          logStatus = GenericDlog::DLog(
            /* testID   */ c3DlogId,
            /* slot     */ (*it).slot,
            /* chan     */ ((*it).chNum+1),
            /* value    */ c3,
            /* expected */ c3Expect,
            /* loLim    */ c3LoLimit,
            /* hiLim    */ c3HiLimit,
            /* scaling  */ DCV::DLOG_SCALE_AUTO,
            /* units    */ DCV::DLOG_UNIT_NONE,
            /* comment  */ c3DlogMsg.str().c_str(),
            /* numDigits*/ DCV::DlogDefaultPrecision,
            /*          */ DCV::STDF_RATIO_LINEAR);
          accLogStatus &= logStatus;
          status &= accLogStatus;

          if (accLogStatus) {
            Cosmos::ConstArrayOfDouble coeffs(&coeffs1D[0], coeffs1D.size(), false); //take ownership of existing array.
            calData.factoryCal.mv.accessElement()[(*it).chNum].setDArray(coeffs);
            calDataSlots.insert((*it).slot);

            //Write default cal to unused channel in software cal
            if (prevSlot != (*it).slot) {
              Cosmos::ArrayOfDouble valDefaultArr;
              valDefaultArr = calData.factoryCal.mv.getDefault();
              for (int chIdx = 0; chIdx < NUM_UNUSED_CHANNELS; chIdx++) {
                int chUnused = UNUSED_CHANNELS[chIdx];
                calData.factoryCal.mv.accessElement()[chUnused].setDArray(valDefaultArr);
              }
              prevSlot = (*it).slot;
            }

#if 0
            Cosmos::ConstArrayOfDouble const &mvCoeff(calData.factoryCal.mv.getElement()[(*it).chNum].getDArray());
            std::cout << "MV Cal: chan=" << (*it).chNum << ", Offset=" << mvCoeff[Core::InstrCal::COEFF_C0] << ", Gain=" << mvCoeff[Core::InstrCal::COEFF_C1] << ", mvC2=" << mvCoeff[Core::InstrCal::COEFF_C2] << ", mvC3=" << mvCoeff[Core::InstrCal::COEFF_C3] << std::endl;
#endif
          }
        }
      } // if (!(*it).meas1D.empty()
    } // for (std::vector
    // write new real cal to hardware
    for (std::set<int>::iterator slotItr(calDataSlots.begin()); slotItr != calDataSlots.end(); ++slotItr) {
      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(*slotItr));
      Helios::HSI2xCalData &calData(Helios::HSI2xCalData::reference(instr->getInstrInfo()));
      Core::Resource const & rsrc(calData.factoryCal.mv.getManagedRsrcs());
      Core::HWContext::ResourcePusher pusher(hwc, rsrc);
      calData.factoryCal.mv.writeDataToHw(hwc);
    }
  } // if (dcvMode

  return status;
}

/* *************************************************************************
     Implementation of class member functions
 *****************************************************************************
******************************************************************************
Execute method for the PPMU ADC and MV for Calibration/Verify:
------------------------------------------------------------------------------
ADC Cal:
THCTL generates a voltage for the ADC to measure through the PMU cal ports,
all ADC channels at the same time. The DMM measures the voltage at the PMU cal ports.
This cal will be used to make the ADC the reference device for FI and MI cal and verify.
1.  Close VLOW_GND and open VLOW_2V375 and VLOW_NEG1V125 switches (reg CAL_RLY_CAL_1B).
    (wait 1us before step ). This should be default.
2.  Set THCTL FV to 0V and connect to HF and LF.
3.  Connect DMM to HS and LS.
4.  Close EF1_F to EF10_F (reg CAL_RLY_CAL_0) and EF1_S to EF10_S (reg CAL_RLY_CAL_1A) switches.
5.  Set all PMU channels to MV Int-EF/Int-ES (reg PE_CH_MON_CTL) and connect Int-EF/Int-ES to
    EF and ES ports (reg PE_CH_DIAG). This is a per ADC channel and PMU chip cal; therefore,
    it does not matter which channel of the PMU chip is used.
6.  Set THCTL FV=-0.95V (first data point). Should have parameters to set starting, ending,
    and step size for data points.
7.  MV on all ADC channels (avg=64). Verbose bit<1> only works for the last channel measured
    for each ADC channel because of FPGA memory limit.
8.  MV on DMM.
9.  Repeat steps 6 to 8 for other voltage points.
10. Calculate gain and offset cal coefficients and save for use in MI and FI cal and verify.
    Equation for applying the cal is Vdmm = gain * Vadc + Voffset. Gain and offset should be
    calculated for this equation. These coefficients are used only in DCV and are not
    processed by the FPGA.
11. Open EF1_F to EF10_F (reg CAL_RLY_CAL_0) and EF1_S to EF10_S (reg CAL_RLY_CAL_1A) switches.
12. Disconnect Int-EF and Int-ES from EF and ES ports (reg PE_CEN_MON_CTL).
13. Disconnect THCTL and DMM.
------------------------------------------------------------------------------
MV Cal:
THCTL generates a voltage for the ADC to measure through the PMU cal port but referenced
to DUT gnd. This is a cal of the PMU DUT gnd buffers, unity gain buffers, and ADC channels.
The DMM measures the voltage at the PMU cal ports (relative to DUT gnd). Differences from
ADC cal are in bold, but the MV cal is per channel while the ADC cal is per PMU chip.
1. Set THCTL FV to 0V and connect to HF and LF.
2. Connect DMM to HS and LF. If there is current in the LF connection, there may be
   a voltage drop on the LF line, which may create an offset. This would be the case
   if LF is also connected to the THCTL gnd and there is a gnd potential difference
   between THCTL and HSI2x.
3. Close EF1_F to EF10_F (reg CAL_RLY_CAL_0) and EF1_S to EF10_S (reg CAL_RLY_CAL_1A) switches.
4. Set all PMU channels to MV Int-EF/DG (reg PE_CH_MON_CTL) and connect Int-EF to EF ports
   (reg PE_CH_DIAG).
5. Set THCTL FV=-0.95V (first data point). Should have parameters to set starting,
   ending, and step size for data points.
6. MV on all PMU channels (avg=64). Verbose bit<1> only works for the last channel
   measured for each ADC channel because of FPGA memory limit.
7. MV on DMM.
8. Repeat steps 5 to 7 for other voltage points.
9. Calculate 3rd order cal coefficients for each PMU channel and save in reg ADC_CAL.
10. Open EF1_F to EF10_F (reg CAL_RLY_CAL_0) and EF1_S to EF10_S (reg CAL_RLY_CAL_1A) switches.
11. Disconnect Int-EF and Int-ES from EF and ES ports (reg PE_CEN_MON_CTL).
12. Disconnect THCTL and DMM.
------------------------------------------------------------------------------
ADC Vrf:
THCTL generates a voltage for the ADC to measure through all PMU channels, all ADC
channels at the same time.  The average value of all the ADCs will be used as the
reference for error calculation after excluding outliers since the ADCs are more
accurate than THCTL MV and faster than the DMM.
1.  Close VLOW_GND and open VLOW_2V375 and VLOW_NEG1V125 switches (reg CAL_RLY_CAL_1B).
    (wait 1us before step ) This should be default.
2.  Set THCTL FV to 0V and connect to HF and LF.
3.  Close EF1_F to EF10_F (reg CAL_RLY_CAL_0) switches.
4.  Set all PMU channels to MV Int-EF/Int-ES (reg PE_CH_MON_CTL) and connect Int-EF/Int-ES
    to EF and ES ports (reg PE_CH_DIAG).
5.  Set THCTL FV=-1V (first data point). Should have parameters to set starting, ending,
    and step size for data points.
6.  MV on all channels (avg=64). Verbose bit<1> only works for the last channel measured
    for each ADC channel because of FPGA memory limit. We should not make the limits too
    loose or bad data points may get into the calculation of the reference.
7.  Throw out measurements that failed their measurement limits, and calculate avg of
    remaining measurements and use that as reference. Calculate error = measurement - reference.
8.  Repeat steps 5 to 7 for other voltage points.
9.  Open EF1_F to EF10_F (reg CAL_RLY_CAL_0) switches.
10. Disconnect Int-EF and Int-ES from EF and ES ports (reg PE_CEN_MON_CTL).
11. Disconnect THCTL.
------------------------------------------------------------------------------
MV Vrf:
THCTL generates a voltage for the ADC to measure through the PMU cal port but referenced
to DUT gnd. The average value of all the ADCs will be used as the reference for error
calculation after excluding outliers since the ADCs are more accurate than THCTL MV and
faster than the DMM.  Differences from ADC cal are in bold.
1. Set THCTL FV to 0V and connect to HF and LF.
2. Close EF1_F to EF10_F (reg CAL_RLY_CAL_0) switches.
3. Set all PMU channels to MV Int-EF/DG (reg PE_CH_MON_CTL) and connect Int-EF to EF ports
(reg PE_CH_DIAG).
4. Set THCTL FV=-1V (first data point). Should have parameters to set starting, ending,
and step size for data points.
5. MV on all channels (avg=64). Verbose bit<1> only works for the last channel measured
for each ADC channel because of FPGA memory limit.
6. Throw out measurements that failed their measurement limits, and calculate avg of
remaining measurements and use that as reference.  Calculate error = measurement - reference.
7. Repeat steps 4 to 6 for other voltage points.
8. Open EF1_F to EF10_F (reg CAL_RLY_CAL_0) and EF1_S to EF10_S (reg CAL_RLY_CAL_1A) switches.
9. Disconnect Int-EF and Int-ES from EF and ES ports (reg PE_CEN_MON_CTL).
10. Disconnect THCTL.
------------------------------------------------------------------------------

LTXC::DCVAPI::DiagStatus SD_PpmuAdcMv::Execute(const utl_IPinML& iPins)
returns DiagStatus
input : full pin list
*******************************************************************************/
LTXC::DCVAPI::DiagStatus SD_PpmuAdcMv::Execute(const utl_IPinML& iPins)
{
  int dcvModeInt(0);
  int testType(0);
  DiagSupportLib::GetTaskParameter("DcvMode", dcvModeInt, 0 /*default*/);
  DcvMode dcvMode((DcvMode)dcvModeInt);
  DiagSupportLib::GetCharParameter("TestType", testType);
  switch (dcvMode) {
  case CALIBRATE:
    GenericDlog::useRegistry(SD1_cal_Registry);
    break;
  case VERIFY:
    GenericDlog::useRegistry(SD1_vrf_Registry);
    break;
  default:
    break;
  }

  GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  runtest(iPins, dcvMode, testType);   // pass the full pin list
	
  // Return status does not really matter:  the DCV datalogger controls the
  // status displayed in the diag summary, and stored in the PDB.
  return DCVAPI::DIAGSTATUS_PASS;
}

void SD_PpmuAdcMv::TaskSetup(const utl_IPinML& iPins)
{
  PpmuDcvUtil::getInstance()->setDutsafe(iPins, false);
}

void SD_PpmuAdcMv::TaskCleanup(const utl_IPinML& iPins)
{
  PpmuDcvUtil::getInstance()->setDutsafe(iPins, true);
}
