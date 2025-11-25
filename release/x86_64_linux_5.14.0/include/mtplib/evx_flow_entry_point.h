/*******************************************************************************
 *             Copyright 1998, LTX Corporation, Westwood, MA
 *
 * Author: Mike Carney
 * evx_flow_entry_point.h  --  
 * 
 *******************************************************************************
 */

#ifndef EVX_FLOW_ENTRY_POINT_H
#define EVX_FLOW_ENTRY_POINT_H

/* This constant defines how many flow entry point currently exist. */
const int MAX_FLOW_ENTRY_POINT = 32;

/* This is the name of the flow entry points. Any changes(add or delete) make to
   the following list, please update the MAX_ENTRY_POINT above. */
enum evo_flow_entry_point
{
    EVOF_NOT_ENTRY_POINT = -1,
    EVOF_ON_START,
    EVOF_ON_RESTART,
    EVOF_ON_LOAD,
    EVOF_ON_UNLOAD,
    EVOF_ON_RESET,
    EVOF_ON_RUNTIME_ERROR,
    EVOF_ON_HALT,
    EVOF_ON_FAULT,
    EVOF_ON_POWERDOWN,
    EVOF_ON_BEGIN_LOT,
    EVOF_ON_END_LOT,
    EVOF_ON_DEBUG,
    EVOF_ON_GPIB_SRQ,
    EVOF_ON_INIT_FLOW,
    EVOF_ON_AFTER_BIN,
    EVOF_START_OF_WAFER,
    EVOF_END_OF_WAFER,
    EVOF_BIN_OVERFLOW,
    EVOF_SUSPEND,
    EVOF_RESUME,
    EVOF_USR_CAL,  /*JWY 9-19-95, UsrCal */
    EVOF_ON_END_OF_SITE,
    EVOF_USR_DEF_0,
    EVOF_USR_DEF_1,
    EVOF_USR_DEF_2,
    EVOF_USR_DEF_3,
    EVOF_USR_DEF_4,
    EVOF_USR_DEF_5,
    EVOF_USR_DEF_6,
    EVOF_USR_DEF_7,
    EVOF_USR_DEF_8,
    EVOF_USR_DEF_9,
    EVOF_LAST_EVENT
};

/*
 * Local Variables:
 * c-file-style: "envision"
 * End:
 *
 */
#endif
