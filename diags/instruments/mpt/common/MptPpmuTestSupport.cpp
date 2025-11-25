/*************************************************************************\
* (c) Copyright 2013, LTX-Credence Corporation                            *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

///////////////////////////////////////////////////////////////////////////
//
// Module:  MptPpmuTestSupport.cpp
//
// Purpose: support functions and variables common to HSIO ppmu cal/ck/ver
//
// History:
//          20130114 -nbg- Created.
//
///////////////////////////////////////////////////////////////////////////

#include <math.h>
#include "common/MptPpmuTestSupport.h"
#include "include/user/UnisonDiag.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "MPTDiagUtil.h"
// #include "cosmlib/time/MicroSecDelay.h"
#include "dev/UTLDriver.h"                                      // for UTL_DRIVER


using namespace std;

using namespace LTXC;
using namespace LTXC::PHX_MP1::SEG1;
// using LTXC::Cosmos::MicroSecDelay;
using namespace DCVAPI; // for PinGroupFilter

namespace DCV {

// Constructor
PinInfoStatusData::PinInfoStatusData() : slot(-1), chNum(-1), isPass(true) { };
// Copy constructor
PinInfoStatusData::PinInfoStatusData(const PinInfoStatusData &from)
{
	slot = from.slot;
	chNum = from.chNum;
	//meas1D = from.meas1D;
	//expect1D = from.expect1D;
	isPass = from.isPass;
}

namespace
{
    int const PORT_REV7(7);
}

PinInfoStatusData& PinInfoStatusData::operator=(const PinInfoStatusData &rhs)
{
	//slot = from.slot;
	//chNum = from.chNum;
	//meas1D = from.meas1D;
	//expect1D = from.expect1D;
	//isPass = from.isPass;

	if (this!=&rhs)
	{
		slot = rhs.slot;
		chNum = rhs.chNum;
		//meas1D = from.meas1D;
		//expect1D = from.expect1D;
		isPass = rhs.isPass;
	}
	return *this;
}





PinInfoStatusDataMix::PinInfoStatusDataMix() : slot(-1), chNum(-1), isPass(true) { };
PinInfoStatusDataMix::PinInfoStatusDataMix(const PinInfoStatusDataMix &from)
{
	slot = from.slot;
	chNum = from.chNum;
//	meas1D = from.meas1D;
//	expect1D = from.expect1D;
	isPass = from.isPass;
}

PinInfoStatusDataMix& PinInfoStatusDataMix::operator=(const PinInfoStatusDataMix &rhs)
{

	if (this!=&rhs)
	{
		slot = rhs.slot;
		chNum = rhs.chNum;
		//meas1D = from.meas1D;
		//expect1D = from.expect1D;
		isPass = rhs.isPass;
	}
	return *this;
}

double
convertToVF(unsigned int hwVal)
{
   unsigned int const SIGNED_BIT_16(0x00008000);
   const double lsb = PAT::PMU_FV_REF_VAL_LSB;

   bool neg(false);
   if (hwVal & SIGNED_BIT_16) {
      hwVal = ~hwVal + 1;
      neg = true;
   }
   double fVal((hwVal & PAT::PMU_FV_REF_VAL) * lsb);
   if (neg)
      fVal = -fVal;
   return fVal;
}

double
convertDacValToFloat(unsigned int hwVal)
{
   const double lsb = PAT::PMU_FV_COR_VAL_LSB;
   const double offset = -2.91925;

   return(((hwVal & PAT::PMU_FV_COR_VAL) * lsb) + offset);
}

PpmuDriverControl::PpmuDriverControl(){
   restore_PE_CH_PMU_CTL_Data.clear();
   restore_PE_CH_LVL_SEL_PMU_CTL_Data.clear();
   restore_PE_CH_ANALOG_CTL_REV7_Data.clear();
}

PpmuDriverControl::~PpmuDriverControl(){
   //reset driver caches
   UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
   dvrMgr->GetDriver("mp1_ppmu")->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD);
}


void PpmuDriverControl::SetFeedbackType(utl_IPinML iPinML, dcvPpmuFeedbackType type){
   // Get HW context
   Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

   // Get resources
   Core::Resource rsrc(iPinML.GetFilteredTesterBusResource());

   for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
      for (Core::RsrcItemIter rItr(*sItr); !rItr.atEnd(); ++rItr) {
	 Core::HWContext::ResourcePusher pushit(hwc, *rItr);
	 Core::Register &reg(hwc.getRegister());
	 reg.setResource(hwc.getResource());

	 reg.write(PAT::PE_CH_PMU_CTL, PAT::PE_CH_PMU_CTL_SEL_PMU_FB_WE | (unsigned int)type);
      }
   }
};

void PpmuDriverControl::Disconnect(utl_IPinML iPinML){

   restore_PE_CH_PMU_CTL_Data.clear();
   restore_PE_CH_LVL_SEL_PMU_CTL_Data.clear();
   restore_PE_CH_ANALOG_CTL_REV7_Data.clear();

   unsigned int PE_CH_PMU_CTL_Data =
      PAT::PE_CH_PMU_CTL_SEL_PMU_FV_WE | (0x4 << PAT::PE_CH_PMU_CTL_SEL_PMU_FV_OFFSET) |
      PAT::PE_CH_PMU_CTL_SEL_ICL_SINK_WE | (0x3 << PAT::PE_CH_PMU_CTL_SEL_ICL_SINK_OFFSET) |
      PAT::PE_CH_PMU_CTL_SEL_ICL_SRC_WE | (0x3 << PAT::PE_CH_PMU_CTL_SEL_ICL_SRC_OFFSET) |
      PAT::PE_CH_PMU_CTL_CON_PMU_FS_WE | (0x1 << PAT::PE_CH_PMU_CTL_CON_PMU_FS_OFFSET) |
      PAT::PE_CH_PMU_CTL_CON_FS_S_WE | (0x1 << PAT::PE_CH_PMU_CTL_CON_FS_S_OFFSET) |
      PAT::PE_CH_PMU_CTL_SEL_PMU_FB_WE | (0x0 << PAT::PE_CH_PMU_CTL_SEL_PMU_FB_OFFSET);

   unsigned int PE_CH_LVL_SEL_PMU_CTL_Data =
      PAT::PE_CH_LVL_SEL_PMU_CTL_IM_WE | 0x0 << PAT::PE_CH_LVL_SEL_PMU_CTL_IM_OFFSET; //select no current range/disconnect pmu driver

   unsigned int PE_CH_LVL_SEL_PMU_CTL_REV7_Data = 0;  //IM field moved to PE_CH_ANALOG_CTL_REV7_Data_Rev7

   unsigned int PE_CH_ANALOG_CTL_REV7_Data =
      PAT::PE_CH_ANALOG_CTL_REV7_IM_WE | 0x0 << PAT::PE_CH_ANALOG_CTL_REV7_IM_OFFSET; //select no current range/disconnect pmu driver

   // Get HW context
   Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

   // Get resources
   Core::Resource rsrc(iPinML.GetFilteredTesterBusResource());

   for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {

      Core::HWContext::ResourcePusher pushSlot(hwc, *sItr);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource());

      bool rev7PE = false;
      int const dieRev((reg.read(PAT::PE_CEN_CHIP_ID) & PAT::PE_CEN_CHIP_ID_DIE_REV) >> PAT::PE_CEN_CHIP_ID_DIE_REV_OFFSET);
      if (dieRev >= PORT_REV7)
      { rev7PE = true; }

      for (Core::RsrcItemIter rItr(*sItr); !rItr.atEnd(); ++rItr) {
	 Core::HWContext::ResourcePusher pushit(hwc, *rItr);
	 reg.setResource(hwc.getResource());

	 restore_PE_CH_PMU_CTL_Data.push_back((unsigned int)reg.read(PAT::PE_CH_PMU_CTL));
	 if (rev7PE)
	 {
	     restore_PE_CH_LVL_SEL_PMU_CTL_Data.push_back((unsigned int)reg.read(PAT::PE_CH_LVL_SEL_PMU_CTL_REV7));
	     restore_PE_CH_ANALOG_CTL_REV7_Data.push_back((unsigned int)reg.read(PAT::PE_CH_ANALOG_CTL_REV7));
	     reg.write(PAT::PE_CH_LVL_SEL_PMU_CTL_REV7, PE_CH_LVL_SEL_PMU_CTL_REV7_Data);
	     reg.write(PAT::PE_CH_ANALOG_CTL_REV7, PE_CH_ANALOG_CTL_REV7_Data);
	 }
	 else
	 {
	     restore_PE_CH_LVL_SEL_PMU_CTL_Data.push_back((unsigned int)reg.read(PAT::PE_CH_LVL_SEL_PMU_CTL));
	     reg.write(PAT::PE_CH_LVL_SEL_PMU_CTL, PE_CH_LVL_SEL_PMU_CTL_Data);
	 }

	 reg.write(PAT::PE_CH_PMU_CTL, PE_CH_PMU_CTL_Data);
      }
   }
}

void PpmuDriverControl::Restore(utl_IPinML iPinML){
   unsigned int PE_CH_PMU_CTL_WE =
      PAT::PE_CH_PMU_CTL_SEL_PMU_FV_WE |
      PAT::PE_CH_PMU_CTL_CON_PMU_FS_WE |
      PAT::PE_CH_PMU_CTL_CON_FS_S_WE |
      PAT::PE_CH_PMU_CTL_SEL_PMU_FB_WE;

   unsigned int PE_CH_LVL_SEL_PMU_CTL_WE = PAT::PE_CH_LVL_SEL_PMU_CTL_IM_WE;

   // Get HW context
   Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

   // Get resources
   Core::Resource rsrc(iPinML.GetFilteredTesterBusResource());

   unsigned int pinIdx = 0;
   for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
      for (Core::RsrcItemIter rItr(*sItr); !rItr.atEnd(); ++rItr) {
	 Core::HWContext::ResourcePusher pushit(hwc, *rItr);
	 Core::Register &reg(hwc.getRegister());
	 reg.setResource(hwc.getResource());

	 reg.write(PAT::PE_CH_PMU_CTL, restore_PE_CH_PMU_CTL_Data[pinIdx] | PE_CH_PMU_CTL_WE);
	 reg.write(PAT::PE_CH_LVL_SEL_PMU_CTL, restore_PE_CH_LVL_SEL_PMU_CTL_Data[pinIdx] | PE_CH_LVL_SEL_PMU_CTL_WE);
	 pinIdx++;
      }
   }
   //reset driver caches
   UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
   dvrMgr->GetDriver("mp1_ppmu")->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD);
}

void PpmuInitialize(utl_IPinML pins){
//    Core::Resource rsrc(pins.GetFilteredTesterBusResource());
}

void PERegisterDump(utl_IPinML pins){
   unsigned int rData1 = 0, rData2 = 0, rData3 = 0, rData4 = 0;

   // Get HW context
   Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

   // Get resources
   Core::Resource rsrc(pins.GetFilteredTesterBusResource());

   for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
      Core::HWContext::ResourcePusher pushit(hwc, *rItr);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource());

      std::cout<<"-------------------------------------"<<std::endl;
      std::cout<<std::dec<<"slot = "<<(*rItr).getSlotId()<<" channel = "<<(*rItr).getInstrRelativeId()<<std::endl;
      std::cout<<"-------------------------------------"<<std::endl;

      cout<<"----------  Dump PE Central Registers:  -----------"<<endl;
      cout<<"PE_CEN_CHIP_ID PE_CEN_RES PE_CEN_PWR_CTL PE_CEN_MON_CTL"<<endl;
      cout<<"PE_CEN_PWR_DN1 PE_CEN_FN_DLY_DAC_CTL PE_CEN_LPF_CTL0 PE_CEN_LPF_CTL1"<<endl;
      cout<<"PE_CEN_LPF_CTL2 PE_CEN_BGTC_ADJ PE_CEN_PWR_DN2 PE_CEN_PLL_CTL"<<endl;
      cout<<"PE_CEN_EXT_ALARM PE_CEN_INT_ALARM"<<endl;


      rData1 = reg.read(PAT::PE_CEN_CHIP_ID);
      rData2 = reg.read(PAT::PE_CEN_RES);
      rData3 = reg.read(PAT::PE_CEN_PWR_CTL);
      rData4 = reg.read(PAT::PE_CEN_MON_CTL);
      cout<<hex<<rData1<<" "<<rData2<<" "<<rData3<<" "<<rData4<<endl;
      rData1 = reg.read(PAT::PE_CEN_PWR_DN1);
      rData2 = reg.read(PAT::PE_CEN_FN_DLY_DAC_CTL);
      cout<<hex<<rData1<<" "<<rData2<<" "<<rData3<<" "<<rData4<<endl;
      rData2 = reg.read(PAT::PE_CEN_BGTC_ADJ);
      rData3 = reg.read(PAT::PE_CEN_PWR_DN1);
      rData4 = reg.read(PAT::PE_CEN_PLL_CTL);
      cout<<hex<<rData1<<" "<<rData2<<" "<<rData3<<" "<<rData4<<endl;
      rData1 = reg.read(PAT::PE_CEN_EXT_ALARM);
      rData2 = reg.read(PAT::PE_CEN_INT_ALARM);
      cout<<hex<<rData1<<" "<<rData2<<endl;

      cout<<"----------  Dump PE ADC Registers:  -----------"<<endl;
      cout<<"PMU_ADC_CSR   PMU_ADC              ADC_CAL         ADC_CAL_P"<<endl;
      cout<<"ADC_MEAS      ADC_MEAS_P           ADC_MEAS_STIME  PMU_FV_REF"<<endl;
      cout<<"PMU_FI_REF    PMU_VC_REF           PMU_IC_REF      PMU_CAL"<<endl;
      cout<<"PMU_CAL_P     PMU_FV_COR           PMU_FI_COR      PMU_VC_COR"<<endl;
      cout<<"PMU_IC_COR    ADC_CAL_MODE         PMU_CFG         CAL_SWITCH_CTL"<<endl;
      cout<<"CAL_LOAD_CTL  CAL_FB_CTL           RLY_TMR         RLY_STAT"<<endl;
      cout<<"PE_FAULT      LVL_STATUS"<<endl;
      rData1 = reg.read(PAT::PMU_ADC_CSR);
      rData2 = reg.read(PAT::PMU_ADC);
      rData3 = reg.read(PAT::ADC_CAL);
      rData4 = reg.read(PAT::ADC_CAL_P);
      cout<<hex<<rData1<<" "<<rData2<<" "<<rData3<<" "<<rData4<<endl;
      rData1 = reg.read(PAT::ADC_MEAS);
      rData2 = reg.read(PAT::ADC_MEAS_P);
      rData3 = reg.read(PAT::ADC_MEAS_STIME);
      rData4 = reg.read(PAT::PMU_FV_REF);
      cout<<hex<<rData1<<" "<<rData2<<" "<<rData3<<" "<<rData4<<endl;
      rData1 = reg.read(PAT::PMU_FI_REF);
      rData2 = reg.read(PAT::PMU_VC_REF);
      rData3 = reg.read(PAT::PMU_IC_REF);
      rData4 = reg.read(PAT::PMU_CAL);
      cout<<hex<<rData1<<" "<<rData2<<" "<<rData3<<" "<<rData4<<endl;
      rData1 = reg.read(PAT::PMU_CAL_P);
      rData2 = reg.read(PAT::PMU_FV_COR);
      rData3 = reg.read(PAT::PMU_FI_COR);
      rData4 = reg.read(PAT::PMU_VC_COR);
      cout<<hex<<rData1<<" "<<rData2<<" "<<rData3<<" "<<rData4<<endl;
      rData1 = reg.read(PAT::PMU_IC_COR);
      rData2 = reg.read(PAT::ADC_CAL_MODE);
      rData3 = reg.read(PAT::PMU_CFG);
      rData4 = reg.read(PAT::CAL_SWITCH_CTL);
      cout<<hex<<rData1<<" "<<rData2<<" "<<rData3<<" "<<rData4<<endl;
      rData1 = reg.read(PAT::CAL_LOAD_CTL);
      rData2 = reg.read(PAT::CAL_FB_CTL);
      rData3 = reg.read(PAT::RLY_TMR);
      rData4 = reg.read(PAT::RLY_STAT);
      cout<<hex<<rData1<<" "<<rData2<<" "<<rData3<<" "<<rData4<<endl;
      rData1 = reg.read(PAT::PE_FAULT);
      rData2 = reg.read(PAT::LVL_STATUS);
      cout<<hex<<rData1<<"    "<<rData2<<endl;

      cout<<"----------  Dump PE CH Registers:  -----------"<<endl;
      cout<<"PE_CH_FLG_STAT     PE_CH_ANALOG_CTL      PE_CH_PMU_CTL         PE_CH_LVL_SEL_PMU_CTL"<<endl;
      cout<<"PE_CH_EN_PATH_CTL  PE_CH_DA_PATH_CTL     PE_CH_CMP_PATH_CTL    "<<endl;
      cout<<"PE_CH_EN_DLY       PE_CH_DA_DLY          PE_CH_CMP_DLY         "<<endl;
      cout<<"PE_CH_RAF_CTL      PE_CH_RNG_OSC         PE_CH_F0_LVL          PE_CH_F1_LVL"<<endl;
      cout<<"PE_CH_F2_LVL       PE_CH_ICLAMP_DPC_CTL  PE_CH_PWR_DN1         PE_CH_PWR_DN2"<<endl;
      cout<<"PE_CH_PWR_DN3      PE_CH_ILOAD_COMP      PE_CH_MON_CTL         PE_CH_DIAG"<<endl;
      cout<<"TX_PIN2PIN_DESKEW  LVL_SWINGXCMM         LVL_SWINGXCMM_P"<<endl;
      cout<<"PE_CH_DA_DLY       PE_CH_EN_DLY          PE_CH_CMP_DLY "<<endl;

      rData1 = reg.read(PAT::PE_CH_FLG_STAT);
      rData2 = reg.read(PAT::PE_CH_ANALOG_CTL);
      rData3 = reg.read(PAT::PE_CH_PMU_CTL);
      rData4 = reg.read(PAT::PE_CH_LVL_SEL_PMU_CTL);
      cout<<hex<<rData1<<"    "<<rData2<<"    "<<rData3<<"    "<<rData4<<endl;
      rData1 = reg.read(PAT::PE_CH_EN_PATH_CTL);
      rData2 = reg.read(PAT::PE_CH_DA_PATH_CTL);
      rData3 = reg.read(PAT::PE_CH_CMP_PATH_CTL);
      cout<<hex<<rData1<<"    "<<rData2<<"    "<<rData3<<endl;
      rData1 = reg.read(PAT::PE_CH_EN_DLY);
      rData2 = reg.read(PAT::PE_CH_DA_DLY);
      rData3 = reg.read(PAT::PE_CH_CMP_DLY);
      cout<<hex<<rData1<<"    "<<rData2<<"    "<<rData3<<endl;
      rData1 = reg.read(PAT::PE_CH_RAF_CTL);
      rData2 = reg.read(PAT::PE_CH_RNG_OSC);
      rData3 = reg.read(PAT::PE_CH_F0_LVL);
      rData4 = reg.read(PAT::PE_CH_F1_LVL);
      cout<<hex<<rData1<<"    "<<rData2<<"    "<<rData3<<"    "<<rData4<<endl;
      rData1 = reg.read(PAT::PE_CH_F2_LVL);
      rData2 = reg.read(PAT::PE_CH_ICLAMP_DPC_CTL);
      rData3 = reg.read(PAT::PE_CH_PWR_DN1);
      rData4 = reg.read(PAT::PE_CH_PWR_DN2);
      cout<<hex<<rData1<<"    "<<rData2<<"    "<<rData3<<"    "<<rData4<<endl;
      rData1 = reg.read(PAT::PE_CH_PWR_DN3);
      rData3 = reg.read(PAT::PE_CH_MON_CTL);
      rData4 = reg.read(PAT::PE_CH_DIAG);
      cout<<hex<<rData1<<"    "<<rData2<<"    "<<rData3<<"    "<<rData4<<endl;
      rData1 = reg.read(PAT::TX_PIN2PIN_DESKEW);
      rData2 = reg.read(PAT::LVL_SWINGXCMM);
      rData3 = reg.read(PAT::LVL_SWINGXCMM_P);
      cout<<hex<<rData1<<"    "<<rData2<<"    "<<rData3<<endl;
      rData1 = reg.read(PAT::PE_CH_DA_DLY);
      rData2 = reg.read(PAT::PE_CH_EN_DLY);
      rData3 = reg.read(PAT::PE_CH_CMP_DLY);
      cout<<hex<<rData1<<"    "<<rData2<<"    "<<rData3<<endl;

      cout<<"----------  Dump LVL Registers:  -----------"<<endl;
      cout<<"DRH_REF         DRL_REF      VTERM_REF        CMP_TH_REF"<<endl;
      cout<<"LVL_CAL         LVL_CAL_P    DRH_COR          DRL_COR   "<<endl;
      cout<<"VTERM_COR       CMP_TH_COR   DAC_F0_OVERLAP   DAC_F1_OVERLAP"<<endl;
      cout<<"DAC_F2_OVERLAP  EXT_DAC_REF  EXT_DAC_C0       EXT_DAC_C1"<<endl;
      cout<<"EXT_DAC_COR     PE_DRV_CTL   DUT_PIN_CFG"<<endl;

      rData1 = reg.read(PAT::DRH_REF);
      rData2 = reg.read(PAT::DRL_REF);
      rData3 = reg.read(PAT::VTERM_REF);
      rData4 = reg.read(PAT::CMP_TH_REF);
      cout<<hex<<rData1<<"    "<<rData2<<"    "<<rData3<<"    "<<rData4<<endl;
      rData1 = reg.read(PAT::LVL_CAL);
      rData2 = reg.read(PAT::LVL_CAL_P);
      rData3 = reg.read(PAT::DRH_COR);
      rData4 = reg.read(PAT::DRL_COR);
      cout<<hex<<rData1<<"    "<<rData2<<"    "<<rData3<<"    "<<rData4<<endl;
      rData1 = reg.read(PAT::VTERM_COR);
      rData2 = reg.read(PAT::CMP_TH_COR);
      rData3 = reg.read(PAT::DAC_F0_OVERLAP);
      rData4 = reg.read(PAT::DAC_F1_OVERLAP);
      cout<<hex<<rData1<<"    "<<rData2<<"    "<<rData3<<"    "<<rData4<<endl;
      rData1 = reg.read(PAT::DAC_F2_OVERLAP);
      rData2 = reg.read(PAT::EXT_DAC_REF);
      rData3 = reg.read(PAT::EXT_DAC_C0);
      rData4 = reg.read(PAT::EXT_DAC_C1);
      cout<<hex<<rData1<<"    "<<rData2<<"    "<<rData3<<"    "<<rData4<<endl;
      rData1 = reg.read(PAT::EXT_DAC_COR);
      rData2 = reg.read(PAT::PE_DRV_CTL);
      rData3 = reg.read(PAT::DUT_PIN_CFG);
      cout<<hex<<rData1<<"    "<<rData2<<"    "<<rData3<<endl;


      cout<<"----------  End  -----------"<<endl;

      //to add
     //PIN_STATE 0x150C
      //XPAT_LVL regs
//       cout<<"PE_DRV_CTL  DUT_PIN_CFG  PMU_CFG  CAL_LOAD_CTL"<<endl;
//       rData1 = reg.read(PAT::PE_DRV_CTL);
//       rData2 = reg.read(PAT::DUT_PIN_CFG);
//       rData3 = reg.read(PAT::PMU_CFG);
//       rData4 = reg.read(PAT::CAL_LOAD_CTL);
//       cout<<hex<<rData1<<"    "<<rData2<<"    "<<rData3<<"    "<<rData4<<endl;
   }
}

void
PpmuDacReferenceDump(utl_IPinML pins, bool writeEnable){
   unsigned int rdData = 0;
   std::cout<<"-----------  DAC References  --------"<<std::endl;

  // Get HW context
   Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

   // Get resources
   Core::Resource rsrc(pins.GetFilteredTesterBusResource());

   for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
      Core::HWContext::ResourcePusher pushit(hwc, *rItr);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource());

      std::cout<<"-------------------------------------"<<std::endl;
      std::cout<<std::dec<<"slot = "<<(*rItr).getSlotId()<<" channel = "<<(*rItr).getInstrRelativeId()<<std::endl;
      std::cout<<"-------------------------------------"<<std::endl;

      //PMU_F0_LVL
      rdData = reg.read(PAT::PE_CH_F0_LVL);
      std::cout<<"PMU_F0_LVL = 0x"<<std::hex<<rdData<<std::endl;
      //PMU_F1_LVL
      rdData = reg.read(PAT::PE_CH_F1_LVL);
      std::cout<<"PMU_F1_LVL = 0x"<<std::hex<<rdData<<std::endl;
      //PMU_F2_LVL
      rdData = reg.read(PAT::PE_CH_F2_LVL);
      std::cout<<"PMU_F2_LVL = 0x"<<std::hex<<rdData<<std::endl;

      //PMU_FV_REF
      rdData = reg.read(PAT::PMU_FV_REF);
      std::cout<<"PMU_FV_REF = 0x"<<std::hex<<rdData<<"("<<convertToVF(rdData)<<")"<<std::endl;
      rdData = reg.read(PAT::PMU_FV_COR);
      std::cout<<"PMU_FV_COR = 0x"<<std::hex<<rdData<<std::endl;
      //PMU_FI_REF
      rdData = reg.read(PAT::PMU_FI_REF);
      std::cout<<"PMU_FI_REF = 0x"<<std::hex<<rdData<<std::endl;
      rdData = reg.read(PAT::PMU_FI_COR);
      std::cout<<"PMU_FI_COR = 0x"<<std::hex<<rdData<<std::endl;
      //F3 DAC used for clamps
      rdData = reg.read(PAT::PMU_VC_REF);
      std::cout<<"PMU_VC_REF = 0x"<<std::hex<<rdData<<std::endl;
      rdData = reg.read(PAT::PMU_VC_COR);
      std::cout<<"PMU_VC_COR = 0x"<<std::hex<<rdData<<std::endl;
      rdData = reg.read(PAT::PMU_IC_REF);
      std::cout<<"PMU_IC_REF = 0x"<<std::hex<<rdData<<std::endl;
      rdData = reg.read(PAT::PMU_IC_COR);
      std::cout<<"PMU_IC_COR = 0x"<<std::hex<<rdData<<std::endl;
      rdData = reg.read(PAT::PE_CH_ICLAMP_DPC_CTL);
      std::cout<<"PE_CH_ICLAMP_DPC_CTL = 0x"<<std::hex<<(0xFF&rdData)<<std::endl;
   }
}

void
PpmuRegisterDump(utl_IPinML pins, bool writeEnable){
   unsigned int rdData = 0;
   std::cout<<"----------- BEGIN SETUP DUMP --------"<<std::endl;

   // Get HW context
   Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

   // Get resources
   Core::Resource rsrc(pins.GetFilteredTesterBusResource());
   for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
      for (Core::RsrcItemIter rItr(*sItr); !rItr.atEnd(); ++rItr) {
      Core::HWContext::ResourcePusher pushit(hwc, *rItr);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource());

      bool rev7PE = false;
      int const dieRev((reg.read(PAT::PE_CEN_CHIP_ID) & PAT::PE_CEN_CHIP_ID_DIE_REV) >> PAT::PE_CEN_CHIP_ID_DIE_REV_OFFSET);
      if (dieRev >= PORT_REV7)
      { rev7PE = true; }

      std::cout<<"-------------------------------------"<<std::endl;
      std::cout<<std::dec<<"slot = "<<(*rItr).getSlotId()<<" channel = "<<(*rItr).getInstrRelativeId()<<std::endl;
      std::cout<<"-------------------------------------"<<std::endl;

      //Check Fault Status(PE_FAULT)
      rdData = reg.read(PAT::PE_FAULT);
      std::cout<<"PE_FAULT = 0x"<<std::hex<<rdData<<std::endl;

      //PE_DRV_CTL
      rdData = reg.read(PAT::PE_DRV_CTL);
      std::cout<<"PE_DRV_CTL = 0x"<<std::hex<<rdData<<std::endl;
      std::cout<<"        DIG_CON  = 0x"<<(PAT::PE_DRV_CTL_DIG_CON&rdData)<< "    0=PEtoDUT disconnected, 1=PEtoDUT connected"<<std::endl;
      std::cout<<"         VI_CON  = 0x"<<(PAT::PE_DRV_CTL_VI_CON&rdData)<< "    0=VItoDUT disconnected, 1=VItoDUT connected"<<std::endl;

      //DUT_PIN_CFG
      rdData = reg.read(PAT::DUT_PIN_CFG);
      std::cout<<"DUT_PIN_CFG = 0x"<<std::hex<<rdData<<std::endl;
      std::cout<<"             DIR = 0x"<<(0x3&rdData)<<"    2=Bidirectional, 1=Output, 0=Input"<<std::endl;

      //PMU_CFG
      rdData = reg.read(PAT::PMU_CFG);
      std::cout<<"PMU_CFG = 0x"<<std::hex<<rdData<<std::endl;
      std::cout<<"          Force  = 0x"<<(0x1&(rdData>>PAT::PMU_CFG_FVFI_OFFSET))<<"    0=voltage, 1=current"<<std::endl;
      std::cout<<"         Measure = 0x"<<(0x1&(rdData>>PAT::PMU_CFG_MVMI_OFFSET))<<"    0=voltage, 1=current"<<std::endl;

      //PE_CH_ANALOG_CTL
      if (rev7PE)
      { rdData = reg.read(PAT::PE_CH_ANALOG_CTL_REV7); }
      else
      { rdData = reg.read(PAT::PE_CH_ANALOG_CTL); }

      std::cout<<"PE_CH_ANALOG_CTL = 0x"<<std::hex<<rdData<<std::endl;
      std::cout<<"      SEL_MI_0_4 = 0x"<<std::hex<<(0x7&(rdData>>PAT::PE_CH_ANALOG_CTL_SEL_MI_0_4_OFFSET))<<"    0x0=IR0, 0x1=IR1, 0x2=IR2, 0x3=IR3, 0x4=IR4"<<std::endl;
      if (rev7PE)
      {
	  std::cout<<"    IM(FI range) = 0x"<<std::hex<<(0x1F & (rdData>>PAT::PE_CH_ANALOG_CTL_REV7_IM_OFFSET))        <<"    Current Ranges -- 0x01=IR0, 0x02=IR1, 0x04=IR2, 0x08=IR3, 0x10=IR4"<<std::endl;
      }

      //PE_CH_LVL_SEL_PMU_CTL
      if (rev7PE)
      { rdData = reg.read(PAT::PE_CH_LVL_SEL_PMU_CTL_REV7); }
      else
      { rdData = reg.read(PAT::PE_CH_LVL_SEL_PMU_CTL); }
      std::cout<<"PE_CH_LVL_SEL_PMU_CTL = 0x"<<std::hex<<rdData<<std::endl;
      if (!rev7PE)
      {
	  std::cout<<"    IM(FI range) = 0x"<<std::hex<<(0x11&(rdData>>PAT::PE_CH_LVL_SEL_PMU_CTL_IM_OFFSET))        <<"    Current Ranges -- 0x01=IR0, 0x02=IR1, 0x04=IR2, 0x08=IR3, 0x10=IR4"<<std::endl;
      }
      std::cout<<"     CON_C_INT_1 = 0x"<<std::hex<<(0x1&(rdData>>PAT::PE_CH_LVL_SEL_PMU_CTL_CON_C_INT_1_OFFSET))<<"    Con-C-Int-0, Con-C-Int-1:  0,0(100pF) 1,0(1nF) 0,1(10nF) 1,1(11nF)"<<std::endl;
      std::cout<<"      SEL_MI_ICL = 0x"<<std::hex<<(0x1&(rdData>>PAT::PE_CH_LVL_SEL_PMU_CTL_SEL_MI_ICL_OFFSET)) <<"    Current Clamp Range Select -- 0x0=MI4, 0x1=MI0-4"<<std::endl;


      rdData = reg.read(PAT::PE_CH_PMU_CTL);
      std::cout<<"PE_CH_PMU_CTL = 0x"<<std::hex<<rdData<<std::endl;
      std::cout<<"          FV_MUX = 0x"<<std::hex<<(0x7&(rdData>>PAT::PE_CH_PMU_CTL_SEL_PMU_FV_OFFSET))<<  "    0x1(F0), 0x3(CV/F2), 0x4(Sense), 0x5(Clamp-N), 0x6(Clamp-P)"<<std::endl;
      std::cout<<"     CON_C_INT_0 = 0x"<<std::hex<<(0x1&(rdData>>PAT::PE_CH_PMU_CTL_CON_C_INT_0_OFFSET))<< "    Con-C-Int-0, Con-C-Int-1:  0,0(100pF) 1,0(1nF) 0,1(10nF) 1,1(11nF)"<<std::endl;
      std::cout<<"    SEL_ICL_SINK = 0x"<<std::hex<<(0x3&(rdData>>PAT::PE_CH_PMU_CTL_SEL_ICL_SINK_OFFSET))<<"    0x0(Clamp-N), 0x1(CV/F2), 0x2(FI-Zero/Clamp=0), 0x3(Clamp-Off)"<<std::endl;
      std::cout<<"     SEL_ICL_SRC = 0x"<<std::hex<<(0x3&(rdData>>PAT::PE_CH_PMU_CTL_SEL_ICL_SRC_OFFSET))<< "    0x0(Clamp-P), 0x1(CV/F2), 0x2(FI-Zero/Clamp=0),  0x3(Clamp-Off)"<<std::endl;
      std::cout<<"      CON_PMU_FS = 0x"<<std::hex<<(0x1&(rdData>>PAT::PE_CH_PMU_CTL_CON_PMU_FS_OFFSET))<<  "    PMU isolation -- 0=open, 1=closed"<<std::endl;
      std::cout<<"        CON_FS_S = 0x"<<std::hex<<(0x1&(rdData>>PAT::PE_CH_PMU_CTL_CON_FS_S_OFFSET))<<    "    Measure Voltage Connect(MV to Sense) -- 0=open, 1=closed"<<std::endl;
      std::cout<<"      SEL_PMU_FB = 0x"<<std::hex<<(0x3&(rdData>>PAT::PE_CH_PMU_CTL_SEL_PMU_FB_OFFSET))<<  "    0x0=tight loop, 0x1=local sense, 0x2=remote sense"<<std::endl;

      if(writeEnable){
	 //connect aux mon buffer
	 reg.write(PAT::PE_CEN_MON_CTL,
		   (PAT::PE_CEN_MON_CTL_AUX_MON_OE_WE | (0x1<<PAT::PE_CEN_MON_CTL_AUX_MON_OE_OFFSET)) |
		   (PAT::PE_CEN_MON_CTL_AUX_MON_BP_WE | (0x0<<PAT::PE_CEN_MON_CTL_AUX_MON_BP_OFFSET)));
      }

      //PE_CEN_MON_CTL (connectPpmuBustoPeCalBus)
      rdData = reg.read(PAT::PE_CEN_MON_CTL);
      std::cout<<"PE_CEN_MON_CTL = 0x"<<std::hex<<rdData<<std::endl;
      std::cout<<"      AUX_MON_BP = 0x"<<std::hex<<(0x1&(rdData>>PAT::PE_CEN_MON_CTL_AUX_MON_BP_OFFSET))<<   "    0=open, 1=closed"<<std::endl;
      std::cout<<"      AUX_MON_OE = 0x"<<std::hex<<(0x1&(rdData>>PAT::PE_CEN_MON_CTL_AUX_MON_OE_OFFSET))<<   "    0=HiZ, 1=active"<<std::endl;
      std::cout<<"      AUX_MON_ON = 0x"<<std::hex<<(0x1&(rdData>>PAT::PE_CEN_MON_CTL_AUX_MON_ON_OFFSET))<<   "    0=off, 1=on"<<std::endl;
      std::cout<<"   CON_INT_EF_EF = 0x"<<std::hex<<(0x1&(rdData>>PAT::PE_CEN_MON_CTL_CON_INT_EF_EF_OFFSET))<<"    0=open, 1=closed"<<std::endl;
      std::cout<<"   CON_INT_ES_ES = 0x"<<std::hex<<(0x1&(rdData>>PAT::PE_CEN_MON_CTL_CON_INT_ES_ES_OFFSET))<<"    0=open, 1=closed"<<std::endl;

      //PE_CH_MON_CTL
      rdData = reg.read(PAT::PE_CH_MON_CTL);
      std::cout<<"PE_CH_MON_CTL = 0x"<<std::hex<<rdData<<std::endl;
      std::cout<<"   SEL_AUX_MON_N = 0x"<<std::hex<<(0x7&(rdData>>PAT::PE_CH_MON_CTL_SEL_AUX_MON_N_OFFSET))<<"   0x0=DG,    0x3=MI-Raw-N, 0x4=S-Gnd, 0x7=An-Diag"<<std::endl;
      std::cout<<"   SEL_AUX_MON_P = 0x"<<std::hex<<(0x7&(rdData>>PAT::PE_CH_MON_CTL_SEL_AUX_MON_P_OFFSET))<<"   0x0=sense, 0x3=MI-Raw-P, 0x7=An-Diag"<<std::endl;

      std::cout<<"PE_CH_DIAG     (connectPpmuInternaltoPpmuBus)"<<std::endl;
      // bit31/bit15 0x4000 INT_EF
      // bit30/bit14 0x8000 INT_ES
      //   reg.write(PAT::PE_CH_DIAG, 0x40000000);//open INT_EF
      rdData = reg.read(PAT::PE_CH_DIAG);
      std::cout<<"PE_CH_DIAG = 0x"<<std::hex<<rdData<<std::endl;
      std::cout<<"  PMU_CON_INT_ES = 0x"<<std::hex<<(0x1&(rdData>>PAT::PE_CH_DIAG_CON_PMU_INT_ES_OFFSET))<<"   0=open, 1=closed"<<std::endl;
      std::cout<<"  PMU_CON_INT_EF = 0x"<<std::hex<<(0x1&(rdData>>PAT::PE_CH_DIAG_CON_PMU_INT_EF_OFFSET))<<"   0=open, 1=closed"<<std::endl;

      //CAL_SWITCH_CTL (connectCalBustoBackplane)
      rdData = reg.read(PAT::CAL_SWITCH_CTL);
      std::cout<<"CAL_SWITCH_CTL = 0x"<<std::hex<<rdData<<std::endl;
      std::cout<<"          BD_CHF = 0x"<<std::hex<<(0x1&(rdData>>PAT::CAL_SWITCH_CTL_BD_CHF_OFFSET))<<"   0=open, 1=closed"<<std::endl;
      std::cout<<"          BD_CHS = 0x"<<std::hex<<(0x1&(rdData>>PAT::CAL_SWITCH_CTL_BD_CHS_OFFSET))<<"   0=open, 1=closed"<<std::endl;

      //CAL_LOAD_CTL - Resistor Setup
      rdData = reg.read(PAT::CAL_LOAD_CTL);
      std::cout<<"CAL_LOAD_CTL = 0x"<<std::hex<<rdData<<std::endl;
      std::cout<<"    RCAL_HF_40MA = 0x"<<std::hex<<(0x1&(rdData>>PAT::CAL_LOAD_CTL_RCAL_HF_40MA_OFFSET))<<  "    0=open, 1=closed"<<std::endl;
      std::cout<<"    RCAL_HS_40MA = 0x"<<std::hex<<(0x1&(rdData>>PAT::CAL_LOAD_CTL_RCAL_HS_40MA_OFFSET))<<  "    0=open, 1=closed"<<std::endl;
      std::cout<<"     RCAL_HF_4MA = 0x"<<std::hex<<(0x1&(rdData>>PAT::CAL_LOAD_CTL_RCAL_HF_4MA_OFFSET))<<   "    0=open, 1=closed"<<std::endl;
      std::cout<<"     RCAL_HS_4MA = 0x"<<std::hex<<(0x1&(rdData>>PAT::CAL_LOAD_CTL_RCAL_HS_4MA_OFFSET))<<   "    0=open, 1=closed"<<std::endl;
      std::cout<<"   RCAL_HF_400UA = 0x"<<std::hex<<(0x1&(rdData>>PAT::CAL_LOAD_CTL_RCAL_HF_400UA_OFFSET))<< "    0=open, 1=closed"<<std::endl;
      std::cout<<"   RCAL_HS_400UA = 0x"<<std::hex<<(0x1&(rdData>>PAT::CAL_LOAD_CTL_RCAL_HS_400UA_OFFSET))<< "    0=open, 1=closed"<<std::endl;
      std::cout<<"    RCAL_HF_40UA = 0x"<<std::hex<<(0x1&(rdData>>PAT::CAL_LOAD_CTL_RCAL_HS_400UA_OFFSET))<< "    0=open, 1=closed"<<std::endl;
      std::cout<<"    RCAL_HS_40UA = 0x"<<std::hex<<(0x1&(rdData>>PAT::CAL_LOAD_CTL_RCAL_HS_40UA_OFFSET))<<  "    0=open, 1=closed"<<std::endl;
      std::cout<<"     RCAL_HF_4UA = 0x"<<std::hex<<(0x1&(rdData>>PAT::CAL_LOAD_CTL_RCAL_HF_4UA_OFFSET))<<   "    0=open, 1=closed"<<std::endl;
      std::cout<<"     RCAL_HS_4UA = 0x"<<std::hex<<(0x1&(rdData>>PAT::CAL_LOAD_CTL_RCAL_HS_4UA_OFFSET))<<   "    0=open, 1=closed"<<std::endl;
      std::cout<<"   RCAL_LOAD_SWF = 0x"<<std::hex<<(0x1&(rdData>>PAT::CAL_LOAD_CTL_RCAL_LOAD_SWF_OFFSET))<< "    0=open, 1=closed"<<std::endl;
      std::cout<<"   RCAL_LOAD_SWS = 0x"<<std::hex<<(0x1&(rdData>>PAT::CAL_LOAD_CTL_RCAL_LOAD_SWS_OFFSET))<< "    0=open, 1=closed"<<std::endl;
      std::cout<<"     CON_D_AN_IN = 0x"<<std::hex<<(0x1&(rdData>>PAT::CAL_LOAD_CTL_CON_D_AN_IN_OFFSET))<<   "    0=open, 1=closed"<<std::endl;
      std::cout<<"       CON_D_CAL = 0x"<<std::hex<<(0x1&(rdData>>PAT::CAL_LOAD_CTL_CON_D_CAL_OFFSET))<<     "    0=open, 1=closed"<<std::endl;
      std::cout<<"    CON_TCAL_LVL = 0x"<<std::hex<<(0x1&(rdData>>PAT::CAL_LOAD_CTL_CON_TCAL_LVL_OFFSET))<<  "    0=open, 1=closed"<<std::endl;

      //ADC_CAL_MODE
      rdData = reg.read(PAT::ADC_CAL_MODE);
      std::cout<<"ADC_CAL_MODE = 0x"<<std::hex<<rdData<<std::endl;
      std::cout<<"     ADC_CAL_INH = 0x"<<std::hex<<(0x1&(rdData>>PAT::ADC_CAL_MODE_ADC_CAL_INH_OFFSET))<<   "   0=cal enabled, 1=cal bypassed"<<std::endl;
      std::cout<<"  ADC_CAL_CM_INH = 0x"<<std::hex<<(0x1&(rdData>>PAT::ADC_CAL_MODE_ADC_CAL_CM_INH_OFFSET))<<"   0=cal enabled, 1=cal bypassed"<<std::endl;
      }//end rsrcItr

      // CAL BUS to Backplane
      const unsigned seg0 = 0;
      Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource());
      int slot = (*sItr).getSlotId();
      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
      Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg0));
      reg.setRegisterBus( regBus  );
      rdData = reg.read(LTXC::PHX_MP1::SEG0::CPIN::CALBUS);
      std::cout<<"CPIN::CALBUS = 0x"<<std::hex<<rdData<<std::endl;
   }//end slotItr
}

void
dumpRawAdcMeasMem(utl_IPinML pins, int numSamples){
   unsigned int rdData = 0;
   double vMeas(0.0);
   double lsb(0.0);
   double offset(0.0);

   // ADC_MEAS_DAT_LSB comes from the PHX_MP1.h header file.  The
   // string is in the format:   "V-LSB: XX.XXe-6"
   lsb = PAT::ADC_MEAS_DAT_LSB;

   // ADC_MEAS_DAT_VMIN comes from the PHX_MP1.h header file.  The
   // string is in the format:   "V : X.X"
   offset = PAT::ADC_MEAS_DAT_VMIN;

   std::cout<<"----------- BEGIN ADC MEAS DUMP --------"<<std::endl;

   // Get HW context
   Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

   // Get resources
   Core::Resource rsrc(pins.GetFilteredTesterBusResource());

   for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
      Core::HWContext::ResourcePusher pushit(hwc, *rItr);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource());

      std::cout<<"-------------------------------------"<<std::endl;
      std::cout<<std::dec<<"slot = "<<(*rItr).getSlotId()<<" channel = "<<(*rItr).getInstrRelativeId()<<std::endl;
      std::cout<<"-------------------------------------"<<std::endl;

   //    rdData = reg.read(PAT::PMU_ADC) & PAT::PMU_ADC;
//       vMeas = (rdData * lsb) + offset;
//       std::cout<<"PMU_ADC = 0x"<<std::hex<<rdData<<std::dec<<" = "<<vMeas<<std::endl;

      std::cout<<"ADC Meas Mem"<<std::endl;
      reg.write(PAT::ADC_MEAS_P, PAT::ADC_MEAS_P_ADR_RESET); //point to start of memory
      int ii(0);

      for(ii = 0; ii < numSamples; ii++){
	 rdData = reg.read(PAT::ADC_MEAS) & PAT::ADC_MEAS_DAT;
	 vMeas = (rdData * lsb) + offset;
	 std::cout<<"sample "<<ii+1<<" = 0x"<<std::hex<<rdData<<std::dec<<" = "<<vMeas<<std::endl;
      }
   }
}


void
PpmuCalfactorDump(utl_IPinML pins, bool writeEnable){
   std::cout<<"----------- BEGIN CALFACTOR DUMP --------"<<std::endl;

   // Get HW context
   Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

   // Get resources
   Core::Resource rsrc(pins.GetFilteredTesterBusResource());
   int slot = 0, channel = 0, portNumber = 0;;
   vector<bool> hasBeenDumped((LTXC::MAX_PORT_PER_BOARD_MP1 * MAX_NUM_MP1), false);

   for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
      for (Core::RsrcItemIter rItr(*sItr); !rItr.atEnd(); ++rItr) {
	 Core::HWContext::ResourcePusher pushit(hwc, *rItr);
	 Core::Register &reg(hwc.getRegister());
	 reg.setResource(hwc.getResource());

	 slot = (*rItr).getSlotId();
	 channel = (*rItr).getInstrRelativeId();
	 portNumber = channel/MPT_MAX_PINS_PER_PE;

	 std::cout<<"-------------------------------------"<<std::endl;
	 std::cout<<std::dec<<"slot = "<<slot<<" channel = "<<channel<<std::endl;
	 std::cout<<"-------------------------------------"<<std::endl;

      //----- Dump Calfactors (ADC_CAL, ADC_CAL_P, PMU_CAL, PMU_CAL_P, LVL_CAL, LVL_CAL_P)
	 const int numDac = 3;
	 const int n = 4;
	 const int nRng = 5;
	 double c[nRng];
	 unsigned int cI[numDac];
	 int ss=0, tt=0;

	 //Dump MV calfactors
	 cout<<"MV Calfactors"<<endl;
	 reg.write(PAT::ADC_CAL_P, 0x0);//MV 0-3(c0,c1,c2,c3)

	 for(ss=0;ss<n;ss++){
	    c[ss] = reg.read(PAT::ADC_CAL);
	 }
	 cout<<"c0 = "<<c[0]<<"  c1 = "<<c[1]<<"  c2 = "<<c[2]<<"  c3 = "<<c[3]<<endl;

	 //Dump FV calfactors
	 reg.write(PAT::PMU_CAL_P, 0x0);//FV 0-3(c0,c1,c2,c3)
	 for(ss=0;ss<n;ss++){
	    c[ss] = reg.read(PAT::PMU_CAL);
	 }
	 cout<<"FV Calfactors"<<endl;
	 cout<<"c0 = "<<c[0]<<"  c1 = "<<c[1]<<"  c2 = "<<c[2]<<"  c3 = "<<c[3]<<endl;

	 //Dump MI calfactors      ADC_CAL_P,ADC_CAL{4-23}
	 cout<<"MI Calfactors"<<endl;
	 reg.write(PAT::ADC_CAL_P, 0x4);

	 for(tt=0;tt<nRng;tt++){
	    for(ss=0;ss<n;ss++){
	       c[ss] = reg.read(PAT::ADC_CAL);
	    }
	    cout<<"IR"<<tt<<"  c0 = "<<c[0]<<"  c1 = "<<c[1]<<"  c2 = "<<c[2]<<"  c3 = "<<c[3]<<endl;
	 }

	 //Dump MIcmrr calfactors  ADC_CAL_P,ADC_CAL{24-28}
	 cout<<"MIcmrr Calfactors"<<endl;
	 reg.write(PAT::ADC_CAL_P, 0x18);

	 for(tt=0;tt<nRng;tt++){
	    c[tt] = reg.read(PAT::ADC_CAL);
	 }
	 cout<<"IR0 = "<<c[0]<<"  IR1 = "<<c[1]<<"  IR2 = "<<c[2]<<"  IR3 = "<<c[3]<<"  IR4 = "<<c[4]<<endl;

	 //Dump FIsrc and FIsnk calfactors
	 unsigned int rng = 0;
	 reg.write(PAT::PMU_CAL_P, 0x4);//FIsrc  4-23(c0,c1,c2,c3 for each of 5 ranges))
	 for(tt=0;tt<nRng*2;tt++){
	    for(ss=0;ss<n;ss++){
	       c[ss] = reg.read(PAT::PMU_CAL);
	    }
	    if(tt==0){
	       cout<<"FIsrc Calfactors"<<endl;
	       rng = 0;
	    }else if(tt==nRng){
	       cout<<"FIsnk Calfactors"<<endl;
	       rng = 0;
	    }
	    cout<<"IR"<<tt<<"  c0 = "<<c[0]<<"  c1 = "<<c[1]<<"  c2 = "<<c[2]<<"  c3 = "<<c[3]<<endl;
	    rng++;
	 }

	 //Dump CV calfactors
	 reg.write(PAT::PMU_CAL_P, 0x2C);//CI 44-47(c0,c1,c2,c3)
	 //c0=high-side offset, c1=high-side gain, c2=low-side offset, c3=low-side gain
	 cout<<"CV Calfactors"<<endl;

	 for(ss=0;ss<n;ss++){
	    c[ss] = reg.read(PAT::PMU_CAL);
	 }

	 cout<<"upper region"<<"  c0 = "<<c[0]<<"  c1 = "<<c[1]<<endl;
	 cout<<"lower region"<<"  c2 = "<<c[2]<<"  c3 = "<<c[3]<<endl;

	 //Dump CI calfactors
	 reg.write(PAT::PMU_CAL_P, 0x30);//CI 48-67(c0,c1,c2,c3 for each of 5 ranges))
	 cout<<"CI Calfactors"<<endl;
	 for(tt=0;tt<nRng;tt++){
	    for(ss=0;ss<n;ss++){
	       c[ss] = reg.read(PAT::PMU_CAL);
	    }
	    cout<<"IR"<<tt<<"  c0 = "<<c[0]<<"  c1 = "<<c[1]<<"  c2 = "<<c[2]<<"  c3 = "<<c[3]<<endl;
	 }

	 //Dump DVH calfactors    LVL_CAL_P,LVL_CAL{0-3}"
	 reg.write(PAT::LVL_CAL_P, 0x0);
	 for(ss=0;ss<n;ss++){
	    c[ss] = reg.read(PAT::LVL_CAL);
	 }
	 cout<<"DVH Calfactors"<<endl;
	 cout<<"c0 = "<<c[0]<<"  c1 = "<<c[1]<<"  c2 = "<<c[2]<<"  c3 = "<<c[3]<<endl;

	 //Dump DVL calfactors    LVL_CAL_P,LVL_CAL{4-7}"
	 reg.write(PAT::LVL_CAL_P, 0x4);
	 for(ss=0;ss<n;ss++){
	    c[ss] = reg.read(PAT::LVL_CAL);
	 }
	 cout<<"DVL Calfactors"<<endl;
	 cout<<"c0 = "<<c[0]<<"  c1 = "<<c[1]<<"  c2 = "<<c[2]<<"  c3 = "<<c[3]<<endl;

	 //Dump CV calfactors     LVL_CAL_P,LVL_CAL{12-15}"
	 reg.write(PAT::LVL_CAL_P, 0xC);
	 for(ss=0;ss<n;ss++){
	    c[ss] = reg.read(PAT::LVL_CAL);
	 }
	 cout<<"CV Calfactors"<<endl;
	 cout<<"c0 = "<<c[0]<<"  c1 = "<<c[1]<<"  c2 = "<<c[2]<<"  c3 = "<<c[3]<<endl;

	 //Dump VTT calfactors    LVL_CAL_P,LVL_CAL{8-11}"
	 reg.write(PAT::LVL_CAL_P, 0x8);
	 for(ss=0;ss<n;ss++){
	    c[ss] = reg.read(PAT::LVL_CAL);
	 }
	 cout<<"VTT Calfactors"<<endl;
	 cout<<"c0 = "<<c[0]<<"  c1 = "<<c[1]<<"  c2 = "<<c[2]<<"  c3 = "<<c[3]<<endl;

	 //Dump AN_IN calfactors
	 c[0] = reg.read(PAT::EXT_DAC_C0);
	 c[1] = reg.read(PAT::EXT_DAC_C1);

	 cout<<"AN_IN/TCAL Calfactors"<<endl;
	 cout<<"c0 = "<<c[0]<<"  c1 = "<<c[1]<<endl;


	 //Dump BandGap Temprature calfactors
	 c[0] = reg.read(PAT::PE_CEN_BGTC_ADJ) && 0x7F;
	 cout<<"BandGap Temperature Calfactors"<<endl;
	 cout<<"bgtc = "<<c[0]<<endl;

	 //Dump DAC Overlap calfactors  (F0, F1, F2)
	 cI[0] = reg.read(PAT::DAC_F0_OVERLAP) && 0xFF;
	 cI[1] = reg.read(PAT::DAC_F1_OVERLAP) && 0xFF;
	 cI[2] = reg.read(PAT::DAC_F2_OVERLAP) && 0xFF;
	 cout<<"DAC Overlap Calfactors"<<endl;
	 cout<<"f0 = "<<cI[0]<<"  f1 = "<<cI[1]<<"  f2 = "<<cI[2]<<endl;

	 //Dump Output Impedance calfactors
	 cI[0] = (reg.read(PAT::PE_CH_ANALOG_CTL) && 0xF8) >> PAT::PE_CH_ANALOG_CTL_R_OUT_ADJ_OFFSET;
	 cout<<"Output Impedance Calfactors"<<endl;
	 cout<<"r_out = "<<cI[0]<<endl;

	 //Dump ADC calfactors
	 Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument((*rItr).getSlotId()));
	 MP1::MP1BoardCalData &caldata(MP1::MP1BoardCalData::reference(instr->getInstrInfo()));
	 //       if(!hasBeenDumped[portNumber]){
	    cout<<"Range"<<tt<<"  c0 = "<<c[0]<<"  c1 = "<<c[1]<<"  c2 = "<<c[2]<<"  c3 = "<<c[3]<<endl;

	 cout<<"ADC Calfactors"<<endl;
	 for(tt = MP1::ADC_GAIN_V; tt < MP1::ADC_GAIN_MAX; tt++){
	 // first element in the D array is offset and second element is gain
	    c[0] = caldata.adcTransfer.adc.getElement()[tt][portNumber].getD(0);
	    c[1] = caldata.adcTransfer.adc.getElement()[tt][portNumber].getD(1);
	    cout<<"Range["<<tt<<"]  offset = "<<c[0]<<"  gain = "<<c[1]<<std::endl;
	 }

	 //Dump Cal Resistor Values
	 cout<<"Cal Resistor Values"<<endl;

	 int calResIdx = 0;
	 for(calResIdx = TornadoDcvUtil::CAL_RESISTOR_MIN_INDEX; calResIdx < TornadoDcvUtil::CAL_RESISTOR_MAX_INDEX; calResIdx++){
	    c[calResIdx] = caldata.adcTransfer.resistor.getElement()[calResIdx].getD();
	 }
	 cout<<"r1 = "<<c[0]<<"  r2 = "<<c[1]<<"  r3 = "<<c[2]<<"  r4 = "<<c[3]<<"  r5 = "<<c[4]<<endl;

      }
   }
   std::cout<<"----------- END CALFACTOR DUMP ----------"<<std::endl;
}

void
PpmuPowerStatusDump(utl_IPinML pins, bool writeEnable){
   unsigned int rdData = 0;

   // Get HW context
   Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

   // Get resources
   Core::Resource rsrc(pins.GetFilteredTesterBusResource());

   for (Core::RsrcItemIter rItr(rsrc); !rItr.atEnd(); ++rItr) {
      Core::HWContext::ResourcePusher pushit(hwc, *rItr);
      Core::Register &reg(hwc.getRegister());
      reg.setResource(hwc.getResource());

      std::cout<<std::dec<<"slot = "<<(*rItr).getSlotId()<<" channel = "<<(*rItr).getInstrRelativeId()<<std::endl;

      // power up all PMU sub circuits in PE
      rdData = reg.read(PAT::PE_CEN_PWR_CTL);
      std::cout<<"-- PE_CEN_PWR_CTL = 0x"<<std::hex<<rdData<<std::endl;
      // PAT.PE_CEN_PWR_CTL
      //                PAT.PE_CEN_PWR_CTL_IO_ON_WE | PAT.PE_CEN_PWR_CTL_IO_ON |
      std::cout<<"PE_CEN_PWR_CTL_IO_ON = 0x"<<std::hex<<(rdData & PAT::PE_CEN_PWR_CTL_IO_ON)<<std::endl;
      //                PAT.PE_CEN_PWR_CTL_CEN_BIAS_ON_WE | PAT.PE_CEN_PWR_CTL_CEN_BIAS_ON )
      std::cout<<"PE_CEN_PWR_CTL_CEN_BIAS_ON = 0x"<<std::hex<<(rdData & PAT::PE_CEN_PWR_CTL_CEN_BIAS_ON)<<std::endl;


      rdData = reg.read(PAT::PE_CEN_MON_CTL);
      std::cout<<"-- PE_CEN_MON_CTL = 0x"<<std::hex<<rdData<<std::endl;
      //                PAT.PE_CEN_MON_CTL_AUX_MON_ON_WE | PAT.PE_CEN_MON_CTL_AUX_MON_ON)
      std::cout<<"PE_CEN_MON_CTL_AUX_MON_ON = 0x"<<std::hex<<(rdData & PAT::PE_CEN_MON_CTL_AUX_MON_ON)<<std::endl;

      rdData = reg.read(PAT::PE_CEN_PWR_DN1);
      std::cout<<"-- PE_CEN_PWR_DN1 = 0x"<<std::hex<<rdData<<std::endl;
      //                PAT.PE_CEN_PWR_DN1_V_REF_ON_WE | PAT.PE_CEN_PWR_DN1_V_REF_ON)
      std::cout<<"PE_CEN_PWR_DN1_V_REF_ON = 0x"<<std::hex<<(rdData & PAT::PE_CEN_PWR_DN1_V_REF_ON)<<std::endl;
      rdData = reg.read(PAT::PE_CH_PWR_DN1);
      std::cout<<"-- PE_CH_PWR_DN1 = 0x"<<std::hex<<rdData<<std::endl;
      //                PAT.PE_CH_PWR_DN1_S_GND_ON_WE     | PAT.PE_CH_PWR_DN1_S_GND_ON |
      std::cout<<"PE_CH_PWR_DN1_S_GND_ON = 0x"<<std::hex<<(rdData & PAT::PE_CH_PWR_DN1_S_GND_ON)<<std::endl;
      //                PAT.PE_CH_PWR_DN1_F_GND_ON_WE     | PAT.PE_CH_PWR_DN1_F_GND_ON |
      std::cout<<"PE_CH_PWR_DN1_F_GND_ON = 0x"<<std::hex<<(rdData & PAT::PE_CH_PWR_DN1_F_GND_ON)<<std::endl;
      //                PAT.PE_CH_PWR_DN1_F2_LVL_ON_WE    | PAT.PE_CH_PWR_DN1_F2_LVL_ON |
      std::cout<<"PE_CH_PWR_DN1_F2_LVL_ON = 0x"<<std::hex<<(rdData & PAT::PE_CH_PWR_DN1_F2_LVL_ON)<<std::endl;
      //                PAT.PE_CH_PWR_DN1_CLMP_LVL_ON_WE  | PAT.PE_CH_PWR_DN1_CLMP_LVL_ON |
      std::cout<<"PE_CH_PWR_DN1_CLMP_LVL_ON = 0x"<<std::hex<<(rdData & PAT::PE_CH_PWR_DN1_CLMP_LVL_ON)<<std::endl;
      //                PAT.PE_CH_PWR_DN1_VTT_LVL_ON_WE   | PAT.PE_CH_PWR_DN1_VTT_LVL_ON |
      std::cout<<"PE_CH_PWR_DN1_VTT_LVL_ON = 0x"<<std::hex<<(rdData & PAT::PE_CH_PWR_DN1_VTT_LVL_ON)<<std::endl;
      //                PAT.PE_CH_PWR_DN1_F1_LVL_ON_WE    | PAT.PE_CH_PWR_DN1_F1_LVL_ON |
      std::cout<<"PE_CH_PWR_DN1_F1_LVL_ON = 0x"<<std::hex<<(rdData & PAT::PE_CH_PWR_DN1_F1_LVL_ON)<<std::endl;
      //                PAT.PE_CH_PWR_DN1_F0_LVL_ON_WE    | PAT.PE_CH_PWR_DN1_F0_LVL_ON |
      std::cout<<"PE_CH_PWR_DN1_F0_LVL_ON = 0x"<<std::hex<<(rdData & PAT::PE_CH_PWR_DN1_F0_LVL_ON)<<std::endl;
      //                PAT.PE_CH_PWR_DN1_ICL_ON_WE       | PAT.PE_CH_PWR_DN1_ICL_ON |
      std::cout<<"PE_CH_PWR_DN1_ICL_ON = 0x"<<std::hex<<(rdData & PAT::PE_CH_PWR_DN1_ICL_ON)<<std::endl;
      //                PAT.PE_CH_s1D(std::vector<double>(0.0)), expect1D(std::vector<double>(0.PWR_DN1_MI_FI_ICI_ON_WE | PAT.PE_CH_PWR_DN1_MI_FI_ICI_ON |
      std::cout<<"PE_CH_PWR_DN1_MI_FI_ICI_ON = 0x"<<std::hex<<(rdData & PAT::PE_CH_PWR_DN1_MI_FI_ICI_ON)<<std::endl;
      //                PAT.PE_CH_PWR_DN1_PMU_ON_WE       | PAT.PE_CH_PWR_DN1_PMU_ON |
      std::cout<<"PE_CH_PWR_DN1_PMU_ON = 0x"<<std::hex<<(rdData & PAT::PE_CH_PWR_DN1_PMU_ON)<<std::endl;
      //                PAT.PE_CH_PWR_DN1_CH_BIAS_ON_WE   | PAT.PE_CH_PWR_DN1_CH_BIAS_ON |
      std::cout<<"PE_CH_PWR_DN1_CH_BIAS_ON = 0x"<<std::hex<<(rdData & PAT::PE_CH_PWR_DN1_CH_BIAS_ON)<<std::endl;
      //                PAT.PE_CH_PWR_DN1_DAC_CEN_ON_WE   | PAT.PE_CH_PWR_DN1_DAC_CEN_ON)
      std::cout<<"PE_CH_PWR_DN1_DAC_CEN_ON = 0x"<<std::hex<<(rdData & PAT::PE_CH_PWR_DN1_DAC_CEN_ON)<<std::endl;
      // power down ILC compensation
      //                PAT.PE_CH_PWR_DN1_MI_ILC_ON_WE    | (0x0 << PAT.PE_CH_PWR_DN1_MI_ILC_ON_OFFSET) |
      std::cout<<"PE_CH_PWR_DN1_MI_ILC_ON = 0x"<<std::hex<<((rdData & (PAT::PE_CH_PWR_DN1_MI_ILC_ON_OFFSET))>>PAT::PE_CH_PWR_DN1_MI_ILC_ON_OFFSET)<<std::endl;
   }
}

void
GetResistorValueMap(utl_IPinML iPins, ResValMap &resValMap){
   PinGroupFilter filtGrp(iPins, 1);
   SlotIPinMLMap slotPinGrpMap(filtGrp.SlotPinMLGroupMap());
   SlotIPinMLMap::iterator slotItr;

   //Get cal resistor values from calfile//
   // container for cal resistor values
   for (slotItr = slotPinGrpMap.begin(); slotItr!= slotPinGrpMap.end(); slotItr++ ) // this will loop on all slots
   {
      int thisSlot = (*slotItr).first;
      Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(thisSlot));
      MP1::MP1BoardCalData &caldata(MP1::MP1BoardCalData::reference(instr->getInstrInfo()));

      resVal1D resValOneSlot;
      int rngIdx = 0;
      for(rngIdx = 0; rngIdx < LTXC::MP1::RANGEI_MAX; rngIdx++) {
	 resValOneSlot.push_back(caldata.adcTransfer.resistor.getElement()[rngIdx].getD());
      }
      resValMap.insert( make_pair(thisSlot, resValOneSlot) );
   }
}
void
viDriverWorkaround(utl_IPinML pins){
   VIDIAG.ConnectDCV(UTL_GetPinMLFromPgid(pins.GetPgid()),VI_TO_DUT, VI_MODE_REMOTE);//workaround for driver bug
   VI.SetMeasureIRange(UTL_GetPinMLFromPgid(pins.GetPgid()), 36.0e-3);//workaround for driver bug
   VIDIAG.ForceDCV(
	    UTL_GetPinMLFromPgid(pins.GetPgid()), //PinML
	    VI_FORCE_I,
	    0.0,//value
	    36.0e-3, // current force range
	    MAX_VCLAMP,
	    MIN_VCLAMP);
   VI.Gate(UTL_GetPinMLFromPgid(pins.GetPgid()), VI_GATE_OFF_LOZ); //this is a no-op. connect is where it all happens
   VIDIAG.DisconnectDCV(UTL_GetPinMLFromPgid(pins.GetPgid()));
//    VIDIAG.ForceDCV(
// 	    UTL_GetPinMLFromPgid((pins).GetPgid()), //PinML
// 	    VI_FORCE_V,
// 	    0.0,//value
// 	    MAX_VFORCE_RANGE, // voltage force range
// 	    30e-3, //clamp hi
// 	    30e-3  //clamp lo
// 	    );
//    VI.SetMeasureIRange (UTL_GetPinMLFromPgid(pins.GetPgid()), 36e-3);
//    VIDIAG.ConnectDCV(UTL_GetPinMLFromPgid(pins.GetPgid()),VI_TO_DUT, VI_MODE_REMOTE);
//    FloatM1D resultM1D;
//    VI.SetMeasureSamples(UTL_GetPinMLFromPgid((pins).GetPgid()), 64);
//    VI.MeasureIAverage  (UTL_GetPinMLFromPgid((pins).GetPgid()), //PinML
// 			resultM1D,
// 			0.0 //simulated_value
// 			);
//    VIDIAG.ForceVDCV( UTL_GetPinMLFromPgid(pins.GetPgid()), 0.0 );
//    VI.Gate(UTL_GetPinMLFromPgid(pins.GetPgid()), VI_GATE_OFF_LOZ); //this is a no-op. connect is where it all happens
//    VIDIAG.DisconnectDCV( UTL_GetPinMLFromPgid(pins.GetPgid()) );
}


} //end namespace DCV

