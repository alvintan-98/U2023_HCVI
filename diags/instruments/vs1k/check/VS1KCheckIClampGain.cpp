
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
/// \file     VS1KCheckIClampGain.cpp
/// \brief    Tests the ID Prom and board ID register
/// 
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <cmath>

#include "UnisonDiagnosticDrivers.h"
#include "dev/PinSupport.h"
#include "dev/UTLDelayManager.h"
#include "VS1KCheckTestIDRegistry.h"
#include "VS1KCheckIClampGain.h"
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
void VS1KCheckIClampGain::InitParams(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckIClampGain::InitParams(const utl_IPinML& iPins)" << std::endl;
}

// Setup is intended for initializing hardware. 
// It is called once per task execution.
void VS1KCheckIClampGain::TaskSetup(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckIClampGain::TaskSetup(const utl_IPinML& iPins)" << std::endl;
}

// Execute is the "meat" of the task.  This is where measurements are made,
// and results are datalogged.
LTXC::DCVAPI::DiagStatus VS1KCheckIClampGain::Execute(const utl_IPinML& iPins)
{
	using namespace UTL;
	if (debugPrint()) std::cout << "VS1KCheckIClampGain::Execute()" << std::endl;
	
	// Display test title once, before starting the pin loop, to init the summary.
	// Following the title is the testID offset, and maximum test ID number.
	// The datalogger will add the offset to all testID's datalogged by this task.
	// All testID's must fall within the range.
    //	DLOG::DLogTestTitle("Example VI Diag: Voltage Measure", 100000, 200000);
    DCV::GenericDlog::useRegistry(VS1K_ck_Registry);
    DCV::GenericDlog::DLogTestTitle("IClamp Gain Chk");
	
    UTL_DELAY_MANAGER *DelayMan = UTL_DELAY_MANAGER::GetDelayManager();
    VS1KCheckUtil *Util = new VS1KCheckUtil();

    const UINT samples = 1023;
    const double lo_lim = 900;
    const double hi_lim = 1100;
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

        VIDIAG.SetBandwidth(*pinIter, 1600);
        VIDIAG.SetBandwidthV(*pinIter, VI_COMP_MIN_RISE_TIME, 0); //highvoltage
        
        VIDIAG.ForceV(*pinIter, 0.0, 1000);
        DelayMan->Wait(10e-3);
        
        // Start the measure
        VIDIAG.SetMeasureVRange(*pinIter, 1000);
        VIDIAG.SetMeasureSamples(*pinIter, samples);
        VIDIAG.StartMeasure(*pinIter, VI_MEASURE_V, VI_MEASURE_SAMPLES);
        
        // While the measure is running, force to 1000V so we can measure the rise time
        DelayMan->Wait(50*VS1K_MV_SAMPLE_PERIOD*1e-9);  //start 50 samples in
        VIDIAG.ForceV(*pinIter, 1000, 1000); 

        FloatM1D Data;
        VIDIAG.ReadMeasureSamples(*pinIter, Data, FloatM1D(0));

        UINT risetime_gain = Util->RiseTime(Data[SITE_1], samples, 1000*0.1, 1000*0.9, VS1K_MV_SAMPLE_PERIOD);
        
        // Test rise time
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, risetime_gain, 2450000, 2300000, 2600000,
                                             DLOG_SCALE_NANO, DLOG_UNIT_SEC, "Risetime, gain enabled");
        
        // Test final value  
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, Data[SITE_1][samples-1], 1000, lo_lim, hi_lim, 
                                             DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, "Final value, gain enabled");

        // Reset voltage to zero
        VIDIAG.ForceV(*pinIter, 0.0, 1000);
        DelayMan->Wait(10e-3);
        
        // Now kill ICLMP_GAIN and rerun the test
        VIDIAG.WriteRegister(slot, 0, CH_ICLMP_GAIN, 0);
        
        // Start the measure
        VIDIAG.StartMeasure(*pinIter, VI_MEASURE_V, VI_MEASURE_SAMPLES);
        
        // While the measure is running, force to 1000V so we can measure the rise time
        DelayMan->Wait(50*VS1K_MV_SAMPLE_PERIOD*1e-9);  //start 50 samples in
        VIDIAG.ForceV(*pinIter, 1000, 1000); 

        VIDIAG.ReadMeasureSamples(*pinIter, Data, FloatM1D(0));

        UINT risetime_nogain = Util->RiseTime(Data[SITE_1], samples, 1000*0.1, 1000*0.9, VS1K_MV_SAMPLE_PERIOD);
        
        // Test rise time.  Note, we shouldn't really be calculating limits based on prior collected
        // data, however the risetime differences are relative, the channel-to-channel variation
        // is large, and the risetime difference is small.
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, risetime_nogain, 
                                             risetime_gain+50000, risetime_gain+4000, risetime_gain+100000, 
                                             DLOG_SCALE_NANO, DLOG_UNIT_SEC, "Risetime, gain disabled");
        // Test final value  
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, Data[SITE_1][samples-1], 1000, lo_lim, hi_lim, 
                                             DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, "Final value, gain disabled");
        
        // Reset voltage to zero
        VIDIAG.ForceV(*pinIter, 0.0, 1000);

	}  // for ipinIter
		
	// This shows why and how to use the return value from DLOG::DLog()
	return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
void VS1KCheckIClampGain::TaskCleanup(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckIClampGain::TaskCleanup(const utl_IPinML& iPins)" << std::endl;
}

// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
void VS1KCheckIClampGain::UpdateCharParams(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckIClampGain::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;
}
