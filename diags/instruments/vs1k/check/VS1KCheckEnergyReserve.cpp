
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
/// \file     VS1KCheckEnergyReserve.cpp
/// \brief    Tests the ID Prom and board ID register
/// 
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <cmath>

#include "UnisonDiagnosticDrivers.h"
#include "dev/PinSupport.h"
#include "dev/UTLDelayManager.h"
#include "VS1KCheckTestIDRegistry.h"
#include "VS1KCheckEnergyReserve.h"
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
void VS1KCheckEnergyReserve::InitParams(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckEnergyReserve::InitParams(const utl_IPinML& iPins)" << std::endl;
}

// Setup is intended for initializing hardware. 
// It is called once per task execution.
void VS1KCheckEnergyReserve::TaskSetup(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckEnergyReserve::TaskSetup(const utl_IPinML& iPins)" << std::endl;
}

// Execute is the "meat" of the task.  This is where measurements are made,
// and results are datalogged.
LTXC::DCVAPI::DiagStatus VS1KCheckEnergyReserve::Execute(const utl_IPinML& iPins)
{
	using namespace UTL;
	if (debugPrint()) std::cout << "VS1KCheckEnergyReserve::Execute()" << std::endl;
	
	// Display test title once, before starting the pin loop, to init the summary.
	// Following the title is the testID offset, and maximum test ID number.
	// The datalogger will add the offset to all testID's datalogged by this task.
	// All testID's must fall within the range.
    //	DLOG::DLogTestTitle("Example VI Diag: Voltage Measure", 100000, 200000);
    DCV::GenericDlog::useRegistry(VS1K_ck_Registry);
    DCV::GenericDlog::DLogTestTitle("Energy Reserve Chk");

    // This is the approximate downward curve for the reserve percentage
    double reserves_lo[] = { 92.0, 52.0, 26.0, 10.0,  0.0, -10.0 };
    double reserves_hi[] = { 99.0, 64.0, 39.0, 22.0, 10.0,   0.0 };
    char str[50];
    const UINT samples = 32;
    const double timeout = 500e-3;  // arbitrarily large
	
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
            
        UINT energymask = NO_ENERGY << (channel - 1);

        // Program 1000V
        VIDIAG.ForceV(*pinIter, 1000.0, 1000.0);
        
        // Set the current sink to 5mA so we lose energy faster, and let it drop a little
        VIDIAG.WriteChannelDAC(slot, channel, true, 5e-3, 0.0);
        DelayMan->Wait(50e-3);
        
        // Loop waiting for NO_ENERGY, read back voltmeter.  Expect it to drop
        // to zero in about 1800ms.
        
        for (int ticktock = 0; ticktock < 6; ticktock++) {
            
            FloatM Credit = VIDIAG.ReadDutyCycleCredit(*pinIter);

            double reservepct = Credit[SITE_1];
            
            UINT csr = VIDIAG.ReadRegister(slot, 0, CH_ENERGY_CSR);
            UINT noenergy = (csr & energymask) >> (channel - 1 + 8);
            
            UINT bulksts = VIDIAG.ReadRegister(slot, 0, BULK_CTRL_STS);
            UINT safety = (bulksts & CTRL_SAFETY) >> 10;
                
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, reservepct, 
                                                 (reserves_hi[ticktock] - reserves_lo[ticktock])/2,
                                                 reserves_lo[ticktock], reserves_hi[ticktock], 
                                                 DLOG_SCALE_AUTO, DLOG_UNIT_PERCENT, "Reserve");

            UINT noenergyexp = reservepct < 0.0 ? 1 : 0;
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, noenergy, noenergyexp, 
                                                 noenergyexp, noenergyexp, 
                                                 DLOG_SCALE_NONE, DLOG_UNIT_HEX16, "No Energy");
            dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, safety, noenergyexp, 
                                                 noenergyexp, noenergyexp, 
                                                 DLOG_SCALE_NONE, DLOG_UNIT_HEX16, "Safety");
            DelayMan->Wait(400e-3);
        }  //ticktock
            
        // Put the channel DAC back and regain a little energy
        VIDIAG.WriteChannelDAC(slot, channel, true, VS1K_CHDAC_DEFAULT_ISINK, 0.0);
        DelayMan->Wait(200e-3);

        // Clear the noenergy bit
        VIDIAG.WriteRegister(slot, 0, CH_ENERGY_CSR, energymask);

        UINT csr = VIDIAG.ReadRegister(slot, 0, CH_ENERGY_CSR);
        UINT noenergy = (csr & energymask) >> (channel - 1 + 8);
        UINT bulksts = VIDIAG.ReadRegister(slot, 0, BULK_CTRL_STS);
        UINT safety = (bulksts & CTRL_SAFETY) >> 10;

        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, noenergy, 0, 0, 0, 
                                             DLOG_SCALE_NONE, DLOG_UNIT_HEX16, "NoEnergy, cleared");
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, safety, 1, 1, 1, 
                                             DLOG_SCALE_NONE, DLOG_UNIT_HEX16, "Safety, NoEnergy cleared");

        // Clear safety        
        VIDIAG.WriteRegister(slot, 0, BULK_CTRL_STS, CTRL_SAFETY);
        
        csr = VIDIAG.ReadRegister(slot, 0, CH_ENERGY_CSR);
        noenergy = (csr & energymask) >> (channel - 1 + 8);
        bulksts = VIDIAG.ReadRegister(slot, 0, BULK_CTRL_STS);
        safety = (bulksts & CTRL_SAFETY) >> 10;

        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, noenergy, 0, 0, 0, 
                                             DLOG_SCALE_NONE, DLOG_UNIT_HEX16, "NoEnergy, safety cleared");
        dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, channel, safety, 0, 0, 0, 
                                             DLOG_SCALE_NONE, DLOG_UNIT_HEX16, "Safety cleared");

        // Clean up        
        VIDIAG.ForceV(*pinIter, 0.0, 1000.0);

	}  // for ipinIter
		
	// This shows why and how to use the return value from DLOG::DLog()
	return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
void VS1KCheckEnergyReserve::TaskCleanup(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckEnergyReserve::TaskCleanup(const utl_IPinML& iPins)" << std::endl;
}

// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
void VS1KCheckEnergyReserve::UpdateCharParams(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckEnergyReserve::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;
}
