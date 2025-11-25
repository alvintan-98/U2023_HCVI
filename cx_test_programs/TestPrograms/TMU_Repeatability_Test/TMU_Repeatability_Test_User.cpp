#include "MSVSDefs.h"
#include "StdAfx.h"

#include "TestExecApi.h"
#include "TMU_Repeatability_Test.h"

#ifndef WIN32
#include "TraceMessage.h"
#include "DLog.h"
#endif
// Local Utilities

void dd_init (void)
{
	ddp->Reset();
	ddp->TMUResetTMU();
	ddp->ForceIdle();
	// Set up the levels, delays and formats
		delay_func_setup(); 				// set the clocks and delays
		level_func_setup(); 				// set the drive, compare, load levels
		ddp->Format (ALLPINS, DDP_NRZ); 	// set non-return to zero format
	// Disable keepalive
		ddp->KeepAliveTset (TSET1); 		// Assign keep alive tset = 1
		ddp->KeepAliveDisable(ALLPINS); 	// Disable keep alive
		ddp->KeepAlive (ALLPINS, DDP_P);	// Set keepalive/idle data to previous


	ddp->ClearRelays(); 					// Open all relays
	ddp->ClearFails();						// Clear all failures
	ddp->ClearUserPinControl (ALLPINS);
} // dd_init


void delay_func_setup (void)
{

	// The period and edge delays are programmed as shown below:
	//
	//				   T0							 T0	
	//				   |  |  |	|  |  |  |	|  |  |  | 
	//
	// Tset1 Drive Period  
	// Driver_En   ____|~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|_________
	// Drive_Data  _______|~~~~~~~~~~~~~~|_____________________
	// Compare_Window ____|~|_________________________________
	//

	// Set up the clocks 
		ddp->C0Clock (TSET1, 5);			  // Set C0 = 5 mclk periods(10nS)
		ddp->T0Clock (TSET1, 2);			  // Set T0 = 2 c0clk periods
		ddp->ClockSelect (ALLPINS, DDP_T0);   // Set allpins at T0 rate

	// Drive Enable Window:
		ddp->Delays (ALLPINS, TSET1, DDP_HIZ, 0.0, 100.0*1e-9, true);
	// Drive Data Window:
		ddp->Delays (ALLPINS, TSET1, DDP_DRIVE, 10.0*1e-9, 60.0*1e-9, true);
	// Compare Window:
		ddp->Delays (ALLPINS, TSET1, DDP_COMPARE, 10.0*1e-9, 15.0*1e-9, true);

} // delay_func_setup



void level_func_setup (void)
{
	// Set drive and compare reference voltages
		ddp->SetRef (ALLPINS, DDP_VIL, 0.0, true);	// driver low level
		ddp->SetRef (ALLPINS, DDP_VIH, 4.0, true);	// driver high level
		ddp->SetRef (ALLPINS, DDP_VOL, 1.0, true);	// comparator low level
		ddp->SetRef (ALLPINS, DDP_VOH, 3.0, true);	// comparator high level

	// Set sink, source, and commutate reference levels
		ddp->SetRef (ALLPINS, DDP_IOL, 4e-3, true);	// 4mA sink current
		ddp->SetRef (ALLPINS, DDP_IOH, 4e-3, true);	// 4mA source current
		ddp->SetRef (ALLPINS, DDP_VC,  2.0, true);	// 2.0 commutate voltage

	// Set slew reference levels
		ddp->SetRef (ALLPINS, DDP_VS,3.5, true);
} // level_func_setup



int DPCThermtest (int slot, int dlogNumber)
{
 bool		test_failed = false;
 char		buff[128],
			test_name_buff[128],
			slot_num_buff[32];
 double 	temperature,
			min_temp_value = 1.0,
			max_temp_value = 100.0;

	sprintf (buff,"DPC Thermometer Test ...");
	TraceMessage (buff, MESSAGE_TYPE_INFO);
	temperature = ddp->ReadTemperature(slot);
	if ((temperature < min_temp_value) || (temperature > max_temp_value)) {
		test_failed = true;
		tester->SetFailed();
		sprintf (buff,"  DPC Temperature in slot %d FAILED", slot);
		TraceMessage (buff, MESSAGE_TYPE_DEBUG);
		sprintf (buff,"    DPC Temperature at %4.1f Expected between 1C and 100C", temperature);
		TraceMessage (buff, MESSAGE_TYPE_DEBUG);
	} // if temperature
	else {
		sprintf (buff,"  DPC Temperature in slot %d = %.2f C ", slot, temperature);
		TraceMessage (buff, MESSAGE_TYPE_INFO);
	} // else temperature

	// create dlog test name and comment
		sprintf (test_name_buff, "DPC Thermometer Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"...DPC Thermometer Test in SLOT %d FAILED", slot);
		TraceMessage (buff, MESSAGE_TYPE_ERROR);
	} // if test_failed
	else {
		sprintf (buff,"...DPC Thermometer Test in SLOT %d PASSED", slot);
		TraceMessage (buff, MESSAGE_TYPE_INFO);
	} // else test_failed

	tester->DLog(dlogNumber, test_name_buff, temperature, min_temp_value, max_temp_value, U_deg_C, slot_num_buff);
	return !test_failed;
} // DPCThermtest
