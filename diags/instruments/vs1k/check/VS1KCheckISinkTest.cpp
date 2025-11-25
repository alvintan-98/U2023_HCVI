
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
/// \file     VS1KCheckISinkTest.cpp
/// \brief    Tests the ID Prom and board ID register
/// 
/////////////////////////////////////////////////////////////////////////////////////

#include <iostream>
#include <cmath>

#include "dev/PinSupport.h"
#include "dev/UTLDelayManager.h"
#include "VS1KCheckTestIDRegistry.h"
#include "VS1KCheckISinkTest.h"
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
void VS1KCheckISinkTest::InitParams(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckISinkTest::InitParams(const utl_IPinML& iPins)" << std::endl;
}

// Setup is intended for initializing hardware. 
// It is called once per task execution.
void VS1KCheckISinkTest::TaskSetup(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckISinkTest::TaskSetup(const utl_IPinML& iPins)" << std::endl;
}

// Execute is the "meat" of the task.  This is where measurements are made,
// and results are datalogged.
LTXC::DCVAPI::DiagStatus VS1KCheckISinkTest::Execute(const utl_IPinML& iPins)
{
	using namespace UTL;
	if (debugPrint()) std::cout << "VS1KCheckISinkTest::Execute()" << std::endl;
	
	// Display test title once, before starting the pin loop, to init the summary.
	// Following the title is the testID offset, and maximum test ID number.
	// The datalogger will add the offset to all testID's datalogged by this task.
	// All testID's must fall within the range.
    //	DLOG::DLogTestTitle("Example VI Diag: Voltage Measure", 100000, 200000);
    DCV::GenericDlog::useRegistry(VS1K_ck_Registry);
    DCV::GenericDlog::DLogTestTitle("Calibration ISink Chk");
	
    UTL_DELAY_MANAGER *DelayMan = UTL_DELAY_MANAGER::GetDelayManager();

    bool slotTested[OEM_TOTAL_SLOTS];
    bzero(slotTested, sizeof(slotTested));

    double rawcurrents[] = { 0.0025, 0.005, 0.0125, 0.025, 0.05, 0.125, 0.25, 0.5, 1.0 };
    int num_rawcurrents = 9;
    double ranges[] = { 400e-6, 40e-3 };
    int num_ranges = 2;
    char str[50];
    const double lo_tol = 0.8;
    const double hi_tol = 1.2;

	bool dlogPassed(true);
	for (utl_IPinMLIter ipinIter = iPins.Begin(); !ipinIter.End(); ipinIter++)
	{
		int slot    = (*ipinIter).GetBoardSlot();
		// int channel = (*ipinIter).GetBoardChannel();

        if (!slotTested[slot]) {
#if 0
FROG how to do OVI?
            int testID = 100;

            PinML ovipin("ovipin");

            VI.Gate(ovipin, VI_GATE_OFF_LOZ);

            // FROG Temporary until real interface available
            // FROG put piniter back!
            PinML vs1kpin("pin1");

            // connect ovi chan 1 to cal bus
            // connect ovi chan 1 board  ground sense    

            SYS.Connect (vs1kpin,  SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL, 
                         ovipin, SYS_PATH_INSTRUMENT, SYS_VI_MODE_LOCAL);
            VI.ConnectDZ(ovipin, VI_MODE_LOCAL);

            // Connect VS1K to calbus -- FROG replace with system call
            VIDIAG.WriteRegister(slot, 0, CAL_BUS_REL_CTRL, CAL_SYSCALBUS_HI | CAL_SYSCALBUS_LO | CAL_HI_FS_OUT | CAL_HI_TO_ISINK | CAL_LO_TO_GND);

            // gate ovi chan 1 on
            VI.Gate(ovipin, VI_GATE_ON);

            for (int ri = 0; ri < num_ranges; ri++) {
    
                double range = ranges[ri];
                double ovirange = range * 1.25;  // decades of '5'
        
                for (int ci = 0; ci < num_rawcurrents; ci++) {

                    double current = rawcurrents[ci] * range;
                    double ovicurrent = current * 1.2;
                    double mincurrent = current * lo_tol;
                    double maxcurrent = current * hi_tol;
                    
                    // set ovi chan 1 to fv 0v measure i max ovicurrent clamp imax ovicurrent imin -1.0 * ovicurrent
                    VIDIAG.Force(ovipin, VI_FORCE_V, 0, 16, ovirange, ovicurrent, ovicurrent*-1, UTL_VOID);
                    
                    VIDIAG.SetCalISink(slot, current, range);
                    DelayMan->Wait(100e-3);
                    
                    //Measure on ovi
                    // measure ovi i on chan 1 average 100 sampled every 10us into result
                    FloatM1D Result;
                    FloatM SimValue(current);
                    VIDIAG.SetMeasureSamples(ovipin, 100);
                    VIDIAG.SetMeasureDelay(ovipin, 10e-6);
                    VIDIAG.MeasureIAverage(ovipin, Result, SimValue);
                    
                    double avg;
                    avg = Result[SITE_1][0];
                    sprintf(str, "Range: %g, Current %g", range, current);
                    dlogPassed &= DCV::GenericDlog::DLog(testID++, slot, 0, avg, current, mincurrent, maxcurrent, DLOG_SCALE_AUTO, DLOG_UNIT_AMP, str);
                }
            }
            
            //gate ovi chan 1 off
            //disconnect ovi chan 1 from cal bus
            VI.Gate(ovipin, VI_GATE_OFF_LOZ);
            
            SYS.Disconnect (vs1kpin, ovipin);
            VI.Disconnect(ovipin);
            
            // Shut cal isink off, remove from calbus
            VIDIAG.SetCalISink(slot, 0.0, 40e-3);
            VIDIAG.WriteRegister(slot, 0, CAL_BUS_REL_CTRL, CAL_OPEN);  // FROG replace
#endif            
            slotTested[slot] = true;
        }  // slotTested

	}  // for ipinIter
		
	// This shows why and how to use the return value from DLOG::DLog()
	return (dlogPassed) ? DCVAPI::DIAGSTATUS_PASS : DCVAPI::DIAGSTATUS_FAIL;
}

// Cleanup is intended for restoring hardware state after task execution.
// It is called after Execute(), even if Execute() returns early due to an
// exception condition.
void VS1KCheckISinkTest::TaskCleanup(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckISinkTest::TaskCleanup(const utl_IPinML& iPins)" << std::endl;
}

// UpdateCharParams is called when the user edits characterization parameter
// values in the SMC+ GUI.  No implementation is required, even if your
// diagnostic uses char params.  It can be used for cases which require
// parameter validation.
void VS1KCheckISinkTest::UpdateCharParams(const utl_IPinML& iPins)
{
	if (debugPrint()) std::cout << "VS1KCheckISinkTest::UpdateCharParams(const utl_IPinML& iPins)" << std::endl;
}
