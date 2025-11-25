// Copyright (C) LTX-Credence Corporation 2017
//               All Rights Reserved
// Author: Hossein Moghadam
// Date: September 21, 2017
// File: AT1x_HVAuthzd.cpp
// Description: AT1x_HVAuthzd DCV source file
//

#include "AT1x_HVAuthzd.h"
#include "common/AT1x_Cal_Vrf_TestID_Registry.h"

#include "UDSDiagSupport.h"   // DiagSupportLib::GetTaskParameter
#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SlotRsrcIter.h"       // for SlotRsrcIter
#include "dev/UTLTesterBusTranslator.h"
#include "common/AT1x_DiagUtil.h"
#include "UnisonDlog.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::PHX_AT1x;

//Enable/Disable High Voltage Supply
//-----------------------------------------------------------------------------
// This method is where the task is performed.
LTXC::DCVAPI::DiagStatus AT1x_HVAuthzdEnable::Execute(const utl_IPinML& iPins)
{
  GenericDlog::useRegistry(AT1x_cal_vrf_Registry);
  GenericDlog::DLogTestTitle("HVAUTHZD Enable");
  
  double HVSupplyDelay(100.0e-3);
  int verbose(0);

  DiagSupportLib::GetCharParameter("Verbose", verbose); 
  DiagSupportLib::GetCharParameter("HVSupplyDelay", HVSupplyDelay);

  int selHvAuthzd = 0;
  int seg0 = 0;
  selHvAuthzd = SEG0::CPIN::SEG0_CTL_HVAUTHZD_OVR_WE | SEG0::CPIN::SEG0_CTL_HVAUTHZD_OVR;

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().enableLog();

  // Translate utl_IPinML to Core::Resource
  const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
  
  // Define HWContext and register once, before writing to registers.
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  // Loop through all selected boards.
  // This iterator selects one pin per board from the pin (resource) list.
  // That's appropriate, because the cal bus relays, are per-board resources.
  for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
    // Push resource into the hardware context for access.
    Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
    Core::Register &reg(hwc.getRegister());
    reg.setResource(hwc.getResource());

    int slot = (*sItr).getSlotId();
    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
    if (! instr) {
      std::stringstream detail;
      detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
      COSMOS_THROW(Cosmos::RuntimeError,
                   "Core::Instrument object not found", detail.str());
    }  // if instr

    Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg0));
    reg.setRegisterBus( regBus  );
    reg.write(SEG0::CPIN::SEG0_CTL, selHvAuthzd);
  }  // for sItr
    
  //Delay only when turning on HVAUTHZD
  hwc.usDelay().wait(reg.getTag((int)(HVSupplyDelay * 1e6)).get()); // wait 100.0 msec

  for (utl_IPinMLIter iPinItr(iPins.Begin()); !iPinItr.End(); ++iPinItr) {
    // Datalog a pass message to prevent "untested" in the diag summary, and
    // the "uncalibrated" triangle in the SMC+ GUI.
    int slot = (*iPinItr).GetBoardSlot();
    GenericDlog::DLogPassMessage(slot, 0, 0, "", "");
  }

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().disableLog();

  return DCVAPI::DIAGSTATUS_PASS;
}

//-----------------------------------------------------------------------------
// This method is where the task is performed.
LTXC::DCVAPI::DiagStatus AT1x_HVAuthzdDisable::Execute(const utl_IPinML& iPins)
{
  GenericDlog::useRegistry(AT1x_cal_vrf_Registry);
  GenericDlog::DLogTestTitle("HVAUTHZD Disable");

  int verbose(0);

  DiagSupportLib::GetCharParameter("Verbose", verbose);

  int selHvAuthzd = 0;
  int seg0 = 0;
  selHvAuthzd = SEG0::CPIN::SEG0_CTL_HVAUTHZD_OVR_WE;

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().enableLog();

  // Translate utl_IPinML to Core::Resource
  const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
  
  // Define HWContext and register once, before writing to registers.
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  Core::Register &reg(hwc.getRegister());

  // Loop through all selected boards.
  // This iterator selects one pin per board from the pin (resource) list.
  // That's appropriate, because the cal bus relays, are per-board resources.
  for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
    // Push resource into the hardware context for access.
    Core::HWContext::ResourcePusher slotPush(hwc, *sItr);
    Core::Register &reg(hwc.getRegister());
    reg.setResource(hwc.getResource());

    int slot = (*sItr).getSlotId();
    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
    if (! instr) {
      std::stringstream detail;
      detail << "Slot = " << slot << ", file = " << __FILE__ << ", line = " << __LINE__;
      COSMOS_THROW(Cosmos::RuntimeError,
                   "Core::Instrument object not found", detail.str());
    }  // if instr

    Core::RegisterBus &regBus(instr->getRegisterBusByIndex(seg0));
    reg.setRegisterBus( regBus  );
    reg.write(SEG0::CPIN::SEG0_CTL, selHvAuthzd);
  }  // for sItr

  for (utl_IPinMLIter iPinItr(iPins.Begin()); !iPinItr.End(); ++iPinItr) {
    // Datalog a pass message to prevent "untested" in the diag summary, and
    // the "uncalibrated" triangle in the SMC+ GUI.
    int slot = (*iPinItr).GetBoardSlot();
    GenericDlog::DLogPassMessage(slot, 0, 0, "", "");
  }

  if (verbose & SIM_TRACE)
    Core::TesterBusIf().disableLog();

  return DCVAPI::DIAGSTATUS_PASS;
}
