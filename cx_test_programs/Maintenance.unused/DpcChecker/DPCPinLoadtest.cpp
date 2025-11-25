// | ------------------------------------------------------------------------ |
// |	StepTech Inc.
// |
// |	StepTech CONFIDENTIAL INFORMATION
// |
// |	Any unauthorized use, reproduction, or transfer of this
// |	Source Code is strictly prohibited.
// |
// |	(C) 2002 StepTech Inc.
// |
// | Checker Name : DPCChecker for Dynamic Digital Pin Card (956-0193-00)
// |
// | Software Module Name  :	DPCPinLoadtest.cpp
// |	Called by:				CheckDPC.cpp
// |
// | Software Modules Used :	DPC_svm_lvm_pattern_test.ds
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (956-0194-00)
// |							Dynamic Digital Pin Card  (956-0193-00)
// |
// | Authors:		David L. Boudreau
// |
// | Description:	This module verifies the pin loads on all channels.
// |
// |
// |				The test is performed as a 2 step process as follows:
// |					Test that communtate voltage VC can be set and measured by the PMU with the driver off
// |					 1) Verify VC @ 0.0v, 0.4v, 2.4v, & 6.0v
// |					Test Iol and Ioh @ 20ma with the PMU forcing voltage
// |					 1) Force 4.0v with PMU and measure source current of 20mA.
// |					 2) Force 0.0v with PMU and measure sink current of 20mA.
// | ------------------------------------------------------------------------ |
// | Revision History
// | 02-Jan-2001	DL.B  Created template  
// | 02-Jul-2002	DL.B  Restructured for TestScape Sequencing
// | ------------------------------------------------------------------------ |

#include "StdAfx.h"         // DPCChecker #includes

// Local Utilities
// return true = pass, false = fail

static bool pin_load_vc_verify (int slot, int testid_offset, double vc);
static bool pin_load_i_verify (int slot, int testid_offset, double expected_current, DDP_PMU_I_RANGE pmu_range, double force_voltage);
static bool analog_verify_current (char test_name_buff[], int slot, int channel, int testid_offset, double measured[], double expected, double guardband);


CCV_STATE DPCPinLoadtest (int slot, int dlogNumber)
{
    tester->DLogTestTitle("dpc_ck: Pin Load");
    
 BOOL               testPassed = TRUE;
 CCV_STATE          test_status = CCV_PASSED;
 int                vc_volt_mode,
					voltage_mode,
					current_pol,
                    testid_offset = 0;
 double 			vc,
					current,
					force_voltage;
 DDP_PMU_I_RANGE	pmu_range;

	// Load the pattern file
		const char *patPath = tester->GetFilePath(SVM_LVM_PATTERN_NAME);
		ddp->PatternLoad (patPath, DDP_PATTERN_LOAD_SVM);
		ddp->PatternCurrent(patPath);

	// init the DD System
		dd_init();

	// load the hram with F's and trigger it	
		hram_init (slot, 40);

	// Test Commutate Voltage
		ddp->SetUserPinControl (OUTPUTS, DDP_DATA_LOW);
		ddp->SetUserPinControl (OUTPUTS, DDP_DRIVER_OFF);
		ddp->SetUserPinControl (OUTPUTS, DDP_LOAD_ON);
		for (vc_volt_mode = 0; vc_volt_mode <= 3; vc_volt_mode++) {
			switch (vc_volt_mode) 
			{
				case 0:
					vc = 0.0;
					break;
				case 1:
					vc = 0.4;
					break;
				case 2:
					vc = 2.4;
					break;
				case 3:
				default:
					vc = 6.0;
					break;
				} // switch vc_volt_mode
			ddp->SetRef (OUTPUTS, DDP_VC, vc, CAL_DC_FLAG);
			tester->WaitmSec(2);

			if ( !pin_load_vc_verify (slot, ++testid_offset, vc))
				testPassed = FALSE;
		} // for vc_volt_mode

		// Clean up
			ddp->ClearRelays(); 
			ddp->ClearUserPinControl (OUTPUTS);

		if ( !testPassed) {
			test_status = CCV_FAILED;
		}

	// Test Source and Sink Current
		testPassed = TRUE;

		ddp->SetUserPinControl (OUTPUTS, DDP_DATA_LOW);
		ddp->SetUserPinControl (OUTPUTS, DDP_DRIVER_OFF);
		ddp->SetUserPinControl (OUTPUTS, DDP_LOAD_ON);

		ddp->SetRef (OUTPUTS, DDP_IOL, 0.0, CAL_DC_FLAG); //set Iol = 0.0a
		ddp->SetRef (OUTPUTS, DDP_IOH, 0.0, CAL_DC_FLAG); //set Ioh = 0.0a
		ddp->SetRef (OUTPUTS, DDP_VOL, 0.0, CAL_DC_FLAG); //set Vol = 0.0v
		ddp->SetRef (OUTPUTS, DDP_VOH, 4.0, CAL_DC_FLAG); //set Voh = 4.0v
		ddp->SetRef (OUTPUTS, DDP_VC,  2.0, CAL_DC_FLAG); //set Vc	= 2.0v
		tester->WaitmSec(2);

		// Connect the PMU to the bus
			ddp->PMUSetMeasureI (OUTPUTS, DDP_I_RANGE_1MA, 0);					// pmu force 0v
			ddp->OnePinRelay (OUTPUTS, 1, DDP_PMU_CONNECT, DDP_RELAY_CLOSE);

		// At low current levels the offset of the load bridge voltage can be as much as 100mV.
		// prior to calibration, this value dwarfs the actual currnet level and may even change the sign.
		// Due to this offset voltage at the load bridge, we are only testing one high current level.
		for (voltage_mode = 0; voltage_mode <= 1; voltage_mode++) {
			switch (voltage_mode) 
			{
				case 0:
					force_voltage = 4.0;
					current_pol = 1;
					break;
				case 1:
				default:
					force_voltage = 0.0;
					current_pol = -1;
					break;
			} // switch voltage_mode

			current = 20.0*1e-3;
			pmu_range = DDP_I_RANGE_40MA;

			ddp->SetRef (OUTPUTS, DDP_IOL, current, CAL_DC_FLAG); //set Iol
			ddp->SetRef (OUTPUTS, DDP_IOH, current, CAL_DC_FLAG); //set Ioh
			tester->WaitmSec(2);

			if ( !pin_load_i_verify (slot, ++testid_offset, current_pol*current, pmu_range, force_voltage))
				testPassed = FALSE;
		} // for voltage_mode

		if ( !testPassed) {
			test_status = CCV_FAILED;
		}

	// Clean up 
		ddp->ForceIdle();
		ddp->ClearFails();
		ddp->ClearAFR(ALLPINS);
		ddp->ClearRelays();
		ddp->ClearUserPinControl (OUTPUTS);
		patPath = tester->GetFilePath(SVM_LVM_PATTERN_NAME);
		ddp->PatternUnLoad (patPath);

	return test_status;
} // DPCPinLoadtest


// return true = pass, false = fail
bool pin_load_vc_verify (int slot, int testid_offset, double vc)
{
 char		channel_name[32] = "0";
 char		test_name_buff[128];
 BOOL       testPassed  = TRUE;
 int		number_errors = 0;
 double 	measured[1],
			expected;
 double 	guardband		= 0.125;		// 125mv
	

    sprintf(test_name_buff, "DPC Pin Load Test");
	// Connect the PMU
		// Don't hot switch the PMU
			ddp->PMUSetMeasureV (OUTPUTS, DDP_I_RANGE_10UA, 0); 	// force 0uA on a channel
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
			ddp->PMUMeasure (channel_name, measured);
			expected = vc;

            BOOL measPassed = tester->DLog(abs(DPCCK_AUTONUM) * testid_offset, test_name_buff, measured[0], 
                           expected-guardband, expected+guardband, U_V, NULL, slot, channel+1);
            testPassed &= measPassed;

            if ( !measPassed) {
                number_errors++;
                if ((tester->GetModeVarBool (STOP_ON_ERROR)) || (number_errors >= g_MaxErrors)) {
                    tester->DLogTestMessage(0, "DPC Pin Load Test ABORTED Early");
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

	return testPassed ? true : false;
} // pin_load_vc_verify

// return true = pass, false = fail
bool pin_load_i_verify (int slot, int testid_offset, double expected_current, DDP_PMU_I_RANGE pmu_range, double force_voltage)
{
    bool	test_passed = true;
    char	channel_name[32] = "0";
    char	test_name_buff[128];
    int		number_errors = 0;
    double 	measured_current[1];
    double 	guardband		= 15.0; // 15.0%


    // begin the measurement process
	for (int channel=0; channel< 16; channel++)
	{
        // close the driver relay to the bus and make the measurement
        ddp->OnePinRelay (ALLPINS, (16 - channel), DDP_DRIVER_CONNECT, DDP_RELAY_CLOSE);
        ddp->OnePinRelay (ALLPINS, (16 - channel), DDP_BUS_CONNECT, DDP_RELAY_CLOSE);
        WaitmSec(3);
        ddp->PMUSetMeasureI (OUTPUTS, pmu_range, force_voltage);	// force voltage on a channel
        WaitmSec(10);												// Wait for PMU to settle
        sprintf(channel_name, "%d", channel+1);
        ddp->PMUMeasure (channel_name, measured_current);				// remove the first measurement and keep the second
        // create dlog test name and comment
        sprintf (test_name_buff, "DPC Source/Sink Current with Force Voltage = %.2Gv", force_voltage);
        if ( !analog_verify_current (test_name_buff, slot, channel, testid_offset, measured_current, expected_current, guardband)) {
            test_passed = false;
            number_errors++;
            if ((tester->GetModeVarBool (STOP_ON_ERROR)) || (number_errors >= g_MaxErrors)) {
                tester->DLogTestMessage(0, "DPC Source/Sink Current Test ABORTED Early");
                // Discconnect the PMU and don't hot switch it
                ddp->PMUSetMeasureV (OUTPUTS, pmu_range, 0);		// force 0uA on a channel
                ddp->OnePinRelay (ALLPINS, (16 - channel), DDP_DRIVER_CONNECT, DDP_RELAY_OPEN);
                ddp->OnePinRelay (ALLPINS, (16 - channel), DDP_BUS_CONNECT, DDP_RELAY_OPEN);
                break;
            } // if tester
        } // if analog_verify
        // Don't hot switch the PMU
        ddp->PMUSetMeasureV (OUTPUTS, pmu_range, 0);		// force 0uA on a channel
        ddp->OnePinRelay (ALLPINS, (16 - channel), DDP_DRIVER_CONNECT, DDP_RELAY_OPEN);
        ddp->OnePinRelay (ALLPINS, (16 - channel), DDP_BUS_CONNECT, DDP_RELAY_OPEN);
    } // for channel
    return test_passed;
} // pin_load_ic_verify

// Verify analog value with guardband
// return true = pass, false = fail
bool analog_verify_current (char test_name_buff[], int slot, int channel, int testid_offset, double measured[], double expected, double guardband)
{
	double	expected_low_limit,
			expected_high_limit,
			expected_value,
			measured_value,
			dlog_measured_value,
			dlog_low_limit,
			dlog_high_limit;

	 BOOL           testPassed  = TRUE;

	expected_value = expected;
	measured_value = measured[0];
	dlog_measured_value = measured[0];
	dlog_low_limit	= expected - expected_value*guardband*0.01;
	dlog_high_limit = expected + expected_value*guardband*0.01;

	if (expected <= 0) {
		expected_value = -1*expected;	// change sign
		measured_value = -1*measured[0];
		dlog_low_limit	= expected + expected*guardband*0.01;
		dlog_high_limit = expected - expected*guardband*0.01;
	} // if expected
	expected_low_limit	= expected_value - expected_value*guardband*0.01;
	expected_high_limit = expected_value + expected_value*guardband*0.01;
	testPassed &= tester->DLog(abs(DPCCK_AUTONUM) * testid_offset, test_name_buff, dlog_measured_value, 
		dlog_low_limit, dlog_high_limit, U_mA, "Current Verify", slot, channel+1);

    return testPassed ? true : false;
} // analog_verify_current

