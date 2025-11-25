// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author: Anthony Thongkham
// Date: November 17, 2016
// File: AT1x_CalSetupCleanup.cpp
// Description: AT1x_CalSetupCleanup DCV source file
//

#include "AT1x_CalSetupCleanup.h"
#include "common/AT1x_Cal_Vrf_TestID_Registry.h"

#include "testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SlotRsrcIter.h"       // for SlotRsrcIter
#include "support_lib/at1x_config_support/cal_data/AT1xCalData.h"
#include "dev/UTLTesterBusTranslator.h"
#include "common/AT1x_DiagUtil.h"
#include "UnisonDlog.h"

using namespace LTXC;
using namespace DCVAPI;
using namespace DCV;
using namespace Core;
using namespace LTXC::PHX_AT1x;

//-----------------------------------------------------------------------------
// This method is where the task is performed.
LTXC::DCVAPI::DiagStatus AT1x_CalSetup::Execute(const utl_IPinML& iPins)
{
  GenericDlog::useRegistry(AT1x_cal_vrf_Registry);
  GenericDlog::DLogTestTitle("Config Check - Setup Cal");

  // Use actual cal values in calibration.
  using namespace LTXC::AT1x;
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
  for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
    int slot = sItr.getSlotId();
    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
    AT1xCalData &calData(AT1xCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
    calData.useDefaults += AT1xCalData::AT1x_RESISTOR;
    calData.useDefaults += AT1xCalData::AT1x_MI;
    calData.useDefaults += AT1xCalData::AT1x_FV;
    calData.useDefaults += AT1xCalData::AT1x_CMR;
    calData.useDefaults += AT1xCalData::AT1x_ATTENUATOR;
  }  // for sItr

  //AT1x_DiagUtil::checkPartialPinList(iPins);

  for (utl_IPinMLIter iPinItr(iPins.Begin()); !iPinItr.End(); ++iPinItr) {
    // Datalog a pass message to prevent "untested" in the diag summary, and
    // the "uncalibrated" triangle in the SMC+ GUI.
    int slot = (*iPinItr).GetBoardSlot();
    GenericDlog::DLogPassMessage(slot, 0, 0, "", "");
  }

  return DCVAPI::DIAGSTATUS_PASS;
}

//-----------------------------------------------------------------------------
// This method is where the task is performed.
LTXC::DCVAPI::DiagStatus AT1x_CalCleanup::Execute(const utl_IPinML& iPins)
{
  GenericDlog::useRegistry(AT1x_cal_vrf_Registry);
  GenericDlog::DLogTestTitle("Cleanup Cal");

  // Use actual cal values in calibration.
  using namespace LTXC::AT1x;
  Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
  const Core::Resource groupRsrc(iPins.GetFilteredTesterBusResource());
  for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
    int slot = sItr.getSlotId();
    Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
    AT1xCalData &calData(AT1xCalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
    calData.useDefaults.clear();
  }  // for sItr

  for (utl_IPinMLIter iPinItr(iPins.Begin()); !iPinItr.End(); ++iPinItr) {
    // Datalog a pass message to prevent "untested" in the diag summary, and
    // the "uncalibrated" triangle in the SMC+ GUI.
    int slot = (*iPinItr).GetBoardSlot();
    GenericDlog::DLogPassMessage(slot, 0, 0, "", "");
  }

  return DCVAPI::DIAGSTATUS_PASS;
}

