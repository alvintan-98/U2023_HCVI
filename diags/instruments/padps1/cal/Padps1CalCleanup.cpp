// Copyright (C) LTX-Credence Corporation 2016-2017
//               All Rights Reserved
// Author: Dennis Lia
// Date: July 21, 2014
// File: Padps1CalCleanup.cpp
// Description: Padps1CalCleanup DCV source file
//

#include "Padps1CalCleanup.h"
#include "Padps1CalIDRegistry.h"      // for localRegistry[]

#include "testerbus/resource/SlotRsrcIter.h"
#include "testerbus/manager/InstrumentTable.h" // for InstrumentTable
#include "support_lib/padps1/PADps1CalData.h"

using namespace DCV;
using namespace std;

//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
void Padps1CalCleanup::InitParams(const utl_IPinML& pins)
{
   DCV_TRACE_BEGIN("InitParams")

   DCV_TRACE_END("InitParams")
}

//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void Padps1CalCleanup::TaskSetup(const utl_IPinML&)
{
   DCV_TRACE_BEGIN("Setup")

   DCV_TRACE_END("Setup")
}

//-----------------------------------------------------------------------------
// This method is where the task is performed.
DiagStatus Padps1CalCleanup::Execute(const utl_IPinML& ipins)
{
	DCV_TRACE_BEGIN("Execute")
	if (TaskSetupPass == false) return(DIAGSTATUS_FAIL);
	TaskPassed = true; // and with DLog return value to keep track of Pass/Fail status
	GenericDlog::useRegistry(PADPS1_cal_task_Registry);
	GenericDlog::DLogTestTitle("Cleanup Cal");

	// Restore regular values at end of the checker.
	const Core::Resource groupRsrc(ipins.GetFilteredTesterBusResource());
	for (Core::SlotRsrcIter sItr(groupRsrc); !sItr.atEnd(); ++sItr) {
		int slot = sItr.getSlotId();
		Core::Instrument *instr(Core::TesterBus::InstrumentTable::getInstrumentTable().getInstrument(slot));
		LTXC::PADPS1::PADps1CalData &calData(LTXC::PADPS1::PADps1CalData::reference(instr->getInstrInfo(), Core::InstrCal::FIELD_CAL));
		calData.useDefaults.clear();
	}  // for sItr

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
void Padps1CalCleanup::TaskCleanup(const utl_IPinML& iPins)
{
   DCV_TRACE_BEGIN("Cleanup")
   

   DCV_TRACE_END("Cleanup")
}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void Padps1CalCleanup::UpdateCharParams(const utl_IPinML& iPins)
{
   DCV_TRACE_BEGIN("UpdateCharParams")

   DCV_TRACE_END("UpdateCharParams")
}






