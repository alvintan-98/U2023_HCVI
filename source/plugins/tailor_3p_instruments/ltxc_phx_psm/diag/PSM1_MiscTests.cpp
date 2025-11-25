
/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/////////////////////////////////////////////////////////////////////////////////////
/// \file     PSM1_MiscTests.cpp
/// \brief    Setup, Cleanup, and other misc PSM1 checker tests.
/// 
/////////////////////////////////////////////////////////////////////////////////////


#include <iostream>
#include "dev/PinSupport.h"
#include "PSM1_MiscTests.h"
#include "testerbus/resource/SlotRsrcIter.h"

// These header files include various API's useful for diagnostics.
#include "dev/DcvApiGenericDlog.h"

using namespace	LTXC;
using namespace LTXC::DCVAPI;

// Show additional information in the dataviewer window,
// if the environment variable is set to non-zero
static bool debugPrint()
{
	// static causes local variable to be "set on first call".
	// After first call, change this variable in the debugger
#if DEBUG_HV_SWITCHES_TEST
	static bool debug_enable = true;
#else
	static bool debug_enable = false;
#endif
	return debug_enable;
}

/******************************************************************************
 *    Implementation of class member functions
 *****************************************************************************/

PSM1_Cleanup::PSM1_Cleanup()
{
}

// Execute is the "meat" of the task.  This is where measurements are made,
// and results are datalogged.
LTXC::DCVAPI::DiagStatus PSM1_Cleanup::Execute(const utl_IPinML& psm1Ipins)
{
    if (debugPrint()) std::cout << __PRETTY_FUNCTION__ << std::endl;

    Core::Resource rsrc(psm1Ipins.GetFilteredTesterBusResource());
    for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
        int slot = sItr.getSlotId();

        // Set pass status (no Dataviewer output)
        DLOG::DLogPassMessage(slot, -1, 0, NULL, NULL);
    }
    return  DCVAPI::DIAGSTATUS_PASS ;
}

