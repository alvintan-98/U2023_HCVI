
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
/// \file     VS1KCheckIClampEnable.cpp
/// \brief    Tests the ID Prom and board ID register
/// 
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <cmath>

#include "UnisonDiagnosticDrivers.h"
#include "dev/PinSupport.h"
#include "dev/UTLDelayManager.h"
#include "VS1KCheckTestIDRegistry.h"
#include "VS1KCheckIClampEnable.h"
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
void VS1KCheckIClampEnable::InitParams(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckIClampEnable::InitParams(const utl_IPinML& iPins)" << std::endl;
}

// Setup is intended for initializing hardware. 
// It is called once per task execution.
void VS1KCheckIClampEnable::TaskSetup(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckIClampEnable::TaskSetup(const utl_IPinML& iPins)" << std::endl;
}

// Execute is the "meat" of the task.  This is where measurements are made,
// and results are datalogged.
LTXC::DCVAPI::DiagStatus VS1KCheckIClampEnable::Execute(const utl_IPinML& iPins)
{
	using namespace UTL;
	if (debugPrint()) std::cout << "VS1KCheckIClampEnable::Execute()" << std::endl;
	
	// Display test title once, before starting the pin loop, to init the summary.
	// Following the title is the testID offset, and maximum test ID number.
	// The datalogger will add the offset to all testID's datalogged by this task.
	// All testID's must fall within the range.
    //	DLOG::DLogTestTitle("Example VI Diag: Voltage Measure", 100000, 200000);
    DCV::GenericDlog::useRegistry(VS1K_ck_Registry);
    DCV::GenericDlog::DLogTestTitle("IClamp Enable Chk");
	
    UTL_DELAY_MANAGER *DelayMan = UTL_DELAY_MANAGER::GetDelayManager();

	bool dlogPassed(true);



	// Generic Driver API's require a PinML object, so convert:
	UTL::PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid()); 

 	PinMLIter pinIter = pins.Begin();
	for (utl_IPinMLIter ipinIter = iPins.Begin(); !ipinIter.End(); ++ipinIter, ++pinIter)
	{
		int slot    = (*ipinIter).GetBoardSlot();
        int channel = (*ipinIter).GetBoardChannel();

        int testID = 100;

        // Set the bulk to a small value        
        VIDIAG.SetBulkSupply(slot, 150.0, 60.0e-3);

        // Set channel isinks to zero
        for (UINT channel = 1; channel <= VS1K_NUM_CHANNELS; channel++)
            VIDIAG.WriteChannelDAC(slot, channel, true, 0.0, 0.0);

        // Disable the clamp, turn down the gain on all channels
        VIDIAG.WriteRegister(slot, 0, CH_ICLMP_DIS, 0);  //FROG backwards in fpga
        VIDIAG.WriteRegister(slot, 0, CH_ICLMP_GAIN, 0);
    
        // Measure bulk imon at quiescent state, stuff that away
        FloatS vprog, iprog, vmon, imon, imon_zero, ref;
        VIDIAG.MeasureBulkSupply(slot, vprog, iprog, vmon, imon_zero, ref);

        // Force zero volts, using Low Voltage mode, which disables the clamp
        VIDIAG.SetBandwidthV(*pinIter, VI_COMP_MIN_SETTLING_TIME, 0);
        VIDIAG.ForceV(*pinIter, 0.0, 100.0);
        
        // Set ISink for that channel to 33mA
        VIDIAG.WriteChannelDAC(slot, channel, true, 33.0e-3, 0.0);
        DelayMan->Wait(20e-3);
        
        // Measure, expect 33mA 
        VIDIAG.MeasureBulkSupply(slot, vprog, iprog, vmon, imon, ref);
        
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, imon - imon_zero, 33e-3, 30e-3, 36e-3,
                                             DLOG_SCALE_AUTO, DLOG_UNIT_AMP, "Clamp Disabled");
   
        // Turn on the clamp
        VIDIAG.WriteRegister(slot, 0, CH_ICLMP_DIS, 1);  //FROG backwards in fpga
        VIDIAG.WriteRegister(slot, 0, CH_ICLMP_GAIN, 1<<(channel-1));
        DelayMan->Wait(20e-3);
        
        // Measure, expect ~25mA
        VIDIAG.MeasureBulkSupply(slot, vprog, iprog, vmon, imon, ref);
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, imon - imon_zero, 25e-3, 20e-3, 30e-3,
                                             DLOG_SCALE_AUTO, DLOG_UNIT_AMP, "Clamped");
        
        // Disable the clamp again, set the global disable, measure, expect 33mA
        VIDIAG.WriteRegister(slot, 0, CH_ICLMP_GAIN, 0);
        VIDIAG.WriteRegister(slot, 0, CH_ICLMP_DIS, 0);  //FROG backwards in fpga
        DelayMan->Wait(20e-3);
        
        VIDIAG.MeasureBulkSupply(slot, vprog, iprog, vmon, imon, ref);
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, imon - imon_zero, 33e-3, 30e-3, 36e-3,
                                             DLOG_SCALE_AUTO, DLOG_UNIT_AMP, "Global Disable");
        
        // Put ISink back to 0
        VIDIAG.WriteChannelDAC(slot, channel, true, 0.0, 0.0);

        // Put bulk back
        VIDIAG.SetBulkSupply(slot, VS1K_BULK_FULL_SCALE_V, VS1K_BULK_FULL_SCALE_I);

        // Put channel isinks back
        for (UINT channel = 1; channel <= VS1K_NUM_CHANNELS; channel++)
            VIDIAG.WriteChannelDAC(slot, channel, true, VS1K_CHDAC_DEFAULT_ISINK, 0.0);

        // Leave clamp enabled
        VIDIAG.WriteRegister(slot, 0, CH_ICLMP_DIS, 1);  //FROG backwards in fpga

	}  // for ipinIter

		
	// This shows why and how to use the return value from DLOG::DLog()
	return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
void VS1KCheckIClampEnable::TaskCleanup(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckIClampEnable::TaskCleanup(const utl_IPinML& iPins)" << std::endl;
}

// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
void VS1KCheckIClampEnable::UpdateCharParams(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckIClampEnable::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;
}
