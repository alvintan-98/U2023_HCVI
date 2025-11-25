
/*************************************************************************\
* (c) Copyright 2020-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/////////////////////////////////////////////////////////////////////////////////////
/// \file     PXIVNA_DCV_LIB.cpp
/// \brief    OnLibraryLoad and OnLibraryUnload call for PXIVNA_DCV_LIB
///
/////////////////////////////////////////////////////////////////////////////////////

#include "pxivna_brd_chk/cal_resistor_chk.h"

// OnLibraryLoad is intended for registering task classes.  Each diagnostic
// library must have an OnLibraryLoad function which is called from the
// Dispatcher, when the library is opened.
extern "C" bool OnLibraryLoad(TaskFactory<LTXC::DCVAPI::DcvTaskBase>& taskFactory)
{
    // ======================================
    // Checker tasks
    // ======================================

    taskFactory.Register<cal_resistor_chk>("cal_resistor_chk");

    // ======================================
    // Cal tasks
    // ======================================
    //taskFactory.Register<pxivna_vi_cal>("pxivna_vi_cal");

    // ======================================
    // Verify tasks
    // ======================================
    //taskFactory.Register<pxivna_vi_Setup>("pxivna_vi_Setup");

   // ======================================
   // Common tasks
   // ======================================

   // ======================================
   // Factory tasks
   // ======================================

   // ======================================
   //Characterization tasks
   // ======================================

    return true;
}

// OnLibraryUnload is optional.
extern "C" bool OnLibraryUnload()
{
    return true;
}
