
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
/// \file     VS1KCheckIntegrOut.cpp
/// \brief    Tests the ID Prom and board ID register
/// 
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <cmath>

#include "UnisonDiagnosticDrivers.h"
#include "dev/PinSupport.h"
#include "dev/UTLDelayManager.h"
#include "VS1KCheckTestIDRegistry.h"
#include "VS1KCheckIntegrOut.h"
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
void VS1KCheckIntegrOut::InitParams(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckIntegrOut::InitParams(const utl_IPinML& iPins)" << std::endl;
}

// Setup is intended for initializing hardware. 
// It is called once per task execution.
void VS1KCheckIntegrOut::TaskSetup(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckIntegrOut::TaskSetup(const utl_IPinML& iPins)" << std::endl;
}

// Execute is the "meat" of the task.  This is where measurements are made,
// and results are datalogged.
LTXC::DCVAPI::DiagStatus VS1KCheckIntegrOut::Execute(const utl_IPinML& iPins)
{
	using namespace UTL;
	if (debugPrint()) std::cout << "VS1KCheckIntegrOut::Execute()" << std::endl;
	
	// Display test title once, before starting the pin loop, to init the summary.
	// Following the title is the testID offset, and maximum test ID number.
	// The datalogger will add the offset to all testID's datalogged by this task.
	// All testID's must fall within the range.
    //	DLOG::DLogTestTitle("Example VI Diag: Voltage Measure", 100000, 200000);
    DCV::GenericDlog::useRegistry(VS1K_ck_Registry);
    DCV::GenericDlog::DLogTestTitle("Integrator Out Chk");
	
    UTL_DELAY_MANAGER *DelayMan = UTL_DELAY_MANAGER::GetDelayManager();

    const UINT samples = 32;
    const double timeout = 500e-3;  // arbitrarily large

	bool dlogPassed(true);

    VIDIAG.SetDebug(VS1K_DEBUG_METER_INTERNAL, true);

	// Generic Driver API's require a PinML object, so convert:
	UTL::PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid()); 

 	PinMLIter pinIter = pins.Begin();
	for (utl_IPinMLIter ipinIter = iPins.Begin(); !ipinIter.End(); ++ipinIter, ++pinIter)
	{
		int slot    = (*ipinIter).GetBoardSlot();
        int channel = (*ipinIter).GetBoardChannel();

        int testID = 100;

        VIDIAG.SetBandwidthV(*pinIter, VI_COMP_MIN_RISE_TIME, 0);
        VIDIAG.SetMeasureFilter(*pinIter, VI_FILTER_BYPASS, 0);
        VIDIAG.ConnectVMInternal(slot, channel, VM_MUX_P_INTEGR_OUT, VM_MUX_M_GND);
    
        // At 0V, we sit at around -5V
        VIDIAG.ForceV(*pinIter, 0.0, 100);
        DelayMan->Wait(20e-3);

        FloatM Result;
        VIDIAG.SetMeasureSamples(*pinIter, samples);
        VIDIAG.SetMeasureVRange(*pinIter, 1000);
        VIDIAG.MeasureVAverage(*pinIter, Result, UTL_VOID);

        double integr_out = Result[SITE_1] / 1000;
        
        IntM Alarm = VIDIAG.ReadAlarms(*pinIter);
        bool underflow = (Alarm & VI_ALARM_MEASURE_UNDERFLOW) != 0;
        
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, integr_out, -5.0, -6.0, -4.0, 
                                             DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, "Integrator at 0V");
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, underflow, false, false, false,
                                             DLOG_SCALE_AUTO, DLOG_UNIT_INT, "Underflow at 0V");

        // At 1KV, we hit the negative clamp limit, about -11V, which means the voltmeter underflows
        VIDIAG.ForceV(*pinIter, 1000.0, 1000);
        DelayMan->Wait(20e-3);
        
        VIDIAG.MeasureVAverage(*pinIter, Result, UTL_VOID);
        integr_out = Result[SITE_1] / 1000;
        
        Alarm = VIDIAG.ReadAlarms(*pinIter);
        underflow = (Alarm & VI_ALARM_MEASURE_UNDERFLOW) != 0;

        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, integr_out, -11.0, -11.0, -10.0,
                                             DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, "Integrator at 1000V");
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, underflow, true, true, true,
                                             DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, "Underflow at 1000V");
	}  // for ipinIter
		
    VIDIAG.SetDebug(VS1K_DEBUG_METER_INTERNAL, false);

	// This shows why and how to use the return value from DLOG::DLog()
	return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
void VS1KCheckIntegrOut::TaskCleanup(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckIntegrOut::TaskCleanup(const utl_IPinML& iPins)" << std::endl;
}

// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
void VS1KCheckIntegrOut::UpdateCharParams(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckIntegrOut::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;
}
