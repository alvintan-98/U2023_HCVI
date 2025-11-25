/*************************************************************************\
* (c) Copyright 2012-2013, LTX-Credence Corporation
*   This computer program includes Confidential, Proprietary Information
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in
*   writing by LTX-Credence, you have no license to use or exploit this
*   program, and all use, disclosure, and/or reproduction is prohibited
*   unless authorized in writing by an officer of LTX-Credence.
*   All Rights Reserved.
\*************************************************************************/
////////////////////////////////////////////////////////////////////////////////
//
// Author:      B. White
// Module:      MPPeriodTestLIB.cpp
// Description:
//      Hardware unit test for testing MP Period operation.
//      This HUT uses diag generic digital API's, which are not available in
//      the apps generic driver.
//
////////////////////////////////////////////////////////////////////////////////


#include "TestProg.hxx"

#include "UnisonDiagnosticDrivers.h"                            // for UTL_SYSTEMDIAG
#include "unit_test/LtxUtso.h"
#include "XDB/Phoenix/derived/registers/PHX_MP1.h"              // register definitions.
#include "core/testerbus/manager/TesterBusIf.h"
#include "core/testerbus/manager/ThreadInfo.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include "cosmlib/time/CpuTickTime.h"
#include "cosmlib/numeric/EngValue.h"
#include "utl_PinML.h"

#include <stdio.h>

using namespace UTL;
using namespace LTXC;

// ***************************************************************************** 


static unsigned int hut_debug_code = 0;
static bool IsBreakpointSet (const char* BPName, unsigned int hut_debug = 0)
{
   bool brk = FALSE;
   if ((hut_debug_code & hut_debug) || (RunTime.BreakpointActive(BPName)))
      brk = TRUE;
   return(brk);
}  

static void Breakpoint (const char* BPName)
{
    if (RunTime.BreakpointActive(BPName)) 
    {
        StringS UserStr = "At Breakpoint: ";
        UserStr += BPName;
        RunTime.Breakpoint(BPName, UserStr);
    }
}

// Use an MP FPGA feature to measure the approximate MP Sequencer clock period.
// 'iPin' should represent a single pin (only the first pin will be used).
static double getMPPeriod(utl_IPinML iPins, double simValue)
{
	char dlogMsg[128];
	int  readData, writeData;
	double seqPeriod;
	bool verbose = false;

	Core::HWContext &hwc(Core::TesterBusIf().getThreadInfo().getHWContext());
	Core::Register &reg(hwc.getRegister());
	const Core::Resource rsrc(iPins.GetFilteredTesterBusResource());
	using namespace LTXC::PHX_MP1::SEG1::PAT;

	// Defines a window of time in which to allow the FPGA counter to count in
	// # of 100MHz clocks (10 nsec per tick).
	int count_window = 0x1FFF;  // count=8191 decimal (82us)

	// Get test mode
	bool simMode = LTXC::Core::TesterBusIf().isSimMode();

	for (Core::SlotRsrcIter sItr(rsrc); !sItr.atEnd(); ++sItr) {
		int slot = sItr.getSlotId();
		Core::HWContext::ResourcePusher pushit(hwc, *sItr);
		reg.setResource(hwc.getResource());
		// Program the window open time
		const int regAddr = SEQ_CLK_CSR;
		writeData = SEQ_CLK_CSR_WINDOW_WE | (count_window<<1);
		reg.write(regAddr, writeData);
		if (verbose) {
				snprintf(dlogMsg, sizeof(dlogMsg), "Slot %d: reg 0x%04X, write = "
								"0x%08X", slot, regAddr, writeData);
				cout << dlogMsg << endl;
		}

		// Start to count the number of Sequencer CLK cycles
		writeData = SEQ_CLK_CSR_CNT_EN;
		reg.write(regAddr, writeData);
		if (verbose) {
				snprintf(dlogMsg, sizeof(dlogMsg), "Slot %d: reg 0x%04X, write = "
								"0x%08X", slot, regAddr, writeData);
				cout << dlogMsg << endl;
		}

		// Delay to allow counter to finish
		TIME.Wait(1000e-6);

		// Read the number of cycles counted in the open window
		readData = reg.read(regAddr);
		if (verbose) {
				snprintf(dlogMsg, sizeof(dlogMsg), "Slot %d: reg 0x%04X, read  = "
								"0x%08X", slot, regAddr, readData);
				cout << dlogMsg << endl;
		}

		// Measure the sequencer clk frequency
		if (simMode) {
				seqPeriod = simValue;
		} else {
				int count_readback = ((readData & SEQ_CLK_CSR_CNT_RB) >> 15) & 0x7FFF;
				double windowTime = static_cast<double>(count_window) / 100.0;  // usec
				seqPeriod = (windowTime * 1000.0) / static_cast<double>(count_readback);    //nsec
				seqPeriod = seqPeriod / 1.0e+9;    // seconds

				if (verbose) {
						snprintf(dlogMsg, sizeof(dlogMsg), "Slot %d: count_readback=0x%08X, "
										"windowTime=%fus, seqPeriod=%fns", slot,
										count_readback, windowTime, seqPeriod);
						cout << dlogMsg << endl;
				}
		}
		cout << "Measured sequencer period for slot " << slot << " = "
		     << seqPeriod << " seconds." << endl;
	}  // for sItr

	// return the period for the last slot visited.
	return seqPeriod;
}

// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0))); // no load board
}

TEST(Period)
{
	std::cout << "Testing Periods ..." << std::endl;

	PinML pins("ALL_MP1");
	//PinML pins("Slot19Pins");

//---------------------------------


	// 533 MHz <= DUT Period <= 1066 MHz
	// Test various periods at min, max and in between.  Also test for some
	// large period changes:  make sure the driver ramps the DDS frequency
	// correctly when requesting large period changes.  And, test for
	// high-resolution periods, too.
	int i=-1;
	double periods[] = {
		1.875e-09,    // 533 MHz  (moon period 1020)
		1.8701171875e-9,
		1.865234375e-09,
		1.500e-09,    // a non-exact period selection (not one of the 193 official periods)
		1.499023438e-09,     // 667 MHz
		1.55e-09,     // 645 MHz
		1.25e-09,     // 800 MHz
#if 0
		// SPR 157142:  Disable testing of all periods above 800 MHz (period <
		// 1.25e-9 nsec) 
		0.9375e-09,   // 1066 MHz  (moon period 1020)
		0.9423828125e-9,
		0.9472265625e-9,
#endif
		1.25e-09,     // 800 MHz
		1.55e-09,     // 645 MHz
		1.499023438e-09,     // 667 MHz
		1.875e-09,    // 533 MHz
#if 0
		1.2353515625e-9,    // medium moon period (5060)
#endif
		1.8701171875e-9     // large moon period (7660)
	};
	const unsigned NUM_PERIODS = sizeof(periods) / sizeof(periods[0]);



	for (unsigned int i = 0; i < NUM_PERIODS; i++)
	{
		cout << "Setting DUT period to " << periods[i] << " seconds "
			<< " (Sequencer period = " << periods[i]*8.0 << " seconds)."
			<< endl;
		Cosmos::CpuTickTime start;
		// Call SetPeriod several times in a loop, in order to attenuate the
		// influence of the measurement itself on the elapsed time value.  This
		// also helps to get DDS ramping time out of the picture (ramping is not
		// used when old period = new period).
		unsigned const NLOOPS = 10;
		for (unsigned j=0; j<NLOOPS; j++) {
			UTL_DIGITALDIAG::instance()->SetPeriod(pins, 1, periods[i]);
			//TIME.Wait(10E-6);  // 10 usec
		}
		Cosmos::CpuTickTime stop;
		double delta(stop.time(start));
		cout << "    Elapsed time = " << Cosmos::SecondsValue(delta/(NLOOPS*1.0)) << endl;

		utl_IPinML iPins(UTL_GetInternalPinML(pins));  // convert PinML to utl_IPinML
		// Display measured period for all boards, and check the value for the
		// last board tested.
		double actual_per = getMPPeriod(iPins, 8*periods[i]);
		// Tolerance is 100 psec.  Note that the FPGA counter is clocked at 10
		// nsec, so we are relying on averaging of many samples to get an
		// "accurate" period value.
		double tolerance = 100e-12;
		CHECK_CLOSE((periods[i]), (actual_per/8.0), tolerance);


		if (IsBreakpointSet("Period: SetPeriod") ) {
			 cout << "Breakpoint for period " << periods[i] << endl;
		}
		Breakpoint("Period: SetPeriod");
	}  // for i
	cout << endl;

}

