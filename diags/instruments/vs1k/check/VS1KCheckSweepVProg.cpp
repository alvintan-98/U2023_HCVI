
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
/// \file     VS1KCheckSweepVProg.cpp
/// \brief    Tests the ID Prom and board ID register
/// 
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <cmath>

#include "UnisonDiagnosticDrivers.h"
#include "dev/PinSupport.h"
#include "dev/UTLDelayManager.h"
#include "VS1KCheckTestIDRegistry.h"
#include "VS1KCheckSweepVProg.h"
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
void VS1KCheckSweepVProg::InitParams(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckSweepVProg::InitParams(const utl_IPinML& iPins)" << std::endl;
}

// Setup is intended for initializing hardware. 
// It is called once per task execution.
void VS1KCheckSweepVProg::TaskSetup(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckSweepVProg::TaskSetup(const utl_IPinML& iPins)" << std::endl;
}

// Execute is the "meat" of the task.  This is where measurements are made,
// and results are datalogged.
LTXC::DCVAPI::DiagStatus VS1KCheckSweepVProg::Execute(const utl_IPinML& iPins)
{
	using namespace UTL;
	if (debugPrint()) std::cout << "VS1KCheckSweepVProg::Execute()" << std::endl;
	
	// Display test title once, before starting the pin loop, to init the summary.
	// Following the title is the testID offset, and maximum test ID number.
	// The datalogger will add the offset to all testID's datalogged by this task.
	// All testID's must fall within the range.
    //	DLOG::DLogTestTitle("Example VI Diag: Voltage Measure", 100000, 200000);
    DCV::GenericDlog::useRegistry(VS1K_ck_Registry);
    DCV::GenericDlog::DLogTestTitle("Sweep VProg Chk");
	
    UTL_DELAY_MANAGER *DelayMan = UTL_DELAY_MANAGER::GetDelayManager();
    bool slotTested[OEM_TOTAL_SLOTS];
    bzero(slotTested, sizeof(slotTested));

    const double voltages[] = { 150, 250, 500, 750, 1000, 1100, 1200 };
    const int num_voltages = 7;  // FROG yeah, I should do this with an iterator

    const double ibulk = 50.0e-3;
    const double lo_tol = 0.9;
    const double hi_tol = 1.1;
    const double lo_zero = -1.0;
    const double hi_zero = 1.0;
    const double vmon_lo_zero = -10.0;
    char str[50];

	bool dlogPassed(true);

	// Generic Driver API's require a PinML object, so convert:
	UTL::PinML pins = UTL_GetPinMLFromPgid(iPins.GetPgid()); 

 	PinMLIter pinIter = pins.Begin();
	for (utl_IPinMLIter ipinIter = iPins.Begin(); !ipinIter.End(); ++ipinIter, ++pinIter)
	{
		int slot    = (*ipinIter).GetBoardSlot();
		// int channel = (*ipinIter).GetBoardChannel();

        if (!slotTested[slot]) {

            int testID = 100;
            FloatS vprog, iprog, vmon, imon, ref;

            // Program all channels to 0V, and set all ISinks to 0
            for (int channel = 1; channel <= VS1K_NUM_CHANNELS; channel++) {
                VIDIAG.ForceV(*pinIter, 0.0, 100.0);
                VIDIAG.WriteChannelDAC(slot, channel, true, 0.0, 0.0);
            }         
            
            // Here we go, turn on the bulk, make sure it's at zero volts
            VIDIAG.SetBulkSupply(slot, 0.0, ibulk);
            VIDIAG.PowerBulkSupply(slot, true);
            DelayMan->Wait(400e-3);
            
            for (int i = 0; i < num_voltages; i++) {  
                
                VIDIAG.SetBulkSupply(slot, voltages[i], ibulk);
                
                VIDIAG.MeasureBulkSupply(slot, vprog, iprog, vmon, imon, ref);
                
                sprintf(str, "Vprog = %g", voltages[i]);
                
                dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, vprog, voltages[i], 
                                                     voltages[i]*lo_tol, voltages[i]*hi_tol, 
                                                     DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, str);
                dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, iprog, ibulk, 
                                                     ibulk*lo_tol, ibulk*hi_tol, 
                                                     DLOG_SCALE_AUTO, DLOG_UNIT_AMP, "IProg");
                dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, vmon, voltages[i], 
                                                     voltages[i]*lo_tol, voltages[i]*hi_tol, 
                                                     DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, "VMon");

                // FROG experimentally determined, need to verify
                double imonexp = voltages[i] / 192e3 - 200e-6;
                dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, imon, imonexp, 
                                                     imonexp*lo_tol, imonexp*hi_tol, 
                                                     DLOG_SCALE_AUTO, DLOG_UNIT_AMP, "Imon");
                
            }        

            // Shut the bulk back off
            VIDIAG.SetBulkSupply(slot, 0.0, 0.0);
            VIDIAG.PowerBulkSupply(slot, false);

            slotTested[slot] = true;

        }  // slotTested

	}  // for ipinIter
		
	// This shows why and how to use the return value from DLOG::DLog()
	return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
void VS1KCheckSweepVProg::TaskCleanup(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckSweepVProg::TaskCleanup(const utl_IPinML& iPins)" << std::endl;
}

// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
void VS1KCheckSweepVProg::UpdateCharParams(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckSweepVProg::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;
}
