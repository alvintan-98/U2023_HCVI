////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2007
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Niraj Rangwala (niraj)
// Module:      EVO_SyncReference_Stage3.cxx
// Created:     Thursday October 04, 2007
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              10/04/07       Initial implementation
//
////////////////////////////////////////////////////////////////////////////////
//
// Header: /vobs/src/include/EVO_SyncReference.hxx
//
////////////////////////////////////////////////////////////////////////////////

#include "EVO_SyncReference.hxx"
#include "UTL_ModelInterface.h"
#include "RunTimeData.hxx"
#include <TestProg.hxx>
#include <Profiler/ProfilerTimer.hxx>

//---------------------------------------------------------------------
// API for UI Notification of change to all the tools who are listening.
// ---------------------------------------------------------------------------
void EVO_SyncReference::
UINotify (int sync_row_index, EV_SR_Col_DataFields column, int msg3) const
{
#if defined(PHASE_EV_LIB)
    EVO_SyncReference *non_const_this = (EVO_SyncReference *)this;
    non_const_this -> Notify (EV_INTERTOOL, sync_row_index, column, msg3);
#endif
}


// ---------------------------------------------------------------------------

boolean EVO_SyncReference::
ExecPrep__vtl ()
{
    boolean status = TRUE;
#if defined (PHASE_EXEC_LIB)
    if (HasStatusFlag (EV_SR_STATUS_INITIAL_STATE) || HasStatusFlag (EV_SR_STATUS_INCREMENTAL_CHANGE)) {
        status = UTL_SyncReference_ExecPrep(GetSyncReferenceID(), 0);
        if (status)
        {
            ResetStatusFlag(EV_SR_STATUS_INITIAL_STATE); 
            ResetStatusFlag(EV_SR_STATUS_INCREMENTAL_CHANGE); 
            ResetStatusFlag(EV_SR_STATUS_ERROR_STATE);
        }
        else
        {
            SetStatusFlag(EV_SR_STATUS_ERROR_STATE);
        }
    } // if (HasPageStatusFlag (EV_SRT_STATUS_INITIAL_STATE) == true)
#endif
    return status;
} // EVO_SyncReference::ExecPrep__vtl ()


// ---------------------------------------------------------------------------

boolean EVO_SyncReference::
Execute__vtl ()
{
    boolean status = FALSE;
#if defined (PHASE_EXEC_LIB)
    ProfilerTimer pt( "Execute", __FILE__, __LINE__, this );
    status = TRUE;
    status &= ExecPrep ();
    ev_RunTime.RegisterSyncRef (this);
    
    status &= UTL_SyncReference_Execute(GetSyncReferenceID(), 0);
    if (status == FALSE) {
	// In case of error, unregister myself from the run-time system
	ev_RunTime.RegisterSyncRef (NULL);
    }
#endif
    return status;
} // EVO_SyncReference::Execute__vtl ()
// ---------------------------------------------------------------------------

// ---------------------------------------------------------------------------

void EVO_SyncReference::
CustomAction__vtl(ev_ObjectDataTransport &obdt)
{
#if defined (PHASE_EXEC_LIB)

    switch ( obdt.GetAction() ) {
    case CA_GetCompileInfo:
        {
            GetCompileInfoTransport &tdata = (GetCompileInfoTransport&) obdt;

            // Call the Compiler Report
            tdata.result = GetCompileInfo(true);
        }
        break;
    default:
        EV_ASSERT1(FALSE, "Transport of unknown action ID %d.", obdt.GetAction() );
        break;
    }
#endif
}

// ---------------------------------------------------------------------------

boolean EVO_SyncReference::
GetCompileInfo(bool runPatternTriggerReport)
{
#if defined(PHASE_EXEC_LIB)

    // Generate line allocation report
    bool return_val = LineAllocationReport();

    if(runPatternTriggerReport) {
        const char* onStartSubFlowName(NULL);
        EVO_Flow *activeNewFlow = (EVO_Flow *) EV_CURTP -> GetActiveNewFlow ();
        if(activeNewFlow != NULL) {
            EVO_SubFlow* onStartSubFlow = activeNewFlow-> GetEntryPoint((evo_flow_entry_point)(EVOF_ON_START));
            if(onStartSubFlow != NULL) { 
                onStartSubFlowName = onStartSubFlow->GetName();
            }
        }
        return_val &= UTL_SyncReference_PatternTriggerReport(UTL::StringS(onStartSubFlowName));
    }

	return return_val;
#elif defined(PHASE_EV_LIB)

	// Setup transport object and stuff the data to be sent
	GetCompileInfoTransport *trans_obj = new(BASE_SYMBOL_SHMINFO) GetCompileInfoTransport( EV_SYNC_REFERENCE, (BaseSymbol*) this );

	// Send the request and get the return value
	boolean return_val = FALSE;
	if( trans_obj->ExecuteSync() == FALSE )
	    return_val = FALSE;
	else
	    return_val = trans_obj->result;

	return return_val;
#else
    return FALSE;
#endif
}

// ---------------------------------------------------------------------------

bool  EVO_SyncReference::
LineAllocationReport()
{
#if defined (PHASE_EXEC_LIB)
    bool status = UTL_SyncReference_LineAllocationReport(GetSyncReferenceID());
    return status;
#endif
    return false;
}

