#pragma once
/*************************************************************************\
* (c) Copyright 2002-2013 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

// This file is for internal LTXC diags only.
// It is not part of the 3rd-party API.

#include "dev/DiagStatus.h"                // for LTXC::DCVAPI::DIAGSTATUS_ENUM

namespace UDS {

    // UDS::DiagStatus was formerly located in UDIAGS_ControlLayer.h
    enum DiagStatus
    {
        // The first set of enum constants tracks DCVAPI::DIAGSTATUS_ENUM
        DIAGSTATUS_NO_STATUS   = LTXC::DCVAPI::DIAGSTATUS_NO_STATUS,
        DIAGSTATUS_PASS        = LTXC::DCVAPI::DIAGSTATUS_PASS,
        DIAGSTATUS_FAIL        = LTXC::DCVAPI::DIAGSTATUS_FAIL,
        DIAGSTATUS_DONE        = LTXC::DCVAPI::DIAGSTATUS_DONE,
        DIAGSTATUS_ERROR       = LTXC::DCVAPI::DIAGSTATUS_ERROR,

        // These are for LTXC internal use only.
        DIAGSTATUS_RESET       = 0x8,  // Reset hit during task
        DIAGSTATUS_INCOMPLETE  = 0x10, // Task not run last execution
        DIAGSTATUS_NEEDS_RECAL = 0x40  // missing or outdated calibration

    };

    // UDS::DiagRoles was previously a member of class DiagSupportLib
    enum DiagRoles
    {
        PM_USER,            // Preventative Maintenance user
        SYS_USER,           // System Repair user
        EXT_SYS_USER,       // Extended System Repair user
        BOARD_USER,         // Board Repair user
        ENG_DEV,            // Engineering Developer
        ROLE_UNDEFINED      // Not define role yet
    };

    // UDS::DlogLevel was previously a member of class DiagSupportLib
    enum DlogLevel
    {
        DLOG_OFF,           // Disable datalogging
        DLOG_ON,            // Full datalogging
        DLOG_ON_FAIL        // Only datalog failing tests
    };

}; // end namespace UDS
