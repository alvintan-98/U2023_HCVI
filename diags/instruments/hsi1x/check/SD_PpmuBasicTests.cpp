
/*************************************************************************\
* (c) Copyright 2012-2013, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: SD_PpmuBasicTests.cpp
//
// Purpose: Contains HSI2x Ppmu Basic Test definition.
//
//
//////////////////////////////////////////////////////////////////////////

#include <cmath>
///#include "SD_PpmuCheckerSupport.h"
#include "dev/DcvReg.h"
#include "dev/PinGroupFilter.h"
#include "PinSupport.h"
#include "genericDlog.h"                  // for GenericDlog::
#include "UDSDiagSupport.h"     // DiagSupportLib::GetTaskParameter
#include "core/testerbus/manager/ThreadInfo.h"
#include "core/testerbus/hwaccess/HWContext.h"                  // LTXC::Core::HWContext
#include "core/testerbus/hwaccess/Register.h"                   // LTXC::Core::Register
#include "libdiags/phx_DcvUtil/phx_digitalUtils.h"

#include "check/SD1_Check_TestID_Registry.h"    // for ck_Registry
#include "SD_PpmuBasicTests.h"               // class definition.
#include "libdiags/DcvUtils/DcvUtils.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "SYSTEMDiag.h"                                         // for UTL_SYSTEMDIAG

#include "EventBusTest.h"
#include "DcvDlogControl.h"  //
#include "XDB/Phoenix/derived/registers/PHX_HSI2x.h"
#include "config/phx_hsi1x/SV3D_RegDefinition.h"
#include "common/SD1_DiagUtil.h"
#include "common/SD_PpmuUtil.h"

#include <sstream>

template<class T>
static std::string SSTR(T && x)
{
  std::ostringstream strm;
  strm << std::dec << x;
  return strm.str();
}

//------------------------------------------------------------------------
// Print debug info
//------------------------------------------------------------------------
#define DIAG_DEBUG(x, y)                                        \
  do {                                                          \
    if (verbose) {                                              \
      cout << left << setw(30) << (x) << ": " << (y) << endl;   \
    }                                                           \
  } while(false)                                                \

#define DIAG_INFO(x)                                            \
  do {                                                          \
    if (verbose) {                                              \
      cout << (x) << endl;                                      \
    }                                                           \
  } while(false)                                                \


#define TOTAL_PES             10
#define ADC_BUSY_TIMEOUT      50

using namespace UTL;
using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;    // for DLOG
using namespace Core;
///using namespace LTXC::PHX_MP1::SEG1;
using namespace LTXC::PHX_HSI2x::SEG1::HS2;

namespace LTXC {
  namespace Core {
    class Register;
  };
};

namespace {
  ///ChkUtils chkUtils;

  // return true is on simulator
  bool isSim() {
    static bool isSim = TesterBusIf::isSimMode();
    return isSim;
  }
}

///ChkUtils BasicTest;
SD_PeIntVoltagesTest PeIntVolt;

//------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------
namespace {
  int verbose=0; // verbosity level for debugging

  // Structure to save original register values
  typedef struct {
    int slot;
    int regAddr;
    int regVal;
  } RegInfo_t;
  vector<RegInfo_t> RegInfo;
}

//------------------------------------------------------------------------
// Check for register LVL_STATUS busy bits:
//------------------------------------------------------------------------
#define CHECK_LEVEL_BUSY(x)                                               \
{                                                                         \
  if (PpmuDcvUtil::getInstance()->checkLevelsBusy(x)) {                   \
    GenericDlog::DLogFailMessage(-1,0,0,"checkLevelsBusy(): timeout",""); \
    return false;                                                         \
  }                                                                       \
}

//*************************************************************************
// Show additional information in the dataviewer window,
// if the environment variable is set to non-zero
//*************************************************************************
static bool debugPrint()
{
  // static causes local variable to be "set on first call".
  // After first call, change this variable in the debugger
  static bool debug_enable = (getenv("DIAG_DEBUG") != 0);
  return debug_enable;
}

//=======================================================================
// Temperature Test
//=======================================================================

/*
** structure to save PE data per slot
*/
struct PeInfo
{
  int    slot;
  double measTempArr[TOTAL_PES];
  bool   isMeasured[TOTAL_PES];
  int    numOfPEs;

  // Initialize PE
  PeInfo(void) {
    numOfPEs = 0;
    for (int i=0; i<TOTAL_PES; i++)
      isMeasured[i] = false;
  }
};
vector<PeInfo> peTempVec;

/**************************************************************************
** Set Levels
***************************************************************************/
void SetLevels(const utl_IPinML& iPins, double vLow, double vHigh)
{
  int  slot, regAddr, wrData;
  char strMsg1[256], strMsg2[125];

  // Get HW context
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register  &reg(hwc.getRegister());

#define USE_GROUP_WRITE
#ifdef USE_GROUP_WRITE
  // Get resources
  const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

  // Program force level for all channels
  for (SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr) {

#else
  // Get resources
  PinGroupFilter filtGrpBy1(iPins, 1);
  utl_IPinML pinGrpBy1(filtGrpBy1.PinMLGroup());
  const Resource rsrcBy1(pinGrpBy1.GetFilteredTesterBusResource());

  // Program force level for all channels
  for (RsrcItemIter rItr(rsrcBy1); !rItr.atEnd(); ++rItr) {
#endif

    HWContext::ResourcePusher pushit(hwc,*rItr );
    reg.setResource(hwc.getResource());
    slot = rItr.getSlotId();
    //int peicRev((reg.read(PE_CEN_CHIP_ID) & PE_CEN_CHIP_ID_DIE_REV) >> PE_CEN_CHIP_ID_DIE_REV_OFFSET);

    // Driver: Program F0 Force Low
    int F0 = int((vLow + 2.91925) / 150e-6);
    regAddr =  PMU_FV_COR;//PE_CH_F0_LVL;
    wrData  =  PMU_FV_COR & F0;
    reg.write(regAddr, wrData);
    snprintf(strMsg1, sizeof(strMsg1), "Slot %2d: reg=0x%04X, "
      "wrData=0x%08X", slot, regAddr, wrData);
    snprintf(strMsg2, sizeof(strMsg2), "Set F0 to %0.2fV", vLow);
    DIAG_DEBUG(strMsg2, strMsg1);

    // Driver: Program F1 Force High
    int F1 = int((vHigh + 2.91925) / 150e-6);
    regAddr =  PMU_VC_COR;//PE_CH_F1_LVL;
    wrData  =  PMU_VC_COR & F1;
    reg.write(regAddr, wrData);
    snprintf(strMsg1, sizeof(strMsg1), "Slot %2d: reg=0x%04X, "
      "wrData=0x%08X", slot, regAddr, wrData);
    snprintf(strMsg2, sizeof(strMsg2), "Set F1 to %0.2fV", vHigh);
    DIAG_DEBUG(strMsg2, strMsg1);

    // Comparator: Program F2 Threshold
    double vThreshold = (vHigh + vLow) / 2;
    int F2 = int((vThreshold + 2.91925) / 150e-6);
    regAddr =  PMU_FI_COR;//PE_CH_F2_LVL;
    wrData  =  PMU_FI_COR & F2;
    reg.write(regAddr, wrData);
    snprintf(strMsg1, sizeof(strMsg1), "Slot %2d: reg=0x%04X, "
      "wrData=0x%08X", slot, regAddr, wrData);
    snprintf(strMsg2, sizeof(strMsg2), "Set F2 to %0.2fV", vThreshold);
    DIAG_DEBUG(strMsg2, strMsg1);

    // Comparator: Selection F2 threshold
    regAddr =  PE_CH_LVL_SEL_PMU_CTL;
    wrData  =  PE_CH_LVL_SEL_PMU_CTL_SEL_CVA_WE |
      (0x0<<PE_CH_LVL_SEL_PMU_CTL_SEL_CVA_OFFSET);
    reg.write(regAddr, wrData);

    snprintf(strMsg1, sizeof(strMsg1), "Slot %2d: reg=0x%04X, "
      "wrData=0x%08X", slot, regAddr, wrData);
    DIAG_DEBUG("Select F2 threshold", strMsg1);
  }
}

/************************************************************************
 * Get PE Temperature
 ************************************************************************/
static bool GetPeTemp(const utl_IPinML& iPins)
{
  bool status = true;
  char dlogMsg[128];
  int  regAddr, rdData, wrData;
  int  adcMeasSamples = 50;
  double  minTemp = 15.0;
  double  maxTemp = 125.0;
  double  readTemp= 0x0;

  PeInfo peInf; // structure to save the PE data per slot

  // Clear structure
  peTempVec.clear();

  // Get HW context
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register &reg(hwc.getRegister());

  // Get resources
  std::vector <int> pmuList;
  SD1DcvUtil::getChanListofPmuChan(0, pmuList);
  PinGroupFilter pmuListPinFilter(iPins, pmuList);
  utl_IPinML pmuListIPinmL(pmuListPinFilter.PinMLGroup());
  Core::Resource rsrc(pmuListIPinmL.GetFilteredTesterBusResource());

  for (SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    int const slot(segItr.getSlotId());
    Core::HWContext::ResourcePusher pushit(hwc, *segItr);
    reg.setResource(hwc.getResource());

    // Enable thermal monitor (PE_CH_PWR_DN1: bit[15])
    regAddr = PE_CH_PWR_DN1;
    wrData  = PE_CH_PWR_DN1_TJ_ON_WE | PE_CH_PWR_DN1_TJ_ON;
    reg.write(regAddr, wrData);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
      "wrData=0x%08X", slot, regAddr, wrData);
    DIAG_DEBUG("Enable thermal monitor", dlogMsg);

    // Enable Central-Bias-On
    regAddr = PE_CEN_PWR_CTL;
    wrData  = PE_CEN_PWR_CTL_CEN_BIAS_ON_WE | PE_CEN_PWR_CTL_CEN_BIAS_ON;
    reg.write(regAddr, wrData);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
      "wrData=0x%08X", slot, regAddr, wrData);
    DIAG_DEBUG("Set Central-Bias-On", dlogMsg);

    // Enable Central Thermal Monitor power
    regAddr = PE_CEN_PWR_DN1;
    wrData  = PE_CEN_PWR_DN1_CEN_TJ_ON_WE | PE_CEN_PWR_DN1_CEN_TJ_ON;
    reg.write(regAddr, wrData);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
      "wrData=0x%08X", slot, regAddr, wrData);
    DIAG_DEBUG("Set Central-Tj-On", dlogMsg);

    // Set to Chip ground and An-Diag (PE_CH_MON_CTL bits[6:4][2:0])
    regAddr = PE_CH_MON_CTL;
    wrData  = PE_CH_MON_CTL_SEL_AUX_MON_N_WE | PE_CH_MON_CTL_SEL_AUX_MON_N    |
              PE_CH_MON_CTL_SEL_AUX_MON_P_WE | PE_CH_MON_CTL_SEL_AUX_MON_P;
    reg.write(regAddr, wrData);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
      "wrData=0x%08X", slot, regAddr, wrData);
    DIAG_DEBUG("Set Ref-GND and An-Diag", dlogMsg);

    // Set to Central-Diag (PE_CH_DIAG bits[4:0])
    regAddr = PE_CH_DIAG;
    wrData  = PE_CH_DIAG_SEL_AD_WE | PE_CH_DIAG_SEL_AD;
    reg.write(regAddr, wrData);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
      "wrData=0x%08X", slot, regAddr, wrData);
    DIAG_DEBUG("Set Central-Diag", dlogMsg);

    // Set Sel-Aux-Mon=0, Central-Tj is routed via Chan#0 Central Diag
    regAddr = PE_CEN_MON_CTL;
    wrData  = (PE_CEN_MON_CTL_AUX_MON_OE_WE  |  PE_CEN_MON_CTL_AUX_MON_OE  |
	       PE_CEN_MON_CTL_AUX_MON_ON_WE  |  PE_CEN_MON_CTL_AUX_MON_ON) |
              (PE_CEN_MON_CTL_SEL_AUX_MON_WE & ~PE_CEN_MON_CTL_SEL_AUX_MON);

    reg.write(regAddr, wrData);

    // Set the sample count
    regAddr = ADC_CSR;
    wrData  = ADC_CSR_SMPL_WE | (adcMeasSamples - 1);
    reg.write(regAddr, wrData);

    // check for busy status
    {
      Core::RegisterBus &regBus((*segItr).getRegisterBus());
      Core::HwStatus::ItemPtr adcBusyStatus(regBus.getStatusItem("LVLBSY").get());
      Core::HwStatus::TagPtr adcTag(reg.getTag(0)); // Get tag and add ADC Busy == 0, with 10ms timeout.
      if (!hwc.isSimMode())
        adcTag->append(Core::HwStatus::Event(adcBusyStatus, Core::HwStatus::IsClear), 1000000);
      reg.waitForTag(adcTag);
    }

    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
      "wrData=0x%08X", slot, regAddr, wrData);
    DIAG_DEBUG("Set Sel-Aux-Mon", dlogMsg);

    // start ADC measurement
    regAddr = ADC_CSR;
    wrData  = ADC_CSR_GO;
    reg.write(regAddr, wrData);

    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
      "wrData=0x%08X", slot, regAddr, wrData);
    DIAG_DEBUG("Set sample cnt & start ADC", dlogMsg);

    {
      Core::RegisterBus &regBus((*segItr).getRegisterBus());
      Core::HwStatus::ItemPtr adcBusyStatus(regBus.getStatusItem("LVLBSY").get());
      Core::HwStatus::TagPtr adcTag(reg.getTag(0)); // Get tag and add ADC Busy == 0, with 10ms timeout.
      if (!hwc.isSimMode())
        adcTag->append(Core::HwStatus::Event(adcBusyStatus, Core::HwStatus::IsClear), 1000000);
      reg.waitForTag(adcTag);
    }
    // Poll on the ADC busy bit to be cleared in LVL_STATUS register
    int adcBusy = 1;
    int timeout = ADC_BUSY_TIMEOUT;
    while (timeout-- && adcBusy) {
      regAddr = LVL_STATUS;
      rdData = reg.read(regAddr);
      adcBusy = rdData & LVL_STATUS_ADC_BUSY;
      snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
        "rdData=0x%08X, loopCnt=%d", slot, regAddr, adcBusy,
        ADC_BUSY_TIMEOUT-timeout);
      DIAG_DEBUG("Read ADC busy bit", dlogMsg);

      // delay 100 usec
      hwc.usDelay().wait(reg.getTag(100).get());
    }
    if (timeout <= 1) { // do dlog if timeout
      snprintf(dlogMsg, sizeof(dlogMsg), "ADC Busy bit has timed out");
      DCV::GenericDlog::DLogFailMessage(slot,0,0,dlogMsg,"");
      return false;
    }
  }  //segment iterator

  for (SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr) {
    for (Core::RsrcItemIter rItr(*segItr); !rItr.atEnd(); ++rItr) {
      int slot = rItr.getSlotId();
      int channel = rItr.getInstrRelativeId();
      int peNum = SD1DcvUtil::getPpmuNumber(channel);

      //==================================
      // Setup ADC measurement
      //==================================
      // regFmt != 0: Push resource into the context for access.
      //        HWContext::ResourcePusher pushit(hwc, rsrcItem);
      ///reg.setResource(rsrcItem);  //hwc.getResource());
      Core::HWContext::ResourcePusher pushit(hwc, *rItr);
      reg.setResource(hwc.getResource());

      //==================================
      // Read ADC measurement
      //==================================

      // Write the start reading address:
      // Since ADC_MEAS_P is on Segment 1, and all segment 1 registers
      // are resurce registers, so we just use "setResource()" and don't
      // need to use "setRegisterBus()"

      wrData = 0;
      regAddr = ADC_MEAS_P;
      reg.write(regAddr, wrData);
      snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
        "wrData=0x%08X", slot, regAddr, wrData);
      DIAG_DEBUG("Write the start address", dlogMsg);

      // Read ADC_MEAS value
      double measSum(0.0);
      regAddr = ADC_MEAS;
      for (int i=0; i<adcMeasSamples; i++) {
        rdData = ((reg.read(regAddr) & ADC_MEAS_DAT)) >> ADC_MEAS_DAT_OFFSET;
        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
          "rdData=0x%08X", slot, regAddr, rdData);
        DIAG_DEBUG("ADC measured value", dlogMsg);
        double const meas(SD1DcvUtil::convertSignInt2Double(rdData, ADC_MEAS_DAT_LSB, ADC_MEAS_DAT));
        measSum += meas;
      }

      // Do the calculation (avarage)
      double const measAvg(measSum/adcMeasSamples);

      readTemp = 24 - (measAvg - 2.08) * 1000/5.6;
      if (isSim()) {
        readTemp = (maxTemp - minTemp) / 2 + minTemp;
      }

      // dlog
      snprintf(dlogMsg, sizeof(dlogMsg), "PE %d Temperature", peNum);
      status &= DCV::GenericDlog::DLog(peNum, dlogMsg, readTemp, minTemp,
        maxTemp, U_deg_C, NULL, slot, channel+1);

      // Save temperature
      peInf.slot               = slot;
      peInf.measTempArr[peNum] = readTemp;   // per PE
      peInf.isMeasured[peNum]  = true;       // this PE is measured
      peInf.numOfPEs           = peNum+1;

      // Clear ADC_ACCUM
      regAddr = ADC_ACCUM;
      wrData  = ADC_ACCUM_TRIGGERED;
      reg.write(regAddr, wrData);
      snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
        "wr=0x%08X", slot, regAddr, wrData);
      DIAG_DEBUG("Clear ADC_ACCUM", dlogMsg);
    }  //port iterator
    peTempVec.push_back(peInf);
  }  //segment iterator
  return status;
}

/************************************************************************
 * Check PE Temperature
 ************************************************************************/
static bool CheckPeTemp(const utl_IPinML& iPins)
{
  bool status=true;
  char dlogMsg[128];
  double lowTemp=0.0, highTemp=0.0, worseDelta=0.0;
  PeInfo peInf; // structure to save the PE data per slot

  double maxTempPE_All = 40;

  // Get PE temperature
  status &= GetPeTemp(iPins);
  if (!status) {
    return status;
  }

  //---------------------------------------------------------
  // PE 0-1: using the same heatsink 1
  // PE 2-3: using the same heatsink 2
  // PE 4-6: using the same heatsink 3
  //---------------------------------------------------------

  //---------------------------------------------------------
  // Delta between the same heatsink
  //---------------------------------------------------------
  vector<PeInfo>::iterator it;

  //---------------------------------------------------------
  // The worse delta between different heatsinks
  //---------------------------------------------------------
  // loop on all the slots in the vector and get the temperature
  for (it=peTempVec.begin(); it<peTempVec.end(); it++) {
    //use this to initialize the low and high temp
    bool firstTime=true;

    for ( int i=0; i<it->numOfPEs; i++) {
      if (it->isMeasured[i]) {
        // Initialize lowTemp and highTemp with the first measured
        if (firstTime) {
          lowTemp  = it->measTempArr[i];
          highTemp = it->measTempArr[i];
          firstTime = false;
        }
        else {
          // set the lowest temp
          if (lowTemp > it->measTempArr[i]) {
            lowTemp = it->measTempArr[i];
          }
          // set the highest temp
          if (highTemp < it->measTempArr[i]) {
            highTemp = it->measTempArr[i];
          }
        }
      }
    }

    if (it->numOfPEs > 2) { //if more than two heatsinks
      worseDelta = highTemp - lowTemp;
      snprintf(dlogMsg, sizeof(dlogMsg), "PE 0-%d worse delta", it->numOfPEs-1);
      status &= GenericDlog::DLog(-1, dlogMsg, worseDelta,
        TR_NO_FLOAT, maxTempPE_All, U_deg_C, NULL, it->slot, 0);
    }
  }
  return status;
}

/************************************************************************
 * PE Internal Voltages Test
 ************************************************************************/
namespace {
  struct PeIntVoltInfo {
    string voltageName;          // voltage name
    const int voltChannel;       // voltage channel (0-31)
    double    voltageExpt;       // expected voltage
    double    voltLoLimit;       // low limit voltage
    double    voltHiLimit;       // high limit voltage
    bool      quickTest;
  };


  PeIntVoltInfo peIntVolt[] =
  {
    //    {
    //      /* name       */ "L-Gnd",
    //      /* channel    */ 0,
    //      /* expected   */ 0.0,
    //      /* loLimit    */ -0.1,
    //      /* hiLimit    */  0.25,
    //      /* quicktest? */ true,
    //    },
    {
      /* name       */ "F-Gnd",
      /* channel    */ 1,
      /* expected   */ 0.0,
      /* loLimit    */ -0.05,
      /* hiLimit    */ 0.05,
      /* quicktest? */ false,
    },
    {
      /* name       */ "S-Gnd",
      /* channel    */ 2,
      /* expected   */ 0.0,
      /* loLimit    */ -0.05,
      /* hiLimit    */ 0.05,
      /* quicktest? */ false,
    },
    {
      /* name       */ "Tj",
      /* channel    */ 3,
      /* expected   */ 1.9,
      /* loLimit    */ 1.3,
      /* hiLimit    */ 2.4,
      /* quicktest? */ true,
    },
    {
      /* name       */ "Ref-Gnd",
      /* channel    */ 4,
      /* expected   */ 0.0,
      /* loLimit    */ -0.1,
      /* hiLimit    */ 0.1,
      /* quicktest? */ true,
    },
    {
      /* name       */ "F0",
      /* channel    */ 8,
      /* expected   */ 0.0,
      /* loLimit    */ -0.25,
      /* hiLimit    */ +0.25,
      /* quicktest? */ false,
    },
    {
      /* name       */ "F1",
      /* channel    */ 9,
      /* expected   */ 1.0,
      /* loLimit    */ 0.75,
      /* hiLimit    */ 1.25,
      /* quicktest? */ false,
    },
    {
      /* name       */ "VTT",
      /* channel    */ 10,
      /* expected   */ 1.0,
      /* loLimit    */ -5.0,
      /* hiLimit    */ +5.0,
      /* quicktest? */ false,
    },
    {
      /* name       */ "F2",
      /* channel    */ 11,
      /* expected   */ 0.5,
      /* loLimit    */ 0.25,
      /* hiLimit    */ 0.75,
      /* quicktest? */ false,
    },
    {
      /* name       */ "Clamp-P",
      /* channel    */ 12,
      /* expected   */ 2.5,
      /* loLimit    */ 2.0,
      /* hiLimit    */ 3.0,
      /* quicktest? */ false,
    },
    {
      /* name       */ "Clamp-N",
      /* channel    */ 13,
      /* expected   */ -0.5,
      /* loLimit    */ -1.0,
      /* hiLimit    */  0.0,
      /* quicktest? */ false,
    },
    {
      /* name       */ "T-Min",
      /* channel    */ 14,
      /* expected   */ 1.3,
      /* loLimit    */ 1.1,
      /* hiLimit    */ 1.5,
      /* quicktest? */ false,
    },
    {
      /* name       */ "T-Max",
      /* channel    */ 15,
      /* expected   */ 0.5,
      /* loLimit    */ 0.3,
      /* hiLimit    */ 0.7,
      /* quicktest? */ false,
    },
    {
      /* name       */ "Int-EF",
      /* channel    */ 16,
      /* expected   */ 0.5,
      /* loLimit    */ 0.25,
      /* hiLimit    */ 0.75,
      /* quicktest? */ false,
    },
    {
      /* name       */ "Int-ES",
      /* channel    */ 17,
      /* expected   */ 0.5,
      /* loLimit    */ 0.25,
      /* hiLimit    */ 0.75,
      /* quicktest? */ false,
    },
    {
      /* name       */ "DAC-Test-1",
      /* channel    */ 18,
      /* expected   */ 0.5,
      /* loLimit    */ 0.3,
      /* hiLimit    */ 0.7,
      /* quicktest? */ false,
    },
    {
      /* name       */ "PMU",
      /* channel    */ 19,
      /* expected   */ 0.0,
      /* loLimit    */ -0.25,
      /* hiLimit    */ 0.25,
      /* quicktest? */ false,
    },
    {
      /* name       */ "PMU-FB",
      /* channel    */ 20,
      /* expected   */ 0.0,
      /* loLimit    */ -0.25,
      /* hiLimit    */ 0.25,
      /* quicktest? */ false,
    },
    {
      /* name       */ "PMU-Out",
      /* channel    */ 21,
      /* expected   */ 0.0,
      /* loLimit    */ -0.25,
      /* hiLimit    */ 0.25,
      /* quicktest? */ false,
    },
    {
      /* name       */ "V-Ref",
      /* channel    */ 22,
      /* expected   */ 1.5,
      /* loLimit    */ 1.0,
      /* hiLimit    */ 2.0,
      /* quicktest? */ true,
    },
    {
      /* name       */ "An-V-Ref",
      /* channel    */ 23,
      /* expected   */ 1.0,
      /* loLimit    */ 0.5,
      /* hiLimit    */ 1.5,
      /* quicktest? */ true,
    },
    {
      /* name       */ "DAC-Test-0",
      /* channel    */ 24,
      /* expected   */ 0.5,
      /* loLimit    */ 0.0,
      /* hiLimit    */ 1.0,
      /* quicktest? */ false,
    },
    //    {
    //      /* name       */ "AN_IN",
    //      /* channel    */ 26,
    //      /* expected   */ 1.5,
    //      /* loLimit    */ 1.0,
    //      /* hiLimit    */ 2.0,
    //      /* quicktest? */ true,
    //    },
    {
      /* name       */ "DG",
      /* channel    */ 27,
      /* expected   */ 0.0,
      /* loLimit    */ -0.1,
      /* hiLimit    */  0.1,
      /* quicktest? */ true,
    },
    {
      /* name       */ "VEE",
      /* channel    */ 28,
      /* expected   */ 2.0,  //-1.5,
      /* loLimit    */ -2.5, //-1.6,
      /* hiLimit    */ 1.5,  //-1.3,
      /* quicktest? */ true,
    },
    {
      /* name       */ "VDD",
      /* channel    */ 29,
      /* expected   */ 1.8,
      /* loLimit    */ 1.4,
      /* hiLimit    */ 2.0,
      /* quicktest? */ true,
    },
    {
      /* name       */ "VCC",
      /* channel    */ 30,
      /* expected   */ 4.7,  //4.4,
      /* loLimit    */ 4.2,
      /* hiLimit    */ 4.95, //4.6,
      /* quicktest? */ true,
    },
    {
      /* name       */ "Central-Diag",
      /* channel    */ 31,
      /* expected   */ 1.9,
      /* loLimit    */ 0.5,
      /* hiLimit    */ 3.0,
      /* quicktest? */ true,
    },
  };
  int const PeIntVoltSize(sizeof(peIntVolt)/sizeof(peIntVolt[0]));

  int RegToSave[] =
  {
    PE_CH_ICLAMP_DPC_CTL,
    PE_CEN_PWR_CTL,
    PE_CEN_MON_CTL,
    PE_CEN_PWR_DN1,
    PE_CH_PWR_DN1,
    PE_CH_LVL_SEL_PMU_CTL,
  };
  int const RegToSaveSize(sizeof(RegToSave)/sizeof(RegToSave[0]));
}

/************************************************************************
 * Save Original Register Values
 ************************************************************************/
void PeIntVoltSaveOrigVal(const utl_IPinML& iPins)
{
  char strMsg[256];
  RegInfo_t RegSaveInfo;

  // Clear vector
  RegInfo.clear();

  // Get HW context
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register &reg(hwc.getRegister());
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

  for (SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    HWContext::ResourcePusher pushit(hwc, *rItr);
    reg.setResource(hwc.getResource());
    int slot = rItr.getSlotId();

    for (int i=0; i<RegToSaveSize; i++)
    {
      int regAddr = RegToSave[i];
      int rdData  = reg.read(regAddr);

      RegSaveInfo.slot    = slot;
      RegSaveInfo.regAddr = regAddr;
      RegSaveInfo.regVal  = rdData;
      RegInfo.push_back(RegSaveInfo);

      if (PeIntVolt.verbose) {
        snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, rd=0x%08X",
          slot, regAddr, rdData);
        string s = SSTR(regAddr);
        printf("%s\n", strMsg);
      }
    }
  }
}

/************************************************************************
 * Restore the Original Register Values
 ************************************************************************/
void PeIntVoltRestoreOrigVal(const utl_IPinML& iPins)
{
  char strMsg[256];
  vector<RegInfo_t>::iterator it;

  // Get HW context
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register &reg(hwc.getRegister());
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

  for (SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    HWContext::ResourcePusher pushit(hwc, *rItr);
    reg.setResource(hwc.getResource());
    int slot = rItr.getSlotId();

    for (it=RegInfo.begin(); it<RegInfo.end(); it++)
    {
      int regAddr = it->regAddr;
      int regVal  = it->regVal;

      if (regAddr == PE_CH_ICLAMP_DPC_CTL) {
        regVal |= PE_CH_ICLAMP_DPC_CTL_DPC_RS_EN_WE |
                  PE_CH_ICLAMP_DPC_CTL_DPC_FL_EN_WE |
                  PE_CH_ICLAMP_DPC_CTL_DPC_FL_WE    |
                  PE_CH_ICLAMP_DPC_CTL_DPC_RS_WE    |
                  PE_CH_ICLAMP_DPC_CTL_ICLMP_WE;
      }
      else if (regAddr == PE_CEN_PWR_CTL) {
        regVal |= PE_CEN_PWR_CTL_R_CK_TERM_WE     |
                  PE_CEN_PWR_CTL_IO_ON_WE         |
                  PE_CEN_PWR_CTL_ALT_T_CK_TERM_WE |
                  PE_CEN_PWR_CTL_CEN_BIAS_ON_WE   |
                  PE_CEN_PWR_CTL_PLL_T_MAX_ON_WE  |
                  PE_CEN_PWR_CTL_PLL_T_MIN_ON_WE  |
                  PE_CEN_PWR_CTL_T_CK_TERM_WE     |
                  PE_CEN_PWR_CTL_AL_PU_WE;
      }
      else if (regAddr == PE_CEN_MON_CTL) {
        regVal |= PE_CEN_MON_CTL_AUX_MON_BP_WE      |
                  PE_CEN_MON_CTL_AUX_MON_ON_WE      |
                  PE_CEN_MON_CTL_CON_INT_EF_EF_WE   |
                  PE_CEN_MON_CTL_SEL_AUX_MON_WE     |
                  PE_CEN_MON_CTL_AUX_MON_OE_WE      |
                  PE_CEN_MON_CTL_MON_BP_WE          |
                  PE_CEN_MON_CTL_MON_ON_WE          |
                  PE_CEN_MON_CTL_CON_INT_ES_ES_WE   |
                  PE_CEN_MON_CTL_SEL_MON_WE         |
                  PE_CEN_MON_CTL_MON_OE_WE;

      }
      else if (regAddr == PE_CEN_PWR_DN1) {
        regVal |= PE_CEN_PWR_DN1_UNUSED4_WE      |
                  PE_CEN_PWR_DN1_SEL_OT_TH_WE    |
                  PE_CEN_PWR_DN1_UNUSED3_WE      |
                  PE_CEN_PWR_DN1_SP_CEN_RST_WE   |
                  PE_CEN_PWR_DN1_CEN_TJ_ON_WE    |
                  PE_CEN_PWR_DN1_UNUSED2_WE      |
                  PE_CEN_PWR_DN1_V_REF_ON_WE     |
                  PE_CEN_PWR_DN1_UNUSED1_WE;
      }
      else if (regAddr == PE_CH_PWR_DN1) {
        regVal |= PE_CH_PWR_DN1_TJ_ON_WE         |
                  PE_CH_PWR_DN1_MI_ILC_ON_WE     |
                  PE_CH_PWR_DN1_ILC_ON_WE        |
                  PE_CH_PWR_DN1_S_GND_ON_WE      |
                  PE_CH_PWR_DN1_F_GND_ON_WE      |
                  PE_CH_PWR_DN1_F2_LVL_ON_WE     |
                  PE_CH_PWR_DN1_CLMP_LVL_ON_WE   |
                  PE_CH_PWR_DN1_VTT_LVL_ON_WE    |
                  PE_CH_PWR_DN1_F1_LVL_ON_WE     |
                  PE_CH_PWR_DN1_F0_LVL_ON_WE     |
                  PE_CH_PWR_DN1_MI_FI_ICI_ON_WE  |
                  PE_CH_PWR_DN1_ICL_ON_WE        |
                  PE_CH_PWR_DN1_PMU_ON_WE        |
                  PE_CH_PWR_DN1_DRV_ON_WE        |
                  PE_CH_PWR_DN1_CH_BIAS_ON_WE    |
                  PE_CH_PWR_DN1_DAC_CEN_ON_WE;
      }
      else if (regAddr == PE_CH_LVL_SEL_PMU_CTL) {
        regVal |= PE_CH_LVL_SEL_PMU_CTL_CON_C_INT_1_WE       |
                  PE_CH_LVL_SEL_PMU_CTL_CON_PMU_COMP_CAP_WE  |
                  PE_CH_LVL_SEL_PMU_CTL_SEL_MI_ICL_WE        |
                  PE_CH_LVL_SEL_PMU_CTL_SEL_VTT_WE           |
                  PE_CH_LVL_SEL_PMU_CTL_SEL_CVA_WE;
      }

      reg.write(regAddr, regVal);
      if (PeIntVolt.verbose) {
        snprintf(strMsg, sizeof(strMsg), "Slot %2d: reg=0x%04X, wr=0x%08X",
          slot, regAddr, regVal);
        printf("%s\n", strMsg);
      }
    }
  }
  SD1DcvUtil::connectSwitchtoCalbus( iPins, EF1 | EF2 | EF3 | EF4 | EF5 | EF6 | EF7 | EF8 | EF9 | EF10, FORCE | SENSE, DISCONNECT);
  SD1DcvUtil::connectSwitchtoCalbus( iPins, R24P9 | R100 | R499 | R2K37 | R10K2 | R47K5 | R200K | R953K, FORCE | SENSE, DISCONNECT);
}

/************************************************************************
 * Test PE Internal Voltages
 ************************************************************************/
bool TestPeIntVoltages(const utl_IPinML& iPins)
{
  bool status=true;
  char dlogMsg[256];
  int  slot, chNum;
  int  regAddr, wrData, rdData;

  // Get HW context
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register &reg(hwc.getRegister());

  // Get resources
  Resource thisSlotRsrc;
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

  //==================================
  // Measurement Setup
  //==================================

  // Program F0=0.0V, F1=1.0V, F2=0.5V
  SetLevels(iPins, 0.0, 1.0);

  for (SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
    HWContext::ResourcePusher pushit(hwc, *rItr);
    reg.setResource(hwc.getResource());
    slot = rItr.getSlotId();

    // Program Current Clamp to half of Imax
    regAddr = PE_CH_ICLAMP_DPC_CTL;
    wrData  = PE_CH_ICLAMP_DPC_CTL_ICLMP_WE | 0x7f;
    reg.write(regAddr, wrData);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
      "wr=0x%08X", slot, regAddr, wrData);
    DIAG_DEBUG("Program ICLAMP", dlogMsg);

    // Enable Central-Bias-On
    regAddr = PE_CEN_PWR_CTL;
    wrData  = PE_CEN_PWR_CTL_CEN_BIAS_ON_WE | PE_CEN_PWR_CTL_CEN_BIAS_ON;
    reg.write(regAddr, wrData);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
      "wr=0x%08X", slot, regAddr, wrData);
    DIAG_DEBUG("Enable Io-On, Central-Bias-On", dlogMsg);

    // Disable Aux Monitor power and connect Aux Monitor Bypass switches
    regAddr =  PE_CEN_MON_CTL;
    wrData  =  PE_CEN_MON_CTL_AUX_MON_ON_WE  | PE_CEN_MON_CTL_AUX_MON_ON;
    reg.write(regAddr, wrData);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
      "wr=0x%08X", slot, regAddr, wrData);
    DIAG_DEBUG("Enable Aux-Mon-On", dlogMsg);

    // Enable V-REF-ON
    regAddr = PE_CEN_PWR_DN1;
    wrData  = PE_CEN_PWR_DN1_V_REF_ON_WE | PE_CEN_PWR_DN1_V_REF_ON;
    reg.write(regAddr, wrData);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
      "wr=0x%08X", slot, regAddr, wrData);
    DIAG_DEBUG("Enable V-Ref-On", dlogMsg);

    // Set Channel Power Down Option1
    regAddr = PE_CH_PWR_DN1;
    wrData  = PE_CH_PWR_DN1_S_GND_ON_WE     | PE_CH_PWR_DN1_S_GND_ON        |
              PE_CH_PWR_DN1_F_GND_ON_WE     | PE_CH_PWR_DN1_F_GND_ON        |
              PE_CH_PWR_DN1_F2_LVL_ON_WE    | PE_CH_PWR_DN1_F2_LVL_ON       |
              PE_CH_PWR_DN1_CLMP_LVL_ON_WE  | PE_CH_PWR_DN1_CLMP_LVL_ON     |
              PE_CH_PWR_DN1_F1_LVL_ON_WE    | PE_CH_PWR_DN1_F1_LVL_ON       |
              PE_CH_PWR_DN1_F0_LVL_ON_WE    | PE_CH_PWR_DN1_F0_LVL_ON       |
              PE_CH_PWR_DN1_MI_FI_ICI_ON_WE | PE_CH_PWR_DN1_MI_FI_ICI_ON    |
              PE_CH_PWR_DN1_PMU_ON_WE       | PE_CH_PWR_DN1_PMU_ON          |
              PE_CH_PWR_DN1_CH_BIAS_ON_WE   | PE_CH_PWR_DN1_CH_BIAS_ON      |
              PE_CH_PWR_DN1_DAC_CEN_ON_WE   | PE_CH_PWR_DN1_DAC_CEN_ON;
    reg.write(regAddr, wrData);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
      "wr=0x%08X", slot, regAddr, wrData);
    DIAG_DEBUG("Set Channel Power Down Option1", dlogMsg);
  }

  SD1DcvUtil::connectSwitchtoCalbus( iPins, R200K, FORCE | SENSE, CONNECT);//4uA range resistor
  SD1DcvUtil::connectSwitchtoCalbus( iPins, EF1 | EF2 | EF3 | EF4 | EF5 | EF6 | EF7 | EF8 | EF9 | EF10, FORCE | SENSE, CONNECT);

  hwc.usDelay().wait(reg.getTag(1000).get());

  // Get resources
  PinGroupFilter filtGrpBy1(iPins, 1);
  utl_IPinML pinGrpBy1(filtGrpBy1.PinMLGroup());
  Resource rsrcBy1(pinGrpBy1.GetFilteredTesterBusResource());

  // Loop on all resources.
  for (RsrcItemIter rItr(rsrcBy1); !rItr.atEnd(); ++rItr)
  {
    HWContext::ResourcePusher pushit(hwc, *rItr);
    reg.setResource(hwc.getResource());
    slot = rItr.getSlotId();
    chNum  = rItr.getInstrRelativeId();
    int chPmu  = SD1DcvUtil::getPpmuChan(chNum);

    // Configure the Sel-VTT mux to make the measurement of VTT: (F0+F1)/2
    regAddr =  PE_CH_LVL_SEL_PMU_CTL;
    wrData  =  PE_CH_LVL_SEL_PMU_CTL_SEL_VTT_WE & ~PE_CH_LVL_SEL_PMU_CTL_SEL_VTT;
    reg.write(regAddr, wrData);
    snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
      "wr=0x%08X", slot, regAddr, wrData);
    DIAG_DEBUG("Set Sel-VTT to (F0+F1)/2", dlogMsg);

    for (int voltIdx=0; voltIdx<PeIntVoltSize; voltIdx++)
    {
      //====================================
      // Test a few PE voltages
      //====================================
      if ((peIntVolt[voltIdx].quickTest==false) &&
          (PeIntVolt.testAllVolts==false)){
        continue;   // skip to next for loop iteration
      }

      // Select voltage channel
      regAddr =  PE_CH_DIAG;
      wrData  =  PE_CH_DIAG_SEL_AD_WE | (PE_CH_DIAG_SEL_AD & peIntVolt[voltIdx].voltChannel);
      reg.write(regAddr, wrData);
      snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: ch=%2d, reg=0x%04X, "
        "wr=0x%08X", slot, chNum, regAddr, wrData);
      DIAG_DEBUG("Select voltage channel", dlogMsg);

      // Select An-Diag and Ref-Gnd
      regAddr = PE_CH_MON_CTL;
      wrData  = PE_CH_MON_CTL_SEL_AUX_MON_P_WE | PE_CH_MON_CTL_SEL_AUX_MON_P    |
                PE_CH_MON_CTL_SEL_AUX_MON_N_WE | PE_CH_MON_CTL_SEL_AUX_MON_N;
      reg.write(regAddr, wrData);
      snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: ch=%2d, reg=0x%04X, "
        "wr=0x%08X", slot, chNum, regAddr, wrData);
      DIAG_DEBUG("Select An-Diag and Ref-Gnd", dlogMsg);

      // Disable Aux Monitor power, connect Aux Monitor Bypass switches
      // and connect Int-EF to E_F, Int-ES to E_S
      regAddr =  PE_CEN_MON_CTL;
      wrData  =  PE_CEN_MON_CTL_AUX_MON_OE_WE    | (0x0<<PE_CEN_MON_CTL_AUX_MON_OE_OFFSET)    |
                 PE_CEN_MON_CTL_AUX_MON_BP_WE    | PE_CEN_MON_CTL_AUX_MON_BP                  |
                 PE_CEN_MON_CTL_CON_INT_ES_ES_WE | (0x1<<PE_CEN_MON_CTL_CON_INT_ES_ES_OFFSET) |
                 PE_CEN_MON_CTL_CON_INT_EF_EF_WE | (0x1<<PE_CEN_MON_CTL_CON_INT_EF_EF_OFFSET) |
                 PE_CEN_MON_CTL_SEL_AUX_MON_WE   | ((chPmu)<<PE_CEN_MON_CTL_SEL_AUX_MON_OFFSET);
      reg.write(regAddr, wrData);
      snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: ch=%2d, reg=0x%04X, "
        "wr=0x%08X", slot, chNum, regAddr, wrData);
      DIAG_DEBUG("Connect Aux mon bypass switch", dlogMsg);

      // Set the sample count
      int adcMeasSamples = 50;
      regAddr = ADC_CSR;
      wrData  = ADC_CSR_SMPL_WE | (adcMeasSamples - 1);
      reg.write(regAddr, wrData);

      // check for busy status
      {
        Core::RegisterBus &regBus((*rItr).getRegisterBus());
        Core::HwStatus::ItemPtr adcBusyStatus(regBus.getStatusItem("LVLBSY").get());
        Core::HwStatus::TagPtr adcTag(reg.getTag(1000)); // Get tag and add ADC Busy == 0, with 10ms timeout.
        if (!hwc.isSimMode())
          adcTag->append(Core::HwStatus::Event(adcBusyStatus, Core::HwStatus::IsClear), 1000000);
        reg.waitForTag(adcTag);
      }

      // start ADC measurement
      regAddr = ADC_CSR;
      wrData  = ADC_CSR_GO;
      reg.write(regAddr, wrData);

      snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: ch=%2d, reg=0x%04X, "
        "wr=0x%08X", slot, chNum, regAddr, wrData);
      DIAG_DEBUG("Set sample cnt & start ADC", dlogMsg);

      {
        Core::RegisterBus &regBus((*rItr).getRegisterBus());
        Core::HwStatus::ItemPtr adcBusyStatus(regBus.getStatusItem("LVLBSY").get());
        Core::HwStatus::TagPtr adcTag(reg.getTag(0)); // Get tag and add ADC Busy == 0, with 10ms timeout.
        if (!hwc.isSimMode())
          adcTag->append(Core::HwStatus::Event(adcBusyStatus, Core::HwStatus::IsClear), 1000000);
        reg.waitForTag(adcTag);
      }

      // Poll on the ADC busy bit to be cleared in LVL_STATUS register
      int adcBusy = 1;
      int timeout = ADC_BUSY_TIMEOUT;
      while (timeout-- && adcBusy) {
        regAddr = LVL_STATUS;
        rdData = reg.read(regAddr);
        adcBusy = rdData & LVL_STATUS_ADC_BUSY;
        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: ch=%2d, reg=0x%04X, "
          "rd=0x%08X, loopCnt=%d", slot, chNum, regAddr, adcBusy,
          ADC_BUSY_TIMEOUT-timeout);
        DIAG_DEBUG("Read ADC busy bit", dlogMsg);

        // delay 100 usec
        hwc.usDelay().wait(reg.getTag(100).get());
      }
      if (timeout <= 1) { // do dlog if timeout
        snprintf(dlogMsg, sizeof(dlogMsg), "ADC Busy bit has timed out");
        DCV::GenericDlog::DLogFailMessage(slot,chNum,0,dlogMsg,"");
        return false;
      }

      //==================================
      // Read ADC measurement
      //==================================

      // Write the start reading address:
      // Since ADC_MEAS_P is on Segment 1, and all segment 1 registers
      // are resource registers, so we just use "setResource()" and don't
      // need to use "setRegisterBus()"

      // Read data from the beginning
      wrData = 0;
      regAddr = ADC_MEAS_P;
      reg.write(regAddr, wrData);
      snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: ch=%2d, reg=0x%04X, "
        "wr=0x%08X", slot, chNum, regAddr, wrData);
      DIAG_DEBUG("Write the start address", dlogMsg);

      // Read ADC_MEAS value
      double measSum(0.0);
      regAddr = ADC_MEAS;
      for (int i=0; i<adcMeasSamples; i++) {
        rdData = ((reg.read(regAddr) & ADC_MEAS_DAT)) >> ADC_MEAS_DAT_OFFSET;
        snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: ch=%2d, reg=0x%04X, "
          "rd=0x%08X", slot, chNum, regAddr, rdData);
        DIAG_DEBUG("ADC measured value", dlogMsg);
        double const meas(SD1DcvUtil::convertSignInt2Double(rdData, ADC_MEAS_DAT_LSB, ADC_MEAS_DAT));
        measSum += meas;
      }

      // Do the calculation (avarage)
      double measAvg(measSum/adcMeasSamples);

      int    testId(100000 + voltIdx);

      if (voltIdx == (PeIntVoltSize-1)) // change the last voltage name   WHY?????
      {
        testId = 100000 + voltIdx + chPmu;

        switch (chPmu) {
          case 0:
            peIntVolt[voltIdx].voltageName = "Central-Tj";
            peIntVolt[voltIdx].voltageExpt = 1.9;
            peIntVolt[voltIdx].voltLoLimit = 0.5;
            peIntVolt[voltIdx].voltHiLimit = 3.0;
            break;
          case 1:
            peIntVolt[voltIdx].voltageName = "OT-Threshold";
            peIntVolt[voltIdx].voltageExpt = 1.9;
            peIntVolt[voltIdx].voltLoLimit = 0.5;
            peIntVolt[voltIdx].voltHiLimit = 3.0;
            break;
          case 2:
            peIntVolt[voltIdx].voltageName = "V-Ref-DAC";
            peIntVolt[voltIdx].voltageExpt = 1.9;
            peIntVolt[voltIdx].voltLoLimit = 0.5;
            peIntVolt[voltIdx].voltHiLimit = 3.0;
            break;
          case 3:
            peIntVolt[voltIdx].voltageName = "DAC-GND";
            peIntVolt[voltIdx].voltageExpt = 0.0;
            peIntVolt[voltIdx].voltLoLimit = -0.05;
            peIntVolt[voltIdx].voltHiLimit = 0.05;
            break;
          case 4:
            peIntVolt[voltIdx].voltageName = "REF-GND-TOP";
            peIntVolt[voltIdx].voltageExpt = 0.0;
            peIntVolt[voltIdx].voltLoLimit = -0.05;
            peIntVolt[voltIdx].voltHiLimit = 0.05;
            break;
          case 5:
            peIntVolt[voltIdx].voltageName = "VCC-Reg-TOP";
            peIntVolt[voltIdx].voltageExpt = 3.5;
            peIntVolt[voltIdx].voltLoLimit = 2.5;
            peIntVolt[voltIdx].voltHiLimit = 4.5;
            break;
          case 6:
            peIntVolt[voltIdx].voltageName = "REF-GND-Mid";
            peIntVolt[voltIdx].voltageExpt = 0.0;
            peIntVolt[voltIdx].voltLoLimit = -0.05;
            peIntVolt[voltIdx].voltHiLimit = 0.05;
            break;
          case 7:
            peIntVolt[voltIdx].voltageName = "REF-GND-Bottom";
            peIntVolt[voltIdx].voltageExpt = 0.0;
            peIntVolt[voltIdx].voltLoLimit = -0.05;
            peIntVolt[voltIdx].voltHiLimit = 0.05;
            break;
          case 8:
            peIntVolt[voltIdx].voltageName = "BG-TC-Adj";
            peIntVolt[voltIdx].voltageExpt = 0.5;
            peIntVolt[voltIdx].voltLoLimit = 0.0;
            peIntVolt[voltIdx].voltHiLimit = 1.0;
            break;
          case 9:
            continue; // skip the PLL-Tmax since it is not set up properly
#if 0
            peIntVolt[voltIdx].voltageName = "PLL-Tmax";
            peIntVolt[voltIdx].voltageExpt = 1.9;
            peIntVolt[voltIdx].voltLoLimit = 1.7;
            peIntVolt[voltIdx].voltHiLimit = 2.1;
            break;
#endif
          case 10:
            continue; // skip the PLL-Tmin since it is not set up properly
#if 0
            peIntVolt[voltIdx].voltageName = "PLL-Tmin";
            peIntVolt[voltIdx].voltageExpt = 1.9;
            peIntVolt[voltIdx].voltLoLimit = 1.7;
            peIntVolt[voltIdx].voltHiLimit = 2.1;
            break;
#endif
          case 11:
            peIntVolt[voltIdx].voltageName = "VCC-Reg-Bottom";
            peIntVolt[voltIdx].voltageExpt = 3.5;
            peIntVolt[voltIdx].voltLoLimit = 3.0;
            peIntVolt[voltIdx].voltHiLimit = 4.0;
            break;
        }
      }

      if (isSim()) {
        measAvg = (peIntVolt[voltIdx].voltHiLimit -
                 peIntVolt[voltIdx].voltLoLimit) / 2 +
                 peIntVolt[voltIdx].voltLoLimit;
      }

      if (peIntVolt[voltIdx].voltageName == "Tj")
        DcvDlogControl::SetStdfEnable(false);
      else
        DcvDlogControl::SetStdfEnable(true);

      // dlog
      status &= DCV::GenericDlog::DLog(
      /* testID   */ testId,
      /* slot     */ slot,
      /* chan     */ chNum+1,
      /* value    */ measAvg,
      /* expected */ peIntVolt[voltIdx].voltageExpt,
      /* loLim    */ peIntVolt[voltIdx].voltLoLimit,
      /* hiLim    */ peIntVolt[voltIdx].voltHiLimit,
      /* scaling  */ DCV::DLOG_SCALE_NONE,
      /* units    */ DCV::DLOG_UNIT_VOLT,
      /* comment  */ peIntVolt[voltIdx].voltageName.c_str(),
      /* digits   */ 3);

      // Clear ADC_ACCUM
      regAddr = ADC_ACCUM;
      wrData  = ADC_ACCUM_TRIGGERED;
      reg.write(regAddr, wrData);
      snprintf(dlogMsg, sizeof(dlogMsg), "Slot %2d: reg=0x%04X, "
        "wr=0x%08X", slot, regAddr, wrData);
      DIAG_DEBUG("Clear ADC_ACCUM", dlogMsg);
    }
  }
  return status;
}

//=======================================================================
// MPT_TemperatureTest::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus SD_PmuTemperatureTest::Execute(const utl_IPinML& iPins)
{
  bool status=true;

  // Log test title
  GenericDlog::useRegistry(SD1_ck_Registry);
  GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  // Get task parameters
  DiagSupportLib::GetCharParameter("Verbose", verbose);
  ///BasicTest.verbose = verbose;

  // Get resource
  std::vector <int> pmuList;
  SD1DcvUtil::getChanListofPmuChan(0, pmuList);
  PinGroupFilter filtGrpBy12(iPins, pmuList);
  utl_IPinML pinGrpBy12(filtGrpBy12.PinMLGroup());

  SlotIPinMLMap slotPinGrpBy12Map(filtGrpBy12.SlotPinMLGroupMap());
  SlotIPinMLMap::iterator slotItr;

  // Loop through all slots
  for (slotItr  = slotPinGrpBy12Map.begin(); slotItr != slotPinGrpBy12Map.end(); slotItr++ )
  {
    utl_IPinML ThisSlotPinMl =((*slotItr).second);

    // Start the test
    status = CheckPeTemp(ThisSlotPinMl);
  }
  return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

void SD_PmuTemperatureTest::TaskSetup(const utl_IPinML& iPins)
{
  PpmuDcvUtil::getInstance()->setDutsafe(iPins, false);
}

void SD_PmuTemperatureTest::TaskCleanup(const utl_IPinML& iPins)
{
  PpmuDcvUtil::getInstance()->setDutsafe(iPins, true);
}

//*************************************************************************
// InitParams is intended for initializing task data, such as
// characterization parameters.  It is called once per session.
//*************************************************************************
void SD_PeIntVoltagesTest::InitParams(const utl_IPinML& iPins)
{
  if (debugPrint()) {
    std::cout << "SD_PeIntVoltagesTest::InitParams(const utl_IPinML& iPins)" << std::endl;
  }
  DiagSupportAPI::GetTaskParameter("Verbose",          PeIntVolt.verbose, 0);
  DiagSupportAPI::GetTaskParameter("TestAllPeVoltages",PeIntVolt.testAllVolts,false);
}

//*************************************************************************
// GetParams is intended for retrieving task data, such as characterization
// parameters from the SMC gui.
//*************************************************************************
void SD_PeIntVoltagesTest::GetParams()
{
  if (debugPrint()) {
    std::cout << "SD_PeIntVoltagesTest::GetParams()" << std::endl;
  }
  DiagSupportAPI::GetCharParameter("Verbose",          PeIntVolt.verbose);
  DiagSupportAPI::GetCharParameter("TestAllPeVoltages",PeIntVolt.testAllVolts);
}

//*************************************************************************
// Setup is intended for initializing hardware.
// It is called once per task execution.
//*************************************************************************
void SD_PeIntVoltagesTest::TaskSetup(const utl_IPinML& iPins)
{
  if (debugPrint()) {
    std::cout << "SD_PeIntVoltagesTest::TaskSetup(const utl_IPinML& iPins)" << std::endl;
  }

  PpmuDcvUtil::getInstance()->setDutsafe(iPins, false);

  // Save original register values
  PeIntVoltSaveOrigVal(iPins);
}

//*************************************************************************
// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
//*************************************************************************
void SD_PeIntVoltagesTest::TaskCleanup(const utl_IPinML& iPins)
{
  if (debugPrint()) {
    std::cout << "SD_PeIntVoltagesTest::TaskCleanup(const utl_IPinML& iPins)" << std::endl;
  }

  // Restore the original register values back
  PeIntVoltRestoreOrigVal(iPins);

  PpmuDcvUtil::getInstance()->setDutsafe(iPins, true);
}

//*************************************************************************
// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
//*************************************************************************
void SD_PeIntVoltagesTest::UpdateCharParams(const utl_IPinML& iPins)
{
  if (debugPrint()) {
    std::cout << "SD_PeIntVoltagesTest::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;
  }
}

//=======================================================================
// SD_PeIntVoltagesTest::Execute()
//=======================================================================
LTXC::DCVAPI::DiagStatus SD_PeIntVoltagesTest::Execute(const utl_IPinML& iPins)
{
  bool status=true;

  // Log test title
  GenericDlog::useRegistry(SD1_ck_Registry);
  GenericDlog::DLogTestTitle(DCVAPI::DiagSupportAPI::GetExternalName());

  // Init and Setup
  GetParams();

  // Start the test
  status = TestPeIntVoltages(iPins);

  return status ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}
