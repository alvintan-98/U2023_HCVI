#pragma once
/*************************************************************************\
* (c) Copyright 2010-2021 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////////////////
//
// Author: Eric Lau
// Module: VTHCTL_Internal_Event_Bus_Check.h
// Created: January 27, 2021
// Description:
//             Tests the connection between the CPIN and the FPGA. This is done
//             by triggering on the CPIN then reading back from the event register
//             and vice-versa.
//
// History:
//      2021/01/27  -elau- Created. Copied from existing PHX Common Test. Need this to
//                         support VBP, as the PHX Internal Event Bus Test has been
//                         modified.
//
//////////////////////////////////////////////////////////////////////////////////////

#include <DCVBase.h>

class VTHCTL_Internal_Event_Bus_Test : public DCVBase
{
    virtual void InitParams();               // Used to initialize Task data
    virtual void TaskSetup();                // Hardware setup
    virtual void TaskCleanup(bool is_reset); // Hardware teardown
    virtual void DCVTaskExecute();           // Used to execute a Task
    virtual void UpdateCharParams();         // Used to update Char parameter
};

UDSTASK_CLASS(VTHCTL_Internal_Event_Bus_Test)
