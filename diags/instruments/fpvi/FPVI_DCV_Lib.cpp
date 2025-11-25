///////////////////////////////////////////////////////////////////////////
//                                                                       //
//    Confidential and Proprietary.                                      //
//    Copyright 2023 by Cohu Inc, Milpitas, California.                  //
//                                                                       //
//    All Rights Reserved Under Copyright Laws Of The United States.     //
//                                                                       //
//    Cohu reserves all rights, title and interest with respect          //
//    to copying, modification or the distribution of such software      //
//    programs and associated documentation.                             //
//                                                                       //
///////////////////////////////////////////////////////////////////////////
//
// Module: FPVI_DCV_Lib.cpp
//
// Description: FPVI code for OnLibraryLoad and OnLibraryUnload
//
// History:
//
///////////////////////////////////////////////////////////////////////////

#include "check/FPVI_RegisterTest.h"
#include "check/FPVI_EventBus.h"
#include "check/FPVI_RelayCount.h"
#include "common/FPVI_LbPresentOverride.h"
// ---------------------------------------------------------------------------

// OnLibraryLoad is intended for registering task classes.
// Each diagnostic library must have an OnLibraryLoad function which is
// called from the Dispatcher, when the library is opened.
bool OnLibraryLoad(TaskFactory<LTXC::DCVAPI::DcvTaskBase>& taskFactory)
{

    // ======================================
    // Checker tasks
    // ======================================

    taskFactory.Register<FPVI_RegisterTest>                      ("FPVI_RegisterTest");
    taskFactory.Register<FPVI_EventBus>                          ("FPVI_EventBus");
    taskFactory.Register<FPVI_RelayCount>                        ("FPVI_RelayCount");

    // ======================================
    // Common tasks
    // ======================================

    taskFactory.Register<FPVI_LbPresentOverride>                 ("FPVI_LbPresentOverride");

    return true;
}

// ---------------------------------------------------------------------------

// OnLibraryUnload is optional.
bool OnLibraryUnload()
{
    return true;
}

// ---------------------------------------------------------------------------

