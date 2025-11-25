////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) Trillium A Division of LTX 2004
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Shirley Techasaratoole (rajanee)
// Module:      GhostExecution.cxx
// Created:     Jan 30, 2004
//
// Description:
//
// History:     Date           Comments
//              --------  ---  ------------------------------------------------
//              01/30/04  rst  Initial implementation by rajanee
//
////////////////////////////////////////////////////////////////////////////////

// IMPORT -- STANDARD LIBRARIES ************************************************

// IMPORT -- LOCAL LIBRARIES ***************************************************

#include "include/Breakpoint.h"
#include <ghost_msgstruct.hxx>
#include <Profiler/Region_Timer.hxx>
#include <envdebug/ENVDebugOption.hxx>
#include <RunTimeData.hxx>

// CONSTANT DECLARATION ********************************************************

// GLOBAL VARIABLE DECLARATION *************************************************

// CLASS IMPLEMENTATION ********************************************************

extern boolean ghost_exec_object(BaseSymbol* symbol, ev_action mtype,
                                 evo_flow_entry_point epoint,
                                 UNO_Shmoo *shmoo, const ShmooPoints &points);

void ghostExecutionOfObject( const msgstruct& the_msg,
                             BaseSymbol*      the_symbol = NULL,
                             ev_action        the_action = EXEC_OBJECT,
                             bool             the_param3 = false )
{
   ProfilerControl::setup();
   EV_SharedMemory::AllocDumpStack( false,
                                    EV_CURTP->TestChangeFlags( EVG_FLOW_FIRST_EXEC ));

   if( the_msg.mtype == EXEC_PRELOAD )	ev_RunTime.Zap( TRUE ); // initialize RunTime object

   BaseSymbol* symbol = the_symbol ? the_symbol : ( BaseSymbol* )the_msg.data.dref();
   EVO_TestContext test_context( symbol, ( int )the_msg.param1,
                                 ( evm_BaseTestMethod::TMFunction )the_msg.param2 );

   evo_flow_entry_point epoint = EVOF_NOT_ENTRY_POINT;
   if( the_param3 ) epoint = ( evo_flow_entry_point )the_msg.param3;

   {
   UTL_BreakpointContext bpcxt( *EV_CURTP->GetBreakpoints() );
   ghost_exec_object( symbol, the_symbol ? the_action : the_msg.mtype, epoint, 0, ShmooPoints() );
   }

   EV_SharedMemory::AllocDumpStack( true );
   ENVDebugOption::EOProgSummary();
}

bool ghostExecShmoo(BaseSymbol *flownode, UNO_Shmoo *shmoo, const ShmooPoints points)
{
    EV_SharedMemory::AllocDumpStack(false, EV_CURTP->TestChangeFlags(EVG_FLOW_FIRST_EXEC));
    EVO_TestContext test_context(flownode);

    bool ret = false;
    {
        UTL_BreakpointContext bpcxt(*EV_CURTP->GetBreakpoints());
        ret = ghost_exec_object(flownode, EXEC_OBJECT, EVOF_NOT_ENTRY_POINT, shmoo, points);
    }

    EV_SharedMemory::AllocDumpStack(true);
    ENVDebugOption::EOProgSummary();

    return ret;
}

//==============================================================================
