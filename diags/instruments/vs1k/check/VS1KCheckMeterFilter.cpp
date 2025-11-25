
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
/// \file     VS1KCheckMeterFilter.cpp
/// \brief    Tests the ID Prom and board ID register
/// 
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <cmath>

#include "UnisonDiagnosticDrivers.h"
#include "dev/PinSupport.h"
#include "dev/UTLDelayManager.h"
#include "VS1KCheckTestIDRegistry.h"
#include "VS1KCheckMeterFilter.h"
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
void VS1KCheckMeterFilter::InitParams(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckMeterFilter::InitParams(const utl_IPinML& iPins)" << std::endl;
}

// Setup is intended for initializing hardware. 
// It is called once per task execution.
void VS1KCheckMeterFilter::TaskSetup(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckMeterFilter::TaskSetup(const utl_IPinML& iPins)" << std::endl;
}

// Execute is the "meat" of the task.  This is where measurements are made,
// and results are datalogged.
LTXC::DCVAPI::DiagStatus VS1KCheckMeterFilter::Execute(const utl_IPinML& iPins)
{
	using namespace UTL;
	if (debugPrint()) std::cout << "VS1KCheckMeterFilter::Execute()" << std::endl;
	
	// Display test title once, before starting the pin loop, to init the summary.
	// Following the title is the testID offset, and maximum test ID number.
	// The datalogger will add the offset to all testID's datalogged by this task.
	// All testID's must fall within the range.
    //	DLOG::DLogTestTitle("Example VI Diag: Voltage Measure", 100000, 200000);
    DCV::GenericDlog::useRegistry(VS1K_ck_Registry);
    DCV::GenericDlog::DLogTestTitle("Meter Filter Chk");
	
    UTL_DELAY_MANAGER *DelayMan = UTL_DELAY_MANAGER::GetDelayManager();
    VS1KCheckUtil *Util = new VS1KCheckUtil();

    const UINT samples = 1023;
    const double lo_lim = 4.096*0.95;
    const double hi_lim = 4.096*1.05;
    const double risetime_lo_point = 4.096*0.1;  //10%
    const double risetime_hi_point = 4.096*0.9;  //90%
    const double timeout = 500e-3;  // arbitrarily large

	bool dlogPassed(true);

	// Generic Driver API's require a PinML object, so convert:
	UTL::PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid()); 

 	PinMLIter pinIter = pins.Begin();
	for (utl_IPinMLIter ipinIter = iPins.Begin(); !ipinIter.End(); ++ipinIter, ++pinIter)
	{
		int slot    = (*ipinIter).GetBoardSlot();
        int channel = (*ipinIter).GetBoardChannel();

        int testID = 100;

        // Start with meter inputs grounded
        //VIDIAG.ConnectVMInternal(slot, channel, VM_MUX_P_GND, VM_MUX_M_GND);
        
        // Meter filter off
        VIDIAG.SetMeasureFilter(*pinIter, VI_FILTER_BYPASS, 0.0);
        
        // Measure the voltage.  Right after the start, switch the meter input
        // to 4V so we see the edge.
        VIDIAG.SetMeasureVRange(*pinIter, 1000);
        VIDIAG.SetMeasureSamples(*pinIter, samples);
        VIDIAG.StartMeasure(*pinIter, VI_MEASURE_GROUND, VI_MEASURE_SAMPLES);
        DelayMan->Wait(300*VS1K_MV_SAMPLE_PERIOD*1e-9);  // wait 300 samples, then switch
        VIDIAG.ConnectVMInternal(slot, channel, VM_MUX_P_GND, VM_MUX_M_4V);
        
        FloatM1D Data;
        VIDIAG.ReadMeasureSamples(*pinIter, Data, FloatM(0.0));
                                  
        // Scale the internal voltage
        Data *= -100.0;
        
        // Test final value 
        double finalvalue = Data[SITE_1][samples-1];
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, finalvalue, 4.096, lo_lim, hi_lim,
                                             DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, "Final value, no filter");
        
        UINT risetime_nofilter = Util->RiseTime(Data[SITE_1], samples, risetime_lo_point, risetime_hi_point, 
                                            VS1K_MV_SAMPLE_PERIOD);
        
        // Test rise time without filter
        // FROG values determined experimentally, make sure they're OK
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, risetime_nofilter, 24000, 
                                             22000, 26000, DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, 
                                             "Risetime, no filter");
        
        // Meter filter on
        VIDIAG.SetMeasureFilter(*pinIter, VI_FILTER_LOW_PASS, 0.0);
 
        // Start with meter inputs grounded
        //        VIDIAG.ConnectVMInternal(slot, channel, VM_MUX_P_GND, VM_MUX_M_GND);
        
        // Measure the voltage.  Right after the start, switch the meter input
        // to 4V so we see the edge.
        VIDIAG.StartMeasure(*pinIter, VI_MEASURE_GROUND, VI_MEASURE_SAMPLES);
        DelayMan->Wait(300*VS1K_MV_SAMPLE_PERIOD*1e-9);  // wait 300 samples, then switch
        VIDIAG.ConnectVMInternal(slot, channel, VM_MUX_P_GND, VM_MUX_M_4V);

        VIDIAG.ReadMeasureSamples(*pinIter, Data, FloatM(0.0));
                                  
        // Scale the internal voltage
        Data *= -100.0;
        
        // Test final value 
        finalvalue = Data[SITE_1][samples-1];
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, finalvalue, 4.096, lo_lim, hi_lim,
                                             DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, 
                                             "Final value, with filter");
        
        UINT risetime_filter = Util->RiseTime(Data[SITE_1], samples, risetime_lo_point, risetime_hi_point, 
                                          VS1K_MV_SAMPLE_PERIOD);

        // Test rise time with filter, should be slower
        // FROG values determined experimentally, make sure they're OK
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, risetime_filter, 125000, 
                                             110000, 140000, DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, 
                                             "Risetime, with filter");
	}  // for ipinIter
		
	// This shows why and how to use the return value from DLOG::DLog()
	return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
void VS1KCheckMeterFilter::TaskCleanup(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckMeterFilter::TaskCleanup(const utl_IPinML& iPins)" << std::endl;
}

// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
void VS1KCheckMeterFilter::UpdateCharParams(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckMeterFilter::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;
}
