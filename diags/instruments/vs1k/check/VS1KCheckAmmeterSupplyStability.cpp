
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
/// \file     VS1KCheckAmmeterSupplyStability.cpp
/// \brief    Tests the ID Prom and board ID register
/// 
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <cmath>

#include "UnisonDiagnosticDrivers.h"
#include "dev/PinSupport.h"
#include "dev/UTLDelayManager.h"
#include "VS1KCheckTestIDRegistry.h"
#include "VS1KCheckAmmeterSupplyStability.h"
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


namespace { UTL_DELAY_MANAGER *DelayMan = NULL; }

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
void VS1KCheckAmmeterSupplyStability::InitParams(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckAmmeterSupplyStability::InitParams(const utl_IPinML& iPins)" << std::endl;
}

// Setup is intended for initializing hardware. 
// It is called once per task execution.
void VS1KCheckAmmeterSupplyStability::TaskSetup(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckAmmeterSupplyStability::TaskSetup(const utl_IPinML& iPins)" << std::endl;
}

// Execute is the "meat" of the task.  This is where measurements are made,
// and results are datalogged.
LTXC::DCVAPI::DiagStatus VS1KCheckAmmeterSupplyStability::Execute(const utl_IPinML& iPins)
{
	using namespace UTL;
	if (debugPrint()) std::cout << "VS1KCheckAmmeterSupplyStability::Execute()" << std::endl;
	
	// Display test title once, before starting the pin loop, to init the summary.
	// Following the title is the testID offset, and maximum test ID number.
	// The datalogger will add the offset to all testID's datalogged by this task.
	// All testID's must fall within the range.
    //	DLOG::DLogTestTitle("Example VI Diag: Voltage Measure", 100000, 200000);
    DCV::GenericDlog::useRegistry(VS1K_ck_Registry);
    DCV::GenericDlog::DLogTestTitle("Ammeter Supply Stability Chk");
	

    const double current = 1000.0/20e6;  //50uA
    const double currentrange = 200e-6;
    const double timeout = 500e-3;  // arbitrarily large
    char str[40];

    const UINT samples = 1023;
    double data[samples];
    const double lo_tol = 0.9;
    const double hi_tol = 1.1;
    const double delta_lo_tol = 0.9;
    const double delta_hi_tol = 1.1;

	bool dlogPassed(true);

    VIDIAG.SetTimeout(timeout);

	// Generic Driver API's require a PinML object, so convert:
	UTL::PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid()); 

#if 0 
FROG segfaults somewhere
    PinMLIter pinIter = pins.Begin();
	for (utl_IPinMLIter ipinIter = iPins.Begin(); !ipinIter.End(); ipinIter++, pinIter++)
	{

		int slot    = (*ipinIter).GetBoardSlot();
		int channel = (*ipinIter).GetBoardChannel();

        int testID = 100;

        // Switch in the 20M divider
        VIDIAG.WriteRegister(slot, 0, CAL_BUS_REL_CTRL,  CAL_HI_DIV100_IN | CAL_LO_TO_GND);
        DelayMan->Wait(5e-3);

        // Put the channel on the cal bus
        VIDIAG.WriteRegister(slot, 0, CH_REL_CAL_HI_LO, REL_CAL_HI << (channel - 1));
        DelayMan->Wait(5e-3);
        
        // Force 1KV
        VIDIAG.SetBandwidth(*pinIter, 800);
        VIDIAG.SetBandwidthV(*pinIter, VI_COMP_MIN_RISE_TIME, 0);
        VIDIAG.ForceV(*pinIter, 1000, 1000);
        DelayMan->Wait(20e-3);
        
        // Measure current
        VIDIAG.StartMeasure(*pinIter, VI_MEASURE_I, VI_MEASURE_SAMPLES,
                            currentrange, samples, 1);  
        FloatM Readavg;
        FloatM1D Data;
        VIDIAG.ReadMeasureAverage(*pinIter, Readavg, FloatM(current));
        VIDIAG.ReadMeasureSamples(*pinIter, Data, FloatM(current));

        // Find the min, max, and average.
        double datamin = Data[SITE_1][0];
        double datamax = Data[SITE_1][0];
        double accum = Data[SITE_1][0];
        for (int i = 1; i < samples; i++) {
            if (Data[SITE_1][i] < datamin) datamin = Data[SITE_1][i];
            if (Data[SITE_1][i] > datamax) datamax = Data[SITE_1][i];
            accum += Data[SITE_1][i];
        }
        double arrayavg = accum / samples;
        
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, Readavg[SITE_1], current, 
                                             current*lo_tol, current*hi_tol, 
                                             DLOG_SCALE_AUTO, DLOG_UNIT_AMP, "Current measurement");

        // Test the over/underflow bits
        IntM Alarms = VIDIAG.ReadAlarms(*pinIter);
        bool measerror = (Alarms & (VI_ALARM_MEASURE_OVERFLOW | VI_ALARM_MEASURE_UNDERFLOW)) == 0;
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, measerror, false, false, false,
                                             DLOG_SCALE_NONE, DLOG_UNIT_BOOL, "Measurement error");

        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, arrayavg, current, 
                                             current*lo_tol, current*hi_tol, 
                                             DLOG_SCALE_AUTO, DLOG_UNIT_AMP, "Array average");

        // Test the first 10 values
        for (int i = 0; i < 10; i++) {
            sprintf(str, "Sample %1d ", i);
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, Data[SITE_1][i], current, 
                                                 current*lo_tol, current*hi_tol, 
                                                 DLOG_SCALE_AUTO, DLOG_UNIT_AMP, str);
        }

        // Test the last 10 samples
        for (int i = samples-10; i < samples; i++) {
            sprintf(str, "Sample %1d ", i);
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, Data[SITE_1][i], current, 
                                                 current*lo_tol, current*hi_tol, 
                                                 DLOG_SCALE_AUTO, DLOG_UNIT_AMP, str);
        }

        // Test min and max
        sprintf(str, "Channel %1d Current minimum", channel);
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, datamin, current, 
                                             current*delta_lo_tol, current*delta_hi_tol, 
                                             DLOG_SCALE_AUTO, DLOG_UNIT_AMP, "Current minimum");
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, datamax, current, 
                                             current*delta_lo_tol, current*delta_hi_tol, 
                                             DLOG_SCALE_AUTO, DLOG_UNIT_AMP, "Current maximum");

        // Put channel to 0v
        VIDIAG.ForceV(*pinIter, 0, 1000);

        // Take channel off calbus
        VIDIAG.WriteRegister(slot, 0, CH_REL_CAL_HI_LO, 0);

        // Clear out calbus
        VIDIAG.WriteRegister(slot, 0, CAL_BUS_REL_CTRL, 0);
  
    }  // for ipinIter
#endif		
	// This shows why and how to use the return value from DLOG::DLog()
	return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
void VS1KCheckAmmeterSupplyStability::TaskCleanup(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckAmmeterSupplyStability::TaskCleanup(const utl_IPinML& iPins)" << std::endl;
}

// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
void VS1KCheckAmmeterSupplyStability::UpdateCharParams(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckAmmeterSupplyStability::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;
}
