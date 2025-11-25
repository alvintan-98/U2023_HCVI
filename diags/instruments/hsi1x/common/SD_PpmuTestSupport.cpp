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
// Module:  SD_PpmuTestSupport.cpp
//
// Purpose: support functions and variables common to HSIO ppmu cal/ck/ver
//
// History:
//          20130114 -nbg- Created.
//
///////////////////////////////////////////////////////////////////////////

#include <math.h>
#include "SD_PpmuTestSupport.h"
#include "support_lib/hsix/cal_data/HSI1xCalData.h"
#include "instrument_generic/generic/Instrument.h" // LTXC::Core::Resource
#include "XDB/Phoenix/derived/registers/PHX_HSI2x.h"
///#include "hwaccess/HWContext.h" // for HWContext and Register
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/manager/InstrumentTable.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/resource/SegmentRsrcIter.h"
#include "testerbus/resource/RsrcItemIter.h"
#include "common/SD_PpmuUtil.h"
#include "dev/PinGroupFilter.h"
#include "dev/UTLDriverManager.h"                               // for UTL_DRIVER_MANAGER
#include "dev/UTLDriver.h"                                      // for UTL_DRIVER

using namespace std;

using namespace LTXC;
using namespace LTXC::PHX_HSI2x::SEG1::HS2;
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
  //meas1D = from.meas1D;
  //expect1D = from.expect1D;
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

double convertDacValToFloat(unsigned int hwVal)
{
  const double lsb = PMU_FV_COR_VAL_LSB;
  const double offset = -2.91925;

  return(((hwVal & PMU_FV_COR_VAL) * lsb) + offset);
}

PpmuDriverControl::PpmuDriverControl(){
  restore_PE_CH_PMU_CTL_Data.clear();
}

PpmuDriverControl::~PpmuDriverControl(){
  //reset driver caches
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
  dvrMgr->GetDriver("hsi2x_ppmu")->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD);
}


void PpmuDriverControl::SetFeedbackType(utl_IPinML iPinML, dcvPpmuFeedbackType type){
  // Get HW context
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

  // Get resources
  Core::Resource rsrc(iPinML.GetFilteredTesterBusResource());

  for (Core::SegmentRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    Core::HWContext::ResourcePusher pushit(hwc, *sItr);
    Core::Register &reg(hwc.getRegister());
    reg.setResource(hwc.getResource());
    reg.write(PE_CH_PMU_CTL, PE_CH_PMU_CTL_SEL_PMU_FB_WE | (unsigned int)type);
  }
}

void PpmuDriverControl::Disconnect(utl_IPinML iPinML)
{
  restore_PE_CH_PMU_CTL_Data.clear();

  unsigned int PE_CH_PMU_CTL_Data =
    PE_CH_PMU_CTL_SEL_PMU_FV_WE | (0x4 << PE_CH_PMU_CTL_SEL_PMU_FV_OFFSET) |
    PE_CH_PMU_CTL_SEL_ICL_SINK_WE | (0x3 << PE_CH_PMU_CTL_SEL_ICL_SINK_OFFSET) |
    PE_CH_PMU_CTL_SEL_ICL_SRC_WE | (0x3 << PE_CH_PMU_CTL_SEL_ICL_SRC_OFFSET) |
    PE_CH_PMU_CTL_CON_PMU_FS_WE | (0x1 << PE_CH_PMU_CTL_CON_PMU_FS_OFFSET) |
    PE_CH_PMU_CTL_SEL_PMU_FB_WE | (0x0 << PE_CH_PMU_CTL_SEL_PMU_FB_OFFSET);

  // Get HW context
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());

  // Get resources
  Core::Resource rsrc(iPinML.GetFilteredTesterBusResource());

  for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
    Core::HWContext::ResourcePusher pushSlot(hwc, *sItr);
    Core::Register &reg(hwc.getRegister());
    reg.setResource(hwc.getResource());

    for (Core::RsrcItemIter rItr(*sItr); !rItr.atEnd(); ++rItr) {
      Core::HWContext::ResourcePusher pushit(hwc, *rItr);
      reg.setResource(hwc.getResource());

      restore_PE_CH_PMU_CTL_Data.push_back((unsigned int)reg.read(PE_CH_PMU_CTL));

      reg.write(PE_CH_PMU_CTL, PE_CH_PMU_CTL_Data);
    }
  }
}

void PpmuDriverControl::Restore(utl_IPinML iPinML)
{
  unsigned int PE_CH_PMU_CTL_WE =
    PE_CH_PMU_CTL_SEL_PMU_FV_WE |
    PE_CH_PMU_CTL_CON_PMU_FS_WE |
    PE_CH_PMU_CTL_SEL_PMU_FB_WE;

  //unsigned int PE_CH_LVL_SEL_PMU_CTL_WE = PE_CH_LVL_SEL_PMU_CTL_IM_WE;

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

      reg.write(PE_CH_PMU_CTL, restore_PE_CH_PMU_CTL_Data[pinIdx] | PE_CH_PMU_CTL_WE);
      pinIdx++;
    }
  }
  //reset driver caches
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
  dvrMgr->GetDriver("hsi2x_ppmu")->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD);
}

void GetResistorValueMap(utl_IPinML iPins, ResValMap &resValMap)
{
  PinGroupFilter filtGrp(iPins, 1);
  SlotIPinMLMap slotPinGrpMap(filtGrp.SlotPinMLGroupMap());
  SlotIPinMLMap::iterator slotItr;

  //Get cal resistor values from calfile//
  // container for cal resistor values
  for (slotItr = slotPinGrpMap.begin(); slotItr!= slotPinGrpMap.end(); slotItr++ ) // this will loop on all slots
  {
    int thisSlot = (*slotItr).first;
    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(thisSlot));
    Helios::HSI2xCalData &caldata(Helios::HSI2xCalData::reference(instr->getInstrInfo()));

    resVal1D resValOneSlot;
    for(int rngIdx(0); rngIdx < LTXC::Helios::RANGEI_MAX; rngIdx++) {
      resValOneSlot.push_back(caldata.factoryCal.resistor.getElement()[rngIdx].getD());
    }
    resValMap.insert( make_pair(thisSlot, resValOneSlot) );
  }
}

} //end namespace DCV

