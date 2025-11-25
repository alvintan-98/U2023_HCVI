/*************************************************************************\
* (c) Copyright 2002-2013, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/
// This is a protected API for the Unison 3rd party interface. Do not change
// the API without explicit authorization.

#pragma once

/** @file 
    @brief Definitions shared between generic and physical DIGITAL drivers for ProgramSection support property. */

// ---------------------------------------------------------------------------
// UTLProgramSectionSupport.h
//
// Structure definitions in /vobs/idrivers/include/dev/UTLProgramSectionSupport.h
// This file is meant to contain common definitions between the generic
// and physical drivers, such as the structures passed down via
// properties.
// ---------------------------------------------------------------------------

#include "UTLProperty.h" // for UTL_GENERIC_STRUCT

// ---------------------------------------------------------------------------
// DEFINITIONS/DECLARATIONS
// ---------------------------------------------------------------------------

/** Valid enum for Event of UTLProgramSectionEventStruct */
enum UTL_PROGRAM_SECTION_EVENTS {
    UTL_PROGRAM_SECTION_CONFIG_CONTEXT_EVENT,  ///< Configuration task for program section
    UTL_PROGRAM_SECTION_SET_CONTEXT_EVENT,     ///< Setting of program section, coming in scope
    UTL_PROGRAM_SECTION_ENABLE_CONTEXT_EVENT,  ///< Enabling of specific selection of program section (when switching between section during Concurrent Test execution)
    UTL_PROGRAM_SECTION_RELEASE_CONTEXT_EVENT  ///< Releasing of program section, going out of scope
};

/** A structure used by the DIGITAL_PR_PROGRAM_SECTION (for DIGITAL) properties. */
struct UTLProgramSectionEventStruct : public UTL_GENERIC_STRUCT
{
    int Event;           ///< UTL_PROGRAM_SECTION_EVENTS event task
    int Param1;          ///< Content based on Event task. Typical usage: Program section identifier
    int Param2;          ///< Content based on Event task. Typical usage: Called from run-time execution or non-runtime execution
    bool Status;         ///< Return pass / fail status information

    /** Constructor with event, two general purpose parameters based on event. */
    UTLProgramSectionEventStruct(int event, int param1, int param2) : UTL_GENERIC_STRUCT(), Event(event), Param1(param1), Param2(param2), Status(true)
    {
    }
}; // struct UTLProgramSectionEventStruct

// ---------------------------------------------------------------------------

/** Valid enum for Task of UTL_DT_PROG_SECTION_STRUCT */
enum UTL_DT_PROG_SECTION_TASK
{
    UTL_DT_PROG_SECTION_CONFIG,         ///< Configuration task for program section per digital type
    UTL_DT_PROG_SECTION_SET,            ///< Setting of program section, coming in scope per digital type
    UTL_DT_PROG_SECTION_RELEASE,        ///< Releasing of program section, going out of scope per digital type
    UTL_DT_PROG_SECTION_ENABLE,         ///< Enabling of specific selection of program section per digital type (when switching between section during Concurrent Test execution)
    UTL_DT_PROG_SECTION_INVALID            ///< Invalid task for program section per digital type (last enumeration in UTL_DT_PROG_SECTION_TASK)
};

/** A structure used by the DIGITAL_PR_DT_PROGRAM_SECTION property. */
struct UTL_DT_PROG_SECTION_STRUCT : public UTL_GENERIC_STRUCT {
    int Task;                           ///< The ProgramSection event/task, see @ref UTL_DT_PROG_SECTION_TASK for a list of event types
    int ProgSecId;                      ///< Program section ID
    int RunTimeExecute;                 ///< True if called during execution of test program, False otherwise (during resolve)
    bool Result;                        ///< Return pass / fail status information

    /** Constructor with task / event, program section id parameter. */
    UTL_DT_PROG_SECTION_STRUCT(int task, int progSecId, int runTimeExecute = -1) :
        Task(task), ProgSecId(progSecId), RunTimeExecute(runTimeExecute), Result(true)
    { /* Intentionally left blank */ }
};

// ---------------------------------------------------------------------------
