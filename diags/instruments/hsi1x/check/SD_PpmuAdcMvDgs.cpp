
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
// Module: SD_PpmuAdcMvDgs.cpp
//
// Purpose: 
//
// History:
//          10/13/2018 Anthony Thongkham  Rev. 1.0  Created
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
#include "SD_PpmuAdcMvDgs.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::PHX_HSI2x::SEG1::HS2;

SD_PpmuAdcMvDgs::SD_PpmuAdcMvDgs()
{
}

double SD_PpmuAdcMvDgs::readMeasure(Core::HWContext & hwc, double measExpect, int adcAvgCount)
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

  reg.write(PE_CH_MON_CTL,
    PE_CH_MON_CTL_SEL_MON_P_WE     |
    PE_CH_MON_CTL_SEL_AUX_MON_P_WE | (0x6 << PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET) | // 110:MonP - Int-EF
    PE_CH_MON_CTL_SEL_AUX_MON_N_WE | (0x0 << PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET));

  // check for busy status
  {
    Core::RegisterBus &regBus(rsrc.getRegisterBus());
    Core::HwStatus::ItemPtr adcBusyStatus(regBus.getStatusItem("LVLBSY").get());
    Core::HwStatus::TagPtr adcTag(reg.getTag(0)); // Get tag and add ADC Busy == 0, with 10ms timeout.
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

bool SD_PpmuAdcMvDgs::runtest(const utl_IPinML& iPins)
{
  bool status(true);
  bool logStatus(true);

  PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
  utl_IPinMLIter pinItr;

  std::vector<double> testPoints;
  std::vector<double> mvExpects;
  std::vector<double> mvLoLimits;
  std::vector<double> mvHiLimits;

  int verbose(0);
  int numTestPoints(3);
  int adcAvgCount(1);
  double tpFvLow(0.0);
  double tpFvHigh(0.0);
  double mvBaseLimit(0.0);

  double meas1p25V0p1VDgsExpect(0.0);
  double meas1p25V0p1VDgsLoLimit(0.0);
  double meas1p25V0p1VDgsHiLimit(0.0);
  double calc0p1VDgsExpect(0.0);
  double calc0p1VDgsLoLimit(0.0);
  double calc0p1VDgsHiLimit(0.0);

  DiagSupportLib::GetCharParameter("Verbose", verbose);
  DiagSupportLib::GetCharParameter("NumTestPoints", numTestPoints);
  DiagSupportLib::GetCharParameter("AdcAvgCount", adcAvgCount);
  DiagSupportLib::GetCharParameter("TpFvLow",  tpFvLow);
  DiagSupportLib::GetCharParameter("TpFvHigh", tpFvHigh);
  DiagSupportLib::GetCharParameter("MvBaseLimit", mvBaseLimit);

  DiagSupportLib::GetTaskLimits("Meas1p25V0p1VDgs", meas1p25V0p1VDgsExpect, meas1p25V0p1VDgsLoLimit, meas1p25V0p1VDgsHiLimit, 0.0, 0.0, 0.0);
  DiagSupportLib::GetTaskLimits("Calc0p1VDgs", calc0p1VDgsExpect, calc0p1VDgsLoLimit, calc0p1VDgsHiLimit, 0.0, 0.0, 0.0);

  double const step((tpFvHigh - tpFvLow) / (numTestPoints-1));
  for (int idx = 0; idx < numTestPoints; ++idx) {
    double tp(tpFvLow + idx * step);
    testPoints.push_back(tp);
    mvExpects.push_back(tp);
    mvLoLimits.push_back(tp - mvBaseLimit);
    mvHiLimits.push_back(tp + mvBaseLimit);
  }

  int const pmuDlogIdBase(10);
  int const meas1p25V0p1VDgsDlogId(1000);
  int const calc0p1VDgsDlogId(meas1p25V0p1VDgsDlogId + 10);

  std::stringstream meas1p25V0p1VDgsDlogMsg;
  meas1p25V0p1VDgsDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Meas 1.25V_0.1V DGS Raw";
  std::stringstream calc0p1VDgsDlogMsg;
  calc0p1VDgsDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", Calculate 0.1V DGS";

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().enableLog();

  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  // intializing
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

      // Chk1. Set THCTL FV=0V and connect to HF and LF.
      g_pmu->force(slot, 1, 0.0, 16.0, 10.0e-3, 10.0e-3, DcvPmu::ForceVoltage);
      SD1DcvUtil::connectCalBusToBackplane(iPinsPerSlot, HF | LF, CONNECT);

      // Chk2. Close EF1_F to EF10_F switches (reg CAL_RLY_CAL_0).
      SD1DcvUtil::connectSwitchtoCalbus(iPinsPerSlot, EF1|EF2|EF3|EF4|EF5|EF6|EF7|EF8|EF9|EF10, FORCE, CONNECT);

      const Core::Resource groupRsrc(iPinsPerSlot.GetFilteredTesterBusResource());
      Core::HWContext::ResourcePusher slotPush(hwc, groupRsrc);
      reg.setResource(hwc.getResource());

      // Chk0. Disconnect Int-EF from EF ports (reg PE_CEN_MON_CTL bit CON_INT_EF_EF)
      //    and Int-EF from all DUT pins (reg PE_CH_DIAG).
      reg.write(PE_CEN_MON_CTL, PE_CEN_MON_CTL_CON_INT_EF_EF_WE);
      reg.write(PE_CH_DIAG, PE_CH_DIAG_CON_PMU_INT_EF_WE);

      // Chk3. Set all PMU channels to MV Int-EF /DG (reg PE_CH_MON_CTL) and connect CON_INT_EF_EF
      //    (reg PE_CEN_MON_CTL).
      reg.write(PE_CEN_MON_CTL, PE_CEN_MON_CTL_CON_INT_EF_EF_WE | PE_CEN_MON_CTL_CON_INT_EF_EF);

      int pmuDlogId(pmuDlogIdBase);
 
      std::vector<double> measTp1p25V;
      for (int idx = 0; idx < numTestPoints; ++idx) {
        double const testPoint(testPoints[idx]);
        double const mvExpect(mvExpects[idx]);
        double const loLimit(mvLoLimits[idx]);
        double const hiLimit(mvHiLimits[idx]);

        pmuDlogId += 10;

        char tpStr[80];
        sprintf(tpStr, " @ TP %g V", testPoint);
        std::stringstream pmuDlogMsg;
        pmuDlogMsg << DCVAPI::DiagSupportAPI::GetExternalName() << ", PMU Measure" << (tpStr);

        // Chk4. Set THCTL FV=-0.95V (first data point). Should have parameters to set starting,
        //   ending, and step size for data points.
        g_pmu->force(slot, 1, testPoint, 16.0, 10.0e-3, 10.0e-3, DcvPmu::ForceVoltage);
        hwc.usDelay().wait(reg.getTag(100000).get());

        for (RsrcItemIter rItr(groupRsrc); !rItr.atEnd(); ++rItr) {
          // Push resource into the context for access.
          HWContext::ResourcePusher pushit(hwc, *rItr);
          reg.setResource(hwc.getResource());
          int const chan(rItr.getInstrRelativeId());
          int const pmuChan(SD1DcvUtil::getPpmuChan(chan));

          // Chk5. MV on all PMU channels.
          // Use reg PE_CEN_MON_CTL bits SEL_MON to select measurement channel (FPGA already does this).
          reg.write(PE_CEN_MON_CTL, PE_CEN_MON_CTL_SEL_AUX_MON_WE | (pmuChan << PE_CEN_MON_CTL_SEL_AUX_MON_OFFSET));

          double const pmuMeas(readMeasure(hwc, mvExpect, adcAvgCount));

          if (idx == 1) // save the meas value for the second idx or testPoint = 1.25V
            measTp1p25V.push_back(pmuMeas);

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
        }

        // Chk6. Repeat steps 4 and 5 for other voltage points.
      }
      // Chk7. Set THCTL FV=1.25V, and close GSEN_0V1 switch (reg CAL_RLY_CAL_1B).
      g_pmu->force(slot, 1, 1.25, 16.0, 10.0e-3, 10.0e-3, DcvPmu::ForceVoltage);
      SD1DcvUtil::connectSwitchtoCalbus(iPinsPerSlot, GSEN_0V1, OTHER_TYPE, CONNECT);

      // Chk8. MV on all PMU channels, save as TX1P_1.25V_0.1VDGSraw, and
      //    calculate TX1P_0.1VDGS = TX1P_1.25V_0.1VDGSraw - TX1P_1.25V.

      int measIdx(0);
      for (RsrcItemIter rItr(groupRsrc); !rItr.atEnd(); ++rItr, ++measIdx) {
        // Push resource into the context for access.
        HWContext::ResourcePusher pushit(hwc, *rItr);
        reg.setResource(hwc.getResource());
        int const chan(rItr.getInstrRelativeId());

        double const meas1p25V0p1VDgs(readMeasure(hwc, meas1p25V0p1VDgsExpect, adcAvgCount));

        if (verbose & SUPPORT_INFO) {
          logStatus = GenericDlog::DLog(
            /* testID   */ meas1p25V0p1VDgsDlogId,
            /* slot     */ slot,
            /* chan     */ (chan+1),
            /* value    */ meas1p25V0p1VDgs,
            /* expected */ meas1p25V0p1VDgsExpect,
            /* loLim    */ meas1p25V0p1VDgsLoLimit,
            /* hiLim    */ meas1p25V0p1VDgsHiLimit,
            /* scaling  */ DCV::DLOG_SCALE_AUTO,
            /* units    */ DCV::DLOG_UNIT_VOLT,
            /* comment  */ meas1p25V0p1VDgsDlogMsg.str().c_str(),
            /* numDigits*/ DCV::DlogDefaultPrecision,
            /*          */ DCV::STDF_RATIO_LINEAR);
          status &= logStatus;
        }

        double const calc0p1VDgs(meas1p25V0p1VDgs - measTp1p25V[measIdx]);
        logStatus = GenericDlog::DLog(
          /* testID   */ calc0p1VDgsDlogId,
          /* slot     */ slot,
          /* chan     */ (chan+1),
          /* value    */ calc0p1VDgs,
          /* expected */ calc0p1VDgsExpect,
          /* loLim    */ calc0p1VDgsLoLimit,
          /* hiLim    */ calc0p1VDgsHiLimit,
          /* scaling  */ DCV::DLOG_SCALE_AUTO,
          /* units    */ DCV::DLOG_UNIT_VOLT,
          /* comment  */ calc0p1VDgsDlogMsg.str().c_str(),
          /* numDigits*/ DCV::DlogDefaultPrecision,
          /*          */ DCV::STDF_RATIO_LINEAR);
        status &= logStatus;
      }

      reg.setResource(hwc.getResource());
      reg.write(PE_CEN_MON_CTL, PE_CEN_MON_CTL_CON_INT_EF_EF_WE);
      reg.write(PE_CH_MON_CTL, PE_CH_MON_CTL_SEL_AUX_MON_P_WE | PE_CH_MON_CTL_SEL_AUX_MON_N_WE);

      // Chk9. Open EF1_F to EF10_F (reg CAL_RLY_CAL_0) and GSEN_0V1 (reg CAL_RLY_CAL_1B) switches.
      SD1DcvUtil::connectSwitchtoCalbus(iPinsPerSlot, EF1|EF2|EF3|EF4|EF5|EF6|EF7|EF8|EF9|EF10, FORCE, DISCONNECT);
      SD1DcvUtil::connectSwitchtoCalbus(iPinsPerSlot, GSEN_0V1, OTHER_TYPE, DISCONNECT);

      UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "VHS_VHF_N", false);   // K10
      UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "VHF_BHF", false);     // K11
      UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "O_VLS_VLF_N", false); // K12
      UTL_SYSTEMDIAG::SetRelay(thcSlotNum, "R_VLF_BLF", false);   // K14

      // Chk10. Disconnect THCTL.
      g_pmu->gate_off(slot, 1);
      g_pmu->open_relay_cal_bus(slot, 1);

      SD1DcvUtil::connectCalBusToBackplane(iPinsPerSlot, HF | LF, DISCONNECT);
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
Execute method for the PPMU ADC and MV for Calibration/Verify:
------------------------------------------------------------------------------
ADC, MV, DGS checker
THCTL generates a voltage for the ADC to measure through PMU DUT pins. This is
similar to MV cal except no DMM measurement and added DGS check.
0. Disconnect Int-EF from EF ports (reg PE_CEN_MON_CTL bit CON_INT_EF_EF)
   and Int-EF from all DUT pins (reg PE_CH_DIAG).
1. Set THCTL FV=0V and connect to HF and LF.
2. Close EF1_F to EF10_F switches (reg CAL_RLY_CAL_0).
3. Set all PMU channels to MV Int-EF /DG (reg PE_CH_MON_CTL) and connect CON_INT_EF_EF
   (reg PE_CEN_MON_CTL).
4. Set THCTL FV=-0.95V (first data point). Should have parameters to set starting,
   ending, and step size for data points.
5. MV on all PMU channels. Use reg PE_CEN_MON_CTL bits SEL_MON to select measurement channel.
6. Repeat steps 4 and 5 for other voltage points.
7. Set THCTL FV=1.25V, and close GSEN_0V1 switch (reg CAL_RLY_CAL_1B).
8. MV on all PMU channels, save as TX1P_1.25V_0.1VDGSraw, and
   calculate TX1P_0.1VDGS = TX1P_1.25V_0.1VDGSraw-TX1P_1.25V.
9. Open EF1_F to EF10_F (reg CAL_RLY_CAL_0) and GSEN_0V1 (reg CAL_RLY_CAL_1B) switches.
10. Disconnect THCTL.
------------------------------------------------------------------------------
LTXC::DCVAPI::DiagStatus SD_PpmuAdcMvDgs::Execute(const utl_IPinML& iPins)
returns DiagStatus
input : full pin list
*******************************************************************************/
LTXC::DCVAPI::DiagStatus SD_PpmuAdcMvDgs::Execute(const utl_IPinML& iPins)
{
  GenericDlog::useRegistry(SD1_ck_Registry);

  GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  runtest(iPins);   // pass the full pin list
	
  // Return status does not really matter:  the DCV datalogger controls the
  // status displayed in the diag summary, and stored in the PDB.
  return DCVAPI::DIAGSTATUS_PASS;
}

void SD_PpmuAdcMvDgs::TaskSetup(const utl_IPinML& iPins)
{
  PpmuDcvUtil::getInstance()->setDutsafe(iPins, false);
}

void SD_PpmuAdcMvDgs::TaskCleanup(const utl_IPinML& iPins)
{
  PpmuDcvUtil::getInstance()->setDutsafe(iPins, true);
}
