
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
/// \file     VS1KCheckTemperatureSensor.cpp
/// \brief    Tests the board and channel temperature sensors
/// 
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <cmath>

#include "UnisonDiagnosticDrivers.h"
#include "dev/PinSupport.h"
#include "dev/UTLDelayManager.h"
#include "VS1KCheckTestIDRegistry.h"
#include "VS1KCheckTemperatureSensor.h"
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
void VS1KCheckTemperatureSensor::InitParams(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckTemperatureSensor::InitParams(const utl_IPinML& iPins)" << std::endl;
}

// Setup is intended for initializing hardware. 
// It is called once per task execution.
void VS1KCheckTemperatureSensor::TaskSetup(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckTemperatureSensor::TaskSetup(const utl_IPinML& iPins)" << std::endl;

}

// Execute is the "meat" of the task.  This is where measurements are made,
// and results are datalogged.
LTXC::DCVAPI::DiagStatus VS1KCheckTemperatureSensor::Execute(const utl_IPinML& iPins)
{
	using namespace UTL;
	if (debugPrint()) std::cout << "VS1KCheckTemperatureSensor::Execute()" << std::endl;
	
	// Display test title once, before starting the pin loop, to init the summary.
	// Following the title is the testID offset, and maximum test ID number.
	// The datalogger will add the offset to all testID's datalogged by this task.
	// All testID's must fall within the range.
    //	DLOG::DLogTestTitle("Example VI Diag: Voltage Measure", 100000, 200000);
    DCV::GenericDlog::useRegistry(VS1K_ck_Registry);
    DCV::GenericDlog::DLogTestTitle("Temperature Sensor Chk");
	
    UTL_DELAY_MANAGER *DelayMan = UTL_DELAY_MANAGER::GetDelayManager();

	bool dlogPassed(true);
	for (utl_IPinMLIter ipinIter = iPins.Begin(); !ipinIter.End(); ipinIter++)
	{
		int slot    = (*ipinIter).GetBoardSlot();
		int channel = (*ipinIter).GetBoardChannel();

        UINT bitmask, csr, faults;
        int temp_fault, safety_fault;

        int testID = 100;

        VIDIAG.ResetSlot(slot, false, false);

        // Be sure all bits are clear
        csr = VIDIAG.ReadRegister(slot, 0, BULK_CTRL_STS);
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, (csr & BOARD_TEMP_FAULT), 0, 0, 0, 
                                 DLOG_SCALE_NONE, DLOG_UNIT_HEX16, "Initial Temp Fault");
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, (csr & CTRL_SAFETY), 0, 0, 0,
                                 DLOG_SCALE_NONE, DLOG_UNIT_HEX16, "Initial Safety");
        faults = VIDIAG.ReadRegister(slot, 0, CH_TEMP_FAULT_STS);
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, faults, 0, 0, 0, 
                                 DLOG_SCALE_NONE, DLOG_UNIT_HEX16, "Channel Temp Faults");
       
        // Measure ambient
        double current_temp = VIDIAG.ReadChannelTemperature(slot, channel);
        
        // Set limit such that ambient is too high
        VIDIAG.SetAlarmTemperature(slot, channel, current_temp - 5.0, current_temp - 5.0);
        
        // Check bits
        csr = VIDIAG.ReadRegister(slot, 0, BULK_CTRL_STS);
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, csr & BOARD_TEMP_FAULT, BOARD_TEMP_FAULT, BOARD_TEMP_FAULT, BOARD_TEMP_FAULT, 
                                 DLOG_SCALE_NONE, DLOG_UNIT_HEX16, "Temp Fault");
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, (csr & CTRL_SAFETY), CTRL_SAFETY, CTRL_SAFETY, CTRL_SAFETY, DLOG_SCALE_NONE, DLOG_UNIT_HEX16, "Safety Fault");
        faults = VIDIAG.ReadRegister(slot, 0, CH_TEMP_FAULT_STS);

        bitmask = 1 << (channel - 1);
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, faults, bitmask, bitmask, bitmask, DLOG_SCALE_NONE, DLOG_UNIT_HEX16, "Temp Fault");

        // Raise the lower limit to clear the fault        
        VIDIAG.SetAlarmTemperature(slot, channel, current_temp + 5.0, current_temp + 5.0);
        // Check bits
        csr = VIDIAG.ReadRegister(slot, 0, BULK_CTRL_STS);
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, (csr & BOARD_TEMP_FAULT), 0, 0, 0, DLOG_SCALE_NONE, DLOG_UNIT_HEX16, "Temp Fault Clear");
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, (csr & CTRL_SAFETY), CTRL_SAFETY, CTRL_SAFETY, CTRL_SAFETY, DLOG_SCALE_NONE, DLOG_UNIT_HEX16, "Safety Latched");
        faults = VIDIAG.ReadRegister(slot, 0, CH_TEMP_FAULT_STS);
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, faults, 0, 0, 0, DLOG_SCALE_NONE, DLOG_UNIT_HEX16, "Channel Temp Faults");

        // Clear the safety bit
        VIDIAG.WriteRegister(slot, 0, BULK_CTRL_STS, CTRL_SAFETY);
        DelayMan->Wait(10e-3);
        csr = VIDIAG.ReadRegister(slot, 0, BULK_CTRL_STS);
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, csr & CTRL_SAFETY, 0, 0, 0, DLOG_SCALE_NONE, DLOG_UNIT_HEX16, "Safety Cleared");

        // Put the original limits back  
        VIDIAG.SetAlarmTemperature(slot, channel, VS1K_TEMPERATURE_LIMIT_MIN, VS1K_TEMPERATURE_LIMIT_MAX);

	}  // for ipinIter
		
	// This shows why and how to use the return value from DLOG::DLog()
	return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
void VS1KCheckTemperatureSensor::TaskCleanup(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckTemperatureSensor::TaskCleanup(const utl_IPinML& iPins)" << std::endl;
}

// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
void VS1KCheckTemperatureSensor::UpdateCharParams(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckTemperatureSensor::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;
}
