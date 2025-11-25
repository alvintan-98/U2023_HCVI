/***************************************************************************
    Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

    Module: FlowWalk.cxx

    Created: M. Deome 4-19-91

    Purpose: ev_exec action to walk the selected flow and do all load
        time actions such as pattern load, focus calibration, and
        stored_state generation.

  9/08/95 -mpb- Commented out flow walk in boolean Flow::ExecPrep__vtl.

 ***************************************************************************/
#include <RunTimeData.hxx>

static unsigned32 WalkInProgress = 0;

static const char *evg_flow_walk_t_names[] = {
    "EVg_LOAD_PATTERN",
    "EVg_EVALUATE_PATTERN",
    "EVg_ALLOCATE_PATTERN",
    "EVg_EVALUATE_PATTERN_EXEC",
    "EVg_GENERATE_WAVEFORM",
    "EVg_PATTERN_RESYNC",
    "EVg_PATTERN_CLEAR",
    "EVg_ON_LOAD_EXEC",
    "EVg_TS_WF_RESOLVE_STAGE1",
    "EVg_TS_WF_RESOLVE_STAGE2",
    "EVg_CHANGE_PATTERN_RELOAD",
    "EVg_GET_PATTERN_RELOAD",
    "EVg_PROGRAM_VALIDATION",
    "EVg_ON_LOAD_MAKE_READY_TM",
    "EVg_GENERIC_WALK",
    "Out Of Range"
};




/* ***************************************************************************** */


