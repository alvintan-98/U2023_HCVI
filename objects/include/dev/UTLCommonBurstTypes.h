/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#pragma once

// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.


/** @file 
    @brief Defines enumerations shared between generic burst objects and @ref ModelSupport APIs.
    @ingroup ModelSupport
    @par
    This file contains pattern burst related enumerations which are shared between the generic
    pattern burst objects and Model Support API providing access to the burst definition.
*/

// ---------------------------------------------------------------------------
// UTL_DSP_TYPE enum - Dsp type pins of the Pattern burst model object
// ---------------------------------------------------------------------------
/// Dsp type enumeration used by @ref UTLBurstExecSupport model support object API
enum UTL_DSP_TYPE {
    UTL_DSP_SEND,        ///< DSP Send type
    UTL_REG_SEND,        ///< Register Send type
    UTL_REG_CAP,         ///< Register Capture type
    UTL_DSP_INVALID      ///< Invalid Dsp type
};

// ---------------------------------------------------------------------------
// ---------------------------------------------------------------------------
// UTL_PB_STATUS_FLAGS enum - Status flags of the Pattern burst model object
// ---------------------------------------------------------------------------
/// Pattern burst status flags in model object used by @ref UTLBurstExecSupport model support object API
enum UTL_PB_STATUS_FLAGS {
    UTL_PB_INVALID                = 0x00000000,        ///< Invalid burst status
    UTL_PB_HAS_NO_ERRORS          = 0x00000001,        ///< Pattern Burst resolved without any errors
    UTL_PB_HAS_RESOLVE_ERROR      = 0x00000002,        ///< Error detected trying to resolve Pattern Burst
    UTL_PB_HAS_ENTRY_LABEL        = 0x00000100,        ///< Entry label defined for Pattern Burst
    UTL_PB_HAS_EXIT_LABEL         = 0x00000200,        ///< Exit label defined for Pattern Burst
    UTL_PB_HAS_MULTI_TIME_DOMAIN  = 0x00001000,        ///< Pattern Burst has Multi-Time-Domain (MTD) usage
    UTL_PB_HAS_KEEP_ALIVE_PATTERN = 0x00002000,        ///< Pattern Burst has KeepAlive pattern association 
    UTL_PB_HAS_PER_SITE_EXECUTE   = 0x00004000         ///< Pattern Burst has PerSite (hardware multisite) exeuction defined
};

// ---------------------------------------------------------------------------
// UTL_PB_ROW_STATUS_FLAGS enum - Status flags of the Pattern burst rows in model object
// ---------------------------------------------------------------------------
/// Pattern burst row status flags in model object used by @ref UTLBurstExecSupport model support object API
enum UTL_PB_ROW_STATUS_FLAGS {
    UTL_PB_ROW_VIRGIN             = 0x00000000,        ///< Pattern Burst row with no status flag information
    UTL_PB_ROW_HAS_PATTERN        = 0x00000001,        ///< Pattern defined for the burst row
    UTL_PB_ROW_START_LAUNCH       = 0x00000002,        ///< Start of launch action defined for the burst row
    UTL_PB_ROW_END_LAUNCH         = 0x00000004,        ///< End of launch action defined for the burst row
    UTL_PB_ROW_BYPASSED           = 0x00000010,        ///< Bypass / NoAction action defined for the burst row
    UTL_PB_ROW_HAS_ERROR          = 0x00000020,        ///< Error detected in resolving the burst row definition
    UTL_PB_ROW_CONTIG_ROW         = 0x00000040,        ///< Contiguous execution action defined from the previous burst row
    UTL_PB_ROW_HAS_ENTRY_LABEL    = 0x00000100,        ///< Entry label defined for the burst row
    UTL_PB_ROW_HAS_EXIT_LABEL     = 0x00000200,        ///< Exit label defined for the burst row
    UTL_PB_ROW_HAS_REF_PATTERN    = 0x00008000         ///< Reference pattern defined for the burst row
};

// ---------------------------------------------------------------------------
// UTL_PB_EventType enum - Event/Task types used by Pattern burst model object
// ---------------------------------------------------------------------------
/// Pattern burst event type used by @ref UTLBurstExecSupport model support object API
enum UTL_PB_EventType {
    UTL_PB_EVALUATE,        ///< Pattern burst Evaluate event task
    UTL_PB_EXECPREP,        ///< Pattern burst ExecPrep / MakeReady event task
    UTL_PB_EXECUTE          ///< Pattern burst Execute event task
};

// ---------------------------------------------------------------------------
// UTL_PB_BurstMode enum - Execution mode of the pattern execution
// ---------------------------------------------------------------------------
/// Pattern burst mode used by @ref UTLBurstExecSupport model support object API
enum UTL_PB_BurstMode {
    UTL_PB_BURST_OBJ,        ///< Pattern execution based on a pattern burst object (contains one or more patterns)
    UTL_PB_PAT_OBJ,          ///< Pattern execution based on single pattern object (execution starts at 1st vector of the pattern)
    UTL_PB_PAT_LABEL,        ///< Pattern execution based on single pattern object using label reference (execution starts at specified label)
    UTL_PB_BURST_ERR,        ///< Error in resolve of the pattern brust definition (not executed)
    UTL_PB_BURST_INVALID     ///< Invalid burst identifier usage
};

// ---------------------------------------------------------------------------
// UTL_PB_RTVFlags enum - Dirty flags for Burst RTV variables
// ---------------------------------------------------------------------------
/// Pattern burst related Run Time Variant (RTV) status flags used by @ref UTLBurstExecSupport model support object API
enum UTL_PB_RTVFlags {
    UTL_PB_NO_CHANGE            = 0x00000000,        ///< No run time variant parameter have changed since last pattern burst execution
    UTL_PB_BURST_CHANGE         = 0x00000001,        ///< Pattern burst object has changed
    UTL_PB_TASK_CHANGE          = 0x00000002,        ///< Pattern burst execution task (TestPattern, ExecutePattern, StartPattern, ...) has changed
    UTL_PB_DLOG_CHANGE          = 0x00000004,        ///< Either datalog mode or datalog size to collect has changed
    UTL_PB_IGNCNT_CHANGE        = 0x00000010,        ///< Pattern burst ignore fail count has changed
    UTL_PB_STPCNT_CHANGE        = 0x00000020,        ///< Pattern burst stop on count has changed
    UTL_PB_PATROW_CHANGE        = 0x00000040,        ///< Pattern burst single row execution value has changed
    UTL_PB_KAP_CHANGE           = 0x00000080,        ///< Active KeepAlive pattern changed
    UTL_PB_CAPT_FF_CHANGE       = 0x00000100,        ///< Capture-First-Fail or Multiple-Fail has changed
};

// ---------------------------------------------------------------------------
// UTL_BURST_TASKS enum - Type of Burst tasks for the driver to perform
// ---------------------------------------------------------------------------
/// Active pattern burst task when DIGITAL_PR_PB_PAT_START property is called. Used by @ref UTLBurstExecSupport model support object API.
enum UTL_BURST_TASKS {
    UTL_BURST_START,         ///< Start a pattern burst
    UTL_BURST_EXEC,          ///< Execute a pattern burst
    UTL_BURST_TEST,          ///< Test a pattern burst
    UTL_BURST_CAP_FAIL,      ///< Capture failed cycles
    UTL_BURST_CAP_ALL        ///< Capture all failed cycles
};

// ---------------------------------------------------------------------------

/// Type of digital stored state
enum UTL_StoredStateType {
    UTL_SEQUENTIAL,         ///< Sequential type. Execution order same as generation order.
    UTL_NON_SEQUENTIAL      ///< Non-Sequential type. Execution order could differ from generation order for optimization.
};

// ---------------------------------------------------------------------------
