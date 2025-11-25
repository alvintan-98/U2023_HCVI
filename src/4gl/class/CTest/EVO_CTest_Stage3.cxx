/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: EVO_CTest_Stage3.cxx

	Created: 02/03/2006 Ravi Kant

	Purpose:

	History:

 ***************************************************************************/

#include <EVO_CTest.hxx>
// this is for the reference to EV_TestProg_Stage2 in CheckForPinsConflict().

#if defined (PHASE_EXEC_LIB)
#include <UTL_ModelInterface.h>
#include "dev/UTLProgramSectionSupport.h"
#endif
//  Return true - if the hardware supports Concurrent execution.
bool EVO_CTest::
SupportsConcurrentExec()
{
    return (EV_CURTP -> GetSystemSupportsConcurrentExec ());
}

Expr *EVO_CTest::
ObtainActualBasePerExpr()
{
    Expr *act_ee = ActualBasePer.dref();
    if (act_ee == NULL) {
	const SharedString *SStr = EV_CURTP->GetSharedStringTable().Submit(EV_SHARED_FLOWNODE, EVt_ACTUAL_BASE_NAME);
	act_ee = new(BASE_SYMBOL_SHMINFO) Expr(*GetTestGroupExprParent(), SStr);
    	act_ee -> FixType(EXPR_REAL);
	act_ee->Change("MasterClock(0s)");
        act_ee -> Jam (0.0);
	ActualBasePer = *act_ee;
    }
    return act_ee;
}

bool EVO_CTest::CheckForPinsConflict()
{
    if (IsPinsFlagDirty() || HasPinsConflict()) {
	ClearPinsFlag();
	if (IsExecModeSerial() == false) {  // Non-Serial Execution - due to user setting or tester not supporting ConcurrentTest.
	    bool status = true;
#if defined (PHASE_EXEC_LIB)
	    status = UTL_ProgramSectionPropertyEvent (UTL_PROGRAM_SECTION_CONFIG_CONTEXT_EVENT, GetProgramSectionId ());
#endif
	    if (status == false) {
		SetPinsConflict();
	    }
	}

    }
    return HasPinsConflict();
}

//------------------------------------------------------------------------------

void EVO_CTest::
SetAttributes (int sectionIndex, const char* attr)
{
  tr_check_shm_sem_c CheckSem (__FILE__,__LINE__);

  EVCT_Section *section = GetSection (sectionIndex);
  if (section != NULL) {
    EVCT_Section::SharedResourceAttr changeAttr = section->SetAttributes(this, attr);
    if (changeAttr != EVCT_Section::NO_ATTRIBUTE) {
      SetAttrFlagDirty ();
    }
    // 107262 042-06-2006 MEM
    // Notify any interested tools that an SetAttributes event
    // has occurred. let the tool figure out what moved
    DoNotify(EV_INTERTOOL, ATTR_CHANGE_EVENT, sectionIndex);
  }
}

//------------------------------------------------------------------------------

bool EVO_CTest::
CheckForAttrConflict ()
{
    if (IsAttrFlagDirty () || HasAttrConflict ()) {
	bool attr_in_conflict = false;
	int num_sections = NumSections ();
	int num_vxtrigger_sections = 0;
	EV_String vxtriggerSectionNames;
	for (int sec_index = 0; sec_index < num_sections; sec_index++) {
	    EVCT_Section *section = GetSection (sec_index);
	    if (section != NULL) {
		if (section -> HasSharedResourceAttr (EVCT_Section::FX_VX_TRIGGER)) {
		    num_vxtrigger_sections++;
		    if (vxtriggerSectionNames.hasString ()) {
			vxtriggerSectionNames += ", ";
		    }
		    vxtriggerSectionNames += section -> GetName ();
		}
	    }
	}
	if (num_vxtrigger_sections > 1) {
	    attr_in_conflict = TRUE;
	    // Error: More than one section have FX_VX_TRIGGER attribute defined.
	    EV_String errorStr;
	    errorStr.sprintf ("Concurrent Test '%s', has more than one section \"%s\" identified as VxTrigger sections. "
			      "On FX tester at most one section can be identified as VxTrigger section using \"%s\" attribute token.",
			      EV_NS(GetDisplayName ()),
			      EV_NS(vxtriggerSectionNames.getString ()),
			      EV_NS (EVCT_Section::GetAttributeTokenString (EVCT_Section::FX_VX_TRIGGER)));
	    tr_error_handler (ERR_ADVISORY, TEST_METHOD, ERR_TR, "ERROR_1_STR", 0, __FILE__, __LINE__,
			      errorStr.getString());
	}
	if (attr_in_conflict) {
	    SetAttrConflict ();
	}
	else {
	    // Set the AttrConflict to NO_ERROR
	    ClearAttrFlag ();
	}
    }
    return (HasAttrConflict ());
}

//------------------------------------------------------------------------------

bool EVO_CTest::
IsExecModeSerial() 
{
    return (SerialEnabled() || (EVO_CTest::SupportsConcurrentExec() == false));
}

//------------------------------------------------------------------------------

#if defined (PHASE_EXEC_LIB)

#if !defined(EVE_ACTIVESITES_HXX)
#include <etic/EVe_Sites.hxx>
#endif

#include <RunTimeData.hxx>

//------------------------------------------------------------------------------
//
//                  class EVCT_ExecTableIterator
//
//------------------------------------------------------------------------------

void EVCT_ExecTableIterator::
SetContext(bool referenced_test)
{
    if (referenced_test == false) {
	// set ActiveSites (not when its for SubTest context, as it would set its own ActiveSites)
	EVO_CTest::SetActiveSites(*(ev_SiteInfo *)&PerSectionActiveSites[GetSectionIndex()]);
    }
    const int sec_idx = CurrentEntry()->GetSectionIndex();
    // Set the ActiveSection for DynamicPin validation
    // Note: Not made part of RunTime.SetActiveSection () since that one is called lot more times
    UTL_CTestSetActiveSection (sec_idx);
    // set RunTime data (ActiveSection, ActivePhase and ActiveExecEntryIndex
    ev_RunTime.SetActiveSection(sec_idx);
    const int phase_num = CurrentEntry()->GetPhaseNumber();
    ev_RunTime.SetActivePhase(phase_num);
    const int exec_entry_index = GetCurrentEntryIndex ();
    ev_RunTime.SetActiveExecEntryIndex(exec_entry_index);
}

//------------------------------------------------------------------------------
//
//                  class EVO_CTest
//
//------------------------------------------------------------------------------

void EVO_CTest::
SetActiveSites (const ev_SiteInfo& sites) 
{
    set_active_sites (sites);
}

#endif  // of if defined (PHASE_EXEC_LIB)

//------------------------------------------------------------------------------
