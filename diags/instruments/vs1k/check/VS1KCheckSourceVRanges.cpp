
/*************************************************************************\
* (c) Copyright 2002-2012, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

/////////////////////////////////////////////////////////////////////////////////////
/// \file     VS1KCheckSourceVRanges.cpp
/// \brief    Tests the ID Prom and board ID register
/// 
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <cmath>

#include "UnisonDiagnosticDrivers.h"
#include "dev/PinSupport.h"
#include "VS1KCheckTestIDRegistry.h"
#include "VS1KCheckSourceVRanges.h"
//#include "../../../idrivers/vi/vs1k/vs1k.h"
#include "../../../idrivers/vi/vs1k/vs1khdw.h"
#include "VS1KCheckUtil.h"

#if 0
// These header files include various API's useful for diagnostics.
#include "dev/DcvApiDiagSupport.h"
#include "dev/DcvApiGenericDlog.h"
#include <stdarg.h>
#include "dev/DcvApiMeter.h"
#include <stdexcept>
#include "dev/DcvApiPmu.h"
#else
#include "genericDlog.h"
#endif


using namespace LTXC;
// using namespace LTXC::DCVAPI;
using namespace UTL;
using namespace DCV;

// Show additional information in the dataviewer window,
// if the environment variable is set to non-zero
static bool debugPrint()
{
	// static causes local variable to be "set on first call".
	// After first call, change this variable in the debugger
	static bool debug_enable = (getenv("LTXC_DEBUG_VS1KDIAG") != 0);
	return debug_enable;
}

/******************************************************************************
 *    Implementation of class member functions
 *****************************************************************************/

// InitParams is intended for initializing task data, such as characterization
// parameters.  It is called once per session.
void VS1KCheckSourceVRanges::InitParams(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckSourceVRanges::InitParams(const utl_IPinML& iPins)" << std::endl;
}

// Setup is intended for initializing hardware. 
// It is called once per task execution.
void VS1KCheckSourceVRanges::TaskSetup(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckSourceVRanges::TaskSetup(const utl_IPinML& iPins)" << std::endl;
}

// Execute is the "meat" of the task.  This is where measurements are made,
// and results are datalogged.
LTXC::DCVAPI::DiagStatus VS1KCheckSourceVRanges::Execute(const utl_IPinML& iPins)
{
	using namespace UTL;
	if (debugPrint()) std::cout << "VS1KCheckSourceVRanges::Execute()" << std::endl;
	
	// Display test title once, before starting the pin loop, to init the summary.
	// Following the title is the testID offset, and maximum test ID number.
	// The datalogger will add the offset to all testID's datalogged by this task.
	// All testID's must fall within the range.
    //	DLOG::DLogTestTitle("Example VI Diag: Voltage Measure", 100000, 200000);
    DCV::GenericDlog::useRegistry(VS1K_ck_Registry);
    DCV::GenericDlog::DLogTestTitle("Source VRanges Chk");
	
    VS1KCheckUtil *Util = new VS1KCheckUtil();

    bool bulkProgrammed[OEM_TOTAL_SLOTS];
    bzero(bulkProgrammed, sizeof(bulkProgrammed));

	bool dlogPassed(true);

	// Generic Driver API's require a PinML object, so convert:
	UTL::PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid()); 

    // First we do the lower voltages on all channels
 	PinMLIter pinIter = pins.Begin();
	for (utl_IPinMLIter ipinIter = iPins.Begin(); !ipinIter.End(); ++ipinIter, ++pinIter)
	{
		int slot    = (*ipinIter).GetBoardSlot();
        int channel = (*ipinIter).GetBoardChannel();

        int testID = 100;

        if (!bulkProgrammed[slot]) {

            // Reinitialize, to clear all the goofy stuff from earlier test blocks
            VIDIAG.Initialize(*pinIter);
            VIDIAG.SetBulkSupply(slot, 125.0, 25.0e-3);
            bulkProgrammed[slot] = true;
        }
        
        dlogPassed &= Util->TestOneVoltage(*pinIter, slot, channel, 0.0, 100.0, true, 100.0, false, testID);
        dlogPassed &= Util->TestOneVoltage(*pinIter, slot, channel, 90.0, 100.0, true, 100.0, false, testID);
        dlogPassed &= Util->TestOneVoltage(*pinIter, slot, channel, 100.0, 100.0, true, 200.0, false, testID);


    }

    // Run a second loop with the higher voltage tests
 	pinIter = pins.Begin();
	for (utl_IPinMLIter ipinIter = iPins.Begin(); !ipinIter.End(); ++ipinIter, ++pinIter)
	{
		int slot    = (*ipinIter).GetBoardSlot();
        int channel = (*ipinIter).GetBoardChannel();

        int testID = 100;

        if (!bulkProgrammed[slot]) {
            VIDIAG.SetBulkSupply(slot, VS1K_BULK_DEFAULT_V, 25.0e-3);
            bulkProgrammed[slot] = true;
        }
        
        dlogPassed &= Util->TestOneVoltage(*pinIter, slot, channel, 250.0, 1000.0, true, 500.0, false, testID);
        dlogPassed &= Util->TestOneVoltage(*pinIter, slot, channel, 1000.0, 1000.0, true, 1000.0, false, testID);

        // Shut the channel off
        VIDIAG.ForceV(*pinIter, 0.0);

	}  // for ipinIter


    // Leave the bulk powered up.  FROG temporary until implementing mandatory tests
 	pinIter = pins.Begin();
	for (utl_IPinMLIter ipinIter = iPins.Begin(); !ipinIter.End(); ++ipinIter, ++pinIter)
	{
		int slot    = (*ipinIter).GetBoardSlot();

        if (!bulkProgrammed[slot]) {
            VIDIAG.SetBulkSupply(slot, VS1K_BULK_DEFAULT_V, VS1K_BULK_DEFAULT_I);
            bulkProgrammed[slot] = true;
        }
        
	}  // for ipinIter

	// This shows why and how to use the return value from DLOG::DLog()
	return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
void VS1KCheckSourceVRanges::TaskCleanup(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckSourceVRanges::TaskCleanup(const utl_IPinML& iPins)" << std::endl;
}

// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
void VS1KCheckSourceVRanges::UpdateCharParams(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckSourceVRanges::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;
}
