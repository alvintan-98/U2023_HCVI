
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
/// \file     VS1KCheckMeasureSupplies.cpp
/// \brief    Tests the ID Prom and board ID register
/// 
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <cmath>

#include "UnisonDiagnosticDrivers.h"
#include "dev/PinSupport.h"
#include "VS1KCheckTestIDRegistry.h"
#include "VS1KCheckMeasureSupplies.h"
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
void VS1KCheckMeasureSupplies::InitParams(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckMeasureSupplies::InitParams(const utl_IPinML& iPins)" << std::endl;
}

// Setup is intended for initializing hardware. 
// It is called once per task execution.
void VS1KCheckMeasureSupplies::TaskSetup(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckMeasureSupplies::TaskSetup(const utl_IPinML& iPins)" << std::endl;
}

// Execute is the "meat" of the task.  This is where measurements are made,
// and results are datalogged.
LTXC::DCVAPI::DiagStatus VS1KCheckMeasureSupplies::Execute(const utl_IPinML& iPins)
{
	using namespace UTL;
	if (debugPrint()) std::cout << "VS1KCheckMeasureSupplies::Execute()" << std::endl;
	
	// Display test title once, before starting the pin loop, to init the summary.
	// Following the title is the testID offset, and maximum test ID number.
	// The datalogger will add the offset to all testID's datalogged by this task.
	// All testID's must fall within the range.
    //	DLOG::DLogTestTitle("Example VI Diag: Voltage Measure", 100000, 200000);
    DCV::GenericDlog::useRegistry(VS1K_ck_Registry);
    DCV::GenericDlog::DLogTestTitle("Measure Supplies Chk");
	
    bool slotTested[OEM_TOTAL_SLOTS];
    bzero(slotTested, sizeof(slotTested));

    const UINT samples = 32;
    const double lo_pct = 0.9;
    const double hi_pct = 1.1;
    const double timeout = 500e-3;  // arbitrarily large

    const double direct_2_values[] = { 12, 15, -15, -20 };
    const char* direct_2_names[] = { "+12V", "+15V", "-15V", "-20V" };
    const double direct_values[] = { 3.3, 5, 5, -5, 1.8, 2.5, 5, 1.2 };
    const char* direct_names[] = { "+3.3V", "+5V", "+5V_A", "-5V_A", "+1.8V", "+2.5V", "VREF_5V", "+1.2V"};

	bool dlogPassed(true);

    // This test uses internal measurement connections
    VIDIAG.SetDebug(VS1K_DEBUG_METER_INTERNAL, true);

	// Generic Driver API's require a PinML object, so convert:
	UTL::PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid()); 

 	PinMLIter pinIter = pins.Begin();
	for (utl_IPinMLIter ipinIter = iPins.Begin(); !ipinIter.End(); ++ipinIter, ++pinIter)
	{
		int slot    = (*ipinIter).GetBoardSlot();
        int channel = (*ipinIter).GetBoardChannel();
        int i = channel - 1;

        int testID = 100;

        // Run these with filter bypassed
        VIDIAG.SetMeasureFilter(*pinIter, VI_FILTER_BYPASS, 0.0);

        VIDIAG.SetMeasureVRange(*pinIter, 1000);
        VIDIAG.SetMeasureSamples(*pinIter, samples);

        // First do the DIRECT/2 input for this channel (all 8 channels)
        VIDIAG.ConnectVMInternal(slot, channel, VM_MUX_P_DIRECT, VM_MUX_M_GND);
        VIDIAG.StartMeasure(*pinIter, VI_MEASURE_V, VI_MEASURE_AVERAGE);
        FloatM Result;
        VIDIAG.ReadMeasureAverage(*pinIter, Result, FloatM(direct_values[i]));

        // DIRECT inputs are 100V full scale
        double value = Result[SITE_1] / 100;
        double lo_lim = direct_values[i] * lo_pct;
        double hi_lim = direct_values[i] * hi_pct;
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, value, direct_values[i], 
                                             lo_lim > 0 ? lo_lim : hi_lim, hi_lim > 0 ? hi_lim : lo_lim,
                                             DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, direct_names[i]);

        // Now do the DIRECT/2 input, only channels 1-4
        if (channel <= 4) {

            VIDIAG.ConnectVMInternal(slot, channel, VM_MUX_P_DIRECT_2, VM_MUX_M_GND);
            VIDIAG.StartMeasure(*pinIter, VI_MEASURE_V, VI_MEASURE_AVERAGE);
            VIDIAG.ReadMeasureAverage(*pinIter, Result, FloatM(direct_2_values[i]));

            // DIRECT/2 inputs are 50V full scale
            value = Result[SITE_1] / 50;
            lo_lim = direct_2_values[i] * lo_pct;
            hi_lim = direct_2_values[i] * hi_pct;
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, value, direct_2_values[i], 
                                                 lo_lim > 0 ? lo_lim : hi_lim, hi_lim > 0 ? hi_lim : lo_lim,
                                                 DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, direct_2_names[i]);
        }

	}  // for ipinIter

    // Turn off internal measurement connections
    VIDIAG.SetDebug(VS1K_DEBUG_METER_INTERNAL, false);

	// This shows why and how to use the return value from DLOG::DLog()
	return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
void VS1KCheckMeasureSupplies::TaskCleanup(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckMeasureSupplies::TaskCleanup(const utl_IPinML& iPins)" << std::endl;
}

// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
void VS1KCheckMeasureSupplies::UpdateCharParams(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckMeasureSupplies::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;
}
