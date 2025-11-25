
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
/// \file     VS1KCheckSourceBandwidthRiseTime.cpp
/// \brief    Tests the ID Prom and board ID register
/// 
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <cmath>

#include "UnisonDiagnosticDrivers.h"
#include "dev/PinSupport.h"
#include "dev/UTLDelayManager.h"
#include "VS1KCheckTestIDRegistry.h"
#include "VS1KCheckSourceBandwidthRiseTime.h"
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
void VS1KCheckSourceBandwidthRiseTime::InitParams(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckSourceBandwidthRiseTime::InitParams(const utl_IPinML& iPins)" << std::endl;
}

// Setup is intended for initializing hardware. 
// It is called once per task execution.
void VS1KCheckSourceBandwidthRiseTime::TaskSetup(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckSourceBandwidthRiseTime::TaskSetup(const utl_IPinML& iPins)" << std::endl;
}

// Execute is the "meat" of the task.  This is where measurements are made,
// and results are datalogged.
LTXC::DCVAPI::DiagStatus VS1KCheckSourceBandwidthRiseTime::Execute(const utl_IPinML& iPins)
{
	using namespace UTL;
	if (debugPrint()) std::cout << "VS1KCheckSourceBandwidthRiseTime::Execute()" << std::endl;
	
	// Display test title once, before starting the pin loop, to init the summary.
	// Following the title is the testID offset, and maximum test ID number.
	// The datalogger will add the offset to all testID's datalogged by this task.
	// All testID's must fall within the range.
    //	DLOG::DLogTestTitle("Example VI Diag: Voltage Measure", 100000, 200000);
    DCV::GenericDlog::useRegistry(VS1K_ck_Registry);
    DCV::GenericDlog::DLogTestTitle("Source Bandwidth Risetime Chk");
	
    UTL_DELAY_MANAGER *DelayMan = UTL_DELAY_MANAGER::GetDelayManager();
    VS1KCheckUtil *Util = new VS1KCheckUtil();

    double data[1023] = { 0 };
    double bandwidths[] = { 200, 400, 800, 1600 };
    int risetimes[] = { 5000, 2900, 2100, 2000 }; //in us
    int num_bandwidths = 4;
    char str[50];

    const UINT samples = 1023;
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

        VIDIAG.SetBandwidthV(*pinIter, VI_COMP_MIN_SETTLING_TIME, 0);
        VIDIAG.SetMeasureVRange(*pinIter, 1000);
        VIDIAG.SetMeasureSamples(*pinIter, samples);

        for (int i = 0; i < num_bandwidths; i++) {

            VIDIAG.SetBandwidth(*pinIter, bandwidths[i]);
                
            // Force 0V
            VIDIAG.ForceV(*pinIter, 0.0, 1000.0);
            DelayMan->Wait(100e-3);
            
            // Measure the voltage.  Right after the start, kick the voltage to 800V
            VIDIAG.StartMeasure(*pinIter, VI_MEASURE_V, VI_MEASURE_SAMPLES);
            VIDIAG.ForceV(*pinIter, 800.0, 1000.0);        

            FloatM1D Data;
            VIDIAG.ReadMeasureSamples(*pinIter, Data, FloatM(0.0));
                                  
            UINT risetime;
            double lo_lim;
            double hi_lim = 800 * 1.05;
            if (i == 0) {  // 200Hz
                // too slow, so we cheat and take half and then double it
                risetime = 2 * Util->RiseTime(Data[SITE_1], samples, 800*0.1, 800*0.9/2, VS1K_MV_SAMPLE_PERIOD);
                lo_lim = (800*0.9/2)*0.95;
            }
            else {
                risetime = Util->RiseTime(Data[SITE_1], samples, 800*0.1, 800*0.9, VS1K_MV_SAMPLE_PERIOD);
                lo_lim = 800 * 0.95;
            }
            
            // Test rise time
            sprintf(str, "Bandwidth %g Risetime", bandwidths[i]);
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, risetime, risetimes[i]*1000, 
                                                 risetimes[i]*800, risetimes[i]*1200, 
                                                 DLOG_SCALE_NANO, DLOG_UNIT_SEC, str);
         
            // Test final value  
            sprintf(str, "Bandwidth %g Final Value", bandwidths[i]);
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, data[samples-1], 800, lo_lim, hi_lim, 
                                                 DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, str);
        }

        // Force 0V
        VIDIAG.ForceV(*pinIter, 0.0, 1000.0);

    }  // for ipinIter
		
	// This shows why and how to use the return value from DLOG::DLog()
	return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
void VS1KCheckSourceBandwidthRiseTime::TaskCleanup(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckSourceBandwidthRiseTime::TaskCleanup(const utl_IPinML& iPins)" << std::endl;
}

// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
void VS1KCheckSourceBandwidthRiseTime::UpdateCharParams(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckSourceBandwidthRiseTime::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;
}
