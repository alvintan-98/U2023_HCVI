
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
/// \file     VS1KCheckVProgIProg.cpp
/// \brief    Tests the ID Prom and board ID register
/// 
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <cmath>

#include "UnisonDiagnosticDrivers.h"
#include "dev/PinSupport.h"
#include "VS1KCheckTestIDRegistry.h"
#include "VS1KCheckVProgIProg.h"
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
void VS1KCheckVProgIProg::InitParams(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckVProgIProg::InitParams(const utl_IPinML& iPins)" << std::endl;
}

// Setup is intended for initializing hardware. 
// It is called once per task execution.
void VS1KCheckVProgIProg::TaskSetup(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckVProgIProg::TaskSetup(const utl_IPinML& iPins)" << std::endl;
}

// Execute is the "meat" of the task.  This is where measurements are made,
// and results are datalogged.
LTXC::DCVAPI::DiagStatus VS1KCheckVProgIProg::Execute(const utl_IPinML& iPins)
{
	using namespace UTL;
	if (debugPrint()) std::cout << "VS1KCheckVProgIProg::Execute()" << std::endl;
	
	// Display test title once, before starting the pin loop, to init the summary.
	// Following the title is the testID offset, and maximum test ID number.
	// The datalogger will add the offset to all testID's datalogged by this task.
	// All testID's must fall within the range.
    //	DLOG::DLogTestTitle("Example VI Diag: Voltage Measure", 100000, 200000);
    DCV::GenericDlog::useRegistry(VS1K_ck_Registry);
    DCV::GenericDlog::DLogTestTitle("VProg IProg Chk");
	
    bool slotTested[OEM_TOTAL_SLOTS];
    bzero(slotTested, sizeof(slotTested));

    const double lo_tol = 0.8;
    const double hi_tol = 1.2;
    const double lo_zero = -1.0;
    const double hi_zero = 1.0;
    const double vmon_lo_zero = -10.0;
    char str[40];

	bool dlogPassed(true);
	for (utl_IPinMLIter ipinIter = iPins.Begin(); !ipinIter.End(); ipinIter++)
	{
		int slot    = (*ipinIter).GetBoardSlot();
		// int channel = (*ipinIter).GetBoardChannel();

        if (!slotTested[slot]) {

            int testID = 100;
            FloatS vprog, iprog, vmon, imon, ref;

            // Make sure bulk supply is off for these tests
            VIDIAG.PowerBulkSupply(slot, false);

            for (int idx = 0; idx <= 10; idx++) {  //test both endpoints
    
                double vbulk = VS1K_BULK_FULL_SCALE_V * idx/10;
                double ibulk = VS1K_BULK_FULL_SCALE_I * idx/10;
        
                VIDIAG.SetBulkSupply(slot, vbulk, ibulk);
        
                VIDIAG.MeasureBulkSupply(slot, vprog, iprog, vmon, imon, ref);
        
                sprintf(str, "Vprog = %g", vbulk);
                if (vbulk == 0.0)
                    dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, vprog, 
                                       0.0, lo_zero, hi_zero, 
                                       DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, str);
                else
                    dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, vprog, 
                                       vbulk, vbulk*lo_tol, vbulk*hi_tol, 
                                       DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, str);

                sprintf(str, "Iprog = %g", ibulk);
                if (ibulk == 0.0)
                    dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, iprog,
                                       0.0, lo_zero, hi_zero, 
                                       DLOG_SCALE_AUTO, DLOG_UNIT_AMP, str);
                else
                    dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, iprog, 
                                       ibulk, ibulk*lo_tol, ibulk*hi_tol, 
                                       DLOG_SCALE_AUTO, DLOG_UNIT_AMP, str);

                // vmon floats negative when bulk is off; imon should be zero
                dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, vmon, 
                                   0.0, vmon_lo_zero, hi_zero, 
                                   DLOG_SCALE_AUTO, DLOG_UNIT_VOLT, "VMon");
                dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, imon, 
                                   0.0, lo_zero, hi_zero, 
                                   DLOG_SCALE_AUTO, DLOG_UNIT_AMP, "IMon");
            } // idx

            // Set programming back to zero 
            VIDIAG.SetBulkSupply(slot, 0.0, 0.0);

            slotTested[slot] = true;

        }  // slotTested
        
	}  // for ipinIter
		
	// This shows why and how to use the return value from DLOG::DLog()
	return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
void VS1KCheckVProgIProg::TaskCleanup(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckVProgIProg::TaskCleanup(const utl_IPinML& iPins)" << std::endl;
}

// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
void VS1KCheckVProgIProg::UpdateCharParams(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckVProgIProg::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;
}
