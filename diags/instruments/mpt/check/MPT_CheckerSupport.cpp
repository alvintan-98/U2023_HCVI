
/*************************************************************************\
* (c) Copyright 2013, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: MPT_CheckerSupport.cpp
//
// Purpose: Utility functions for use by checker.
//
// History:
//          06/27/2013 Ming Fu.  Created
//
//////////////////////////////////////////////////////////////////////////
#include "MPT_CheckerSupport.h"
#include "core/testerbus/manager/TesterBusIf.h"
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "core/testerbus/resource/SegmentRsrcIter.h"
#include "dev/UTLDriver.h"                        // for UTL_DRIVER

using namespace UTL;
using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;    // for DLOG
using namespace Core;
using namespace LTXC::PHX_MP1::SEG1;
using namespace LTXC::PHX_MP1::SEG1::PAT;

namespace LTXC {
  namespace Core {
    class Register;
  };
};

namespace {
    // return true is on simulator
    bool isSim() {
        static bool isSim = TesterBusIf::isSimMode();
        return isSim;
    }

    int const PORT_REV7(7);
}

ChkUtils::~ChkUtils() {}

/**************************************************************************/


/*
** Set PE to default values
*/
void ChkUtils::SetPeToDefaultValues(const utl_IPinML& iPins)
{
  Resource thisSlotRsrc;
  Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register &reg(hwc.getRegister());

  //loop on all resources.
  for (SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
  {
    reg.setResource(*slotItr);

    // Enable path ctl
    reg.write(PAT::PE_CH_EN_PATH_CTL,
                PAT::PE_CH_EN_PATH_CTL_SEL_FEA_EN_WE   | PAT::PE_CH_EN_PATH_CTL_SEL_FEA_EN  |
                PAT::PE_CH_EN_PATH_CTL_SEL_FD_EN_WE    | PAT::PE_CH_EN_PATH_CTL_SEL_FD_EN   |
                PAT::PE_CH_EN_PATH_CTL_SEL_SYNC_EN_WE  | PAT::PE_CH_EN_PATH_CTL_SEL_SYNC_EN |
                PAT::PE_CH_EN_PATH_CTL_SEL_ASYNC_EN_WE |
                PAT::PE_CH_EN_PATH_CTL_SEL_PAT_EN_WE   | PAT::PE_CH_EN_PATH_CTL_SEL_PAT_EN  |
                PAT::PE_CH_EN_PATH_CTL_SEL_DIAG_EN_WE  |
                PAT::PE_CH_EN_PATH_CTL_SP_EN_WE        );

    // Data Path Ctl
    reg.write(PAT::PE_CH_DA_PATH_CTL,
                PAT::PE_CH_DA_PATH_CTL_1_2_POL_WE          |
                PAT::PE_CH_DA_PATH_CTL_HIZ_MD_WE           |
                PAT::PE_CH_DA_PATH_CTL_HOLD_DATA_WE        |
                PAT::PE_CH_DA_PATH_CTL_HOLD_EN_WE          |
                PAT::PE_CH_DA_PATH_CTL_SEL_FEA_DA_WE       | PAT::PE_CH_DA_PATH_CTL_SEL_FEA_DA    |
                PAT::PE_CH_DA_PATH_CTL_SEL_FD_DA_WE        | PAT::PE_CH_DA_PATH_CTL_SEL_FD_DA  |
                PAT::PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_WE   |
                PAT::PE_CH_DA_PATH_CTL_SEL_PAT_FB_WE       |
                PAT::PE_CH_DA_PATH_CTL_SEL_PE_BP_FB_WE     |
                PAT::PE_CH_DA_PATH_CTL_SEL_ASYNC_DA_WE     |
                PAT::PE_CH_DA_PATH_CTL_SEL_T_CK_WE         |
                PAT::PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE       |
                PAT::PE_CH_DA_PATH_CTL_SEL_DIAG_D_WE       |
                PAT::PE_CH_DA_PATH_CTL_SP_D_WE             );

    // Compare A path ctl
    reg.write(PAT::PE_CH_CMP_PATH_CTL,
                PAT::PE_CH_CMP_PATH_CTL_SEL_DIAG_CK_WE       |
                PAT::PE_CH_CMP_PATH_CTL_COMP_CK_POLARITY_WE  |
                PAT::PE_CH_CMP_PATH_CTL_TOGGLE_MODE_WE       |
                PAT::PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT_WE    | PAT::PE_CH_CMP_PATH_CTL_SEL_COMP_A_OUT |
                PAT::PE_CH_CMP_PATH_CTL_SEL_ALT_CA_WE        |
                PAT::PE_CH_CMP_PATH_CTL_SEL_FEA_CA_WE        |                                        // CA-Source (FEA Bypassed)
                PAT::PE_CH_CMP_PATH_CTL_SEL_CA_DIG_DIAG_WE   |
                PAT::PE_CH_CMP_PATH_CTL_SEL_CA_DIAG_WE       |
                PAT::PE_CH_CMP_PATH_CTL_SEL_PE_DIAG_WE       | PAT::PE_CH_CMP_PATH_CTL_SEL_PE_DIAG    |
                PAT::PE_CH_CMP_PATH_CTL_SEL_CA_SRC_WE        | PAT::PE_CH_CMP_PATH_CTL_SEL_CA_SRC     |
                PAT::PE_CH_CMP_PATH_CTL_SEL_RT_CA_SRC_WE     |
                PAT::PE_CH_CMP_PATH_CTL_SEL_CA_WE            | PAT::PE_CH_CMP_PATH_CTL_SEL_CA         |
                PAT::PE_CH_CMP_PATH_CTL_SP_CA_WE             );

    // Ch pwr dn1
    reg.write(PAT::PE_CH_PWR_DN1,
              PAT::PE_CH_PWR_DN1_TJ_ON_WE         |
              PAT::PE_CH_PWR_DN1_TJ_ON |
              PAT::PE_CH_PWR_DN1_MI_ILC_ON_WE     |
              PAT::PE_CH_PWR_DN1_ILC_ON_WE        |
              PAT::PE_CH_PWR_DN1_S_GND_ON_WE      |
              PAT::PE_CH_PWR_DN1_S_GND_ON       |
              PAT::PE_CH_PWR_DN1_F_GND_ON_WE      |
              PAT::PE_CH_PWR_DN1_F_GND_ON       |
              PAT::PE_CH_PWR_DN1_F2_LVL_ON_WE     |
              PAT::PE_CH_PWR_DN1_F2_LVL_ON      |
              PAT::PE_CH_PWR_DN1_CLMP_LVL_ON_WE   |
              PAT::PE_CH_PWR_DN1_CLMP_LVL_ON    |
              PAT::PE_CH_PWR_DN1_VTT_LVL_ON_WE    |
              PAT::PE_CH_PWR_DN1_VTT_LVL_ON     |
              PAT::PE_CH_PWR_DN1_F1_LVL_ON_WE     |
              PAT::PE_CH_PWR_DN1_F1_LVL_ON      |
              PAT::PE_CH_PWR_DN1_F0_LVL_ON_WE     |
              PAT::PE_CH_PWR_DN1_F0_LVL_ON      |
              PAT::PE_CH_PWR_DN1_MI_FI_ICI_ON_WE  |
              PAT::PE_CH_PWR_DN1_MI_FI_ICI_ON   |
              PAT::PE_CH_PWR_DN1_ICL_ON_WE        |
              PAT::PE_CH_PWR_DN1_ICL_ON         |
              PAT::PE_CH_PWR_DN1_PMU_ON_WE        |
              PAT::PE_CH_PWR_DN1_PMU_ON         |
              PAT::PE_CH_PWR_DN1_DRV_ON_WE        |
              PAT::PE_CH_PWR_DN1_DRV_ON         |
              PAT::PE_CH_PWR_DN1_CH_BIAS_ON_WE    |
              PAT::PE_CH_PWR_DN1_CH_BIAS_ON     |
              PAT::PE_CH_PWR_DN1_DAC_CEN_ON_WE    |
              PAT::PE_CH_PWR_DN1_DAC_CEN_ON     );

    // Ch Monitor Ctl
    reg.write(PAT::PE_CH_MON_CTL,
              PAT::PE_CH_MON_CTL_SEL_AUX_MON_N_WE  |
              (0x7 << PAT::PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET) |
              PAT::PE_CH_MON_CTL_SEL_AUX_MON_P_WE  |
              (0x7 << PAT::PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET) |
              PAT::PE_CH_MON_CTL_SEL_MON_N_WE      |
              PAT::PE_CH_MON_CTL_SEL_MON_P_WE      );
  }  //slot loop

  for (SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
  {
      HWContext::ResourcePusher slotPush(hwc, *slotItr);
      Core::Resource diffNegRsrcs("MP1_IODIFF_NEG");//9,11,21,23,33,35,45,47,57,59,71,83
      diffNegRsrcs &= hwc.getResource(); // only select this segment.
      reg.setResource(diffNegRsrcs);

      // Data Path Ctl
      reg.write(PE_CH_DA_PATH_CTL,
		PE_CH_DA_PATH_CTL_1_2_POL_WE          | PE_CH_DA_PATH_CTL_1_2_POL |
		PE_CH_DA_PATH_CTL_HIZ_MD_WE           |
		PE_CH_DA_PATH_CTL_HOLD_DATA_WE        |
		PE_CH_DA_PATH_CTL_HOLD_EN_WE          |
		PE_CH_DA_PATH_CTL_SEL_FEA_DA_WE       | PE_CH_DA_PATH_CTL_SEL_FEA_DA |
		PE_CH_DA_PATH_CTL_SEL_FD_DA_WE        | PE_CH_DA_PATH_CTL_SEL_FD_DA  |
		PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_WE   | (0x1 << PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_OFFSET) |
		PE_CH_DA_PATH_CTL_SEL_PAT_FB_WE       |
		PE_CH_DA_PATH_CTL_SEL_PE_BP_FB_WE     |
		PE_CH_DA_PATH_CTL_SEL_ASYNC_DA_WE     |
		PE_CH_DA_PATH_CTL_SEL_T_CK_WE         |
		PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE       | PE_CH_DA_PATH_CTL_SEL_PAT_DA |
		PE_CH_DA_PATH_CTL_SEL_DIAG_D_WE       |
		PE_CH_DA_PATH_CTL_SP_D_WE             );
  }  //slot loop

  for (SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
  {
      HWContext::ResourcePusher slotPush(hwc, *slotItr);
      Core::Resource allClocksRsrcs("MP1_CLOCK");//10,11,22,23,34,35,46,47,58,59,70,71,82,83
      allClocksRsrcs &= hwc.getResource(); // only select this segment.
      reg.setResource(allClocksRsrcs);

      // Data Path Ctl
      reg.write(PE_CH_DA_PATH_CTL,
                PE_CH_DA_PATH_CTL_SEL_T_CK_WE |  PE_CH_DA_PATH_CTL_SEL_T_CK );
  }  //slot loop
}

/**************************************************************************
** Instrument Reset
***************************************************************************/
void ChkUtils::FullReset(const utl_IPinML& iPins)
{
  int resetWaitDly(1000); // Wait 1000us after issuing an SBUS reset

  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register  &reg(hwc.getRegister());
  const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

  //========================
  // Reset FPGAs
  //========================
  for (SlotRsrcIter slotItr(rsrc); !slotItr.atEnd(); ++slotItr)
  {
    HWContext::ResourcePusher pushit(hwc,*slotItr );
    reg.setResource(hwc.getResource());

    int errBits = reg.read(CPIN::SBUS_STAT) &
                          (CPIN::SBUS_STAT_SB_OFF |
                           CPIN::SBUS_STAT_SB_TO  |
                           CPIN::SBUS_STAT_SB_ERR);
    if (errBits != 0) {

      // Reset CPIN
      reg.write(CPIN::SBUS_CTL, CPIN::SBUS_CTL_RST);

      hwc.usDelay().wait(reg.getTag(resetWaitDly).get());
    }
  }

  //========================
  // Driver reset
  //========================
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
  dvrMgr->GetDriver("mp1_ppmu")   ->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD);
  dvrMgr->GetDriver("mp1_digital")->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD);
  hwc.usDelay().wait(reg.getTag(resetWaitDly).get());
}

/**************************************************************************
** Set Levels
***************************************************************************/
void ChkUtils::SetLevels(const utl_IPinML& iPins, double vLow, double vHigh)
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
    PinGroupFilter filtGrpBy1(iPins, MPT_REGFMT_1);
    utl_IPinML pinGrpBy1(filtGrpBy1.PinMLGroup());
    const Resource rsrcBy1(pinGrpBy1.GetFilteredTesterBusResource());

    // Program force level for all channels
    for (RsrcItemIter rItr(rsrcBy1); !rItr.atEnd(); ++rItr) {
#endif

      HWContext::ResourcePusher pushit(hwc,*rItr );
      reg.setResource(hwc.getResource());
      slot = rItr.getSlotId();
      int peicRev((reg.read(PE_CEN_CHIP_ID) & PE_CEN_CHIP_ID_DIE_REV) >> PE_CEN_CHIP_ID_DIE_REV_OFFSET);

      // Driver: Program F0 Force Low
      int F0 = int((vLow + 2.91925) / 150e-6);
      regAddr =  PAT::PE_CH_F0_LVL;
      wrData  =  PAT::PE_CH_F0_LVL_F0 & F0;
      reg.write(regAddr, wrData);
      snprintf(strMsg1, sizeof(strMsg1), "Slot %2d: reg=0x%04X, "
              "wrData=0x%08X", slot, regAddr, wrData);
      snprintf(strMsg2, sizeof(strMsg2), "Set F0 to %0.2fV", vLow);
      DIAG_DEBUG(strMsg2, strMsg1);

      // Driver: Program F1 Force High
      int F1 = int((vHigh + 2.91925) / 150e-6);
      regAddr =  PAT::PE_CH_F1_LVL;
      wrData  =  PAT::PE_CH_F1_LVL_F1 & F1;
      reg.write(regAddr, wrData);
      snprintf(strMsg1, sizeof(strMsg1), "Slot %2d: reg=0x%04X, "
              "wrData=0x%08X", slot, regAddr, wrData);
      snprintf(strMsg2, sizeof(strMsg2), "Set F1 to %0.2fV", vHigh);
      DIAG_DEBUG(strMsg2, strMsg1);

      // Comparator: Program F2 Threshold
      double vThreshold = (vHigh + vLow) / 2;
      int F2 = int((vThreshold + 2.91925) / 150e-6);
      regAddr =  PAT::PE_CH_F2_LVL;
      wrData  =  PAT::PE_CH_F2_LVL_F2 & F2;
      reg.write(regAddr, wrData);
      snprintf(strMsg1, sizeof(strMsg1), "Slot %2d: reg=0x%04X, "
              "wrData=0x%08X", slot, regAddr, wrData);
      snprintf(strMsg2, sizeof(strMsg2), "Set F2 to %0.2fV", vThreshold);
      DIAG_DEBUG(strMsg2, strMsg1);

      if (peicRev == 7)
      {
	  // Comparator: Selection F2 threshold
	  regAddr =  PAT::PE_CH_LVL_SEL_PMU_CTL_REV7;
	  wrData  =  PAT::PE_CH_LVL_SEL_PMU_CTL_REV7_SEL_CVA_WE |
	      (0x0<<PAT::PE_CH_LVL_SEL_PMU_CTL_REV7_SEL_CVA_OFFSET);
	  reg.write(regAddr, wrData);
      }
      else
      {
	  // Comparator: Selection F2 threshold
	  regAddr =  PAT::PE_CH_LVL_SEL_PMU_CTL;
	  wrData  =  PAT::PE_CH_LVL_SEL_PMU_CTL_SEL_CVA_WE |
	      (0x0<<PAT::PE_CH_LVL_SEL_PMU_CTL_SEL_CVA_OFFSET);
	  reg.write(regAddr, wrData);
      }

      snprintf(strMsg1, sizeof(strMsg1), "Slot %2d: reg=0x%04X, "
	       "wrData=0x%08X", slot, regAddr, wrData);
      DIAG_DEBUG("Select F2 threshold", strMsg1);
    }
}

/**************************************************************************
** Set DAC
***************************************************************************/
void ChkUtils::SetDAC(const utl_IPinML& iPins, double forceVal)
{
    int  slot, regAddr, wrData;
    char strMsg1[256], strMsg2[125];

    // Get HW context
    HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
    Register  &reg(hwc.getRegister());

    // Get resources
    const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

    // Program force level for all channels
    for (SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
    {
      HWContext::ResourcePusher pushit(hwc,*rItr );
      reg.setResource(hwc.getResource());
      slot = rItr.getSlotId();

      // Program DAC
      int dacVal = int(forceVal / 62.5e-6);
      regAddr =  PAT::EXT_DAC_REF;
      wrData  =  PAT::EXT_DAC_REF_VAL & dacVal;
      reg.write(regAddr, wrData);
      snprintf(strMsg1, sizeof(strMsg1), "Slot %2d: reg=0x%04X, "
              "wrData=0x%08X", slot, regAddr, wrData);
      snprintf(strMsg2, sizeof(strMsg2), "Force DAC to %0.2fV", forceVal);
      DIAG_DEBUG(strMsg2, strMsg1);
    }
}

//*************************************************************************
// PE Init
//*************************************************************************
void ChkUtils::InitPEsForDiffComp(const utl_IPinML& iPins)
{
  using namespace PHX_MP1::SEG1::PAT;

  // Get HW context
  std::string  thisRegSegName("Seg1");
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register  &reg(hwc.getRegister());

  // Get resources
  Resource thisSlotRsrc;
  const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

   PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid());
   DIGITAL.SetVil(pins, 0.0);
   DIGITAL.SetVih(pins, 1.0);
   DIGITAL.SetVoh(pins, 0.45);

  //Configure the Drive Data Differential N channels to receive the data
  //from the P channels. For example in PE0, pin channel 9 and 11 will
  //get the inverted data from pin channel 8 and 10.
  Core::Resource diffNegRsrcs("MP1_IODIFF_NEG");//9,11,21,23,33,35,45,47,57,59,71,83
  diffNegRsrcs &= hwc.getResource(); // only select this segment.
  for (Core::SegmentRsrcIter segItr(diffNegRsrcs); !segItr.atEnd(); ++segItr)
  {
    Core::HWContext::ResourcePusher pushit(hwc, *segItr);
    reg.setResource(hwc.getResource());

    // Data Path Ctl
    reg.write(PE_CH_DA_PATH_CTL,
              PE_CH_DA_PATH_CTL_1_2_POL_WE          |
              PE_CH_DA_PATH_CTL_1_2_POL             |
              PE_CH_DA_PATH_CTL_HIZ_MD_WE           |
              PE_CH_DA_PATH_CTL_HOLD_DATA_WE        |
              PE_CH_DA_PATH_CTL_HOLD_EN_WE          |
              PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_WE   |
              (0x1 << PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_OFFSET) |
              PE_CH_DA_PATH_CTL_SEL_PAT_FB_WE       |
              PE_CH_DA_PATH_CTL_SEL_PE_BP_FB_WE     |
              PE_CH_DA_PATH_CTL_SEL_ASYNC_DA_WE     |
              PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE       |
              PE_CH_DA_PATH_CTL_SEL_PAT_DA |
              PE_CH_DA_PATH_CTL_SEL_DIAG_D_WE       |
              PE_CH_DA_PATH_CTL_SP_D_WE             );

    Core::HwStatus::ItemPtr lvlBusy(segItr->currRegisterBus()->
                                    getStatusItem("LVLBSY").get());
    Core::HwStatus::TagPtr lvlTag(reg.getTag(0));
    if (!hwc.isSimMode())
    {
      lvlTag->append(Core::HwStatus::Event(lvlBusy,
                     Core::HwStatus::IsClear), 1000000);
    }
    reg.waitForTag(lvlTag);
  }

  TIME.Wait(1);
}

void ChkUtils::RestorePEsAfterDiffComp(const utl_IPinML& iPins)
{
  using namespace PHX_MP1::SEG1::PAT;

  // Get HW context
  std::string  thisRegSegName("Seg1");
  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register  &reg(hwc.getRegister());

  // Get resources
  Resource thisSlotRsrc;
  const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());

  for (SegmentRsrcIter segItr(rsrc); !segItr.atEnd(); ++segItr)
  {
    HWContext::ResourcePusher pushit(hwc, *segItr);
    reg.setResource(hwc.getResource());

    std::string rsrcSegName(segItr->currRegisterBus()->getName(false));
    if (rsrcSegName!=thisRegSegName) // Do it for seg1 only.
      continue;

    // make sure that the level is not busy before initializing the PE.
    Core::HwStatus::ItemPtr lvlBusy(segItr
                            ->currRegisterBus()
                            ->getStatusItem("LVLBSY").get());
    Core::HwStatus::TagPtr lvlTag(reg.getTag(0));
    if (!hwc.isSimMode()) {
      lvlTag->append(HwStatus::Event(lvlBusy, HwStatus::IsClear), 1000000);
    }
    reg.waitForTag(lvlTag);

  }// for segment

  //Configure the Drive Data Differential N channels to receive the data
  //from the P channels. For example in PE0, pin channel 9 and 11 will
  //get the inverted data from pin channel 8 and 10.
  Core::Resource diffNegRsrcs("MP1_IODIFF_NEG");//9,11,21,23,33,35,45,47,57,59,71,83
  diffNegRsrcs &= hwc.getResource(); // only select this segment.
  for (Core::SegmentRsrcIter segItr(diffNegRsrcs); !segItr.atEnd(); ++segItr)
  {
    Core::HWContext::ResourcePusher pushit(hwc, *segItr);
    reg.setResource(hwc.getResource());

    // Data Path Ctl
    reg.write(PE_CH_DA_PATH_CTL,
              PE_CH_DA_PATH_CTL_1_2_POL_WE          |
              PE_CH_DA_PATH_CTL_1_2_POL             |
              PE_CH_DA_PATH_CTL_HIZ_MD_WE           |
              PE_CH_DA_PATH_CTL_HOLD_DATA_WE        |
              PE_CH_DA_PATH_CTL_HOLD_EN_WE          |
              PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_WE   |
              (0x1 << PE_CH_DA_PATH_CTL_SEL_SYNC_D_SRC_OFFSET) |
              PE_CH_DA_PATH_CTL_SEL_PAT_FB_WE       |
              PE_CH_DA_PATH_CTL_SEL_PE_BP_FB_WE     |
              PE_CH_DA_PATH_CTL_SEL_ASYNC_DA_WE     |
              PE_CH_DA_PATH_CTL_SEL_PAT_DA_WE       |
              PE_CH_DA_PATH_CTL_SEL_PAT_DA |
              PE_CH_DA_PATH_CTL_SEL_DIAG_D_WE       |
              PE_CH_DA_PATH_CTL_SP_D_WE             );

    Core::HwStatus::ItemPtr lvlBusy(segItr->currRegisterBus()->
                                    getStatusItem("LVLBSY").get());
    Core::HwStatus::TagPtr lvlTag(reg.getTag(0));
    if (!hwc.isSimMode())
    {
      lvlTag->append(Core::HwStatus::Event(lvlBusy,
                     Core::HwStatus::IsClear), 1000000);
    }
    reg.waitForTag(lvlTag);
  }

  TIME.Wait(1);
}



//*************************************************************************
// Check Measurements
//*************************************************************************
bool ChkUtils::CheckMeasures(int testNum, const utl_IPinML& iPins, string strMsg,
                             double exptVal, FloatM1D measureVal,
                             double resolution, STI_UNITS displayScale)
{
  bool status=true;
  utl_IPinMLIter pinItr;

  utl_IRFloatM1DIter valueItr(measureVal, pinItr);
  
  for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr)
    {
      int    slot   = (*pinItr).GetBoardSlot();
      int    chNum  = (*pinItr).GetBoardChannel();
      string chName = "";  //GetDutPinName(chNum, true);
      
      double measVal = isSim() ? exptVal : *valueItr;
      double loExptVal = exptVal * (1 - resolution);
      double hiExptVal = exptVal * (1 + resolution);
      
      status &= GenericDlog::DLog(testNum, strMsg, measVal, loExptVal, hiExptVal,
                                  displayScale, chName.c_str(), slot, chNum);
    }
  
  return status;
}


//*************************************************************************
// Check Measurements
//*************************************************************************
bool ChkUtils::CheckMeasures(int testNum, const utl_IPinML& iPins, string strMsg,
                             double exptVal, FloatM1D measureVal,
                             double loExptVal, double hiExptVal,
                             STI_UNITS displayScale)
{
  bool status=true;
  utl_IPinMLIter pinItr;
  utl_IRFloatM1DIter valueItr(measureVal, pinItr);
  
  for (pinItr = iPins.Begin(); !pinItr.End(); ++pinItr)
    {
      int    slot   = (*pinItr).GetBoardSlot();
      int    chNum  = (*pinItr).GetBoardChannel();
      string chName = "";  //GetDutPinName(chNum, true);
      
      double measVal = isSim() ? exptVal : *valueItr;
      
      status &= GenericDlog::DLog(testNum, strMsg, measVal, loExptVal, hiExptVal,
                                  displayScale, chName.c_str(), slot, chNum);
    }
  
  return status;
}

