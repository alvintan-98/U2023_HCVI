// Copyright (C) LTX-Credence Corporation 2016
//               All Rights Reserved
// Author: Dennis Lia
// Date: July 21, 2014
// File: Padps1VrfCleanup.cpp
// Description: Padps1VrfCleanup DCV source file
//

#include "Padps1VrfCleanup.h"
#include "common/PADPS1_Cal_Vrf_TestID_Registry.h"      // for localRegistry[]

using namespace DCV;
using namespace std;

//-----------------------------------------------------------------------------
// This method is where parameters are initialized.
void Padps1VrfCleanup::InitParams(const utl_IPinML& pins)
{
   DCV_TRACE_BEGIN("InitParams")

   DCV_TRACE_END("InitParams")
}

//-----------------------------------------------------------------------------
// This method is where Hardware setup is done.
void Padps1VrfCleanup::TaskSetup(const utl_IPinML&)
{
   DCV_TRACE_BEGIN("Setup")

   DCV_TRACE_END("Setup")
}

//-----------------------------------------------------------------------------
// This method is where the task is performed.
DiagStatus Padps1VrfCleanup::Execute(const utl_IPinML& ipins)
{
	DCV_TRACE_BEGIN("Execute")
	if (TaskSetupPass == false) return(DIAGSTATUS_FAIL);
	TaskPassed = true; // and with DLog return value to keep track of Pass/Fail status
	GenericDlog::useRegistry(PADPS1_cal_vrf_Registry);
	GenericDlog::DLogTestTitle("Cleanup Vrf");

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
void Padps1VrfCleanup::TaskCleanup(const utl_IPinML& iPins)
{
   DCV_TRACE_BEGIN("Cleanup")

   DCV_TRACE_END("Cleanup")
}

//-----------------------------------------------------------------------------
// This method is called when the characterization parameters are modified and should be used to validate the input values for the characterization parameters.
void Padps1VrfCleanup::UpdateCharParams(const utl_IPinML& iPins)
{
   DCV_TRACE_BEGIN("UpdateCharParams")

   DCV_TRACE_END("UpdateCharParams")
}






