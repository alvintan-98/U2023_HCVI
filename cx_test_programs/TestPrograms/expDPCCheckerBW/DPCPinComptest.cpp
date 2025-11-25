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
// | Software Module Name  :	DPCPinComptest.cpp
// |	Called by:				CheckDPC.cpp
// |
// | Software Modules Used :	DPC_svm_lvm_pattern_test.ds
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (956-0194-00)
// |							Dynamic Digital Pin Card  (956-0193-00)
// |
// | Authors:		David L. Boudreau
// |
// | Description:	This module verifies the dual pin comparators on all channels.
// |
// |				The test sets comparator voltage levels and sources either slightly higher 
// |				or lower voltages with the PMU depending on a data high or data low test.
// |				The CPU then reads and verifies the output of the dual level comparators on all channels.
// |
// |				The test is performed as a 6 step process as follows:
// |				For (data low to data high)
// |					 1) Verify the dual comparator with
// |							Vol = 0.8,
// |							Voh = 2.0;
// |					 2) Verify the dual comparator with
// |							Vol = 1.5,
// |							Voh = 3.0;
// |					 3) Verify the dual comparator with
// |							Vol = 2.5,
// |							Voh = 5.0;
// |				} for data low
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

// Local Utilities
	bool pin_comparator_verify (int slot, float pin_vol, float pin_voh, float pin_vc, int pin_data);
	void DPCPinComptestCleanUp (int slot);

 /////////////////////////////////////////////////////////////////////////////
 // The pin comparator test will use the PMU to force voltage while reading the 
 // comparator outputs thru the use of cpu registers.  Both the high and low 
 // level comparators will be tested with Vol = 0.8v, Voh = 2.0v; 
 // Vol = 1.5v, Voh = 3.0v; Vol = 2.5v, Voh = 5.0v. 
 /////////////////////////////////////////////////////////////////////////////

int DPCPinComptest (int slot, int dlogNumber)
{
 bool		test_failed = false;
 char		buff[128],
			test_name_buff[128],
			slot_num_buff[32];
 int		pin_data;
 double 	pin_vol,
			pin_voh,
			pin_vc;

	sprintf (buff,"DPC Pin Comp Test ...");
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

	if (tester->GetModeVarBool (SKIP_PIN_COMP_TEST)) {
		sprintf (buff,"...DPC Pin_Comp Test in SLOT %d SKIPPED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
		return TEST_SKIPPED;
	} // tester->GetModeVarBool

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "DPC Pin Comp Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

	// Load the svm_lvm_pattern_test micro-code
		sprintf(buff, GetFilePath(SVM_LVM_PATTERN_NAME));
		ddp->PatternLoad (buff, DDP_PATTERN_LOAD_SVM);
		ddp->PatternCurrent(buff);

	// Init the dynamic digital system
		dd_init();

	for (pin_data = DDP_DATA_LOW; pin_data <= DDP_DATA_HIGH; pin_data++) {
		// Test comparator Voh @ 2.0v when pin_data = DDP_DATA_HIGH
		// Test comparator Vol @ 0.8v when pin_data = DDP_DATA_LOW
			pin_vol = 0.8;
			pin_voh = 2.0;
			pin_vc	= (pin_voh-pin_vol)/2 + pin_vol;
			if (!pin_comparator_verify (slot, pin_vol, pin_voh, pin_vc, pin_data))
				test_failed = true;
		// Test comparator Voh @ 3.0v when pin_data = DDP_DATA_HIGH
		// Test comparator Vol @ 1.5v when pin_data = DDP_DATA_LOW
			pin_vol = 1.5;
			pin_voh = 3.0;
			pin_vc	= (pin_voh-pin_vol)/2 + pin_vol;
			if (!pin_comparator_verify (slot, pin_vol, pin_voh, pin_vc, pin_data))
				test_failed = true;
		// Test comparator Voh @ 5.0v when pin_data = DDP_DATA_HIGH
		// Test comparator Vol @ 2.5v when pin_data = DDP_DATA_LOW
			pin_vol = 2.5;
			pin_voh = 5.0;
			pin_vc	= (pin_voh-pin_vol)/2 + pin_vol;
			if (!pin_comparator_verify (slot, pin_vol, pin_voh, pin_vc, pin_data))
				test_failed = true;
	} // for pin_data

	DPCPinComptestCleanUp (slot);

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"...DPC Pin Comp Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_ERROR);
	} // if test_failed
	else {
		sprintf (buff,"...DPC Pin Comp Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff,MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "DPC Pin Comp Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

	return !test_failed;
} // DPCPinComptest

bool pin_comparator_verify (int slot, float pin_vol, float pin_voh, float pin_vc, int pin_data)
{
 bool			test_failed 	= false;
 char			buff[128],
				test_name_buff[128],
				slot_num_buff[32];
 char			channel_name[2] = "0";		// 0 ascii = 48 decimal
 unsigned int	low_comp,high_comp;
 int			i;
 double 		forcev;
 double 		guardband		= 0.10; 	// 10% error is OK for checkers
 DDP_PIN_VALUE	pin;

	// Set comparator reference voltages
		ddp->SetRef (OUTPUTS, DDP_VOL, pin_vol);
		ddp->SetRef (OUTPUTS, DDP_VOH, pin_voh);
		ddp->SetRef (OUTPUTS, DDP_VC, pin_vc);
		ddp->SetUserPinControl (OUTPUTS, DDP_DRIVER_OFF);

	// Don't hot switch the PMU
		ddp->PMUSetMeasureI (OUTPUTS, DDP_I_RANGE_40MA, 0);
		ddp->ClearRelays(); 
		WaitmSec(3);
		
	// Assign the force voltage
		pin = (const DDP_PIN_VALUE) pin_data;
		if (pin ==	DDP_DATA_HIGH)
			forcev = pin_voh+(pin_voh*guardband);	// force V higher than voh
		else
			forcev = pin_vol-(pin_vol*guardband);	// force V lower than vol

	// Connect all 16 drivers to the PMU bus
		for (i=16; i >= 1; i--) {
			// close the driver relays to the bus
			ddp->OnePinRelay (OUTPUTS, i, DDP_DRIVER_CONNECT, DDP_RELAY_CLOSE);
			ddp->OnePinRelay (OUTPUTS, i, DDP_BUS_CONNECT, DDP_RELAY_CLOSE);
		} // for i
		WaitmSec(3);

	// Connect the PMU
		ddp->OnePinRelay (OUTPUTS, 1, DDP_PMU_CONNECT, DDP_RELAY_CLOSE);
		WaitmSec(3);		// Wait for relay to settle before applying voltage
		ddp->PMUSetMeasureI (OUTPUTS, DDP_I_RANGE_40MA, forcev);
		WaitmSec(3);		// Wait for PMU to settle

	// Read the low and high comparator outputs and verify.
		low_comp	= GETREG ( dpc, slot, DPC_PE_COMPARATOR_LO); 
		high_comp	= GETREG ( dpc, slot, DPC_PE_COMPARATOR_HI); 
		switch (pin) 
		{
		case DDP_DATA_HIGH:
			// check for all 1's in high comparator and all 0's in low comparator 
			if ((high_comp != 0xFFFF) || (low_comp != 0x0000)) {
				// got an error
				tester->SetFailed();
				test_failed  = true;
				sprintf (buff,"    DPC Pin Comp with Vol = %.2fv Voh = %.2fv Verifying = %.2fv Failed ", pin_vol, pin_voh, forcev);
				ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
				sprintf (buff,"        Expected low comparator  = 0x0000 Read low comparator  = 0x%.4X", low_comp);
				ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
				sprintf (buff,"        Expected high comparator = 0xFFFF Read high comparator = 0x%.4X", high_comp);
				ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
			} // if high_comp
			break;
		case DDP_DATA_LOW:
			// check for all 0's in high comparator and all 1's in low comparator
			if ((high_comp != 0x0000) || (low_comp != 0xFFFF)) {
				// got an error
				tester->SetFailed();
				test_failed  = true;
				sprintf (buff,"    DPC Pin Comp with Vol = %.2fv Voh = %.2fv Verifying = %.2fv Failed ", pin_vol, pin_voh, forcev);
				ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
				sprintf (buff,"        Expected low comparator  = 0xFFFF Read low comparator  = 0x%.4X", low_comp);
				ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
				sprintf (buff,"        Expected high comparator = 0x0000 Read high comparator = 0x%.4X", high_comp);
				ShowTraceMessage (buff, MESSAGE_TYPE_DEBUG);
			} //if high_comp
			break;
		default:
		break;
	} // switch pin

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "  DPC Pin Comp with Vol = %.2fv Voh = %.2fv Verifying = %.2fv", pin_vol, pin_voh, forcev);
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

	// clean up
		ddp->PMUSetMeasureI (OUTPUTS, DDP_I_RANGE_40MA, 0);
		ddp->ClearRelays();
		WaitmSec(3);
	return (!test_failed);
} // pin_comparator_verify

void DPCPinComptestCleanUp (int slot)
{
 char	buff[128];

	// Clean up
		ddp->ForceIdle();
		ddp->ClearFails(); 
		ddp->ClearAFR (ALLPINS);
		ddp->ClearRelays(); 
		ddp->SetPatternPinControl (OUTPUTS, DDP_DRIVER_OFF);
		ddp->SetPatternPinControl (OUTPUTS, DDP_DATA_LOW);
		ddp->SetPatternPinControl (OUTPUTS, DDP_LOAD_OFF);
		ddp->PMUSetMeasureI (OUTPUTS, DDP_I_RANGE_40MA, 0);
		ddp->ClearRelays();
		sprintf(buff, GetFilePath(SVM_LVM_PATTERN_NAME));
		ddp->PatternUnLoad (buff);
} // DPCPinComptestCleanUp