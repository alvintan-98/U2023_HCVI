
/*************************************************************************\
* (c) Copyright 2020, Cohu Inc.                                           *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/////////////////////////////////////////////////////////////////////////////////////
/// \file    Padps1DiagLib.cpp
/// \brief    Routine to execute when loading this library
///
/////////////////////////////////////////////////////////////////////////////////////

#include "check/HPRF_DI_ChkCleanup.h"
#include "check/HPRF_DI_ChkEEProm.h"
#include "check/HPRF_DI_ChkSetup.h"
#include "check/HPRF_DI_ChkCBit.h"
#include "check/HPRF_DI_RFChkConnections.h"
#include "check/HPRF_DI_RFChkEVM.h"
//#include "check/HPRF_DI_RFChkHarmonic.h"

// OnLibraryLoad is intended for registering task classes.
// Each diagnostic library must have an OnLibraryLoad function which is called from the Dispatcher,
// when the library is opened.
extern "C"
bool OnLibraryLoad(TaskFactory<LTXC::DCVAPI::DcvTaskBase>& taskFactory)
{
    //                  <diagnostic class name>   ("class name as string") This string appears in xml file in DCV_TEST_CLASS field.
    taskFactory.Register<HPRF_DI_ChkSetup>        ("HPRF_DI_ChkSetup");
    taskFactory.Register<HPRF_DI_ChkCleanup>      ("HPRF_DI_ChkCleanup");
    taskFactory.Register<HPRF_DI_ChkEEProm>       ("HPRF_DI_ChkEEProm");
    taskFactory.Register<HPRF_DI_ChkCBit>         ("HPRF_DI_ChkCBit");
    taskFactory.Register<HPRF_DI_RFChkConnections>("HPRF_DI_RFChkConnections");
    taskFactory.Register<HPRF_DI_RFChkEVM>        ("HPRF_DI_RFChkEVM");
    return true;
}


// OnLibraryUnload is optional.
extern "C"
bool OnLibraryUnload()
{
    return true;
}
