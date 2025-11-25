
/*************************************************************************\
 * (c) Copyright 2021, Cohu, Inc.                                          *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
 *   writing by Cohu, you have no license to use or exploit this           *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of Cohu, Inc.              *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: MMW_SLOT_DCV_Lib.cpp
//
// Purpose: MMW_SLOT code for OnLibraryLoad and OnLibraryUnload 
//
// History:
//  10/19/2021
//      Created
//
//////////////////////////////////////////////////////////////////////////

#include "check/MMW_SLOT_TriggerTest.h"

// ---------------------------------------------------------------------------

// OnLibraryLoad is intended for registering task classes.
// Each diagnostic library must have an OnLibraryLoad function which is
// called from the Dispatcher, when the library is opened.
bool OnLibraryLoad(TaskFactory<LTXC::DCVAPI::DcvTaskBase>& taskFactory)
{

    // ======================================
    // Checker tasks
    // ======================================

    taskFactory.Register<MMW_SLOT_TriggerTest>                      ("MMW_SLOT_TriggerTest");

    return true;
}

// ---------------------------------------------------------------------------

// OnLibraryUnload is optional.
bool OnLibraryUnload()
{
    return true;
}

// ---------------------------------------------------------------------------

