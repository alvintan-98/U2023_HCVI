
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
/// \file     VS1KCheckCurrentMeasurement.cpp
/// \brief    Tests the ID Prom and board ID register
/// 
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <cmath>

#include "dev/PinSupport.h"
#include "dev/UTLDelayManager.h"
#include "VS1KCheckTestIDRegistry.h"
#include "VS1KCheckCurrentMeasurement.h"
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
void VS1KCheckCurrentMeasurement::InitParams(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckCurrentMeasurement::InitParams(const utl_IPinML& iPins)" << std::endl;
}

// Setup is intended for initializing hardware. 
// It is called once per task execution.
void VS1KCheckCurrentMeasurement::TaskSetup(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckCurrentMeasurement::TaskSetup(const utl_IPinML& iPins)" << std::endl;
}

// Execute is the "meat" of the task.  This is where measurements are made,
// and results are datalogged.
LTXC::DCVAPI::DiagStatus VS1KCheckCurrentMeasurement::Execute(const utl_IPinML& iPins)
{
	using namespace UTL;
	if (debugPrint()) std::cout << "VS1KCheckCurrentMeasurement::Execute()" << std::endl;
	
	// Display test title once, before starting the pin loop, to init the summary.
	// Following the title is the testID offset, and maximum test ID number.
	// The datalogger will add the offset to all testID's datalogged by this task.
	// All testID's must fall within the range.
    //	DLOG::DLogTestTitle("Example VI Diag: Voltage Measure", 100000, 200000);
    DCV::GenericDlog::useRegistry(VS1K_ck_Registry);
    DCV::GenericDlog::DLogTestTitle("Current Measurement Chk");
	
    UTL_DELAY_MANAGER *DelayMan = UTL_DELAY_MANAGER::GetDelayManager();

    double currents[] = { 0.0, 2.0e-3, 1.0e-3, 100.0e-6, 10.0e-6, -1.0e-3, -2.0e-3, -100.0e-6, -10.0e-6 };
    double currentranges[] = { 20e-6, 2e-3, 2e-3, 200e-6, 20e-6, 2e-3, 2e-3, 200e-6, 20e-6 };
    int num_currents = 9;
    char str[40];

    const UINT samples = 32;
    const double lo_zero = -0.1;
    const double hi_zero = 0.1;
    const double lo_tol = 0.9;
    const double hi_tol = 1.1;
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
#if 0
FROG how to do OVI?

        PinML ovipin("ovipin");

        //gate ovi chan 1 off
        VI.Gate(ovipin, VI_GATE_OFF_LOZ);
        
        //connect ovi chan 1 to cal
        // FROG Temporary until real interface available, get PinIter here
        PinML vs1kpin("pin1");
        SYS.Connect (vs1kpin,  SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, 
                     ovipin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);
        
        
        //set ovi chan 1 to fv 0v measure i max 15mA clamp imax 15mA imin -15mA
        VI.Force(ovipin, VI_FORCE_V, 0.0, 16.0, 15e-3, 15e-3, -15e-3, UTL_VOID);
        //    VI.ForceV(ovipin, VI_FORCE_V, 0.0);
        
        // Connect to system calbus -- FROG replace this with real interface
        VIDIAG.WriteRegister(slot, 0, CAL_BUS_REL_CTRL, CAL_SYSCALBUS_HI | CAL_SYSCALBUS_LO | CAL_HI_FS_OUT | CAL_LO_TO_GND);
        DelayMan->Wait(5e-3);
        
        //gate ovi chan 1 on
        VI.Gate(ovipin, VI_GATE_ON);
        
        // Put this channel on calbus
        VIDIAG.WriteRegister(slot, 0, CH_REL_CAL_HI_LO, (REL_CAL_HI|REL_CAL_LO) << (channel - 1));
        
        // Force a small voltage
        VIDIAG.ForceV(*pinIter, 1.0, 100);
        
        for (int i = 0; i < num_currents; i++) {
            
            // set ovi chan 1 to fi currents[i] clamp vmax 16v vmin -16v
            // wait(10ms)
            //                VI.Force(ovipin, VI_FORCE_I, currents[i], currents[i], 16, -16);
            //                VI.Force(ovipin, VI_FORCE_I, currents[i], currents[i], 16, 16, 0, UTL_VOID);
            VI.ForceI(ovipin, currents[i]);
            DelayMan->Wait(10e-3);

            
            // Measure current
            FloatM Result;
            VIDIAG.SetMeasureSamples(*pinIter, samples);
            VIDIAG.SetMeasureIRange(*pinIter, currentranges[i]);
            VIDIAG.MeasureIAverage(*pinIter, Result, UTL_VOID);

            double current = -1.0 * Result[SITE_1];

            // Test the over/underflow bits
            IntM Alarm = VIDIAG.ReadAlarms(*pinIter);
            UINT measerror = Alarm[SITE_1] & (VI_ALARM_MEASURE_OVERFLOW | VI_ALARM_MEASURE_UNDERFLOW);
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, measerror, 0, 0, 0, 
                                                 DLOG_SCALE_NONE, DLOG_UNIT_HEX16, "Measurement error");
            
            sprintf(str, "Current = %g", currents[i]);
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, current, currents[i], 
                                                 currents[i]*lo_tol, currents[i]*hi_tol, 
                                                 DLOG_SCALE_AUTO, DLOG_UNIT_AMP, str);
        }
            
        // Take channel off calbus
        VIDIAG.WriteRegister(slot, 0, CH_REL_CAL_HI_LO, REL_CAL_OPEN);
#endif		
            
	}  // for ipinIter

	// This shows why and how to use the return value from DLOG::DLog()
	return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
void VS1KCheckCurrentMeasurement::TaskCleanup(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckCurrentMeasurement::TaskCleanup(const utl_IPinML& iPins)" << std::endl;
}

// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
void VS1KCheckCurrentMeasurement::UpdateCharParams(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckCurrentMeasurement::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;
}
