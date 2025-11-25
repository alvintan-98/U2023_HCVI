// Copyright (C) LTX-Credence Corporation 2016-2017
//               All Rights Reserved
// Author: Dennis Lia
// Date: July 21, 2014
// File: Padps1CalSetup.cpp
// Description: Padps1CalSetup DCV source file
//

#include "Padps1CalSetup.h"
#include "instruments/padps1/common/PADPS1_Cal_Vrf_TestID_Registry.h"

#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "support_lib/padps1/PADps1CalData.h"

using namespace DCV;
using namespace std;

//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
void Padps1CalSetup::InitParams(const utl_IPinML& pins)
{
   DCV_TRACE_BEGIN("InitParams")

   DCV_TRACE_END("InitParams")
}

//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void Padps1CalSetup::TaskSetup(const utl_IPinML&)
{
   DCV_TRACE_BEGIN("Setup")

   DCV_TRACE_END("Setup")
}

//-----------------------------------------------------------------------------
// This method is where the task is performed.
DiagStatus Padps1CalSetup::Execute(const utl_IPinML& ipins)
{
	DCV_TRACE_BEGIN("Execute")
	if (TaskSetupPass == false) return(DIAGSTATUS_FAIL);
	TaskPassed = true; // and with DLog return value to keep track of Pass/Fail status
	GenericDlog::useRegistry(PADPS1_cal_vrf_Registry);
	GenericDlog::DLogTestTitle("Config Check - Setup Cal");

	// Use default cal values for calibration.  Individual cal tasks may turn
	// off specific bits when they complete.
	using namespace LTXC::PADPS1;
	const Core::Resource groupRsrc(ipins.GetFilteredTesterBusResource());
	for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
		int slot = sItr.getSlotId();
		Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
		PADps1CalData &calData(PADps1CalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
		calData.useDefaults = PADps1CalData::DPS_MV ;
		calData.useDefaults += PADps1CalData::DPS_MI ;
		calData.useDefaults += PADps1CalData::DPS_FV ;
		calData.useDefaults += PADps1CalData::DPS_FI;
	}  // for sItr

#if 0
	// TODO:  update this for U5_X
	PADPS1_DiagUtil::checkPartialPinList(ipins);
#endif

	for (utl_IPinMLIter iPinItr(ipins.Begin()); !iPinItr.End(); ++iPinItr) {
		// Datalog a pass message to prevent "untested" in the diag summary, and
		// the "uncalibrated" triangle in the SMC+ GUI.
		int slot = (*iPinItr).GetBoardSlot();
		GenericDlog::DLogPassMessage(slot, 0, 0, "", "");
	}
	// Trace
	DCV_TRACE_VAR("TaskPassed", TaskPassed);
	DCV_TRACE_END("Execute")
 return DCVAPI::DIAGSTATUS_PASS;
}

//-----------------------------------------------------------------------------
// This method is where Hardware cleanup is done (also called when user presses reset).
void Padps1CalSetup::TaskCleanup(const utl_IPinML& iPins)
{
   DCV_TRACE_BEGIN("Cleanup")
   

   DCV_TRACE_END("Cleanup")
}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void Padps1CalSetup::UpdateCharParams(const utl_IPinML& iPins)
{
   DCV_TRACE_BEGIN("UpdateCharParams")

   DCV_TRACE_END("UpdateCharParams")
}

