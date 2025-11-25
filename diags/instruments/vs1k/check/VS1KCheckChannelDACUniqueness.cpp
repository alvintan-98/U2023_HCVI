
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
/// \file     VS1KCheckChannelDACUniqueness.cpp
/// \brief    Tests address uniqueness for Channel DACs
/// 
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <cmath>

#include "UnisonDiagnosticDrivers.h"
#include "dev/PinSupport.h"
#include "VS1KCheckTestIDRegistry.h"
#include "VS1KCheckChannelDACUniqueness.h"
//#include "../../../idrivers/vi/vs1k/vs1k.h"
#include "../../../idrivers/vi/vs1k/vs1khdw.h"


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
void VS1KCheckChannelDACUniqueness::InitParams(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckChannelDACUniqueness::InitParams(const utl_IPinML& iPins)" << std::endl;
}

// Setup is intended for initializing hardware. 
// It is called once per task execution.
void VS1KCheckChannelDACUniqueness::TaskSetup(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckChannelDACUniqueness::TaskSetup(const utl_IPinML& iPins)" << std::endl;
}

// Execute is the "meat" of the task.  This is where measurements are made,
// and results are datalogged.
LTXC::DCVAPI::DiagStatus VS1KCheckChannelDACUniqueness::Execute(const utl_IPinML& iPins)
{
	using namespace UTL;
	if (debugPrint()) std::cout << "VS1KCheckChannelDACUniqueness::Execute()" << std::endl;
	
	// Display test title once, before starting the pin loop, to init the summary.
	// Following the title is the testID offset, and maximum test ID number.
	// The datalogger will add the offset to all testID's datalogged by this task.
	// All testID's must fall within the range.
    //	DLOG::DLogTestTitle("Example VI Diag: Voltage Measure", 100000, 200000);
    DCV::GenericDlog::useRegistry(VS1K_ck_Registry);
    DCV::GenericDlog::DLogTestTitle("Channel DAC Uniqueness Chk");
	
    bool slotTested[OEM_TOTAL_SLOTS];
    bzero(slotTested, sizeof(slotTested));

	bool dlogPassed(true);
	for (utl_IPinMLIter ipinIter = iPins.Begin(); !ipinIter.End(); ipinIter++)
	{
		int slot    = (*ipinIter).GetBoardSlot();
		// int channel = (*ipinIter).GetBoardChannel();
        int channel;
        UINT readback;

        const UINT id = 1309;

        if (!slotTested[slot]) {

            int testID = 100;
            
            // Test all channels in case there is an addressing problem

            for (channel = 1; channel <= VS1K_NUM_CHANNELS; channel++) {
                VIDIAG.WriteChannelDACRaw(slot, channel, false, channel);
                VIDIAG.WriteChannelDACRaw(slot, channel, true, channel << 4);
            }

            for (channel = 1; channel <= VS1K_NUM_CHANNELS; channel++) {

                readback = VIDIAG.ReadChannelDACRaw(slot, channel, false);
                dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, readback, channel, channel, channel, 
                                                     DLOG_SCALE_NONE, DLOG_UNIT_HEX16, "FV DAC");

                UINT isinkdata = channel << 4;
                readback = VIDIAG.ReadChannelDACRaw(slot, channel, true);
                dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, readback, isinkdata, isinkdata,
                                                     isinkdata, DLOG_SCALE_NONE, DLOG_UNIT_HEX16, "ISink DAC");
            }
            
            slotTested[slot] = true;

        }  // slotTested

	}  // for ipinIter
		
	// This shows why and how to use the return value from DLOG::DLog()
	return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
void VS1KCheckChannelDACUniqueness::TaskCleanup(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckChannelDACUniqueness::TaskCleanup(const utl_IPinML& iPins)" << std::endl;
}

// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
void VS1KCheckChannelDACUniqueness::UpdateCharParams(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckChannelDACUniqueness::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;
}
