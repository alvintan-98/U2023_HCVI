/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

	Module: RunTimeData_Stage3.cxx

	Created: Don Organ 9-24-93

	Purpose: Split out from RunTimeData.cxx for the StagedBuild.

	History:
	    07/10/95  vas  Revised reg_limits[].modifier check to include 0
             6-23-99  vas  Revised to bypass constraint checking for TCH pgids (SPR LTXun05018)
            12-16-902 vas  Revised for pin expansion above 1024 (SPR LTXun23525)


 ***************************************************************************/

#include <tm_globals.hxx>

#ifndef TEST_PROG_STAGE3_HXX
#endif

#ifndef PAT_SETUP_CACHE_HXX
#endif



/* ***************************************************************************** */

boolean EVR_RuntimeData::
VerifyPinGroup (const EV_Pgid &pgid)
{
    return EVe_VerifyPinGroup (pgid);
}


/* ***************************************************************************** */

void EVR_RuntimeData::
SetNumStops(int nstops)
{
    int section_index = GetActiveSection ();
    if (section_index != -1) {
	NumSectionStops[section_index] = nstops;
    }
    else {
	NumStops = nstops;
    }  
}

int EVR_RuntimeData::
GetNumStops()
{
    int nstops = 0;
    int section_index = GetActiveSection ();
    if (section_index != -1) {
	nstops = NumSectionStops[section_index];
    }
    else {
	nstops = NumStops;
    }
    return nstops;
}

/* ***************************************************************************** */

void EVR_RuntimeData::
RegisterPatSetup (EVO_PatSetup *pat_setup)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);
    EV_ASSERT1 ((pat_setup != NULL), "NULL PatSetup passed to EVR_RuntimeData::RegisterPatSetup() step # %d", NumPatSetups);

    TR_DEBUG2 (GHOST, BIT_29, FALSE, "Entering EVR_RuntimeData::RegisterPatSetup(%s) - this = %X", pat_setup -> GetName (), this);

    int section_index = GetActiveSection ();
    if (GetNumPatSetups (section_index) > 0) {
        EVO_PatSetup *get_pat_setup = GetPatSetup (0);
	EV_WARNING1 (get_pat_setup == pat_setup, "Multiple Pattern Setup defined - Not Supported! `%s` will be ignored",
		     pat_setup -> GetName ());
	TR_DEBUG2 (GHOST, BIT_29, FALSE, "Exiting EVR_RuntimeData::RegisterPatSetup() - NumPatSetups = %d - NumStops = %d",
		   GetNumPatSetups (section_index), NumStops);
	return;
    }



    if ((GetNumPatSetups (section_index) == 0)) {
	int setupId = pat_setup -> GetDigitalId ();
	int exitId = -1;
	ev_digital_base_change_enum ExitChangeBits = EVDB_None;
	if (DelayedOnExitObj != NULL) {
	    exitId = DelayedOnExitObj->GetDigitalId();
	    if( exitId != setupId)
		ExitChangeBits = EVDB_SaveContext;

	    ev_SiteInfo savedActiveSites = EV_CURTP->GetActiveSites();
	    force_active_sites(DelayedOnExitSites);
	    DelayedOnExitObj->Exit(ExitChangeBits);
	    force_active_sites(savedActiveSites);
	}

	int first_empty_digitals_index = 0;	// Look for first empty slot to store digital pointer
	for (int ii = 0; ii < EVr_RT_MAX_DIGITALS; ii++) {
	    if (digitals[ii] == NULL) {
		first_empty_digitals_index = ii;
		break;
	    }
	}
	if (section_index != -1) {
	    NumSectionPatSetups[section_index]++;
	    DigitalIndex[section_index] = first_empty_digitals_index;
	}
	// Now register the new PatSetup object
	digitals[first_empty_digitals_index] = pat_setup;
	NumPatSetups++;	// Increement the NumPatSetups (as one more is added)
	SetNumStops(pat_setup -> GetNumPatternListRows());

	EV_CURTP -> SetActivePatSetup (pat_setup);
	ev_digital_base_change_enum EnterChangeBits = EVDB_New_is_MSD;
	if (HasValidLastDigital () == TRUE) {
	    if (HasLastDigitalId (setupId) == FALSE) {
		EnterChangeBits = (ev_digital_base_change_enum) (EnterChangeBits | EVDB_ContextChange);
	    }
	    EnterChangeBits = (ev_digital_base_change_enum) (EnterChangeBits | GetLastDigitalChangeEnum ());
	}
	else {
	    EnterChangeBits = (ev_digital_base_change_enum) (EnterChangeBits | EVDB_ContextChange);
	}

	pat_setup -> Enter (EnterChangeBits);
	if (exitId != setupId) {
	    DelayedOnExitObj = pat_setup;
	    DelayedOnExitSites = EV_CURTP->GetActiveSites();
	}
    }

    TR_DEBUG1 (GHOST, BIT_29, FALSE, "Exiting EVR_RuntimeData::RegisterPatSetups() - NumPatSetups = %d",
               NumPatSetups);
}

/* ***************************************************************************** */

void EVR_RuntimeData::
UnregisterPatSetup (EVO_PatSetup* pat_setup)
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);
    if (pat_setup != NULL) {
        TR_DEBUG2 (GHOST, BIT_29, FALSE, "Entering EVR_RuntimeData::UnregisterPatSetup(%s) - this = %X", pat_setup -> GetName (), this);
        int section_index = GetActiveSection ();
        if (GetNumPatSetups (section_index) > 0) {
            // Find whether PatSetup is same as registered last
            if (GetPatSetup (0) == pat_setup) {
                // Now unregister the PatSetup object
                for (int ii = 0; ii < EVr_RT_MAX_DIGITALS; ii++) {
                    if (digitals[ii] == pat_setup) {
                        digitals[ii] = NULL;
                        NumPatSetups--; // Decrement the NumPatSetups (as one more is removed)
                        break;
                    } // if (digitals[ii] == pat_setup)
                } // for (int ii = 0; ...)
                SetNumStops (0);
                EV_CURTP -> SetActivePatSetup (EVO_PatSetupPtr::SHMNULL());
                if (section_index != -1) {
                    NumSectionPatSetups[section_index]--;
                    DigitalIndex[section_index] = -1;
                } // if (section_index != -1)
            } // if (GetPatSetup (0) == pat_setup)
        } // if (GetNumPatSetup (section_index) > 0)
        TR_DEBUG3 (GHOST, BIT_29, FALSE, "Exiting EVR_RuntimeData::UnregisterPatSetup() - NumPatSetups = %d - NumStops = %d - ActiveSection = %d", NumPatSetups, GetNumStops(), section_index);
    } // if (pat_setup != NULL)
}

/* ***************************************************************************** */
typedef std::map<int, std::pair<std::string, std::string>> TestIDMap;
TestIDMap & UTL_GetGlobalTestIDMap();

void EVR_RuntimeData::
StartOfTest ()
{
    tr_check_shm_sem_c CheckShmSem (__FILE__, __LINE__);
    flownode = NULL; 
    NumPatSetups = NumStops = 0;
    for (int ii = 0; ii < EVr_RT_MAX_DIGITALS; ii++) {
	digitals[ii] = NULL;
	LastDigitalArray[ii] = NULL;
	SyncRefArray[ii] = NULL;
	RegisteredSyncRefSiteInfo[ii].Reset();
    }
    UTL_GetGlobalTestIDMap().clear();
    EV_CURTP -> SetActiveEVOFlowNode (EVO_FlowNodePtr::SHMNULL());    
    EV_CURTP -> SetActiveMSD (EVO_MSDPtr::SHMNULL());
    MCharOutput = 0;
    numAxes = 0;
    ActiveAxis = 0;
    AxisEvent = 0;
    VarianceObj = NULL;
    AxisTestResult = 0;
    ActiveSite = ev_AllSites; 
    // Initialize ActiveSection, NumSectionPSeqs, NumSectionPatSetups, DigitalIndex, TestMethodColumn, ActiveExecEntryIndex, NumSectionStops, CurrentExecMode, KAModeRunCache, BPChangeCache
    SetActiveSection (EVr_INIT_ALL_SECTION_INFO);
    SetActivePhase(0);
    ev_ts -> DynamicConfig.ClearAllRegSendEnable ();  // Reset RegSend bitmode data
    ev_ts -> DynamicConfig.ClearAllRegCapEnable  ();  // Reset RegCap  bitmode data
}

/* ***************************************************************************** */

void EVR_RuntimeData::
SetRegSendEnable (intptr_t RegSendHandle, int16 NumBds, int16 *RegSendBdArr, bool *RegSendBitMode)
{
    ev_ts -> DynamicConfig.SetRegSendEnable (RegSendHandle, NumBds, RegSendBdArr, RegSendBitMode);
}

/* ***************************************************************************** */

void EVR_RuntimeData::
ClearRegSendEnable (intptr_t RegSendHandle, int16 NumBds, int16 *RegSendBdArr)
{
    ev_ts -> DynamicConfig.ClearRegSendEnable (RegSendHandle, NumBds, RegSendBdArr);
}

/* ***************************************************************************** */

void EVR_RuntimeData::
ClearAllRegSendEnable ()
{
    ev_ts -> DynamicConfig.ClearAllRegSendEnable ();
}

/* ***************************************************************************** */

void EVR_RuntimeData::
SetRegCapEnable    (intptr_t RegCapHandle, int16 NumBds, int16 *RegCapBdArr, bool *RegCapBitMode)
{
    ev_ts -> DynamicConfig.SetRegCapEnable (RegCapHandle, NumBds, RegCapBdArr, RegCapBitMode);
}

/* ***************************************************************************** */

void EVR_RuntimeData::
ClearRegCapEnable (intptr_t RegCapHandle, int16 NumBds, int16 *RegCapBdArr)
{
    ev_ts -> DynamicConfig.ClearRegCapEnable (RegCapHandle, NumBds, RegCapBdArr);
}

/* ***************************************************************************** */

void EVR_RuntimeData::
ClearAllRegCapEnable ()
{
    ev_ts -> DynamicConfig.ClearAllRegCapEnable ();
}




