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
// | 02-Aug-2001    DL.B  Released
// | 02-Jul-2002	DL.B  Restructured for TestScape Sequencing
// | ------------------------------------------------------------------------ |

#include "StdAfx.h"         // DPCChecker #includes

// Local Utility programs

BOOL pin_driver_verify (int slot, int testid_offset, double pin_vil, double pin_vih, DDP_PIN_VALUE pin_data);
void dd_init(void);
void DPCPinDrivetestCleanUp (void);

 /////////////////////////////////////////////////////////////////////////////
 //  
 // The pin driver test utilizes the PMU to force current while measuring 
 // the pin driver voltage levels.	Three (3) driver Vih levels will be 
 // tested at 0.4v, 2.4v, and 5.0v while holding Vol at 0.0v.  
 // Three (3) Vil levels will be tested at 0.4v, 2.4v, and 5.0v while holding 
 // Vih at 6.0v.  

CCV_STATE DPCPinDrivetest (int slot, int dlogNumber)
{
    tester->DLogTestTitle("dpc_ck: Pin Driver");
    
 CCV_STATE  test_status = CCV_PASSED;
 double 	pin_vil,
			pin_vih;
 DDP_PIN_VALUE	pin_data;

	// Load the svm_lvm_pattern_test micro-code
		const char *patPath = tester->GetFilePath(SVM_LVM_PATTERN_NAME);
		ddp->PatternLoad (patPath, DDP_PATTERN_LOAD_SVM);
		ddp->PatternCurrent(patPath);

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
		if (!pin_driver_verify (slot, abs(DPCCK_AUTONUM) * 1, pin_vil, pin_vih, pin_data))
			test_status = CCV_FAILED;
	// Test driver Vih @ 2.4v
		pin_vil = 0.0;
		pin_vih = 2.4;
		pin_data = DDP_DATA_HIGH;
		if (!pin_driver_verify (slot, abs(DPCCK_AUTONUM) * 2, pin_vil, pin_vih, pin_data))
			test_status = CCV_FAILED;
	// Test driver Vih @ 5.0v
		pin_vil = 0.0;
		pin_vih = 5.0;
		pin_data = DDP_DATA_HIGH;
		if (!pin_driver_verify (slot, abs(DPCCK_AUTONUM) * 3, pin_vil, pin_vih, pin_data))
			test_status = CCV_FAILED;
	// Test driver Vil @ 0.4v
		pin_vil = 0.4;
		pin_vih = 6.0;
		pin_data = DDP_DATA_LOW;
		if (!pin_driver_verify (slot, abs(DPCCK_AUTONUM) * 4, pin_vil, pin_vih, pin_data))
			test_status = CCV_FAILED;
	// Test driver Vil @ 2.4v
		pin_vil = 2.4;
		pin_vih = 6.0;
		pin_data = DDP_DATA_LOW;
		if (!pin_driver_verify (slot, abs(DPCCK_AUTONUM) * 5, pin_vil, pin_vih, pin_data))
			test_status = CCV_FAILED;
	// Test driver Vil @ 5.0v
		pin_vil = 5.0;
		pin_vih = 6.0;
		pin_data = DDP_DATA_LOW;
		if (!pin_driver_verify (slot, abs(DPCCK_AUTONUM) * 6, pin_vil, pin_vih, pin_data))
			test_status = CCV_FAILED;

	DPCPinDrivetestCleanUp();

	return test_status;
} // DPCPinDrivetest

// Local Utility programs

BOOL pin_driver_verify (int slot, int testid_offset, double pin_vil, double pin_vih, DDP_PIN_VALUE pin_data)
{
 char		channel_name[32] = "0";
 char		test_name_buff[128];
 BOOL       whole_test_passed = TRUE; // status for whole test
 int		number_errors = 0;
 double 	measured[1],
			measure0[1], // first measurement to ignore until Fixed whatever the issue is
			expected;
 double 	guardband		= 0.125;		// 125mv
	

    sprintf (test_name_buff, "DPC Pin Driver Test");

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
	ddp->PMUSetMeasureV (OUTPUTS, DDP_I_RANGE_10UA, 0); 	// force 0uA on PMU
	ddp->OnePinRelay (OUTPUTS, 1, DDP_PMU_CONNECT, DDP_RELAY_CLOSE);

	// begin the measurement process
	for (int channel=0; channel< 16; channel++)
	{
			// close the driver relay to the bus and make the measurement
            ddp->OnePinRelay (ALLPINS, (16 - channel), DDP_DRIVER_CONNECT, DDP_RELAY_CLOSE);
            ddp->OnePinRelay (ALLPINS, (16 - channel), DDP_BUS_CONNECT, DDP_RELAY_CLOSE);
            WaitmSec(3);
            ddp->PMUSetMeasureV (OUTPUTS, DDP_I_RANGE_10UA, 0); 	// force 0uA on a channel
            WaitmSec(10);											// Wait for PMU to settle
			sprintf(channel_name, "%d", channel+1);

            if (channel == 0)
			    ddp->PMUMeasure (channel_name, measure0);					// I have seen some ADC's 1st measurement bit 8 = 1 when it should have = 0.

			ddp->PMUMeasure (channel_name, measured);					// remove the first measurement and keep the second

            BOOL testPassed = tester->DLog(testid_offset, test_name_buff, measured[0], 
                           expected-guardband, expected+guardband, U_V, NULL, slot, channel+1);
			whole_test_passed &= testPassed;
            if ( !testPassed)
            {
                number_errors++;
                if (tester->GetModeVarBool (STOP_ON_ERROR) || (number_errors >= g_MaxErrors)) {
                    tester->DLogTestMessage(0, "DPC Pin Driver Test ABORTED Early");
                    // Disconnect the PMU and don't hot switch it
                    ddp->PMUSetMeasureV (OUTPUTS, DDP_I_RANGE_10UA, 0); 	// force 0uA on a channel
                    ddp->OnePinRelay (ALLPINS, (16 - channel), DDP_DRIVER_CONNECT, DDP_RELAY_OPEN);
                    ddp->OnePinRelay (ALLPINS, (16 - channel), DDP_BUS_CONNECT, DDP_RELAY_OPEN);
                    break;
                } // if tester
            }

			// Don't hot switch the PMU
            ddp->PMUSetMeasureV (OUTPUTS, DDP_I_RANGE_10UA, 0); 	// force 0uA on a channel
		ddp->OnePinRelay (ALLPINS, (16 - channel), DDP_DRIVER_CONNECT, DDP_RELAY_OPEN);
		ddp->OnePinRelay (ALLPINS, (16 - channel), DDP_BUS_CONNECT, DDP_RELAY_OPEN);

	} // for channel

	return whole_test_passed;
} // pin_driver_verify

void DPCPinDrivetestCleanUp (void)
{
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
		const char *patPath = tester->GetFilePath(SVM_LVM_PATTERN_NAME);
		ddp->PatternUnLoad (patPath);
} // DPCPinDrivetestCleanUp

