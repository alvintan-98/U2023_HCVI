// | ------------------------------------------------------------------------ |
// |	StepTech Inc.
// |
// |	StepTech CONFIDENTIAL INFORMATION
// |
// |	Any unauthorized use, reproduction, or transfer of this
// |	Source Code is strictly prohibited.
// |
// |	(C) 2001 StepTech Inc.
// |
// | Checker Name : DPCChecker for Dynamic Digital Pin Card (956-0193-00)
// |
// | Software Module Name  :	DPCPinDrivetest.cpp
// |	Called by:				CheckDPC.cpp
// |
// | Software Modules Used :	DPC_svm_lvm_pattern_test.ds
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (956-0194-00)
// |							Dynamic Digital Pin Card  (956-0193-00)
// |
// | Authors:		David L. Boudreau
// |
// | Description:	This module verifies the pin drivers on all channels.
// |
// |				The test sets driver voltage levels and measures each channels 
// |				output with the PMU 
// |
// |				The test is performed as a 6 step process as follows:
// |					Test for data low
// |					 1) Verify the pin driver with
// |							Vil = 0.0,
// |							Vih = 0.4;
// |					 2) Verify the pin driver with
// |							Vil = 0.0,
// |							Vih = 2.4;
// |					 3) Verify the pin driver with
// |							Vil = 0.0,
// |							Vih = 5.0;
// |					Test for data high
// |					 1) Verify the pin driver with
// |							Vil = 0.4,
// |							Vih = 6.0;
// |					 2) Verify the pin driver with
// |							Vil = 2.4,
// |							Vih = 6.0;
// |					 3) Verify the pin driver with
// |							Vil = 5.0,
// |							Vih = 6.0;
// |
// | ------------------------------------------------------------------------ |
// | Revision History
// | 02_Aug-2001    DL.B  Released
// | ------------------------------------------------------------------------ |

#include "MSVSDefs.h"
#include "StdAfx.h"

#include "TestExecApi.h"
#include "DPCChecker.h"
#include "DpcExtern.h"

#ifndef WIN32
#include "TraceMessage.h"
#include "DLog.h"
#endif

// Local Utility programs

bool pin_driver_verify (int slot, double pin_vil, double pin_vih, DDP_PIN_VALUE pin_data);
bool analog_verify (double measured[], double expected, double guardband);
void dd_init(void);
void DPCPinDrivetestCleanUp (void);

 /////////////////////////////////////////////////////////////////////////////
 //  
 // The pin driver test utilizes the PMU to force current while measuring 
 // the pin driver voltage levels.	Three (3) driver Vih levels will be 
 // tested at 0.4v, 2.4v, and 5.0v while holding Vol at 0.0v.  
 // Three (3) Vil levels will be tested at 0.4v, 2.4v, and 5.0v while holding 
 // Vih at 6.0v.  

int DPCPinDrivetest (int slot, int dlogNumber)
{
 bool		test_failed = false;
 char		buff[128],
			test_name_buff[128],
			slot_num_buff[32];
 double 	pin_vil,
			pin_vih;
 DDP_PIN_VALUE	pin_data;

	sprintf (buff,"DPC Pin Driver Test ...");
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

	if (tester->GetModeVarBool (SKIP_PIN_DRIVE_TEST)) {
		sprintf (buff,"...DPC Pin Driver Test in SLOT %d SKIPPED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
		return TEST_SKIPPED;
	} // tester->GetModeVarBool

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "DPC Pin Driver Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

	// Load the svm_lvm_pattern_test micro-code
		sprintf(buff, GetFilePath(SVM_LVM_PATTERN_NAME));
		ddp->PatternLoad (buff, DDP_PATTERN_LOAD_SVM);
		ddp->PatternCurrent(buff);

	ddp->ClearRelays();
	ddp->SetPatternPinControl (OUTPUTS, DDP_DRIVER_OFF);
	ddp->SetPatternPinControl (OUTPUTS, DDP_DATA_LOW);
	ddp->SetPatternPinControl (OUTPUTS, DDP_LOAD_OFF);

	// Init the dynamic digital system
		dd_init();
	// Test driver Vih @ 0.4v
		pin_vil = 0.0;
		pin_vih = 0.4;
		pin_data = DDP_DATA_HIGH;
		if (!pin_driver_verify (slot, pin_vil, pin_vih, pin_data))
			test_failed = true;
	// Test driver Vih @ 2.4v
		pin_vil = 0.0;
		pin_vih = 2.4;
		pin_data = DDP_DATA_HIGH;
		if (!pin_driver_verify (slot, pin_vil, pin_vih, pin_data))
			test_failed = true;
	// Test driver Vih @ 5.0v
		pin_vil = 0.0;
		pin_vih = 5.0;
		pin_data = DDP_DATA_HIGH;
		if (!pin_driver_verify (slot, pin_vil, pin_vih, pin_data))
			test_failed = true;
	// Test driver Vil @ 0.4v
		pin_vil = 0.4;
		pin_vih = 6.0;
		pin_data = DDP_DATA_LOW;
		if (!pin_driver_verify (slot, pin_vil, pin_vih, pin_data))
			test_failed = true;
	// Test driver Vil @ 2.4v
		pin_vil = 2.4;
		pin_vih = 6.0;
		pin_data = DDP_DATA_LOW;
		if (!pin_driver_verify (slot, pin_vil, pin_vih, pin_data))
			test_failed = true;
	// Test driver Vil @ 5.0v
		pin_vil = 5.0;
		pin_vih = 6.0;
		pin_data = DDP_DATA_LOW;
		if (!pin_driver_verify (slot, pin_vil, pin_vih, pin_data))
			test_failed = true;

	DPCPinDrivetestCleanUp();

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"...DPC Pin Driver Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_ERROR);
	} // if test_failed
	else {
		sprintf (buff,"...DPC Pin Driver Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "DPC Pin Driver Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

	return !test_failed;
} // DPCPinDrivetest

// Local Utility programs

bool pin_driver_verify (int slot, double pin_vil, double pin_vih, DDP_PIN_VALUE pin_data)
{
 bool		test_failed 	= false;
 char		channel_name[32] = "0";
 char		buff[128],
			test_name_buff[128],
			slot_num_buff[32];
 int		i,
			number_errors = 0;
 double 	measured[1],
//			measure0[1],
			expected;
 double 	guardband		= 0.125;		// 125mv
	

	// Set drive reference voltages, drive high, and init expected data and guardband
		ddp->SetRef (INPUTS, DDP_VIL, pin_vil);
		ddp->SetRef (INPUTS, DDP_VIH, pin_vih);
		ddp->SetUserPinControl (INPUTS, pin_data);
		ddp->SetUserPinControl (INPUTS, DDP_DRIVER_ON);
		ddp->SetUserPinControl (INPUTS, DDP_LOAD_OFF);

	ddp->ClearRelays(); 
	WaitmSec(3);
	if (pin_data == DDP_DATA_HIGH)
		expected = pin_vih;
	else
		expected = pin_vil;

	// Connect the PMU
		// Don't hot switch the PMU
			ddp->PMUSetMeasureV (OUTPUTS, DDP_I_RANGE_10UA, 0); 	// force 0uA on a channel
		ddp->OnePinRelay (OUTPUTS, 1, DDP_PMU_CONNECT, DDP_RELAY_CLOSE);

	// begin the measurement process
		for (i=16; i >= 1; i--) {
			// close the driver relay to the bus and make the measurement
				ddp->OnePinRelay (ALLPINS, i, DDP_DRIVER_CONNECT, DDP_RELAY_CLOSE);
				ddp->OnePinRelay (ALLPINS, i, DDP_BUS_CONNECT, DDP_RELAY_CLOSE);
				WaitmSec(3);
				ddp->PMUSetMeasureV (OUTPUTS, DDP_I_RANGE_10UA, 0); 	// force 0uA on a channel
				WaitmSec(10);											// Wait for PMU to settle
			sprintf(channel_name, "%d", 17-i);
//			ddp->PMUMeasure (channel_name, measure0);					// I have seen some ADC's 1st measurement bit 8 = 1 when it should have = 0.
			ddp->PMUMeasure (channel_name, measured);					// remove the first measurement and keep the second

			if (analog_verify (measured, expected, guardband)) {
				tester->SetFailed();
				test_failed = true;
				sprintf (buff,"  DPC Pin Driver Channel %d w/ Vil = %.2fv Vih = %.2fv FAILED", (16-i), pin_vil, pin_vih);
				ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
				sprintf (buff,"    Expected = %.2fv Measured = %.2fv Guardband = +/-%.2fv", expected, measured[0], (guardband));
				ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
				number_errors++;
				if ((tester->GetModeVarBool (STOP_ON_ERROR)) || (number_errors >= gMaxErrors)) {
					sprintf (buff,"  DPC Pin Driver Test ABORTED Early");
					ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
					// Disconnect the PMU and don't hot switch it
						ddp->PMUSetMeasureV (OUTPUTS, DDP_I_RANGE_10UA, 0); 	// force 0uA on a channel
						ddp->OnePinRelay (ALLPINS, i, DDP_DRIVER_CONNECT, DDP_RELAY_OPEN);
						ddp->OnePinRelay (ALLPINS, i, DDP_BUS_CONNECT, DDP_RELAY_OPEN);
					break;
				} // if tester
			}	// if analog_verify
			// Don't hot switch the PMU
				ddp->PMUSetMeasureV (OUTPUTS, DDP_I_RANGE_10UA, 0); 	// force 0uA on a channel
				ddp->OnePinRelay (ALLPINS, i, DDP_DRIVER_CONNECT, DDP_RELAY_OPEN);
				ddp->OnePinRelay (ALLPINS, i, DDP_BUS_CONNECT, DDP_RELAY_OPEN);

			// create dlog test name, comment, and dlog
				sprintf (test_name_buff, "  DPC Pin Driver Channel %d w/ Vil = %.2fv Vih = %.2fv", (16-i), pin_vil, pin_vih);
				sprintf (slot_num_buff, "DPC in SLOT %d", slot);
				tester->DLog(AUTONUM, test_name_buff, measured[0], (expected-guardband), (expected+guardband), U_V, slot_num_buff);
		} // for i

	return !test_failed;
} // pin_driver_verify

// Verify analog value with guardband
bool analog_verify (double measured[], double expected, double guardband)
{
	if ((measured[0] <= (expected+guardband)) & (measured[0] >= (expected-guardband)))
		return false;
	else
		return true;
} // analog_verify

void DPCPinDrivetestCleanUp (void)
{
 char	buff[128];

	// Clean up
		ddp->ForceIdle();
		ddp->ClearFails(); 
		ddp->ClearAFR (ALLPINS);
		ddp->ClearRelays();
		// Disconnect the PMU
			ddp->PMUSetMeasureV (OUTPUTS, DDP_I_RANGE_10UA, 0); 	// force 0uA on a channel
			ddp->OnePinRelay (OUTPUTS, 1, DDP_PMU_CONNECT, DDP_RELAY_OPEN);
		ddp->SetPatternPinControl (OUTPUTS, DDP_DRIVER_OFF);
		ddp->SetPatternPinControl (OUTPUTS, DDP_DATA_LOW);
		ddp->SetPatternPinControl (OUTPUTS, DDP_LOAD_OFF);
		sprintf(buff, GetFilePath(SVM_LVM_PATTERN_NAME));
		ddp->PatternUnLoad (buff);
} // DPCPinDrivetestCleanUp