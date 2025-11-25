
/*************************************************************************\
* (c) Copyright 2014-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: PD1_CheckerSupport.cpp
//
// Purpose: Utility functions for use by checker.
//
// History:
//          10/13/2014 Anthony T.  Created
//
//////////////////////////////////////////////////////////////////////////
#include "PD1_CheckerSupport.h"
#include "core/testerbus/resource/SlotRsrcIter.h"
#include "dev/UTLDriver.h"                        // for UTL_DRIVER
#include "common/PD1_DiagUtil.h"

using namespace UTL;
using namespace LTXC;
using namespace DCVAPI; // for PinGroupFilter
using namespace DCV;    // for DLOG
using namespace Core;
using namespace LTXC::PHX_PD1::SEG1;
using namespace LTXC::PHX_PD1::SEG1::PDIG;

namespace LTXC {
  namespace Core {
    class Register;
  };
};

ChkUtils::~ChkUtils() {}

/**************************************************************************/

/**************************************************************************
** Instrument Reset 
***************************************************************************/
void ChkUtils::FullReset(const utl_IPinML& iPins)
{
  int const resetWaitDly(1000); // Wait 1000us after issuing an SBUS reset

  HWContext &hwc(TesterBusIf().getThreadInfo().getHWContext());
  Register  &reg(hwc.getRegister());
  const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
  const Core::Resource allPd1Rsrc("PD1");
  const Core::Resource allPd2Rsrc("PD2");

#if 0
  //========================
  // Hard reset internal Fpga.
  //========================
  for (SegmentRsrcIter rItr(rsrc); !rItr.atEnd(); ++rItr)
  {
    HWContext::ResourcePusher pushit(hwc,*rItr );
    reg.setResource(hwc.getResource());

    int errBits = reg.read(CPIN::SBUS_STAT) &
                          (CPIN::SBUS_STAT_SB_OFF |
                           CPIN::SBUS_STAT_SB_TO  |
                           CPIN::SBUS_STAT_SB_ERR);

    if (errBits != 0)
    {
      using namespace PHX_MP1::SEG0::CPIN; // Set to Segment0 access.
      int segNum=0;
      int slot = rItr.getSlotId();
      Instrument *instr(TesterBus::InstrumentTable::getInstrumentTable()
                                      .getInstrument(slot));
      RegisterBus &regBus(instr->getRegisterBusByIndex(segNum));
      reg.setRegisterBus(regBus);

      // Read before to assure reset is processed next.
      // Cannot read after until delay is pro
      reg.read(CKR_RST);
      reg.write(CKR_RST, CKR_RST_LCL_RST );

      // Wait 200us before any read/writes to CPI
      Cosmos::MicroSecDelay::wait(200);
    }
  }
#endif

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

#if 0
  //========================
  // Reset Instrument
  //========================
  PinGroupFilter filtGrpByPin(iPins, 1);
  SlotIPinMLMap slotPinGrpByPinMap(filtGrpByPin.SlotPinMLGroupMap());
  SlotIPinMLMap::iterator slotPinItr;

  for (slotPinItr = slotPinGrpByPinMap.begin();
       slotPinItr!= slotPinGrpByPinMap.end(); slotPinItr++ )
  {
    int thisSlot = (*slotPinItr).first;
    utl_IPinML ThisSlotPinMl =((*slotPinItr).second);
    const Core::Resource slotRsrc(ThisSlotPinMl.GetFilteredTesterBusResource());

    HWContext::ResourcePusher pushit(hwc, slotRsrc);
    reg.setResource(hwc.getResource());
    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable()
                                               .getInstrument(thisSlot));

    instr->fullReset(hwc); // It calls the full reset routine for PD1
  }

  TIME.Wait(1);  //1s delay
#endif

  //========================
  // Driver reset
  //========================
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();
  if (allPd1Rsrc.hasIntersect(rsrc))
    dvrMgr->GetDriver("pd1")   ->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD);
  if (allPd2Rsrc.hasIntersect(rsrc))
    dvrMgr->GetDriver("pd2")   ->ProcessEvent(UTL_DRIVER_EVENT_PROGRAM_PRE_LOAD);
  hwc.usDelay().wait(reg.getTag(resetWaitDly).get());

}

