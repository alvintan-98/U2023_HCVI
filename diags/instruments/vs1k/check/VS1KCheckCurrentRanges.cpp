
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
/// \file     VS1KCheckCurrentRanges.cpp
/// \brief    Tests the ID Prom and board ID register
/// 
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <cmath>

#include "UnisonDiagnosticDrivers.h"
#include "dev/PinSupport.h"
#include "dev/UTLDelayManager.h"
#include "VS1KCheckTestIDRegistry.h"
#include "VS1KCheckCurrentRanges.h"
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
void VS1KCheckCurrentRanges::InitParams(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckCurrentRanges::InitParams(const utl_IPinML& iPins)" << std::endl;
}

// Setup is intended for initializing hardware. 
// It is called once per task execution.
void VS1KCheckCurrentRanges::TaskSetup(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckCurrentRanges::TaskSetup(const utl_IPinML& iPins)" << std::endl;
}

// Execute is the "meat" of the task.  This is where measurements are made,
// and results are datalogged.
LTXC::DCVAPI::DiagStatus VS1KCheckCurrentRanges::Execute(const utl_IPinML& iPins)
{
	using namespace UTL;
	if (debugPrint()) std::cout << "VS1KCheckCurrentRanges::Execute()" << std::endl;
	
	// Display test title once, before starting the pin loop, to init the summary.
	// Following the title is the testID offset, and maximum test ID number.
	// The datalogger will add the offset to all testID's datalogged by this task.
	// All testID's must fall within the range.
    //	DLOG::DLogTestTitle("Example VI Diag: Voltage Measure", 100000, 200000);
    DCV::GenericDlog::useRegistry(VS1K_ck_Registry);
    DCV::GenericDlog::DLogTestTitle("Current Ranges Chk");
	
    UTL_DELAY_MANAGER *DelayMan = UTL_DELAY_MANAGER::GetDelayManager();

    double currents[] = { 10e-6, 100e-6, 1e-3, 10e-3 };
    double isinkranges[] = { 400e-6, 400e-6, 40e-3, 40e-3 };
    double ranges[] = { 20e-6, 200e-6, 2e-3, 20e-3 };

    const UINT samples = 32;
    const double lo_tol = 0.9;
    const double hi_tol = 1.1;
    const double timeout = 500e-3;  // arbitrarily large
    char str[40];

	bool dlogPassed(true);


	// Generic Driver API's require a PinML object, so convert:
	UTL::PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid()); 

 	PinMLIter pinIter = pins.Begin();
	for (utl_IPinMLIter ipinIter = iPins.Begin(); !ipinIter.End(); ++ipinIter, ++pinIter)
	{
		int slot    = (*ipinIter).GetBoardSlot();
        int channel = (*ipinIter).GetBoardChannel();

        int testID = 100;

        // Set all channels to 0V
        for (UINT channel = 1; channel <= VS1K_NUM_CHANNELS; channel++) {
            VIDIAG.SetBandwidthV(*pinIter, VI_COMP_MIN_RISE_TIME, 0);
            VIDIAG.SetBandwidth(*pinIter, 800);
            VIDIAG.ForceV(*pinIter, 0.0, 100);
        }

        // Put the cal isink on the calbus
        VIDIAG.WriteRegister(slot, 0, CAL_BUS_REL_CTRL, CAL_HI_TO_ISINK | CAL_LO_TO_GND);

        // Put this channel on the calbus
        VIDIAG.WriteRegister(slot, 0, CH_REL_CAL_HI_LO, (REL_CAL_HI | REL_CAL_LO) << (channel - 1));

        for (int i = 0; i < 4; i++) {
    
            VIDIAG.SetCalISink(slot, currents[i], isinkranges[i]);
            //            DelayMan->Wait(10e-3);
            DelayMan->Wait(100e-3);

            FloatM Average;
            VIDIAG.SetMeasureSamples(*pinIter, samples);
            VIDIAG.SetMeasureIRange(*pinIter, ranges[i]);
            VIDIAG.MeasureIAverage(*pinIter, Average, UTL_VOID);

            VIDIAG.ReadMeasureAverage(*pinIter, Average, UTL_VOID);
            
            // Test the over/underflow bits
            IntM Alarms = VIDIAG.ReadAlarms(*pinIter);
            // FROG old checker did this per-pin.  Mull over that.
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, Alarms[SITE_1], 0, 0, 0, 
                                                 DLOG_SCALE_NONE, DLOG_UNIT_HEX16, "Measurement error");

            sprintf(str, "Current, %g range", ranges[i]);
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, Average[SITE_1], currents[i],
                                                 currents[i]*lo_tol, currents[i]*hi_tol, 
                                                 DLOG_SCALE_AUTO, DLOG_UNIT_AMP, str);

        }

        // Shut cal isink off
        VIDIAG.SetCalISink(slot, 0, 40e-3);

        // Clear cal bus
        VIDIAG.WriteRegister(slot, 0, CH_REL_CAL_HI_LO, 0);
        VIDIAG.WriteRegister(slot, 0, CAL_BUS_REL_CTRL, 0);

	}  // for ipinIter
		
	// This shows why and how to use the return value from DLOG::DLog()
	return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
void VS1KCheckCurrentRanges::TaskCleanup(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckCurrentRanges::TaskCleanup(const utl_IPinML& iPins)" << std::endl;
}

// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
void VS1KCheckCurrentRanges::UpdateCharParams(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckCurrentRanges::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;
}
