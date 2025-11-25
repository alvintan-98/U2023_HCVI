/*************************************************************************\
* (c) Copyright 2020-2020, Cohu Inc.                                      *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of Cohu.  Unless otherwise agreed to in         *
*   writing by Cohu, you have no license to use or exploit this           *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of Cohu.                   *
*   All Rights Reserved.                                                  *
\*************************************************************************/


#include <iostream>

// These header files include various API's useful for diagnostics.
#include "cal_resistor_chk.h"
#include "dev/DcvApiDiagSupport.h"
#include "dev/DcvApiGenericDlog.h"
#include "Unison.h"
#include "dev/PinSupport.h"

// Register definitions (bit charts) for instruments which have registers,
// appear in a header file.
//#include "PXIVNA.h"   // register definitions

using namespace LTXC;
using namespace LTXC::DCVAPI;

// Show additional information in the dataviewer window,
// if the environment variable is set to non-zero
static bool debugPrint()
{
    // static causes local variable to be "set on first call".
    // After first call, change this variable in the debugger
    static bool debug_enable = (getenv("DEBUG_EXAMPLEDIAG") != 0);
    return debug_enable;
}

/**
 * RunTask is the "meat" of the diagnostic task.  This is where measurements
 * are made, and results are datalogged.
 *
 * @return single PASS/FAIL result of the task
 */
LTXC::DCVAPI::DiagStatus cal_resistor_chk::Execute(const utl_IPinML& iPins)

{
    using namespace UTL;
    if (debugPrint()) std::cout << __func__ << std::endl;

    // Display test title once, before starting the pin loop, to init the summary.
    // Following the title is the testID offset, and maximum test ID number.
    // The datalogger will add the offset to all testID's datalogged by this task.
    // All testID's must fall within the range.
    // Get Test Title to match SMC+ task name, e.g. "Voltage Force Chk"
    DLOG::DLogTestTitle(DiagSupportAPI::GetExternalName(), 100000, 200000);

    // Generic Driver API's require a PinML object, so convert:
    UTL::PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid()); 

    PinMLIter pinIter = pins.Begin();
    bool dlogPassed(true);
    for (utl_IPinMLIter ipinIter = iPins.Begin(); !ipinIter.End(); ++ipinIter, ++pinIter)
    {
        int slot    = (*ipinIter).GetBoardSlot();
        int channel = (*ipinIter).GetBoardChannel();

        //
        // TODO: PUT INSTRUMENT-SPECIFIC SETUP AND MEASURE CODE HERE.
        // Setup test here.
        // SYS.Connect, VI.ForceV, etc.
        // Wait appropriate settling time.

        // Datalog here:
        double expect(0.0), lowLimit(0.0), highLimit(0.0);
        DiagSupportAPI::GetTaskLimits("Test100", expect, lowLimit, highLimit, 0.0, 0.0, 0.0);
        const int testID = 100;
        dlogPassed &= DLOG::DLog(testID, slot, channel,
            1.0,         // measured value
            1.0,         // expected value
            lowLimit,
            highLimit,   // lower & upper limits
            DLOG::DLOG_SCALE_NONE,
            DLOG::DLOG_UNIT_VOLT,
            "Vmeasure Test");

        //
        // TODO:  PUT INSTRUMENT-SPECIFIC CLEANUP CODE HERE.
        // Force 0V and Disconnect
        //VI.ClearMeasurements((*pinIter));
        //VI.Disconnect( (*pinIter) );

    }  // for ipinIter

    // This shows why and how to use the return value from DLOG::Dlog()
    return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

