/*************************************************************************\
* (c) Copyright 2015-2015 Ltx-Credence Inc, unpublished work.
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of Ltx-Credence.  All use, disclosure, and/or
*   reproduction is prohibited unless authorized in writing by an officer
*   of Ltx-Credence.  All Rights Reserved.
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////////////////
//
// Module: dcv_common_lib.cpp
// Description:
//   Registration for common tests.
//
// History:
//   2015/10/19  B. White     created.
//   YYYY/MM/DD  
//
//////////////////////////////////////////////////////////////////////////////////////


#include "Board_ID_Test.h"
#include "Meter_Terminals_Test.h"
//#include "UDSTask.h"

using namespace LTXC;

// OnLibraryLoad is intended for registering task classes.
// Each diagnostic library must have an OnLibraryLoad function
// which is called from the Dispatcher, when the library is opened.
extern "C" bool OnLibraryLoad(TaskFactory<DCVAPI::DcvTaskBase>& taskFactory)
{
    taskFactory.Register<Board_ID_Test>         ("Board_ID_Test"         );
    taskFactory.Register<Meter_Terminals_Test>  ("Meter_Terminals_Test"  );
    return true;
}
