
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
/// \file     VS1KCheckEnergyThreshold.cpp
/// \brief    Tests the ID Prom and board ID register
/// 
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <cmath>

#include "UnisonDiagnosticDrivers.h"
#include "dev/PinSupport.h"
#include "dev/UTLDelayManager.h"
#include "VS1KCheckTestIDRegistry.h"
#include "VS1KCheckEnergyThreshold.h"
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
void VS1KCheckEnergyThreshold::InitParams(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckEnergyThreshold::InitParams(const utl_IPinML& iPins)" << std::endl;
}

// Setup is intended for initializing hardware. 
// It is called once per task execution.
void VS1KCheckEnergyThreshold::TaskSetup(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckEnergyThreshold::TaskSetup(const utl_IPinML& iPins)" << std::endl;
}

// Execute is the "meat" of the task.  This is where measurements are made,
// and results are datalogged.
LTXC::DCVAPI::DiagStatus VS1KCheckEnergyThreshold::Execute(const utl_IPinML& iPins)
{
	using namespace UTL;
	if (debugPrint()) std::cout << "VS1KCheckEnergyThreshold::Execute()" << std::endl;
	
	// Display test title once, before starting the pin loop, to init the summary.
	// Following the title is the testID offset, and maximum test ID number.
	// The datalogger will add the offset to all testID's datalogged by this task.
	// All testID's must fall within the range.
    //	DLOG::DLogTestTitle("Example VI Diag: Voltage Measure", 100000, 200000);
    DCV::GenericDlog::useRegistry(VS1K_ck_Registry);
    DCV::GenericDlog::DLogTestTitle("Energy Threshold Chk");
	
    UTL_DELAY_MANAGER *DelayMan = UTL_DELAY_MANAGER::GetDelayManager();

    double thresholds[] = { 0, .25, .50, .75, 1 };
    int num_thresholds = 5;
    char str[50];

	bool dlogPassed(true);

	// Generic Driver API's require a PinML object, so convert:
	UTL::PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid()); 

 	PinMLIter pinIter = pins.Begin();
	for (utl_IPinMLIter ipinIter = iPins.Begin(); !ipinIter.End(); ++ipinIter, ++pinIter)
	{
		int slot    = (*ipinIter).GetBoardSlot();
        int channel = (*ipinIter).GetBoardChannel();

        int testID = 100;
            
        UINT threshmask = OVR_THRESH << (channel - 1);

        // Program 1000V
        VIDIAG.ForceV(*pinIter, 1000, 1000);

        for (int t = 0; t < num_thresholds; t++) {
            
             double lolim = thresholds[t] * 0.6;
             double hilim = thresholds[t] * 1.25;
          
             VIDIAG.SetChargeWaitThreshold(*pinIter, thresholds[t]);
          
             // Set the current sink to 5mA so we lose energy faster
             VIDIAG.WriteChannelDAC(slot, channel, true, 5e-3, 0.0);
             DelayMan->Wait(50e-3);

             // Loop waiting to hit threshold, read back voltmeter
             for (int ticktock = 0; ticktock < 25; ticktock++) {
                  
                 FloatM Credit = VIDIAG.ReadDutyCycleCredit(*pinIter);

                 double reservepct = Credit[SITE_1];

                 UINT csr = VIDIAG.ReadRegister(slot, 0, CH_ENERGY_CSR);
                 UINT sts = VIDIAG.ReadRegister(slot, 0, BULK_CTRL_STS);
                 UINT ovrthresh = (csr & threshmask) >> (channel - 1);

                 sprintf(str, "Threshold %g, reserve %g", thresholds[t], reservepct);

                 // We only test outside of a rather loose guardband
  
                 // We never see ovrthresh for a zero threshold          
                 if (thresholds[t] == 0.0)
                     dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, ovrthresh, 0, 0, 0, 
                                                          DLOG_SCALE_NONE, DLOG_UNIT_HEX16, str);
                 else
                     if (reservepct > hilim) 
                         dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, ovrthresh, 0, 0, 0,
                                                              DLOG_SCALE_NONE, DLOG_UNIT_HEX16, str);
                     else if (reservepct < lolim)
                         dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, ovrthresh, 1, 1, 1,
                                                              DLOG_SCALE_NONE, DLOG_UNIT_HEX16, str);
                    
                 // At zero shut the current off and let the energy recover
                 if (reservepct <= 0.0)
                     VIDIAG.WriteChannelDAC(slot, channel, true, 0.0, 0.0);
                 
                 DelayMan->Wait(200e-3);
             }
             
             // Clear the flags for this channel
             VIDIAG.WriteRegister(slot, 0, CH_ENERGY_CSR, NO_ENERGY << (channel-1));
             VIDIAG.WriteRegister(slot, 0, BULK_CTRL_STS, CTRL_SAFETY);
             
        }
        
        // Shut the channel off and put the current back
        VIDIAG.ForceV(*pinIter, 0.0, 1000.0);
        VIDIAG.WriteChannelDAC(slot, channel, true, VS1K_CHDAC_DEFAULT_ISINK, 0.0);
        
	}  // for ipinIter
    
	// This shows why and how to use the return value from DLOG::DLog()
	return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
void VS1KCheckEnergyThreshold::TaskCleanup(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckEnergyThreshold::TaskCleanup(const utl_IPinML& iPins)" << std::endl;
}

// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
void VS1KCheckEnergyThreshold::UpdateCharParams(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckEnergyThreshold::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;
}
