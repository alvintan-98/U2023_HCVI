#pragma once

/*************************************************************************\
* (c) Copyright 2014-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: PD1_CheckerSupport.h
//
// Purpose: Utility functions for use by Checker.
//
// History:
//          10/13/2014 Anthony T.  Created
//
//////////////////////////////////////////////////////////////////////////
#include "dev/PinGroupFilter.h"
#include "utl_PinML.h"               // for utl_IPinML
#include "genericDlog.h"                  // for GenericDlog::
#include "UDSDiagSupport.h"     // DiagSupportLib::GetTaskParameter
#include "core/testerbus/manager/TesterBusIf.h"                 // TesterBusIf
#include "core/testerbus/manager/ThreadInfo.h"
#include "libdiags/phx_DcvUtil/phx_digitalUtils.h"

class utl_IPinML;

//------------------------------------------------------------------------
// Print debug info
//------------------------------------------------------------------------
#define DIAG_DEBUG(x, y)                                        \
do {                                                            \
    if (verbose) {                                              \
        cout << left << setw(30) << (x) << ": " << (y) << endl; \
    }                                                           \
} while(false)

#define DIAG_INFO(x)                                            \
do {                                                            \
    if (verbose) {                                              \
        cout << (x) << endl;                                    \
    }                                                           \
} while(false)


//*************************************************************************
// Checker Utility class:
//*************************************************************************
class ChkUtils 
{
  public:
    ChkUtils() {};    
    virtual ~ChkUtils();

    int  verbose;
    void FullReset(const utl_IPinML& iPins);   
};
