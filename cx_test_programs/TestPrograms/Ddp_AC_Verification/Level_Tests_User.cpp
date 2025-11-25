// | ------------------------------------------------------------------------ |
// |	StepTech Inc.
// |
// |	StepTech CONFIDENTIAL INFORMATION
// |
// |	Any unauthorized use, reproduction, or transfer of this
// |	Source Code is strictly prohibited.
// |
// |	(C) 2003 StepTech Inc.
// |
// | Test Program Name:			Ddp AC Verification Program for Dynamic Digital Subsystem
// |							Pin Card and Sequencer Card
// |
// | Software Module Name :		Level_Tests_User.cpp
// |	Called by:				Ddp_Drive_Edge_Placement.cpp
// |							Ddp_Compare_Edge_Placement.cpp
// |							Ddp_Drive_Inp_To_Cmp_Out_Acc.cpp
// |
// | Software Modules Used:		None
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (974-0217-00)
// |							Dynamic Digital Pin Card (974-0218-00)
// |							
// | Author:		John Gilday
// |				(except 'dd_init' and 'DPCThermtest' by Dave Boudreau
// |				 and 'Run_Burst' by ?)
// |
// | Description:	This module contains a library of user functions.
// |
// | ------------------------------------------------------------------------ |
// | Revision History
// | xx_May-2003    JG  Released
// | ------------------------------------------------------------------------ |

#include "MSVSDefs.h"
#include "StdAfx.h"

#include "TestExecApi.h"
#include "Ddp_AC_Verification.h"
#include "TDS510A.h"
#include <sys/timeb.h>

#ifndef WIN32
#include "TraceMessage.h"
#include "DLog.h"
#endif

// Local Utilities
StiDpcBoard*	dpcBoard;
unsigned int	g_verbose_mode;

int load_board_present (DUT_BOARD load_board)
{
	int				intStatus = 0;
	StiFlashHeader	dutHeader;
	const char *	serial_number;
	char			buff[128];

	if (load_board == DRIVE_PV) {
		// Install Drive PV Load Board
		tester->PromptBox("Install Drive PV Load Board(974-0272) at DUT Site.",PB_OK);
		// Check for Drive PV Load Board
		if (sba->ReadEEPromHeader  (0,dutHeader,INV_EEPROM_DUT_MAIN) != STISTATUS_OK) {
			tester->SetFailed();
			tester->DLog (0, "DUT board eeprom read error. ABORTING", "ABORTING");
			return TEST_ABORTED;
		}
		sba->ReadEEPromHeader  (0,dutHeader,INV_EEPROM_DUT_MAIN);
		// If Drive PV Load Board not detected
		if (strcmp("974-0272",dutHeader.GetPartNumber()) != 0) {
			intStatus = tester->PromptBox("Drive PV Load Board(974-0272) NOT FOUND, ABORTING",PB_OK);
			tester->SetFailed();
			tester->DLog (0, "Drive PV Load Board(974-0272) NOT FOUND, ABORTING", "ABORTING");
			return TEST_ABORTED;
		} // if strcmp
		serial_number	= dutHeader.GetSerialNumber();
		sprintf (buff, "S/N %s",serial_number);
		tester->DLog(0, "Drive PV Load Board", buff);
	} // if load_board

	if (load_board == AC_CAL_LOAD) {
		// Install AC Cal Load Board
		tester->PromptBox("Install AC Cal Load Board(974-0219) at DUT Site.",PB_OK);
		// Check for AC Cal Load Board
		if (sba->ReadEEPromHeader  (0,dutHeader,INV_EEPROM_DUT_MAIN) != STISTATUS_OK) {
			tester->SetFailed();
			tester->DLog (0, "DUT board eeprom read error. ABORTING", "ABORTING");
			return TEST_ABORTED;
		}
		// If AC Cal Load Board not detected
		if (strcmp("974-0219",dutHeader.GetPartNumber()) != 0) {
			intStatus = tester->PromptBox("AC Cal Load Board(974-0219) NOT FOUND, ABORTING",PB_OK);
			tester->SetFailed();
			tester->DLog (0, "AC Cal Load Board(974-0219) NOT FOUND, ABORTING", "ABORTING");
			return TEST_ABORTED;
		} // if strcmp
		serial_number	= dutHeader.GetSerialNumber();
		sprintf (buff, "S/N %s",serial_number);
		tester->DLog(0, "AC Cal Load Board", buff);
	} // if load_board

	if (load_board == CHAN_JMP) {
		// Install Channel Jumper Load Board
		tester->PromptBox("Install Chan JMP Load Board(974-0246) at DUT Site.",PB_OK);
		// Check for Channel Jumper Load Board
		if (sba->ReadEEPromHeader  (0,dutHeader,INV_EEPROM_DUT_MAIN) != STISTATUS_OK) {
			tester->SetFailed();
			tester->DLog (0, "DUT board eeprom read error. ABORTING", "ABORTING");
			return TEST_ABORTED;
		}
		// If Channel Jumper Load Board not detected
		if (strcmp("974-0246",dutHeader.GetPartNumber()) != 0) {
			intStatus = tester->PromptBox("Chan JMP Load Board(974-0246) NOT FOUND, ABORTING",PB_OK);
			tester->SetFailed();
			tester->DLog (0, "Chan JMP Load Board(974-0246) NOT FOUND, ABORTING", "ABORTING");
			return TEST_ABORTED;
		} // if strcmp
		serial_number = NULL;
		serial_number	= dutHeader.GetSerialNumber();
		sprintf (buff, "S/N %s",serial_number);
		tester->DLog(0, "Chan JMP Load Board", buff);
	} // if load_board

	return TEST_PASSED;

} // load_board_present

void dd_init (void)
{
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
		ddp->C0Clock (TSET1, 10);			  // Set C0 = 10 mclk periods
		ddp->T0Clock (TSET1, 1);			  // Set T0 = 1 c0clk periods
		ddp->A0Clock(10);
		ddp->A1Clock(10);
		ddp->SyncAllClocks();	// This prevents clock crosstalk at the DUT site.
		ddp->ClockSelect (ALLPINS, DDP_T0);   // Set allpins at T0 rate

	// Drive Enable Window:
		ddp->Delays (ALLPINS, TSET1, DDP_HIZ, 0.0, 1.0*1e-6, false);
	// Drive Data Window:
		ddp->Delays (ALLPINS, TSET1, DDP_DRIVE, 0.0, 50.0*1e-9, true);
	// Compare Window:
		ddp->Delays (ALLPINS, TSET1, DDP_COMPARE, 10.0*1e-9, 15.0*1e-9, true);

} // delay_func_setup



void level_func_setup (void)
{
	// Set drive and compare reference voltages
		ddp->SetRef (ALLPINS,  DDP_VIL, 0.0, true);	// driver low level
		ddp->SetRef (ALLPINS,  DDP_VIH, 2.4, true);	// driver high level
		ddp->SetRef (ALLPINS, DDP_VOL, 1.2, true);	// comparator low level
		ddp->SetRef (ALLPINS, DDP_VOH, 1.2, true);	// comparator high level

	// Set sink, source, and commutate reference levels
		ddp->SetRef (ALLPINS, DDP_IOL, 4e-3, true);	// 4mA sink current
		ddp->SetRef (ALLPINS, DDP_IOH, 4e-3, true);	// 4mA source current
		ddp->SetRef (ALLPINS, DDP_VC,  2.0, true);	// 2.0 commutate voltage

	// Set slew reference levels
		ddp->SetRef (ALLPINS, DDP_VS,4, true);
} // level_func_setup

/****************************************************************************
			cal_find_edges_Cmp

	Slide compare of selected channel 10ns coarse steps until #fails < 500 (1000/2)
		for CompHi, fails > 500 for CompLo.
	Back up delay 15ns, then slide ahead 250ps, up to +20ns.  This brackets
		the coarse search by 5ns on each side of the 10ns window.

	Return CAL_ERROR_VAL for any value with an error.

		NOTE: Based on 5 MHz T0 = 200ns period.
****************************************************************************/

BOOL cal_find_edges_Cmp (const short chan_0base, const char *strCmpPinList, double *CmpStartRise_location, double *CmpStartFall_location, double *CmpEndRise_location, double *CmpEndFall_location)
{

	char	pattern[16];
//	char	edge_type[16];
	double	search_start_location,
			edge_found_location;

	// initialize edge measurements to a failed value of -1.0
		*CmpStartRise_location = *CmpStartFall_location = *CmpEndRise_location = *CmpEndFall_location = ERROR_VAL;


	// Starting position for a compare window to search for it's start edge
	// using the SuperNode start edge as a test signal.
		search_start_location = 10.0*1e-9;

	//find CmpStartRise edge
		sprintf (pattern, "CompHiAll");
//		sprintf (edge_type, "CmpStartRise");
//		if (edge_find( SN_CMP_THRESH_LEVEL, chan_0base, DDP_VOH, DDP_CLKE, search_start_location, edge_type, pattern, strCmpPinList, &edge_found_location ) == FALSE)
			return FALSE;
		*CmpStartRise_location = edge_found_location;

	//find CmpStartFall edge
		sprintf (pattern, "CompLoAll");
//		sprintf (edge_type, "CmpStartFall");
//		if (edge_find( SN_CMP_THRESH_LEVEL, chan_0base, DDP_VOL, DDP_CLKEC, search_start_location, edge_type, pattern, strCmpPinList, &edge_found_location ) == FALSE)
			return FALSE;
		*CmpStartFall_location = edge_found_location;

	if (measure_cmp_end_edges) {
		// Starting position for a compare window to search for it's end edge
		// using the SuperNode start edge as a test signal.
			search_start_location = 25.0 * 1e-9;

		//find CmpEndRise edge
			sprintf (pattern, "CompLoAll");
//			sprintf (edge_type, "CmpEndRise");
//			if (edge_find( SN_CMP_THRESH_LEVEL, chan_0base, DDP_VOL, DDP_CLKE, search_start_location, edge_type, pattern, strCmpPinList, &edge_found_location ) == FALSE)
				return FALSE;
			*CmpEndRise_location = edge_found_location;

		//find CmpEndFall edge
			sprintf (pattern, "CompHiAll");
//			sprintf (edge_type, "CmpEndFall");
//			if (edge_find( SN_CMP_THRESH_LEVEL, chan_0base, DDP_VOH, DDP_CLKEC, search_start_location, edge_type, pattern, strCmpPinList, &edge_found_location ) == FALSE)
				return FALSE;
			*CmpEndFall_location = edge_found_location;
	} // if measure_cmp_end_edges

	return TRUE;
}	// cal_find_edges_Cmp

BOOL find_edge_transitions(unsigned short voltage_swing, unsigned short direction, unsigned int test_cycle, unsigned short format, CHANNEL* edge_Measure)
{

	char			partial_pattern_label[20],
					pattern_label[20],
					edge_type[16],
					strDrvPinList[50],
					strCmpPinList[50];
	unsigned short	format_edge_mask;
	unsigned long	num_valid_channels;
	int				valid_pin_index,
					valid_pin,
					number_mclk_periods;
	double			search_start_location,
					edge_found_location[MAX_CHAN / 2],
					percent_pulse_width,
					percent_format_start,
					drv_delay_start_edge,
					drv_delay_end_edge,
					cmp_thresh_level;
	DDP_REF			reference;
	DDP_FORMAT		format_type;
	AMPLITUDE		amplitude;

	ddp->SetRef (ALLPINS,  DDP_VIL, 0.0, true);	// driver low level
	switch (voltage_swing)
	{
		case _1V:
			ddp->SetRef (ALLPINS,  DDP_VIH, 1.0, true);	// driver high level
			amplitude = _1V;
			cmp_thresh_level = 0.25;
			break;
		case _3V:
			ddp->SetRef (ALLPINS,  DDP_VIH, 3.0, true);	// driver high level
//			ddp->SetRef (ALLPINS,  DDP_VIH, 2.4, true);	// driver high level
			amplitude = _3V;
			cmp_thresh_level = 0.75;
//			cmp_thresh_level = 0.60;
			break;
		case _5V:
			ddp->SetRef (ALLPINS,  DDP_VIH, 5.0, true);	// driver high level
			amplitude = _5V;
			cmp_thresh_level = 1.25;
			break;
	}

	ddp->SetUserPinControl( "Allpins", DDP_DATA_LOW );
	ddp->SetUserPinControl( "Allpins", DDP_DRIVER_ON );
	switch (direction)
	{
		case B_Group_drv_and_A_Group_cmp:
			strcpy(partial_pattern_label, "BtoA_");
			sprintf(strDrvPinList,"B_Group");
			sprintf(strCmpPinList, "A_Group");
			break;
		case A_Group_drv_and_B_Group_cmp:
			strcpy(partial_pattern_label, "AtoB_");
			sprintf(strDrvPinList,"A_Group");
			sprintf(strCmpPinList, "B_Group");
			break;
	}

	VPinList valid_pin_list = VPinList(strCmpPinList);
	num_valid_channels = valid_pin_list.Size();
	ddp->SetPatternPinControl( strDrvPinList, DDP_DATA_LOW );
	ddp->SetPatternPinControl( strDrvPinList, DDP_DRIVER_ON );
	ddp->SetUserPinControl( strCmpPinList, DDP_DATA_LOW );
	ddp->SetUserPinControl( strCmpPinList, DDP_DRIVER_ON );
	WaitmSec( 10 );

	number_mclk_periods = test_cycle + 3;
//	number_mclk_periods = 10;
//	number_mclk_periods = 12;
	// Set up the clocks 
	ddp->C0Clock (TSET1, number_mclk_periods);   // Set C0 = number of mclk periods
	ddp->T0Clock (TSET1, 1);	  // Set T0 = 1 c0clk periods

	if (format == manc_format)
		percent_pulse_width = 0.333;
	else
		percent_pulse_width = 0.5;

	if (test_cycle == 0)
		percent_pulse_width = 0.333;

	percent_format_start = 0.05;

	drv_delay_start_edge = (MCLOCK_PERIOD * number_mclk_periods * percent_format_start);
	drv_delay_end_edge = (drv_delay_start_edge + (MCLOCK_PERIOD * number_mclk_periods * percent_pulse_width));

//drv_delay_start_edge = DBLSTARTEDGE;
//drv_delay_end_edge = DBLENDEDGE;
//drv_delay_start_edge = 0.0*1e-9;
//drv_delay_end_edge = 50.0*1e-9;

	// Drive Data Window:
	ddp->Delays (ALLPINS, TSET1, DDP_DRIVE, drv_delay_start_edge, drv_delay_end_edge, true);

	switch (format)
		{
			case rtz_format:
				strcat(partial_pattern_label, "RZ_");
				format_type = DDP_RZ;
				format_edge_mask = (STARTRISE | ENDFALL);
				break;
			case rto_format:
				strcat(partial_pattern_label, "RO_");
				format_type = DDP_RO;
				format_edge_mask = (STARTFALL | ENDRISE);
				break;
			case manc_format:
				strcat(partial_pattern_label, "MANC_");
				format_type = DDP_MANC;
				format_edge_mask = (STARTRISE | STARTFALL | ENDRISE | ENDFALL);
				break;
			case nr_format:
				strcat(partial_pattern_label, "NRZ_");
				format_type = DDP_NRZ;
				format_edge_mask = (STARTRISE | STARTFALL);
				break;
		}

		if (format_edge_mask & STARTRISE)
		{
			strcpy(pattern_label, partial_pattern_label);
			strcat(pattern_label, "StartRise");
			search_start_location = drv_delay_start_edge + g_tester_path_delay;
			reference = DDP_VOH;
			strcpy(edge_type, "DrvStartRise");
			test_status = edge_find( valid_pin_list, num_valid_channels, cmp_thresh_level, reference, format_type, search_start_location, edge_type, pattern_label, strCmpPinList, edge_found_location);
			if (test_status == TEST_ABORTED){
				return TEST_ABORTED;
			} // if test_status
			for (valid_pin_index = 0; valid_pin_index < num_valid_channels; valid_pin_index++) {
				valid_pin = &(valid_pin_list.SetIndex((valid_pin_index + 1)));
				edge_Measure->channel[valid_pin - 1].voltage_swing[amplitude].testCycle[test_cycle].format[format].transition[startRise] = edge_found_location[valid_pin_index] - drv_delay_start_edge;
			}
		}
		if (format_edge_mask & STARTFALL)
		{
			strcpy(pattern_label, partial_pattern_label);
			strcat(pattern_label, "StartFall");
			search_start_location = drv_delay_start_edge + g_tester_path_delay;
			reference = DDP_VOL;
			strcpy(edge_type, "DrvStartFall");
			test_status = edge_find( valid_pin_list, num_valid_channels, cmp_thresh_level, reference, format_type, search_start_location, edge_type, pattern_label, strCmpPinList, edge_found_location);
			if (test_status == TEST_ABORTED){
				return TEST_ABORTED;
			} // if test_status
			for (valid_pin_index = 0; valid_pin_index < num_valid_channels; valid_pin_index++) {
				valid_pin = &(valid_pin_list.SetIndex((valid_pin_index + 1)));
				edge_Measure->channel[valid_pin - 1].voltage_swing[amplitude].testCycle[test_cycle].format[format].transition[startFall] = edge_found_location[valid_pin_index] - drv_delay_start_edge;
			}
		}
		if (format_edge_mask & ENDRISE)
		{
			strcpy(pattern_label, partial_pattern_label);
			strcat(pattern_label, "EndRise");
			search_start_location = drv_delay_end_edge + g_tester_path_delay;
			reference = DDP_VOH;
			strcpy(edge_type, "DrvEndRise");
			test_status = edge_find( valid_pin_list, num_valid_channels, cmp_thresh_level, reference, format_type, search_start_location, edge_type, pattern_label, strCmpPinList, edge_found_location);
			if (test_status == TEST_ABORTED){
				return TEST_ABORTED;
			} // if test_status
			for (valid_pin_index = 0; valid_pin_index < num_valid_channels; valid_pin_index++) {
				valid_pin = &(valid_pin_list.SetIndex((valid_pin_index + 1)));
				edge_Measure->channel[valid_pin - 1].voltage_swing[amplitude].testCycle[test_cycle].format[format].transition[endRise] = edge_found_location[valid_pin_index] - drv_delay_end_edge;
			}
		}
		if (format_edge_mask & ENDFALL)
		{
			strcpy(pattern_label, partial_pattern_label);
			strcat(pattern_label, "EndFall");
			search_start_location = drv_delay_end_edge + g_tester_path_delay;
			reference = DDP_VOL;
			strcpy(edge_type, "DrvEndFall");
			test_status = edge_find( valid_pin_list, num_valid_channels, cmp_thresh_level, reference, format_type, search_start_location, edge_type, pattern_label, strCmpPinList, edge_found_location);
			if (test_status == TEST_ABORTED){
				return TEST_ABORTED;
			} // if test_status
			for (valid_pin_index = 0; valid_pin_index < num_valid_channels; valid_pin_index++) {
				valid_pin = &(valid_pin_list.SetIndex((valid_pin_index + 1)));
				edge_Measure->channel[valid_pin - 1].voltage_swing[amplitude].testCycle[test_cycle].format[format].transition[endFall] = edge_found_location[valid_pin_index] - drv_delay_end_edge;
			}
		}

	return TRUE;
}	// find_edge_transitions

void getTesterPathDelay(void)
{
	double drv_path_delay;
	double cmp_path_delay;
	double calFactor;

	dpcBoard = (StiDpcBoard*) dpc->GetBoard(DPCSlotNum[0]);
	drv_path_delay = dpcBoard->GetCalibration()->GetPinDelay (0, DDP_DRIVE_START_RISE);
	for (int i = 0; i < 16*dpc_count; i++) {
		dpcBoard = (StiDpcBoard*) dpc->GetBoard(DPCSlotNum[i/16]);
		calFactor = dpcBoard->GetCalibration()->GetPinDelay (i%16, DDP_DRIVE_START_RISE);
		if (drv_path_delay < calFactor)
			drv_path_delay = calFactor;
		calFactor = dpcBoard->GetCalibration()->GetPinDelay (i%16, DDP_DRIVE_START_FALL);
		if (drv_path_delay < calFactor)
			drv_path_delay = calFactor;
		calFactor = dpcBoard->GetCalibration()->GetPinDelay (i%16, DDP_DRIVE_END_RISE);
		if (drv_path_delay < calFactor)
			drv_path_delay = calFactor;
		calFactor = dpcBoard->GetCalibration()->GetPinDelay (i%16, DDP_DRIVE_END_FALL);
		if (drv_path_delay < calFactor)
			drv_path_delay = calFactor;
	}

	dpcBoard = (StiDpcBoard*) dpc->GetBoard(DPCSlotNum[0]);
	cmp_path_delay = dpcBoard->GetCalibration()->GetPinDelay (0, DDP_COMPARE_START);
	for (i = 0; i < 16*dpc_count; i++) {
		dpcBoard = (StiDpcBoard*) dpc->GetBoard(DPCSlotNum[i/16]);
		calFactor = dpcBoard->GetCalibration()->GetPinDelay (i%16, DDP_COMPARE_START);
		if (cmp_path_delay < calFactor)
			cmp_path_delay = calFactor;
		calFactor = dpcBoard->GetCalibration()->GetPinDelay (i%16, DDP_COMPARE_END);
		if (cmp_path_delay < calFactor)
			cmp_path_delay = calFactor;
	}
	g_tester_path_delay = drv_path_delay + cmp_path_delay;
}

BOOL edge_find( VPinList valid_pin_list, unsigned long num_valid_channels, const double cmp_thresh,
				const DDP_REF reference, const DDP_FORMAT format, const double search_start_location,
				const char *edge_type, const char *pattern, const char *strCmpPinList,
				double *found_edge )


{
	bool					first_edge_detected,
							all_edges_detected,
							pass_to_fail_edge_search,
							fail_to_pass_edge_search,
							all_pins_fail,
							compare_start_edge,
							compare_end_edge,
							AC_Cmp_Cal_Factors,
							passesAllCyclesAllChannels = false;
	unsigned long			perChanFailCounter[MAX_CHAN / 2];
	int						test_all_passing,
							hw_count_array[MAX_POINTS_ON_EDGE],
							hw_vernier_array[MAX_POINTS_ON_EDGE],
							current_hw_vernier_value,
							search_index,
							search_range,
							valid_pin_index,
							valid_pin;
	double					edge_location,
							interpolated_edge_location[MAX_CHAN / 2],
							fine_search_start_location,
							sum_num_fails_array[MAX_CHAN/2],
							avg_num_fails_array[MAX_CHAN/2];
							
	EDGE_INCR_DECR			edge_incr_decr;

	// Set up comparator thresholds for all channels to prevent them from triggering.
		ddp->SetRef( "Allpins", DDP_VOL, -1.0, true );
		ddp->SetRef( "Allpins", DDP_VOH, 6.0, true );
	// Set up comparator threshold of strCmpPinList to trigger either Voh or Vol.
		ddp->SetRef( strCmpPinList, reference, cmp_thresh, true );

		WaitmSec(5);

	// Set up drive format. 
		ddp->Format( "Allpins", format );
	// Mask failures for all channels.
		ddp->MaskChannels( "Allpins" );
	// Unmask failures for strCmpPinList.
		ddp->UnMaskChannels(strCmpPinList);

	// Determine whether a compare_start edge is to be measured.
		compare_start_edge = false;
		if ((strcmp(edge_type, "CmpStartRise") == 0) || (strcmp(edge_type, "CmpStartFall")==0))
			compare_start_edge = true;

	// Determine whether the edge search is Pass to Fail or Fail to Pass.
		pass_to_fail_edge_search = false;
		fail_to_pass_edge_search = false;
		if ((strcmp(edge_type, "DrvStartRise") == 0) || (strcmp(edge_type, "DrvStartFall")==0)
			|| (strcmp(edge_type, "DrvEndRise") == 0) || (strcmp(edge_type, "DrvEndFall")==0))
			pass_to_fail_edge_search = true;
		if ((strcmp(edge_type, "CmpStartRise") == 0) || (strcmp(edge_type, "CmpStartFall")==0)
			|| (strcmp(edge_type, "CmpEndRise") == 0) || (strcmp(edge_type, "CmpEndFall")==0))
			fail_to_pass_edge_search = true;

	// An edge is found by "walking" the compare window past a Test Signal.
	//
	//Test Signal						________________|~~~~~~~~~~~~~~~~~|_____________________
	// Compare_Window				 _____|~~~~|_________________________________
	//					   
	//			   					      ^
	//			  					      |__	'search_start_location' refers to the initial position
	//											of the start edge of the compare window.
	//
	// The 'edge_location' refers to the current position of the start edge of the compare window. 
	// The end edge of the compare window is always COMPARE_WINDOW larger than 'edge_location'. 
	
	// Perform an edge search with COARSE_EDGE_MOVEMENT.
		// Set 'edge_location' to an intial position.
			edge_location = search_start_location;
		// Set 'edge_incr_decr' to EDGE_INCREMENT for a compare_start edge. 
		// Set 'edge_incr_decr' to EDGE_DECREMENT for a compare_end, drive_start, or drive_end edge. 
			if (compare_start_edge == true)
				edge_incr_decr = EDGE_INCREMENT;
			else
				edge_incr_decr = EDGE_DECREMENT;
		// Do not use comparator calibration factors for any measurements.
			AC_Cmp_Cal_Factors = false;
		// Search for the edge.
			first_edge_detected = false;
			all_edges_detected = false;
			for (search_index = SEARCH_START;search_index < SEARCH_STOP;search_index++) {
				if (Run_Burst(pattern, edge_location, edge_location + COMPARE_WINDOW, strCmpPinList, AC_Cmp_Cal_Factors) == FALSE)
					return FALSE;

				if (fail_to_pass_edge_search) {
/*
					// Initially all cycles of the pin list should be failing. Level detection.
					test_status = search_start_level_detection(all_failing, strCmpPinList, edge_type);
					if (test_status == TEST_ABORTED){
						return TEST_ABORTED;
					} // if test_status

					if (!(ddp->ReadAFL())) {
						passesAllCyclesAllChannels = true;
						all_edges_detected = true;
					} // if ddp->ReadAFL

					// Finally all cycles of the pin list should be passing. Level detection.
					test_status = search_stop_level_detection(all_passing, strCmpPinList, edge_type);
					if (test_status == TEST_ABORTED){
						return TEST_ABORTED;
					} // if test_status


//					if ((search_index == SEARCH_STOP) && (!ddp->ReadAFL())) {
//						first_failing_Channel = &(valid_pin_list.SetIndex((1)));
//						break;
//					}
					if ((search_index == (SEARCH_STOP-1)) && (ddp->ReadAFL())) {
						ddp->ReadFailCounter(strCmpPinList,perChanFailCounter);
						for (fail_index = 0; fail_index < num_valid_channels; fail_index++) {
							if (perChanFailCounter[fail_index] < NUM_FAILS) {
								first_failing_Channel = &(valid_pin_list.SetIndex((fail_index + 1)));
								break;
							} // if perChanFailCounter
						} // for fail_index
						break;
					}
*/
				}
				else if (pass_to_fail_edge_search) {
					// Initially all cycles of the pin list should be passing. Level detection.
					if (search_index == SEARCH_START) {
						test_status = search_start_level_detection(all_passing, strCmpPinList, edge_type);
						if (test_status == TEST_ABORTED){
							return TEST_ABORTED;
						} // if test_status
					} // if search_index

					// Some cycles of the pin list are starting to fail. Edge detection.
					if (ddp->ReadAFL()) {
						test_status = edge_detection(valid_pin_list, num_valid_channels, starting_to_fail, strCmpPinList, &first_edge_detected, &fine_search_start_location, &all_edges_detected);
						if (test_status == TEST_ABORTED){
							return TEST_ABORTED;
						} // if test_status
					} // if ddp->ReadAFL
					
					// Finally all cycles of the pin list should be failing. Level detection.
					if (search_index == (SEARCH_STOP-1)) {
						test_status = search_stop_level_detection(all_failing, strCmpPinList, edge_type);
						if (test_status == TEST_ABORTED){
							return TEST_ABORTED;
						} // if test_status
					} // if search_index

				} // if fail_to_pass & pass_to_fail
				if (all_edges_detected == true) {
					fine_search_start_location -= (edge_incr_decr * COARSE_EDGE_MOVEMENT); 
					break;
				}
				// Move the compare window
				edge_location += (edge_incr_decr * COARSE_EDGE_MOVEMENT);
			} // for search_index

			edge_location = fine_search_start_location;

		// Perform an edge search in fine increments.
		// Initialize the 'num_fails_array', 'hw_count_array', and 'hw_vernier_array' to zero.
		// The num_fails_array is an array of double(s) corresponding to the 'num_fails' of a
		// FEDEX channel at different hardware time settings. The hw_count_array is an array of unsigned
		// short(s) which contains the FEDEX COUNT hardware times at which the num_fails occurred.  The
		// hw_vernier_array is an array of unsigned short(s) which contains the FEDEX VERNIER hardware
		// times at which the num_fails occurred.
			for (search_index = SEARCH_START; search_index < MAX_POINTS_ON_EDGE; search_index++) {
				for (valid_pin_index = 0; valid_pin_index < num_valid_channels; valid_pin_index++)
					perChan_num_fails_array[valid_pin_index].num_fails_array[search_index] = 0;
				hw_count_array[search_index] = 0;
				hw_vernier_array[search_index] = 0;
			}
		// Determine whether a compare_end edge is to be measured.
			compare_end_edge = false;
			if ((strcmp(edge_type, "CmpEndRise") == 0) || (strcmp(edge_type, "CmpEndFall")==0))
				compare_end_edge = true;
		// Initialize 'edge_location'. Adding or subtracting 8 LSBs guarantees the edge_location
		// is not along the edge of the Test Signal.
		// Set 'edge_search_direction' to increment or decrement the compare window.
			if (compare_end_edge == true)
				edge_incr_decr = EDGE_INCREMENT;
			else
				edge_incr_decr = EDGE_DECREMENT;

			for (test_all_passing = 0; test_all_passing < 10; test_all_passing++) {
				if (Run_Burst(pattern, edge_location, edge_location + COMPARE_WINDOW, strCmpPinList, AC_Cmp_Cal_Factors) == FALSE)
					return FALSE;
				if (ddp->ReadAFL()) {
					if (compare_end_edge == true) {
					edge_location -= (VERNLSBNSEC * (1.0 * 1e-9));
						test_all_passing = -1;
					}
					else {
					edge_location += (VERNLSBNSEC * (1.0 * 1e-9));
						test_all_passing = -1;
					}
				}
			}

			for (valid_pin_index = 0; valid_pin_index < num_valid_channels; valid_pin_index++) {
				sum_num_fails_array[valid_pin_index] = 0.0;
				avg_num_fails_array[valid_pin_index] = 0.0;
			}

			// Search for the edge.
			search_range = MAX_POINTS_ON_EDGE;
			for ( search_index = SEARCH_START;search_index < MAX_POINTS_ON_EDGE;search_index++ ) {
				if (Run_Burst(pattern, edge_location, edge_location + COMPARE_WINDOW, strCmpPinList, AC_Cmp_Cal_Factors) == FALSE)
					return FALSE;

				// Load  the hw_count_array and hw_vernier_array with the 'END' CNT and VER for
				// a compare_end edge or the 'START' CNT and VER for a compare_start,
				// drive_start, or drive_end edge.
				valid_pin = &(valid_pin_list.SetIndex(1));
				// Get a pointer(dpc) to the hardware address of the DPCs FEDEX CNT and VERNIER registers.
				SETPINREG (dpc, DPCSlotNum[((valid_pin - 1)/16)], ((valid_pin - 1)%16), DPC_TIMING_SET_MEM_ADDR, TSET_ADDRESS);
				if (compare_end_edge == true) {	
					hw_count_array[search_index] = GETPINREG (dpc, DPCSlotNum[((valid_pin - 1)/16)], ((valid_pin - 1)%16), DPC_CMP_END_CNT_DELAY);
					hw_vernier_array[search_index] = GETPINREG (dpc, DPCSlotNum[((valid_pin - 1)/16)], ((valid_pin - 1)%16), DPC_CMP_END_VER_DELAY);
				}
				else {
					hw_count_array[search_index] = GETPINREG (dpc, DPCSlotNum[((valid_pin - 1)/16)], ((valid_pin - 1)%16), DPC_CMP_START_CNT_DELAY);
					hw_vernier_array[search_index] = GETPINREG (dpc, DPCSlotNum[((valid_pin - 1)/16)], ((valid_pin - 1)%16), DPC_CMP_START_VER_DELAY);
				} // if compare_end_edge

				if (search_index == SEARCH_START)
					current_hw_vernier_value = hw_vernier_array[search_index];
				if (current_hw_vernier_value != hw_vernier_array[search_index]) {
					current_hw_vernier_value = hw_vernier_array[search_index];
					for (valid_pin_index = 0; valid_pin_index < num_valid_channels; valid_pin_index++) {
						sum_num_fails_array[valid_pin_index] = 0.0;
						avg_num_fails_array[valid_pin_index] = 0.0;
					}
				}
				// Some cycles of the pin list are starting to fail. Edge detection.
				// A valid_pin is a member of a pin list with detected hardware.
				ddp->ReadFailCounter(strCmpPinList,perChanFailCounter);



				for (valid_pin_index = 0; valid_pin_index < num_valid_channels; valid_pin_index++) {
					perChan_num_fails_array[valid_pin_index].num_fails_array[search_index] = perChanFailCounter[valid_pin_index];
					sum_num_fails_array[valid_pin_index] = sum_num_fails_array[valid_pin_index] + perChanFailCounter[valid_pin_index];
					avg_num_fails_array[valid_pin_index] = sum_num_fails_array[valid_pin_index] / DIVIDER;
				}


				// The fine edge search is Pass to Fail. Break if all measurements indicate Fail.
					if (ddp->ReadAFL()) {
						all_pins_fail = true;
						for (valid_pin_index = 0; valid_pin_index < num_valid_channels; valid_pin_index++) {

							if (avg_num_fails_array[valid_pin_index] < NUM_FAILS) {
								all_pins_fail = false;
								break;
							}
						}
						if (all_pins_fail) {
							search_range = search_index +1;
							break;
						}
					}

				// Move the compare window
					edge_location += edge_incr_decr * FINE_EDGE_MOVEMENT;
			} // for search_index
			if (search_index == MAX_POINTS_ON_EDGE) {
					tester->SetFailed ();
					tester->DLog (0,"perChan_num_fails_array size was violated in edge_find function","MAX_POINTS_ON_EDGE too small");
					return TEST_ABORTED;
			} // if array_size_exceeded
	// Interpolate the edge data in 'num_fails_array', 'hw_count_array', and 'hw_vernier_array'
	// to a straight line using	the least squares technique. Use the 50% point as the 'found_edge'.
		if (edge_interpolation(num_valid_channels,search_range, perChan_num_fails_array, hw_count_array, hw_vernier_array, 
			interpolated_edge_location) == TEST_ABORTED)
			return TEST_ABORTED;

	for (valid_pin_index = 0; valid_pin_index < num_valid_channels; valid_pin_index++) {
		valid_pin = &(valid_pin_list.SetIndex((valid_pin_index + 1)));
		dpcBoard = (StiDpcBoard*) dpc->GetBoard(DPCSlotNum[((valid_pin - 1)/16)]);
		if (compare_end_edge == true)	
			found_edge[valid_pin_index] = interpolated_edge_location[valid_pin_index] - (dpcBoard->GetCalibration()->GetPinDelay (((valid_pin - 1)%16), DDP_COMPARE_END));
		else
			found_edge[valid_pin_index] = interpolated_edge_location[valid_pin_index] - dpcBoard->GetCalibration()->GetPinDelay (((valid_pin - 1)%16), DDP_COMPARE_START);
	}


	return TRUE;
} //edge_find

BOOL search_start_level_detection(int all_passing_or_failing, const char *strCmpPinList, const char *edge_type)
{
	char			str_edge_find_fail_message[64],
					str_slot_and_chan[128];
	int				fail_index,
					channel_detection_error;
	VPinList		valid_pin_list = VPinList(strCmpPinList);
	unsigned long	perChanFailCounter[MAX_CHAN / 2],
					num_valid_channels = valid_pin_list.Size();
/*
	if (all_passing_or_failing == all_failing) {
		if (!ddp->ReadAFL()) {
			ddp->ReadFailCounter(strCmpPinList,perChanFailCounter);
			for (fail_index = 0; fail_index < num_valid_channels; fail_index++) {
				if (perChanFailCounter[fail_index] < NUM_FAILS) {
					channel_detection_error = &(valid_pin_list.SetIndex((fail_index + 1)));
					break;
				} // if perChanFailCounter
			} // for fail_index
			// Abort the test program.
			strcpy(str_edge_find_fail_message, "Failed to Detect ");
			strcat (str_edge_find_fail_message, edge_type);
			strcat (str_edge_find_fail_message, " edge in 'edge_find' function");
			sprintf(str_slot_and_chan,"Slot %u, Comparator Pin %u",DPCSlotNum[((channel_detection_error - 1)/16)], (((channel_detection_error - 1)%16)+1));
			tester->SetFailed ();
			tester->DLog (AUTONUM, str_edge_find_fail_message, str_slot_and_chan);
			return TEST_ABORTED;
		} // if !ddp->ReadAFL
	} // if all_passing_or_failing
*/
	if (all_passing_or_failing == all_passing) {
		if (ddp->ReadAFL()) {
			ddp->ReadFailCounter(strCmpPinList,perChanFailCounter);
			for (fail_index = 0; fail_index < num_valid_channels; fail_index++) {
				if (perChanFailCounter[fail_index] > 0) {
					channel_detection_error = &(valid_pin_list.SetIndex((fail_index + 1)));
					break;
				} // if perChanFailCounter
			} // for fail_index
			// Abort the test program.
			strcpy(str_edge_find_fail_message, "Failed to Detect ");
			strcat (str_edge_find_fail_message, edge_type);
			strcat (str_edge_find_fail_message, " edge in 'edge_find' function");
			sprintf(str_slot_and_chan,"Slot %u, Comparator Pin %u",DPCSlotNum[((channel_detection_error - 1)/16)], (((channel_detection_error - 1)%16)+1));
			tester->SetFailed ();
			tester->DLog (AUTONUM, str_edge_find_fail_message, str_slot_and_chan);
			return TEST_ABORTED;
		} // if ddp->ReadAFL
	} // if all_passing_or_failing

	return TRUE;
}

BOOL edge_detection(VPinList valid_pin_list, unsigned long num_valid_channels, int starting_to_pass_or_fail, const char *strCmpPinList, bool *first_edge_detected, double *fine_search_start_location, bool *all_edges_detected)
{

	bool			failsAllCyclesAllChannels;
	unsigned long	perChanFailCounter[MAX_CHAN / 2];
	int				fail_index,
					edge_detected,
					hw_count,
					hw_vernier;


	if (starting_to_pass_or_fail == starting_to_fail) {
		// Some cycles of the pin list are starting to fail. Edge detection.
		ddp->ReadFailCounter(strCmpPinList,perChanFailCounter);
		// Detect the first cycle failure in the pin list. This time location will be used 
		//    as the starting point of the fine edge search.
		if (*first_edge_detected == false) {
			for (fail_index = 0; fail_index < num_valid_channels; fail_index++) {
				if (perChanFailCounter[fail_index] > 0) {
					edge_detected = &(valid_pin_list.SetIndex((fail_index + 1)));
					// Get a pointer(dpc) to the hardware address of the DPCs FEDEX CNT and VERNIER registers.
					SETPINREG (dpc, DPCSlotNum[((edge_detected - 1)/16)], ((edge_detected - 1)%16), DPC_TIMING_SET_MEM_ADDR, TSET_ADDRESS);
					// Get the hardware position of the compare window's start edge and convert to a real time.
					hw_count = GETPINREG (dpc, DPCSlotNum[((edge_detected - 1)/16)], ((edge_detected - 1)%16), DPC_CMP_START_CNT_DELAY);
					hw_vernier = GETPINREG (dpc, DPCSlotNum[((edge_detected - 1)/16)], ((edge_detected - 1)%16), DPC_CMP_START_VER_DELAY);
					*fine_search_start_location = (hw_count * (MCLOCK_PERIOD)) + (hw_vernier * (VERNLSBNSEC * 1e-9));
					*first_edge_detected = true;
					break;
				} // perChanFailCounter
			} // for fail_index
		} // if first_edge_detected
		// Assume all cycles of the pin list are failing. Then check them.
		failsAllCyclesAllChannels = true;
		for (fail_index = 0; fail_index < num_valid_channels; fail_index++) {
			if (perChanFailCounter[fail_index] < NUM_FAILS) {
				failsAllCyclesAllChannels = false;
				break;
			} // if perChanFailCounter
		} // for fail_index
		if (failsAllCyclesAllChannels) {
			*all_edges_detected = true;
		}
	} // if starting_to_pass_or_fail

	return TRUE;
}

BOOL search_stop_level_detection(int all_passing_or_failing, const char *strCmpPinList, const char *edge_type)
{
	char			str_edge_find_fail_message[64],
					str_slot_and_chan[128];
	int				fail_index,
					channel_detection_error;
	VPinList		valid_pin_list = VPinList(strCmpPinList);
	unsigned long	perChanFailCounter[MAX_CHAN / 2],
					num_valid_channels = valid_pin_list.Size();

	if (all_passing_or_failing == all_failing) {
		if (!ddp->ReadAFL()) {
			channel_detection_error = &(valid_pin_list.SetIndex(1));
			// Abort the test program.
			strcpy(str_edge_find_fail_message, "Failed to Detect ");
			strcat (str_edge_find_fail_message, edge_type);
			strcat (str_edge_find_fail_message, " edge in 'edge_find' function");
			sprintf(str_slot_and_chan,"Slot %u, Comparator Pin %u",DPCSlotNum[((channel_detection_error - 1)/16)], (((channel_detection_error - 1)%16)+1));
			tester->SetFailed ();
			tester->DLog (AUTONUM, str_edge_find_fail_message, str_slot_and_chan);
			return TEST_ABORTED;
		} // if !ddp->ReadAFL

		if (ddp->ReadAFL()) {
			ddp->ReadFailCounter(strCmpPinList,perChanFailCounter);
			for (fail_index = 0; fail_index < num_valid_channels; fail_index++) {
				if (perChanFailCounter[fail_index] < NUM_FAILS) {
					channel_detection_error = &(valid_pin_list.SetIndex((fail_index + 1)));
					break;
				} // if perChanFailCounter
			} // for fail_index
			// Abort the test program.
			strcpy(str_edge_find_fail_message, "Failed to Detect ");
			strcat (str_edge_find_fail_message, edge_type);
			strcat (str_edge_find_fail_message, " edge in 'edge_find' function");
			sprintf(str_slot_and_chan,"Slot %u, Comparator Pin %u",DPCSlotNum[((channel_detection_error - 1)/16)], (((channel_detection_error - 1)%16)+1));
			tester->SetFailed ();
			tester->DLog (AUTONUM, str_edge_find_fail_message, str_slot_and_chan);
			return TEST_ABORTED;
		} // if ddp->ReadAFL
	} // if passing_failing

	return TRUE;
}

BOOL Run_Burst(const char *burst_pattern, double start_edge, double stop_edge, const char *strCmpPinList, bool AC_Cmp_Cal_Factors)
{
	int				bursting;
	double			start,time_diff;
	struct			timeb timebuffer;

	// Clear all failures
		ddp->ClearFails();
	// Clear all fails
		ddp->ClearAFR( "Allpins" );
	// Load edge current edge postion of compare window
//stop_edge = start_edge + (0.3 * 1e-9);
		ddp->Delays( strCmpPinList, "Tset1", DDP_COMPARE, start_edge, stop_edge, AC_Cmp_Cal_Factors );
	// Run pattern
//burst:
		ddp->BurstEnableAt(burst_pattern);
//		ddp->BurstEnableAt("CompHiAll");
//goto burst;
//		ddp ->SetDutSite(true);
//		ddp->Format( "Allpins", DDP_NRZ );
//		ddp->BurstEnableAt("BtoA_NRZ_Hi");
//		ddp->SetRef ("Allpins",  DDP_VIH, 2.4, true);	// driver high level
//		ddp->SetRef ("16",  DDP_VIH, 5.0, true);	// driver high level
//		ddp->Format( "Allpins", DDP_CLKE );
//		ddp->Format( "16", DDP_CLKEC );
//		ddp->BurstEnableAt("BtoA_Loop");
//		ddp->ForceIdle();
//		ddp ->SetDutSite(false);
//	int	numfails = ddp->HRAMNumberFailures();

		// Process pattern timeout
		ftime( &timebuffer );
		start = (double)timebuffer.time*1e3 +  (double)timebuffer.millitm;
		time_diff = start + PATTERN_TIME_OUT;
		bursting = ddp->BurstInProgress();
		while((start <= time_diff) && bursting) {
			bursting = ddp->BurstInProgress();
			ftime( &timebuffer );
			start = (double)timebuffer.time*1e3 +  (double)timebuffer.millitm;
		}
		if (start >= time_diff) {
			tester->SetFailed ();
			tester->DLog (AUTONUM, "Pattern T-OUT",burst_pattern);
			return FALSE;
		}
	return TRUE;
} //Run_Burst

// edge_interpolation uses data in the 'perChan_num_fails_array', 'hw_count_array', and 'hw_vernier_array' to find the 50% point of
// a least squares straight line.
BOOL edge_interpolation(unsigned long num_valid_channels, int data_range, pts_on_edge *perChan_num_fails_array, int *hw_count_array, int *hw_vernier_array, double *interpolated_edge)
{
	int		i,
			j,
			edge_start,
			edge_end,
			numpoints_on_edge,
			valid_pin_index,
			search_index;
	double	mclock_period,
			loc_perChan_Num_Fails_Array[MAX_CHAN / 2][MAX_POINTS_ON_EDGE],
			loc_hw_count_array[MAX_POINTS_ON_EDGE],
			loc_hw_vernier_array[MAX_POINTS_ON_EDGE],
			loc_Time_Array[MAX_POINTS_ON_EDGE],
			SumXy=0,
			SumXSqr=0,
			SumX=0,
			SumY=0,
			slope=0,
			intercept=0;

	mclock_period = 1/MCLOCK_FREQ;

	// Map 'Num_Fails_Array' to 'loc_Num_Fails_Array'. This is for debug.
	for (valid_pin_index = 0; valid_pin_index < num_valid_channels; valid_pin_index++) {
		for (search_index = 0; search_index < data_range; search_index++) {
			loc_perChan_Num_Fails_Array[valid_pin_index][search_index] = perChan_num_fails_array[valid_pin_index].num_fails_array[search_index];
		}
	} 
	// Map 'hw_count_array' to 'loc_hw_count_array'. This is for debug.
	// Map 'hw_vernier_array' to 'loc_hw_vernier_array'. This is for debug.
	for (search_index = 0; search_index < data_range; search_index++) {
		loc_hw_count_array[search_index] = hw_count_array[search_index];
		loc_hw_vernier_array[search_index] = hw_vernier_array[search_index];
	}

	// The 'num_fails' data in 'perChan_num_fails_array' is pass to fail. This means that
	// the array starts with multiple num_fails values of 0, and ends with num_fails
	// values of 'NUM_FAILS' as determined by 'data_range'. The for loop looks for the first
	// non-zero num_fails value to determine 'edge_start'. edge_start is decremented to
	// include a single num_fails value of 0 in the edge data to be interpolated. The single
	// num_fails value of NUM_FAILS pointed at by 'edge_end' is used in the edge data.
	// The extra zero values in loc_Num_Fails_Array are ignored. 'numpoints_on_edge' is
	// the number of num_fails values on the edge.
	for (valid_pin_index = 0; valid_pin_index < num_valid_channels; valid_pin_index++) {
		edge_start = 0;
		edge_end = 0;
		numpoints_on_edge = 0;
		for (i = 0; i < data_range; i++) {
			if (loc_perChan_Num_Fails_Array[valid_pin_index][i] != 0.0) {
				if (i == 0)
					edge_start = 0;
				else
					edge_start = i - 1;
				break;
			} // if loc_Num_Fails_Array
		} // for i = 0

		for (i = (data_range - 1); i > -1; i--) {
			if (loc_perChan_Num_Fails_Array[valid_pin_index][i] != NUM_FAILS) {
				if (i == (data_range - 1))
					edge_end = (data_range - 1);
				else
					edge_end = i + 1;
				break;
			}
		}
		numpoints_on_edge = (edge_end - edge_start) + 1;

	// Map only the 'num_fails' values on the edge to the beginning of 'loc_Num_Fails_Array'.
		i = 0;
		for (j = edge_start; j < (edge_end + 1); j++) {
			loc_perChan_Num_Fails_Array[valid_pin_index][i] = perChan_num_fails_array[valid_pin_index].num_fails_array[j];
			i++;
		} // for j=edge_start

	// Convert only the 'hw_count_array' and 'hw_vernier_array' values on the edge to real
	// numbers and map them to the beginning of 'loc_Time_Array'.
		i = 0;
		for (j = edge_start; j < (edge_end + 1); j++) {
//			loc_Time_Array[i] = hw_count_array[j] * mclock_period + (hw_vernier_array[j] - 11) * (VERNLSBNSEC * 1e-9);
			loc_Time_Array[i] = hw_count_array[j] * mclock_period + hw_vernier_array[j] * (VERNLSBNSEC * 1e-9);
			i++;
		} // for j=edge_start

		SumX = 0;
		SumY = 0;
		SumXy = 0;
		SumXSqr = 0;
	// Using the 'loc_Num_Fails_Array'(y axis) and the 'loc_Time_Array'(x axis), compute the 
	// slope/intercept of a straight line using the least squares technique.
		for ( i= 0; i< numpoints_on_edge; i++ ) {
			SumX += loc_Time_Array[i];
			SumY += loc_perChan_Num_Fails_Array[valid_pin_index][i];
			SumXy += ( loc_Time_Array[i] * loc_perChan_Num_Fails_Array[valid_pin_index][i] );
			SumXSqr += ( loc_Time_Array[i] * loc_Time_Array[i] );
		} // for i=0

		slope = ( (numpoints_on_edge * SumXy) - (SumX * SumY) ) / ( (numpoints_on_edge * SumXSqr) - (SumX * SumX) );
		intercept = ( (SumXSqr * SumY) - ( SumXy * SumX ) ) / ( (numpoints_on_edge * SumXSqr) - (SumX * SumX) );

	// Obtain the time at which NUM_FAILS = 50%.
		if (slope != 0)
			interpolated_edge[valid_pin_index] = ((NUM_FAILS/2) - intercept)/slope;
		else
		{
			tester->SetFailed ();
			tester->DLog (0,"slope = 0 in edge_interpolation function","ABORTED");
			return TEST_ABORTED;
		} // if slope!=0
	} // for valid_pin_index

	return TRUE;
} // edge_interpolation

BOOL Ddp_DrvToCmp_Edge_Placement_Statisics(CHANNEL* edge_Measure)
{

//	char			strCmpPinList[50];
	short	channel_to_test;
	unsigned short	format_edge_mask,
					voltage_swing,
//					direction,
					format;
	unsigned int	test_cycle,
					mintest_cycle,
					maxtest_cycle;
//	unsigned long	num_valid_channels;
	int				verbose_mode,
					max_num_errors,
//					valid_pin_index,
//					valid_pin,
					min_chan,
					max_chan;
	double			startRiseEdge,
					startFallEdge,
					endRiseEdge,
					endFallEdge,
					min_edge,
					max_edge,
					avg_edge,
					divider;
	AMPLITUDE		amplitude;

	min_edge = edge_Measure->channel[0].voltage_swing[1].testCycle[0].format[0].transition[startRise];
	max_edge = edge_Measure->channel[0].voltage_swing[1].testCycle[0].format[0].transition[startRise];
	avg_edge = 0;
	divider = 0;
//	for (voltage_swing = _1V;voltage_swing <= _5V;voltage_swing++) {
	for (voltage_swing = _3V;voltage_swing <= _3V;voltage_swing++) {
		switch (voltage_swing)
		{
			case _1V:
				amplitude = _1V;
				break;
			case _3V:
				amplitude = _3V;
				break;
			case _5V:
				amplitude = _5V;
				break;
		}

		for (channel_to_test = 0; channel_to_test < 4; channel_to_test++) {
//		for (channel_to_test = 0; channel_to_test < g_max_channel; channel_to_test++) {

//			for (test_cycle = 0;test_cycle < 503;test_cycle++) {
			for (test_cycle = 0;test_cycle < 30;test_cycle++) {

				for (format = rtz_format;format <= nr_format;format++) {

					switch (format)
					{
						case rtz_format:
							format_edge_mask = (STARTRISE | ENDFALL);
							break;
						case rto_format:
							format_edge_mask = (STARTFALL | ENDRISE);
							break;
						case manc_format:
							format_edge_mask = (STARTRISE | STARTFALL | ENDRISE | ENDFALL);
							break;
						case nr_format:
							format_edge_mask = (STARTRISE | STARTFALL);
							break;
					}
					if (format_edge_mask & STARTRISE) {
						startRiseEdge = edge_Measure->channel[channel_to_test].voltage_swing[amplitude].testCycle[test_cycle].format[format].transition[startRise];
						if (startRiseEdge < min_edge) {
							min_edge = startRiseEdge;
							min_chan = channel_to_test;
							mintest_cycle = test_cycle;
						}
						if (startRiseEdge > max_edge) {
							max_edge = startRiseEdge;
							max_chan = channel_to_test;
							maxtest_cycle = test_cycle;
						}
						if (dlog_edge(channel_to_test, 1, startRiseEdge, "DrvStartRise", Cmp_REF) == TEST_ABORTED)
							return TEST_ABORTED;
						avg_edge = avg_edge + startRiseEdge;
						divider = divider + 1;
					}
					if (format_edge_mask & STARTFALL) {
						startFallEdge = edge_Measure->channel[channel_to_test].voltage_swing[amplitude].testCycle[test_cycle].format[format].transition[startFall];
						if (startFallEdge < min_edge) {
							min_edge = startFallEdge;
							min_chan = channel_to_test;
							mintest_cycle = test_cycle;
						}
						if (startFallEdge > max_edge) {
							max_edge = startFallEdge;
							max_chan = channel_to_test;
							maxtest_cycle = test_cycle;
						}
						if (dlog_edge(channel_to_test, 0, startFallEdge, "DrvStartFall", Cmp_RAW) == TEST_ABORTED)
							return TEST_ABORTED;
						avg_edge = avg_edge + startFallEdge;
						divider = divider + 1;
					}
					if (format_edge_mask & ENDRISE) {
						endRiseEdge = edge_Measure->channel[channel_to_test].voltage_swing[amplitude].testCycle[test_cycle].format[format].transition[endRise];
						if (endRiseEdge < min_edge) {
							min_edge = endRiseEdge;
							min_chan = channel_to_test;
							mintest_cycle = test_cycle;
						}
						if (endRiseEdge > max_edge) {
							max_edge = endRiseEdge;
							max_chan = channel_to_test;
							maxtest_cycle = test_cycle;
						}
						if (dlog_edge(channel_to_test, 0, endRiseEdge, "DrvEndRise", Cmp_RAW) == TEST_ABORTED)
							return TEST_ABORTED;
						avg_edge = avg_edge + endRiseEdge;
						divider = divider + 1;
					}
					if (format_edge_mask & ENDFALL) {
						endFallEdge = edge_Measure->channel[channel_to_test].voltage_swing[amplitude].testCycle[test_cycle].format[format].transition[endFall];
						if (endFallEdge < min_edge) {
							min_edge = endFallEdge;
							min_chan = channel_to_test;
							mintest_cycle = test_cycle;
						}
						if (endFallEdge > max_edge) {
							max_edge = endFallEdge;
							max_chan = channel_to_test;
							maxtest_cycle = test_cycle;
						}
						if (dlog_edge(channel_to_test, 0, endFallEdge, "DrvEndFall", Cmp_RAW) == TEST_ABORTED)
							return TEST_ABORTED;
						avg_edge = avg_edge + endFallEdge;
						divider = divider + 1;
					}
				} // for format
			} // for test_cycle
		} // for channel_to_test
	} // for voltage_swing
	verbose_mode = tester->GetModeVarBool (VERBOSE_MODE);
	max_num_errors = tester->GetModeVarInt(MAX_NUM_ERRORS);
	if (verbose_mode) {
		if (divider != 0) 
			avg_edge = avg_edge / divider;
		g_passFlag &= tester->DLog (AUTONUM, "  Per Slot AC DrvToCmp Avg", avg_edge, -3.0*1e-9, 1.0*1e-9, U_ns, "+/- 1nS range");
		g_passFlag &= tester->DLog (AUTONUM, "  Per Slot AC DrvToCmp Max Edge", max_edge, -2.0*1e-9, 2.0*1e-9, U_ns, "+/- 1nS range");
		g_passFlag &= tester->DLog (AUTONUM, "  Per Slot AC DrvToCmp Min Edge", min_edge, -4.0*1e-9, 0.0*1e-9, U_ns, "+/- 1nS range");
		g_passFlag &= tester->DLog (AUTONUM, "  Per Slot AC DrvToCmp Skew", max_edge - min_edge, 0.0*1e-9, 4.0*1e-9, U_ns, "+/- 1nS range");
	}

	return TRUE;
}	// Ddp_DrvToCmp_Edge_Placement_Statisics


void Init_AC_Verification_arrays ( void )
{
 short	i;

	for (i = 0; i < MAX_CHAN; i++) {
		gDelays[i].DrvStartRise = 0.0;
		gDelays[i].DrvStartFall = 0.0;
		gDelays[i].DrvEndRise = 0.0;
		gDelays[i].DrvEndFall = 0.0;
		gDelays[i].CmpStartRise = 0.0;
		gDelays[i].CmpStartFall = 0.0;
		gDelays[i].CmpEndRise = 0.0;
		gDelays[i].CmpEndFall = 0.0;
	} // for i
	if (ddp->BurstInProgress())
		ddp->ForceIdle();
	return;
} // Init_AC_Verification_arrays

int Init_AC_Verification ( void )
{
	const char *	serial_number;
	const char *	part_number;
	const char *	version_number;
	const char *	board_revision;
	char			buff[128],
				slot_num_buff[32];
	short 		i,
				j;
	int			intStatus = 0,			
				unit,
				pin,
				dpcCount,
				DSQSlot =0 ;
	DpcSys		*pDPC[ACTUAL_TESTHEAD_SLOTS];
	StiFlashHeader eeprom;
	

	// Can not run this program on Poke Tester
	sba->ReadEEPromHeader  (0,eeprom,INV_EEPROM_BASE);
	if (strcmp("956-0192",eeprom.GetPartNumber()) == 0)	{ 
		tester->SetFailed();
		tester->DLog(0,"Does not run on Poke Tester. ABORTING","ABORTING");
		return TEST_ABORTED;
	}

	// Find Sequencer
    for (i = 0 ; i < ACTUAL_TESTHEAD_SLOTS ; i++) {
        if (! DSQSlot)
            if (dsq->IsDsq(i))
                DSQSlot = i;
	}
	// DLog Sequencer Slot & Serial #
	if (ddp->ReadEEPromHeader(DSQSlot,eeprom) == STISTATUS_ERROR) {
		tester->SetFailed();
		serial_number	= "xxxxxxxx";
		sprintf (buff, "DSQ in SLOT %d S/N: %s.",DSQSlot, serial_number);
		tester->DLog(0,"DSQ eeprom read error. ABORTING",buff);
		return TEST_ABORTED;
	} // if ddp->ReadEEPromHeader
	else {
		if (ddp->ReadEEPromHeader(DSQSlot,eeprom) == STISTATUS_OK){
		sprintf (buff, "DSQ in SLOT %d S/N: %s",DSQSlot, eeprom.GetSerialNumber ());
		tester->DLog(0,"DSQ Slot & Serial Numbers",buff);
		}
	}

	if (dpc_count == 0) {
		tester->SetFailed();
		tester->DLog(data_log_number,"No DPC detected in the system. ABORTING","ABORTING");
		return TEST_ABORTED;
	} // if dpc_count

	// Reset all boards and Program Master Clock
	ddp->Reset();
	ddp->MasterClock( DDP_INTERNAL_CLOCK, MCLOCK_FREQ );

	// Get pin card slots, map pin cards, and map channels
	for (i = 0;i < ACTUAL_TESTHEAD_SLOTS;i++) {
		DPCSlotNum[i] = 0;
		pDPC[i] = NULL;
	}
	for (i = 0;i < ACTUAL_TESTHEAD_SLOTS;i++)
		pDPC[i] = dpc_cards[i];
	dpcCount = 0;
	for (i = 0;i < ACTUAL_TESTHEAD_SLOTS;i++) {
		if (dpc->IsDpc(i)) {
			ddp->GetUnitMap(1, i, &unit);
			if ( unit > 0 )
				ddp->UnMapPinCard(1, unit);
			ddp->MapPinCard(dpcCount + 1, i );
			DPCSlotNum[dpcCount] = i;
			dpcBoard = (StiDpcBoard*) dpc->GetBoard(DPCSlotNum[dpcCount]);
			if (dpcBoard) {
				CCV_STATE  STATUS;
				STATUS = dpcBoard->GetCalibrated();
				if (STATUS != CCV_PASSED) {
					tester->SetFailed();
					tester->DLog (0, "DPC not calibrated. ABORTING", "ABORTING");
					return TEST_ABORTED;
				}
			} // if &dpcBoard
			pDPC[dpcCount] = dpc_cards[dpcCount];
			dpcCount++;
		} // if dpc->IsDpc(i)
	} // for i
	// Map channels to pin cards
	for (i = 0; i < dpc_count; i++) {	// For every Board in the Card Cage
		pDPC[i] = (dpc_cards[i]);
		for (j = 1; j <= 16; j++) { 	// Map All 16 Channels
			ddp->DutPin(1, (DPCSlotNum[i]),j, &pin);
			if ( pin > 0 )
				ddp->UnMapDutPin(1, pin);
			// Map (Virtual) Pin, Slot Number, Physical Pin
			ddp->MapDUTPin( ((i * 16) + j) , (DPCSlotNum[i]), j );
		} // for j
	} // for i

	// Test EEprom read of each Pin card, read and dlog serial number and slot number
	for (i = 0; i < dpc_count; i++) {
 	  sprintf (slot_num_buff, "DPC in SLOT %d", DPCSlotNum[i]);
	  tester->DLog (0,"DPC Slot Number", slot_num_buff);
	  // Identify board part serial number, part number. version, and revision
	  if (ddp->ReadEEPromHeader(DPCSlotNum[i],eeprom) == STISTATUS_ERROR) {
		tester->SetFailed();
		serial_number	= "xxxxxxxx";
		part_number		= "xxx-xxxx";
		version_number	= "xx";
		board_revision	= "xx";
		sprintf (buff, "S/N %s P/N: %s-%s Rev %s ",serial_number, part_number, version_number, board_revision);
		tester->DLog (0,"DPC eeprom Read Error. ABORTING",buff);
		return TEST_ABORTED;
	  } // if ddp->ReadEEPromHeader
	  else {
		serial_number	= eeprom.GetSerialNumber();
		part_number		= eeprom.GetPartNumber();
		version_number	= eeprom.GetBoardVersion();
		board_revision	= eeprom.GetBoardRevision();
		sprintf (buff, "DPC S/N %s",serial_number);
		tester->DLog(0, "DPC Serial Number", buff);
		sprintf (buff, "DPC P/N %s", part_number);
		tester->DLog(0, "DPC Part Number", buff);
		sprintf (buff, "DPC Rev %s ",board_revision);
		tester->DLog(0, "DPC Revision", buff);
	  } // else ddp->ReadEEPromHeader
	  DPCThermtest(DPCSlotNum[i],0);
	}

	GetFilePath(VERIFICATION_PATTERN_NAME, buff);
	if (ddp->PatternLoad( buff ) != STISTATUS_OK) {			// Load Pattern so we can set levels, delays and formats
		tester->SetFailed();
		tester->DLog (0,"Pattern load error. ABORTING","ABORTING");
		return TEST_ABORTED;
	}
	if (ddp->PatternCurrent( buff ) != STISTATUS_OK) {
		tester->SetFailed();
		tester->DLog (0,"Pattern current error. ABORTING","ABORTING");
		return TEST_ABORTED;
	}

	StiDsqBoard& dsqBoard = (StiDsqBoard&) *dsq->GetBoard(DSQSlot);
	CCV_STATE  STATUS;
	STATUS = dsqBoard.GetCalibrated();
	if (STATUS != CCV_PASSED) {
		tester->SetFailed();
		tester->DLog (0, "DSQ not calibrated. ABORTING", "ABORTING");
		return TEST_ABORTED;
	}

	if (tester->GetModeVarBool (PER_SEMI_SPEC))
		sprintf (buff, "per_SEMI_Spec - True");
	else
		sprintf (buff, "per_SEMI_Spec - False");
	tester->DLog(0, "Mode Variable",buff);

	if (tester->GetModeVarBool (PASSIVE_OR_FET_PROBES))
		sprintf (buff, "Using Passive Probes");
	else
		sprintf (buff, "Using FET Probes");
	tester->DLog(0, "Mode Variable",buff);

	if (tester->GetModeVarBool (SKIP_DRIVE_EDGE_PLACEMENT_TEST))
		sprintf (buff, "Skip_Drive_Edge_Placement_Test - True");
	else
		sprintf (buff, "Skip_Drive_Edge_Placement_Test - False");
	tester->DLog(0, "Mode Variable",buff);

	if (tester->GetModeVarBool (SKIP_COMPARE_EDGE_CALCULATION_TEST))
		sprintf (buff, "Skip_Compare_Edge_Calculation_Test - True");
	else
		sprintf (buff, "Skip_Compare_Edge_Calculation_Test - False");
	tester->DLog(0, "Mode Variable",buff);

	if (tester->GetModeVarBool (SKIP_DRIVE_TO_COMPARE_EDGE_PLACEMENT))
		sprintf (buff, "Skip_Drive_To_Compare_Edge_Placement - True");
	else
		sprintf (buff, "Skip_Drive_To_Compare_Edge_Placement - False");
	tester->DLog(0, "Mode Variable",buff);

	return TEST_PASSED;
} // Init_AC_Verification

int acquire_edge_transitions(int dlogNumber, short channel_to_test, unsigned short voltage_swing, unsigned int test_cycle, unsigned short format, CHANNEL* edge_Measure)
{
	BOOL		measurement_no_good;
	char		strlocation[50],
				strChannel[50],
				partial_pattern_label[20],
				pattern_label[20];
	unsigned short	format_edge_mask;
	int			number_mclk_periods,
				acquire_status = 0,
				PromptBox_Status = 0,
				Scope_Probe_Status = 0,
				recordLength;
	double		percent_pulse_width,
				delay_start,
				percent_format_start,
				delay_end,
				dblMeasDelay,
				dblVil,
				dblVih,
				dblTimeBase;
	AMPLITUDE	amplitude;

	g_verbose_mode = tester->GetModeVarBool (VERBOSE_MODE);
	dblTimeBase = 5.0*1e-9;
	dblVil = 0.0;
	ddp->SetRef (ALLPINS,  DDP_VIL, dblVil, true);	// driver low level
	switch (voltage_swing)
	{
		case _1V:
			dblVih = 1.0;
			ddp->SetRef (ALLPINS,  DDP_VIH, dblVih, true);	// driver high level
			amplitude = _1V;
			strcpy(strlocation, "Vs=1V");
			break;
		case _3V:
			dblVih = 3.0;
			ddp->SetRef (ALLPINS,  DDP_VIH, dblVih, true);	// driver high level
			amplitude = _3V;
			strcpy(strlocation, "Vs=3V");
			dlogNumber = dlogNumber + 40;
			break;
		case _5V:
			dblVih = 5.0;
			ddp->SetRef (ALLPINS,  DDP_VIH, dblVih, true);	// driver high level
			amplitude = _5V;
			strcpy(strlocation, "Vs=5V");
			dlogNumber = dlogNumber + 80;
			break;
	}

	// Set up the relays, format, and drivers
	ddp->ClearRelays();
	ddp->PinRelayState( "Allpins", DDP_DRIVE_SENSE );
	ddp->SetUserPinControl( "Allpins", DDP_LOAD_OFF );
	ddp->SetUserPinControl( "Allpins", DDP_DRIVER_ON );
	ddp->SetUserPinControl( "Allpins", DDP_DATA_LOW );
	sprintf(strChannel,"%u",channel_to_test+1);
	ddp->SetPatternPinControl(strChannel, DDP_DATA_LOW);
	WaitmSec(10);

	percent_format_start = 0.05;

	switch (test_cycle)
	{
		case 0:
			number_mclk_periods = 3;
			percent_pulse_width = 0.333;
			dblTimeBase = 5.0*1e-9;
			recordLength = 500;
			strcat(strlocation, ", T0=30nS");
			break;
		case 1:
			number_mclk_periods = 6;
			percent_pulse_width = 0.5;
			dblTimeBase = 5.0*1e-9;
			recordLength = 1000;
			strcat(strlocation, ", T0=60nS");
			break;
		case 2:
			number_mclk_periods = 9;
			percent_pulse_width = 0.5;
			dblTimeBase = 5.0*1e-9;
			recordLength = 1000;
			strcat(strlocation, ", T0=90nS");
			break;
		case 3:
			number_mclk_periods = 30;
			percent_pulse_width = 0.5;
			dblTimeBase = 5.0*1e-9;
			recordLength = 2500;
			strcat(strlocation, ", T0=300nS");
			break;
	}

	// ReConfigure scope for different voltage swings and clock periods
	if (ReConfigTds510aForDelayMeas(gpib_address,dblVil,dblVih, recordLength, dblTimeBase)== TEST_ABORTED)
		return TEST_ABORTED;

	// Set up the clocks 
	ddp->C0Clock (TSET1, number_mclk_periods);   // Set C0 = number of mclk periods
	ddp->T0Clock (TSET1, 1);	  // Set T0 = 1 c0clk periods

	delay_start = (MCLOCK_PERIOD * number_mclk_periods * percent_format_start);
	delay_end = (delay_start + (MCLOCK_PERIOD * number_mclk_periods * percent_pulse_width));

	// Drive Data Window:
	ddp->Delays (ALLPINS, TSET1, DDP_DRIVE, delay_start, delay_end, true);

	switch (format)
		{
			case rtz_format:
				strcpy(pattern_label, "Loop_DriveAll_Hi");
				ddp->Format (ALLPINS, DDP_RZ);
				format_edge_mask = (STARTRISE | ENDFALL);
				strcat(strlocation, ", Format=RTZ");
				break;
			case rto_format:
				strcpy(pattern_label, "Loop_DriveAll_Lo");
				ddp->Format (ALLPINS, DDP_RO);
				format_edge_mask = (STARTFALL | ENDRISE);
				strcat(strlocation, ", Format=RO");
				break;
			case manc_format:
				strcpy(partial_pattern_label, "Loop_DriveAll");
				ddp->Format (ALLPINS, DDP_MANC);
				format_edge_mask = (STARTRISE | STARTFALL | ENDRISE | ENDFALL);
				strcat(strlocation, ", Format=MANC");
				break;
			case nr_format:
				strcpy(pattern_label, "Loop_DriveAll_HiLo");
				ddp->Format (ALLPINS, DDP_NRZ);
				format_edge_mask = (STARTRISE | STARTFALL);
				strcat(strlocation, ", Format=NRZ");
				break;
		}

	if (g_verbose_mode)
		tester->DLog(0, strlocation, "");

	if (format_edge_mask & STARTRISE)
	{
		// Measure STARTRISE edge
		if (format == manc_format) {
			strcpy(pattern_label, partial_pattern_label);
			strcat(pattern_label, "_Hi");
		} // if format
		ddp->BurstEnableAt(pattern_label);
		measurement_no_good = true;
		while ( measurement_no_good ) {
			acquire_status = AcquireTds510aDelayMeas(gpib_address, startRise, delay_start, delay_end, &dblMeasDelay);
			if (process_acquire_status(acquire_status, channel_to_test, &measurement_no_good, &dblMeasDelay) == TEST_ABORTED)
				return TEST_ABORTED;
		} // while measurement_no_good
		edge_Measure->channel[channel_to_test].voltage_swing[amplitude].testCycle[test_cycle].format[format].transition[startRise] = dblMeasDelay;
		if (dlog_edge(channel_to_test, dlogNumber, dblMeasDelay, "DrvStartRise", Drv_RAW) == TEST_ABORTED)
			return TEST_ABORTED;
		ddp->ForceIdle();
	} // if format_edge_mask

	if (format_edge_mask & STARTFALL)
	{
		// Measure STARTFALL edge:
		if (format == manc_format) {
			strcpy(pattern_label, partial_pattern_label);
			strcat(pattern_label, "_Lo");
		} // if format
		ddp->BurstEnableAt(pattern_label);
		measurement_no_good = true;
		while ( measurement_no_good ) {
  			acquire_status = AcquireTds510aDelayMeas(gpib_address, startFall, delay_start, delay_end, &dblMeasDelay);
			if (process_acquire_status(acquire_status, channel_to_test, &measurement_no_good, &dblMeasDelay) == TEST_ABORTED)
				return TEST_ABORTED;
		} // while measurement_no_good	  
		edge_Measure->channel[channel_to_test].voltage_swing[amplitude].testCycle[test_cycle].format[format].transition[startFall] = dblMeasDelay;
		if (dlog_edge(channel_to_test, dlogNumber, dblMeasDelay, "DrvStartFall", Drv_RAW) == TEST_ABORTED)
			return TEST_ABORTED;
		ddp->ForceIdle();
	} // if format_edge_mask

	if (format_edge_mask & ENDRISE)
	{
		// Measure ENDRISE edge:
		if (format == manc_format) {
			strcpy(pattern_label, partial_pattern_label);
			strcat(pattern_label, "_Lo");
		} // if format
		ddp->BurstEnableAt(pattern_label);
		measurement_no_good = true;
		while ( measurement_no_good ) {
  			acquire_status = AcquireTds510aDelayMeas(gpib_address, endRise, delay_start, delay_end, &dblMeasDelay);
			if (process_acquire_status(acquire_status, channel_to_test, &measurement_no_good, &dblMeasDelay) == TEST_ABORTED)
				return TEST_ABORTED;
		} // while measurement_no_good	  
		edge_Measure->channel[channel_to_test].voltage_swing[amplitude].testCycle[test_cycle].format[format].transition[endRise] = dblMeasDelay;
		if (dlog_edge(channel_to_test, dlogNumber, dblMeasDelay, "DrvEndRise", Drv_RAW) == TEST_ABORTED)
			return TEST_ABORTED;
		ddp->ForceIdle();
	} // if format_edge_mask

	if (format_edge_mask & ENDFALL)
	{
		// Measure ENDFALL edge
		if (format == manc_format) {
			strcpy(pattern_label, partial_pattern_label);
			strcat(pattern_label, "_Hi");
		} // if format
		ddp->BurstEnableAt(pattern_label);
		measurement_no_good = true;
		while ( measurement_no_good ) {
		  acquire_status = AcquireTds510aDelayMeas(gpib_address, endFall, delay_start, delay_end, &dblMeasDelay);
			if (process_acquire_status(acquire_status, channel_to_test, &measurement_no_good, &dblMeasDelay) == TEST_ABORTED)
				return TEST_ABORTED;
		} // while measurement_no_good	  
		edge_Measure->channel[channel_to_test].voltage_swing[amplitude].testCycle[test_cycle].format[format].transition[endFall] = dblMeasDelay;
		if (dlog_edge(channel_to_test, dlogNumber, dblMeasDelay, "DrvEndFall", Drv_RAW) == TEST_ABORTED)
			return TEST_ABORTED;
		ddp->ForceIdle();
	} // if format_edge_mask

	return TEST_PASSED;

} // acquire_edge_transitions

int process_acquire_status(int acquire_status, short channel_to_test, BOOL *measurement_no_good, double *dblMeasDelay)
{
	char		strCommand[120];
	int			PromptBox_Status = 0,
				Scope_Probe_Status = 0;

	switch (acquire_status) 
	{
		case TEST_ABORTED:
			ddp->ForceIdle();
			return TEST_ABORTED;
		case TEST_FAILED:
			strcpy(strCommand, "No Signal was detected. Check both probe's connections, and try again(YES), continue(NO), or exit(CANCEL).");
			PromptBox_Status = tester->PromptBox(strCommand, PB_YESNOCANCEL);
			switch (PromptBox_Status)
			{
				case PBR_YES:  
					Scope_Probe_Status = Move_Scope_Probe (Channel_1_T0, 0);
					if (Scope_Probe_Status == PBR_CANCEL) 
						return TEST_ABORTED;
					Scope_Probe_Status = Move_Scope_Probe (Channel_2, channel_to_test);
					if (Scope_Probe_Status == PBR_CANCEL) 
						return TEST_ABORTED;
					break;
				case PBR_NO: 
					*dblMeasDelay = ERROR_VAL;				
					tester->PromptBox("The edge's data will be set to -0.001.", PB_OK);
					*measurement_no_good = false;
					g_passFlag = false;
					break;
				case PBR_CANCEL:
					ddp->ForceIdle();
					return TEST_ABORTED;
				default:
					ddp->ForceIdle();
					return TEST_ABORTED;
			} // switch intStatus
			break;
		default:
			*measurement_no_good = false;
			break;
	} // switch intStatus

	return TEST_PASSED;

} // process_acquire_status

int dlog_edge(short channel_to_test, int dlogNumber, double value, const char* value_name, LIMIT_TYPE value_type)
{

	char	buff[128],
			test_name_buff[128],
			comment_buff[128];
	short	intSlot,
			intPin;
	int		max_num_errors,
			passFlag = true;
	double	lo_limit,
			hi_limit;


	if (channel_to_test != -1) {
		intSlot = channel_to_test / 16;
		intSlot = DPCSlotNum[intSlot];
		sprintf(buff,"%u",intSlot);
		strcpy(comment_buff, "Slot ");
		strcat(comment_buff, buff);
		if ((value_type == Drv_RAW) || (value_type == Drv_REF)|| (value_type == Cmp_REF)) {
			strcat(comment_buff, ", Channel ");
			intPin = (channel_to_test % 16) + 1;
			sprintf(buff,"%u",intPin);
			strcat (comment_buff, buff);
		}
	}
	else
		strcpy(comment_buff, "");

	switch (value_type)
	{
		case Drv_RAW:
			lo_limit = DRV_LO_LIMIT_RAW;
			hi_limit = DRV_HI_LIMIT_RAW;
			break;
		case Drv_REF:
			lo_limit = DRV_LO_LIMIT_REF;
			hi_limit = DRV_HI_LIMIT_REF;
			break;
		case Drv_STAT:
			lo_limit = DRV_LO_LIMIT_REF;
			hi_limit = DRV_HI_LIMIT_REF;
			break;
		case Drv_SKEW:
			lo_limit = DRV_LO_LIMIT_SKEW;
			hi_limit = DRV_HI_LIMIT_SKEW;
			break;
		case Cmp_REF:
			lo_limit = CMP_LO_LIMIT_REF;
			hi_limit = CMP_HI_LIMIT_REF;
			break;

		case Cmp_SKEW:
			lo_limit = CMP_LO_LIMIT_REF;
			hi_limit = CMP_HI_LIMIT_REF;
			break;
	}


	if (value < lo_limit)
		passFlag = false;
	if (value > hi_limit)
		passFlag = false;

	if ((g_verbose_mode) || (channel_to_test == -1)) {
		if (use_Offset_DLog) {
			tester->DLog (dlogNumber, value_name, value, lo_limit, hi_limit, U_ns, comment_buff);
			g_DLogNumber = testExec->GetNextTestNumber(AUTONUM, SITE1);
			g_DLogNumber = g_DLogNumber - 1;
			g_DLogNumber = (g_DLogNumber & TEST_NUMBER_MASK);
			use_Offset_DLog = false;
		}
		else {
			g_DLogNumber++;
			tester->DLog ((g_DLogNumber), value_name, value, lo_limit, hi_limit, U_ns, comment_buff);
		} // if use_Offset_DLog
	} // if g_verbose_mode

	if (passFlag == false) {
		g_passFlag = false;
		g_num_errors++;
		max_num_errors = tester->GetModeVarInt(MAX_NUM_ERRORS);
		if (g_num_errors > max_num_errors) {
			sprintf (test_name_buff, "Max_Num_Errors exceeded. ABORTING");
			sprintf (comment_buff,"ABORTING");
			tester->SetFailed();
			tester->DLog(0, test_name_buff, comment_buff);
			return TEST_ABORTED;
		} // if g_num_errors
	} // if passFlag

	return TEST_PASSED;

} // dlog_edge

int Ddp_Drive_Edge_Placement_Statistics(int dlogNumber, CHANNEL* edge_Measure)
{

	char			strVoltage[6],
					strCycle[11],
					strFormat[14],
					strlocation[50];
	unsigned int	format_edge_mask,
					voltage_swing,
					format,
					test_cycle,
					dpc,
					channel,
					mod4_channel,
					intSlot,
					per_SEMI_Spec,
					base_dlogNumber,
					offset_dlogNumber;	
	double			drv_slot_mean[MAX_DPC],
					drv_slot_min[MAX_DPC],
					drv_slot_max[MAX_DPC],
					divider,
					drv_system_mean,
					drv_system_min,
					drv_system_max;
	AMPLITUDE		amplitude;
	TRANSITION		* edge_ptr;

	// SEMI mode variable
	per_SEMI_Spec = tester->GetModeVarBool (PER_SEMI_SPEC);
	g_verbose_mode = tester->GetModeVarBool (VERBOSE_MODE);

	base_dlogNumber = dlogNumber + MAX_CHAN * 120;
	for (dpc = 0; dpc < dpc_count; dpc++) {
		// Zero out the drive mean of each DPCs drive edges.
		drv_slot_mean[dpc] = 0;
		// Assign initial values to the drive slot min/max
		drv_slot_min[dpc] = edge_Measure->channel[(dpc*16)].voltage_swing[1].testCycle[0].format[0].transition[startRise];
		drv_slot_max[dpc] = edge_Measure->channel[(dpc*16)].voltage_swing[1].testCycle[0].format[0].transition[startRise];
	} // for dpc
	// Zero out the drive mean of all channels
	drv_system_mean = 0;
	// Assign initial values to the drive system min/max
	drv_system_min = edge_Measure->channel[0].voltage_swing[1].testCycle[0].format[0].transition[startRise];
	drv_system_max = edge_Measure->channel[0].voltage_swing[1].testCycle[0].format[0].transition[startRise];
	

	divider = 0;
	for (channel = 0; channel < 4; channel++) {
//	for (channel = 0; channel < g_max_channel; channel++) {
		intSlot = channel / 16;
		mod4_channel = channel % 4;
		// If not following the SEMI spec, process all channels.
		// If following the SEMI spec, process the first two of every four channels.
		if ((!per_SEMI_Spec) || ((per_SEMI_Spec) && (mod4_channel <= 1))) {
			for (voltage_swing = _3V;voltage_swing <= _3V;voltage_swing++) {
//			for (voltage_swing = _1V;voltage_swing <= _5V;voltage_swing++) {
				if (per_SEMI_Spec && (voltage_swing != _3V))
					continue;
				switch (voltage_swing)
				{
					case _1V:
						amplitude = _1V;
						break;
					case _3V:
						amplitude = _3V;
						break;
					case _5V:
						amplitude = _5V;
						break;
				}
				for (test_cycle = 0;test_cycle < 4;test_cycle++) {

					for (format = rtz_format;format <= manc_format;format++) {
						//	rtz_format  = 0
						//	rto_format  = 1
						//	manc_format = 2
						//	nr_format   = 3	<- TDS Scope can not measure this format
						switch (format)
						{
							case rtz_format:
								format_edge_mask = (STARTRISE | ENDFALL);
								break;
							case rto_format:
								format_edge_mask = (STARTFALL | ENDRISE);
								break;
							case manc_format:
								format_edge_mask = (STARTRISE | STARTFALL | ENDRISE | ENDFALL);
								break;
							case nr_format:
								format_edge_mask = (STARTRISE | STARTFALL);
								break;
						}

						edge_ptr = &(edge_Measure->channel[channel].voltage_swing[voltage_swing].testCycle[test_cycle].format[format]);

						if (format_edge_mask & STARTRISE) {
							// Calculate the sum of each DPCs drive edges
							drv_slot_mean[intSlot] = drv_slot_mean[intSlot] + (*edge_ptr).transition[startRise];
							// Find min/max edges for each DPC and for the system
							if ((*edge_ptr).transition[startRise] < drv_slot_min[intSlot])
								drv_slot_min[intSlot] = (*edge_ptr).transition[startRise];
							if ((*edge_ptr).transition[startRise] > drv_slot_max[intSlot])
								drv_slot_max[intSlot] = (*edge_ptr).transition[startRise];
							if ((*edge_ptr).transition[startRise] < drv_system_min)
								drv_system_min = (*edge_ptr).transition[startRise];
							if ((*edge_ptr).transition[startRise] > drv_system_max)
								drv_system_max = (*edge_ptr).transition[startRise];
							divider++;
						}

						if (format_edge_mask & STARTFALL) {
							drv_slot_mean[intSlot] = drv_slot_mean[intSlot] + (*edge_ptr).transition[startFall];
							if ((*edge_ptr).transition[startFall] < drv_slot_min[intSlot])
								drv_slot_min[intSlot] = (*edge_ptr).transition[startFall];
							if ((*edge_ptr).transition[startFall] > drv_slot_max[intSlot])
								drv_slot_max[intSlot] = (*edge_ptr).transition[startFall];
							if ((*edge_ptr).transition[startFall] < drv_system_min)
								drv_system_min = (*edge_ptr).transition[startFall];
							if ((*edge_ptr).transition[startFall] > drv_system_max)
								drv_system_max = (*edge_ptr).transition[startFall];
							divider++;
						}

						if (format_edge_mask & ENDRISE) {
							drv_slot_mean[intSlot] = drv_slot_mean[intSlot] + (*edge_ptr).transition[endRise];
							if ((*edge_ptr).transition[endRise] < drv_slot_min[intSlot])
								drv_slot_min[intSlot] = (*edge_ptr).transition[endRise];
							if ((*edge_ptr).transition[endRise] > drv_slot_max[intSlot])
								drv_slot_max[intSlot] = (*edge_ptr).transition[endRise];
							if ((*edge_ptr).transition[endRise] < drv_system_min)
								drv_system_min = (*edge_ptr).transition[endRise];
							if ((*edge_ptr).transition[endRise] > drv_system_max)
								drv_system_max = (*edge_ptr).transition[endRise];
							divider++;
						}

						if (format_edge_mask & ENDFALL) {
							drv_slot_mean[intSlot] = drv_slot_mean[intSlot] + (*edge_ptr).transition[endFall];
							if ((*edge_ptr).transition[endFall] < drv_slot_min[intSlot])
								drv_slot_min[intSlot] = (*edge_ptr).transition[endFall];
							if ((*edge_ptr).transition[endFall] > drv_slot_max[intSlot])
								drv_slot_max[intSlot] = (*edge_ptr).transition[endFall];
							if ((*edge_ptr).transition[endFall] < drv_system_min)
								drv_system_min = (*edge_ptr).transition[endFall];
							if ((*edge_ptr).transition[endFall] > drv_system_max)
								drv_system_max = (*edge_ptr).transition[endFall];
							divider++;
						}
					} // for format
				} // for test_cycle
			} // for voltage_swing
		} // if !per_SEMI_Spec
	} // for channel

	// Calculate the drive slot mean of each DPC
	for (dpc = 0; dpc < dpc_count; dpc++)
			drv_slot_mean[dpc] = drv_slot_mean[dpc] / (divider);
	// Calculate the drive system mean of all DPCs drive slot means
	for (dpc = 0; dpc < dpc_count; dpc++)
		drv_system_mean = drv_system_mean + drv_slot_mean[dpc];
	drv_system_mean = drv_system_mean / dpc_count;

	// Subtract the system mean from each DPCs mean, min, and max of all drive edges
	for (dpc = 0; dpc < dpc_count; dpc++) {
		drv_slot_mean[dpc] = drv_slot_mean[dpc] - drv_system_mean;
		drv_slot_min[dpc] = drv_slot_min[dpc] - drv_system_mean;
		drv_slot_max[dpc] = drv_slot_max[dpc] - drv_system_mean;
	} // for dpc
	drv_system_min = drv_system_min - drv_system_mean;
	drv_system_max = drv_system_max - drv_system_mean;

	for (channel = 0; channel < 4; channel++) {
//	for (channel = 0; channel < g_max_channel; channel++) {
		offset_dlogNumber = base_dlogNumber + channel * 120;
		intSlot = channel / 16;
		mod4_channel = channel % 4;
		if ((!per_SEMI_Spec) || ((per_SEMI_Spec) && (mod4_channel <= 1))) {
			for (voltage_swing = _3V;voltage_swing <= _3V;voltage_swing++) {
//			for (voltage_swing = _1V;voltage_swing <= _5V;voltage_swing++) {
				use_Offset_DLog = true;
				if (per_SEMI_Spec && (voltage_swing != _3V))
					continue;
				switch (voltage_swing)
				{
					case _1V:
						amplitude = _1V;
						strcpy(strVoltage,"Vs=1V");
						break;
					case _3V:
						amplitude = _3V;
						strcpy(strVoltage,"Vs=3V");
						offset_dlogNumber = offset_dlogNumber + 40;
						break;
					case _5V:
						amplitude = _5V;
						strcpy(strVoltage,"Vs=5V");
						offset_dlogNumber = offset_dlogNumber + 40;
						break;
				}
				for (test_cycle = 0;test_cycle < 4;test_cycle++) {
					switch (test_cycle)
						{
							case 0:
								strcpy(strCycle,", T0=30nS");
								break;
							case 1:
								strcpy(strCycle,", T0=60nS");
								break;
							case 2:
								strcpy(strCycle,", T0=90nS");
								break;
							case 3:
								strcpy(strCycle,", T0=300nS");
								break;
						}

					for (format = rtz_format;format <= manc_format;format++) {
						//	rtz_format  = 0
						//	rto_format  = 1
						//	manc_format = 2
						//	nr_format   = 3	<- TDS Scope can not measure this format
						switch (format)
						{
							case rtz_format:
								format_edge_mask = (STARTRISE | ENDFALL);
								strcpy(strFormat,", Format=RTZ");
								break;
							case rto_format:
								format_edge_mask = (STARTFALL | ENDRISE);
								strcpy(strFormat,", Format=RO");
								break;
							case manc_format:
								format_edge_mask = (STARTRISE | STARTFALL | ENDRISE | ENDFALL);
								strcpy(strFormat,", Format=MANC");
								break;
							case nr_format:
								format_edge_mask = (STARTRISE | STARTFALL);
								strcpy(strFormat,", Format=NRZ");
								break;
						}

						sprintf(strlocation,"%s%s%s",strVoltage,strCycle,strFormat);
						if (g_verbose_mode)
							tester->DLog(0, strlocation, "");

						edge_ptr = &(edge_Measure->channel[channel].voltage_swing[voltage_swing].testCycle[test_cycle].format[format]);

						if (format_edge_mask & STARTRISE) {
							// Subtract the drive system mean from all drive edges in the system
							(*edge_ptr).transition[startRise] = (*edge_ptr).transition[startRise] - drv_system_mean;
							// DataLog all edges,means,mins,maxs,and skews of the DPCs
							// dblMeasDelay
							if (dlog_edge(channel, offset_dlogNumber, (*edge_ptr).transition[startRise], "DrvStartRise", Drv_REF) == TEST_ABORTED)
								return TEST_ABORTED;
						}
						if (format_edge_mask & STARTFALL) {
							(*edge_ptr).transition[startFall] = (*edge_ptr).transition[startFall] - drv_system_mean;
							if (dlog_edge(channel, offset_dlogNumber, (*edge_ptr).transition[startFall], "DrvStartFall", Drv_REF) == TEST_ABORTED)
								return TEST_ABORTED;
						}
						if (format_edge_mask & ENDRISE) {
							(*edge_ptr).transition[endRise] = (*edge_ptr).transition[endRise] - drv_system_mean;
							if (dlog_edge(channel, offset_dlogNumber, (*edge_ptr).transition[endRise], "DrvEndRise", Drv_REF) == TEST_ABORTED)
								return TEST_ABORTED;
						}
						if (format_edge_mask & ENDFALL) {
							(*edge_ptr).transition[endFall] = (*edge_ptr).transition[endFall] - drv_system_mean;
							if (dlog_edge(channel, offset_dlogNumber, (*edge_ptr).transition[endFall], "DrvEndFall", Drv_REF) == TEST_ABORTED)
								return TEST_ABORTED;
						}
					} // for format
				} // for test_cycle
			} // for voltage_swing
		} // if !per_SEMI_Spec
	} // for channel

	offset_dlogNumber = base_dlogNumber + MAX_CHAN * 120;
	use_Offset_DLog = true;
	for (channel = 0; channel < 4; channel++) {
//	for (channel = 0; channel < (16 * dpc_count); channel++) {
		intSlot = channel / 16;
		if (((!per_SEMI_Spec) && (channel == ((intSlot+1)*16 - 1))) || ((per_SEMI_Spec) && (channel == ((intSlot+1)*14 - 1)))) {
			if (dlog_edge(channel, offset_dlogNumber, drv_slot_mean[intSlot], "Per Slot Mean Drive Edge", Drv_STAT) == TEST_ABORTED)
				return TEST_ABORTED;
			if (dlog_edge(channel, offset_dlogNumber, drv_slot_min[intSlot], "Per Slot Min Drive Edge", Drv_STAT) == TEST_ABORTED)
				return TEST_ABORTED;
			if (dlog_edge(channel, offset_dlogNumber, drv_slot_max[intSlot], "Per Slot Max Drive Edge", Drv_STAT) == TEST_ABORTED)
				return TEST_ABORTED;
			if (dlog_edge(channel, offset_dlogNumber, (drv_slot_max[intSlot] - drv_slot_min[intSlot]), "Per Slot AC Drive Skew", Drv_SKEW) == TEST_ABORTED)
				return TEST_ABORTED;
		} // if !per_SEMI_Spec
	} // for channel

	// Null the system mean
	drv_system_mean = 0;

	// DataLog the mean, min, max ,and skew of the system
	use_Offset_DLog = true;
	offset_dlogNumber = offset_dlogNumber + 32;
	channel = -1;
	if (dlog_edge(channel, (offset_dlogNumber), drv_system_mean, "System Mean Drive Edge", Drv_STAT) == TEST_ABORTED)
		return TEST_ABORTED;
	if (dlog_edge(channel, (offset_dlogNumber), drv_system_min, "System Min Drive Edge", Drv_STAT) == TEST_ABORTED)
		return TEST_ABORTED;
	if (dlog_edge(channel, (offset_dlogNumber), drv_system_max, "System Max Drive Edge", Drv_STAT) == TEST_ABORTED)
		return TEST_ABORTED;
	if (dlog_edge(channel, (offset_dlogNumber), (drv_system_max - drv_system_min), "System AC Drive Skew", Drv_SKEW) == TEST_ABORTED)
		return TEST_ABORTED;

	return true;

} // Ddp_Drive_Edge_Placement_Statistics

int Ddp_Compare_Edge_Placement_Statistics( int dlogNumber )
{
	char	buff[128],
			strCommand[80];
	short	i;
	int		intSlot,
			intDPCSlot,
			intPin;	
	double	cmp_slot_mean[MAX_DPC],
			cmp_slot_min[MAX_DPC],
			cmp_slot_max[MAX_DPC],
			cmp_system_mean,
			cmp_system_min,
			cmp_system_max;

	// Calculate the mean of each DPCs compare edges
	for (i = 0; i < dpc_count; i++)
		cmp_slot_mean[i] = 0;
	for (i = 0; i < (16 * dpc_count); i++) {
		intSlot = i / 16;
		cmp_slot_mean[intSlot] = cmp_slot_mean[intSlot] + gDelays[i].CmpStartRise;
		cmp_slot_mean[intSlot] = cmp_slot_mean[intSlot] + gDelays[i].CmpStartFall;
		cmp_slot_mean[intSlot] = cmp_slot_mean[intSlot] + gDelays[i].CmpEndRise;
		cmp_slot_mean[intSlot] = cmp_slot_mean[intSlot] + gDelays[i].CmpEndFall;
	}
	for (i = 0; i < dpc_count; i++)
			cmp_slot_mean[i] = cmp_slot_mean[i] / (16 * 4);

	// Calculate the system mean of all compare edges
	cmp_system_mean = 0;
	for (i = 0; i < (16 * dpc_count); i++) {
		cmp_system_mean = cmp_system_mean + gDelays[i].CmpStartRise;
		cmp_system_mean = cmp_system_mean + gDelays[i].CmpStartFall;
		cmp_system_mean = cmp_system_mean + gDelays[i].CmpEndRise;
		cmp_system_mean = cmp_system_mean + gDelays[i].CmpEndFall;
	}
	cmp_system_mean = cmp_system_mean / (16 * 4 * dpc_count);

	for (i = 0; i < dpc_count; i++) {
		cmp_slot_min[i] = gDelays[(i*16)].CmpStartRise;
		cmp_slot_max[i] = gDelays[(i*16)].CmpStartRise;
	}
	cmp_system_min = gDelays[0].CmpStartRise;
	cmp_system_max = gDelays[0].CmpStartRise;

	// Find min/max edges for each DPC and for the system
	for (i = 0; i < (16 * dpc_count); i++) {
		intSlot = i / 16;

		// Find the Most Negative Edge of each slot.
		if (gDelays[i].CmpStartRise < cmp_slot_min[intSlot])
			cmp_slot_min[intSlot] = gDelays[i].CmpStartRise;

		if (gDelays[i].CmpStartFall < cmp_slot_min[intSlot])
			cmp_slot_min[intSlot] = gDelays[i].CmpStartFall;

		if (gDelays[i].CmpEndRise < cmp_slot_min[intSlot])
			cmp_slot_min[intSlot] = gDelays[i].CmpEndRise;

		if (gDelays[i].CmpEndFall < cmp_slot_min[intSlot])
			cmp_slot_min[intSlot] = gDelays[i].CmpEndFall;

		// Find the Most Positive Edge of each slot.
		if (gDelays[i].CmpStartRise > cmp_slot_max[intSlot])
			cmp_slot_max[intSlot] = gDelays[i].CmpStartRise;

		if (gDelays[i].CmpStartFall > cmp_slot_max[intSlot])
			cmp_slot_max[intSlot] = gDelays[i].CmpStartFall;

		if (gDelays[i].CmpEndRise > cmp_slot_max[intSlot])
			cmp_slot_max[intSlot] = gDelays[i].CmpEndRise;

		if (gDelays[i].CmpEndFall > cmp_slot_max[intSlot])
			cmp_slot_max[intSlot] = gDelays[i].CmpEndFall;

		// Find the Most Negative Edge of the system.
		if (gDelays[i].CmpStartRise < cmp_system_min)
			cmp_system_min = gDelays[i].CmpStartRise;

		if (gDelays[i].CmpStartFall < cmp_system_min)
			cmp_system_min = gDelays[i].CmpStartFall;

		if (gDelays[i].CmpEndRise < cmp_system_min)
			cmp_system_min = gDelays[i].CmpEndRise;

		if (gDelays[i].CmpEndFall < cmp_system_min)
			cmp_system_min = gDelays[i].CmpEndFall;

		// Find the Most Positive Edge of the system.
		if (gDelays[i].CmpStartRise > cmp_system_max)
			cmp_system_max = gDelays[i].CmpStartRise;

		if (gDelays[i].CmpStartFall > cmp_system_max)
			cmp_system_max = gDelays[i].CmpStartFall;

		if (gDelays[i].CmpEndRise > cmp_system_max)
			cmp_system_max = gDelays[i].CmpEndRise;

		if (gDelays[i].CmpEndFall > cmp_system_max)
			cmp_system_max = gDelays[i].CmpEndFall;

	}
	// DataLog all edges,means,mins,maxs,and skews of the DPCs and the system
	for (i = 0; i < (16 * dpc_count); i++) {
		intSlot = i / 16;
		intDPCSlot = DPCSlotNum[intSlot];
		sprintf(buff,"%u",intDPCSlot);
		strcpy(strCommand, "Slot ");
		strcat(strCommand, buff);
		strcat(strCommand, ", Channel ");
		intPin = (i % 16) + 1;
		sprintf(buff,"%u",intPin);
		strcat (strCommand, buff);
		if (i == 0)
			g_passFlag &= tester->DLog ((dlogNumber), "  CmpStartRise", gDelays[i].CmpStartRise, CMP_LO_LIMIT_RAW, CMP_HI_LIMIT_RAW, U_ns, strCommand);
		else
			g_passFlag &= tester->DLog ((AUTONUM), "  CmpStartRise", gDelays[i].CmpStartRise, CMP_LO_LIMIT_RAW, CMP_HI_LIMIT_RAW, U_ns, strCommand);
		g_passFlag &= tester->DLog (AUTONUM, "  CmpStartFall", gDelays[i].CmpStartFall, CMP_LO_LIMIT_RAW, CMP_HI_LIMIT_RAW, U_ns, strCommand);
		g_passFlag &= tester->DLog (AUTONUM, "  CmpEndRise",   gDelays[i].CmpEndRise,   CMP_LO_LIMIT_RAW, CMP_HI_LIMIT_RAW, U_ns, strCommand);
		g_passFlag &= tester->DLog (AUTONUM, "  CmpEndFall",   gDelays[i].CmpEndFall,   CMP_LO_LIMIT_RAW, CMP_HI_LIMIT_RAW, U_ns, strCommand);
		if (i == ((intSlot+1)*16 - 1)) {
			g_passFlag &= tester->DLog (AUTONUM, "  Per Slot Mean Compare Edge", cmp_slot_mean[intSlot], CMP_LO_LIMIT_RAW, CMP_HI_LIMIT_RAW, U_ns, "");
			g_passFlag &= tester->DLog (AUTONUM, "  Per Slot Min Compare Edge", cmp_slot_min[intSlot], CMP_LO_LIMIT_RAW, CMP_HI_LIMIT_RAW, U_ns, "");
			g_passFlag &= tester->DLog (AUTONUM, "  Per Slot Max Compare Edge", cmp_slot_max[intSlot], CMP_LO_LIMIT_RAW, CMP_HI_LIMIT_RAW, U_ns, "");
			g_passFlag &= tester->DLog (AUTONUM, "  Per Slot AC Compare Skew", (cmp_slot_max[intSlot] - cmp_slot_min[intSlot]), CMP_LO_LIMIT_SKEW, CMP_HI_LIMIT_SKEW, U_ns, "+/- 1nS range");
		}
		if (i == (g_max_channel-1)) {
			g_passFlag &= tester->DLog (AUTONUM, "  System Mean Compare Edge", cmp_system_mean, CMP_LO_LIMIT_RAW, CMP_HI_LIMIT_RAW, U_ns, "");
			g_passFlag &= tester->DLog (AUTONUM, "  System Min Compare Edge", cmp_system_min, CMP_LO_LIMIT_RAW, CMP_HI_LIMIT_RAW, U_ns, "");
			g_passFlag &= tester->DLog (AUTONUM, "  System Max Compare Edge", cmp_system_max, CMP_LO_LIMIT_RAW, CMP_HI_LIMIT_RAW, U_ns, "");
			g_passFlag &= tester->DLog (AUTONUM, "  System AC Compare Skew", (cmp_system_max - cmp_system_min), CMP_LO_LIMIT_SKEW, CMP_HI_LIMIT_SKEW, U_ns, "+/- 1nS range");
		}
	}
		return true;
} // Ddp_Compare_Edge_Placement_Statistics

// Calculate_AC_Cmp_Skew' identifies the slowest compare edge(Most_Positive_Edge)
// and the fastest compare edge(Most_Negative_Edge) and takes the difference.
double Calculate_AC_Cmp_Skew ( int channel_to_test, bool system )
{
 
 short  i;
 double Most_Positive_Edge; // Refers to the slowest compare edge in the system
 double Most_Negative_Edge; // Refers to the fastest compare edge in the system
 double Skew;
 short	intSlot;
 double	mean;

	if (!system) {
		intSlot = channel_to_test / 16;
		if (channel_to_test == ((intSlot+1)*16 - 1)) {
			mean = 0;
			for (i = intSlot*16; i < (intSlot+1)*16; i++) {
				mean = mean + gDelays[i].CmpStartRise;
				mean = mean + gDelays[i].CmpStartFall;
				mean = mean + gDelays[i].CmpEndRise;
				mean = mean + gDelays[i].CmpEndFall;
			}
			mean = mean / (16 * 4);
			g_passFlag &= tester->DLog (AUTONUM, "  Per Slot Mean Edge", mean, DRV_CMP_LO_LIMIT_RAW, DRV_CMP_HI_LIMIT_RAW, U_ns, "");
		}
		intSlot = channel_to_test / 16;
		if (channel_to_test == ((intSlot+1)*16 - 1)) {
			// Find the Most_Positive_Edge of all compare edges.
			Most_Positive_Edge = gDelays[0].CmpStartRise;

			for (i = intSlot*16; i < (intSlot+1)*16; i++) {
				if (gDelays[i].CmpStartRise > Most_Positive_Edge)
					Most_Positive_Edge = gDelays[i].CmpStartRise;
				if (gDelays[i].CmpStartFall > Most_Positive_Edge)
					Most_Positive_Edge = gDelays[i].CmpStartFall;
				if (gDelays[i].CmpEndRise > Most_Positive_Edge)
					Most_Positive_Edge = gDelays[i].CmpEndRise;
				if (gDelays[i].CmpEndFall > Most_Positive_Edge)
					Most_Positive_Edge = gDelays[i].CmpEndFall;
			} // for i

			// Find the Most_Negative_Edge of all compare edges.
			Most_Negative_Edge = gDelays[0].CmpStartRise;

			for (i = intSlot*16; i < (intSlot+1)*16; i++) {
				if (gDelays[i].CmpStartRise < Most_Negative_Edge)
					Most_Negative_Edge = gDelays[i].CmpStartRise;
				if (gDelays[i].CmpStartFall < Most_Negative_Edge)
					Most_Negative_Edge = gDelays[i].CmpStartFall;
				if (gDelays[i].CmpEndRise < Most_Negative_Edge)
					Most_Negative_Edge = gDelays[i].CmpEndRise;
				if (gDelays[i].CmpEndFall < Most_Negative_Edge)
					Most_Negative_Edge = gDelays[i].CmpEndFall;
			} // for i

		}
	}
	
	if (system) {
		mean = 0;
		for (i = 0; i < (16 * dpc_count); i++) {
			mean = mean + gDelays[i].CmpStartRise;
			mean = mean + gDelays[i].CmpStartFall;
			mean = mean + gDelays[i].CmpEndRise;
			mean = mean + gDelays[i].CmpEndFall;
		}
		mean = mean / (16 * 4 * dpc_count);
		g_passFlag &= tester->DLog (AUTONUM, "  System Mean Edge", mean, DRV_CMP_LO_LIMIT_RAW, DRV_CMP_HI_LIMIT_RAW, U_ns, "");

		// Find the Most_Positive_Edge of all compare edges.
		Most_Positive_Edge = gDelays[0].CmpStartRise;

		for (i = 0; i < (16 * dpc_count); i++) {
			if (gDelays[i].CmpStartRise > Most_Positive_Edge)
				Most_Positive_Edge = gDelays[i].CmpStartRise;
			if (gDelays[i].CmpStartFall > Most_Positive_Edge)
				Most_Positive_Edge = gDelays[i].CmpStartFall;
			if (gDelays[i].CmpEndRise > Most_Positive_Edge)
				Most_Positive_Edge = gDelays[i].CmpEndRise;
			if (gDelays[i].CmpEndFall > Most_Positive_Edge)
				Most_Positive_Edge = gDelays[i].CmpEndFall;
		} // for i

		// Find the Most_Negative_Edge of all compare edges.
		Most_Negative_Edge = gDelays[0].CmpStartRise;

		for (i = 0; i < (16 * dpc_count); i++) {
			if (gDelays[i].CmpStartRise < Most_Negative_Edge)
				Most_Negative_Edge = gDelays[i].CmpStartRise;
			if (gDelays[i].CmpStartFall < Most_Negative_Edge)
				Most_Negative_Edge = gDelays[i].CmpStartFall;
			if (gDelays[i].CmpEndRise < Most_Negative_Edge)
				Most_Negative_Edge = gDelays[i].CmpEndRise;
			if (gDelays[i].CmpEndFall < Most_Negative_Edge)
				Most_Negative_Edge = gDelays[i].CmpEndFall;
		} // for i
	}

	g_passFlag &= tester->DLog (AUTONUM, "  MostNegativeEdge", Most_Negative_Edge, DRV_CMP_LO_LIMIT_RAW, DRV_CMP_HI_LIMIT_RAW, U_ns, "");
	g_passFlag &= tester->DLog (AUTONUM, "  MostPositiveEdge", Most_Positive_Edge, DRV_CMP_LO_LIMIT_RAW, DRV_CMP_HI_LIMIT_RAW, U_ns, "");

	Skew = 0;
	Skew = Most_Positive_Edge - Most_Negative_Edge;

	return Skew;

} // Calculate_AC_Cmp_Skew

int Move_Scope_Probe (SCOPE_CHANNEL scope_channel, short DPC_channel)
{

	char		strCommand[120],
				buff[128];
	short 		intSlot,
				intPin;
	int			intStatus;

	switch (scope_channel)
	{
		case Channel_1_T0:
			strcpy(strCommand, "Connect TDS510A Scope's Channel 1 Probe to T0_CLK\n\n        Cancel ABORTS the Test Program");
			intStatus = tester->PromptBox(strCommand, PB_OKCANCEL);
			if (intStatus == PBR_CANCEL) return PBR_CANCEL;
			break;
		case Channel_1:
			intSlot = DPC_channel / 16;
			intSlot = DPCSlotNum[intSlot];
			sprintf(buff,"%u",intSlot);
			strcpy(strCommand, "Connect TDS510A Scope's Channel 1 Probe to Slot ");
			strcat(strCommand, buff);
			strcat(strCommand, ", Channel ");
			intPin = (DPC_channel % 16) + 1;
			sprintf(buff,"%u",intPin);
			strcat (strCommand, buff);
			intStatus = tester->PromptBox(strCommand, PB_OKCANCEL);
			if (intStatus == PBR_CANCEL) return PBR_CANCEL;
			break;
		case Channel_2:
			intSlot = DPC_channel / 16;
			intSlot = DPCSlotNum[intSlot];
			sprintf(buff,"%u",intSlot);
			strcpy(strCommand, "Connect TDS510A Scope's Channel 2 Probe to Slot ");
			strcat(strCommand, buff);
			strcat(strCommand, ", Channel ");
			intPin = (DPC_channel % 16) + 1;
			sprintf(buff,"%u",intPin);
			strcat (strCommand, buff);
			intStatus = tester->PromptBox(strCommand, PB_OKCANCEL);
			if (intStatus == PBR_CANCEL) return PBR_CANCEL;
			break;
	} // switch Signal

	return PBR_OK;

} // Move_Scope_Probe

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
		sprintf (buff,"DPC Temperature in slot %d FAILED", slot);
		TraceMessage (buff, MESSAGE_TYPE_DEBUG);
		sprintf (buff,"DPC Temperature at %4.1f Expected between 1C and 100C", temperature);
		TraceMessage (buff, MESSAGE_TYPE_DEBUG);
	} // if temperature
	else {
		sprintf (buff,"DPC Temperature in slot %d = %.2f C ", slot, temperature);
		TraceMessage (buff, MESSAGE_TYPE_INFO);
	} // else temperature

	// create dlog test name and comment
		sprintf (test_name_buff, "DPC Thermometer Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"DPC Thermometer Test in SLOT %d FAILED", slot);
		TraceMessage (buff, MESSAGE_TYPE_ERROR);
	} // if test_failed
	else {
		sprintf (buff,"DPC Thermometer Test in SLOT %d PASSED", slot);
		TraceMessage (buff, MESSAGE_TYPE_INFO);
	} // else test_failed

	tester->DLog(dlogNumber, test_name_buff, temperature, min_temp_value, max_temp_value, U_deg_C, slot_num_buff);
	return !test_failed;
} // DPCThermtest

void Align_To_Channel1 ( void )
{
 	short  i;
//	double offset;
	double Channel1;

	// Align all drive edges relative to Channel 1's DrvStartRise edge.
	Channel1 = gDelays[0].DrvStartRise;
    for (i = 0; i < (16 * dpc_count); i++) {
	  gDelays[i].DrvStartRise = gDelays[i].DrvStartRise - Channel1;
	  gDelays[i].DrvStartFall = gDelays[i].DrvStartFall - Channel1;
	  gDelays[i].DrvEndRise = gDelays[i].DrvEndRise - Channel1;
	  gDelays[i].DrvEndFall = gDelays[i].DrvEndFall - Channel1;
    }
/*
	// Align all compare edges relative to Channel 1's DrvStartRise and DrvStartFall edges.
    for (i = 0; i < (16 * dpc_count); i++) {
		if (gDelays[0].DrvStartRise > gDelays[i].DrvStartFall) {
		  offset = gDelays[0].DrvStartRise - gDelays[i].DrvStartFall;
		  gDelays[i].CmpStartFall = gDelays[i].CmpStartFall - offset;
		  gDelays[i].CmpEndFall = gDelays[i].CmpEndFall - offset;
		}
		if (gDelays[0].DrvStartRise < gDelays[i].DrvStartFall) {
		  offset = gDelays[i].DrvStartFall - gDelays[0].DrvStartRise;
		  gDelays[i].CmpStartFall = gDelays[i].CmpStartFall + offset;
		  gDelays[i].CmpEndFall = gDelays[i].CmpEndFall + offset;
		}
	}
*/
} // Align_To_Channel1
/*
// Align_To_Slowest_Drv_Edge' identifies the slowest drive edge(Most_Positive_Edge)
//   and sets it's value in the gDelays array to zero.
// The Most_Positive_Edge is subtracted from all other edges and loaded into the gDelays array.
void Align_To_Slowest_Drv_Edge ( void )
{
 
	short  i;
	double Most_Positive_Edge; // Refers to the slowest valid drive edge in the system
	double compare_offset_fall;
	double compare_offset_rise;

	// Find the Most_Positive_Edge of all drive edges.
    Most_Positive_Edge = gDelays[0].DrvStartRise;

    for (i = 0; i < (16 * dpc_count); i++) {
	    if (gDelays[i].DrvStartRise > Most_Positive_Edge)
		    Most_Positive_Edge = gDelays[i].DrvStartRise;
	    if (gDelays[i].DrvStartFall > Most_Positive_Edge)
		    Most_Positive_Edge = gDelays[i].DrvStartFall;
	    if (gDelays[i].DrvEndRise > Most_Positive_Edge)
		    Most_Positive_Edge = gDelays[i].DrvEndRise;
	    if (gDelays[i].DrvEndFall > Most_Positive_Edge)
		    Most_Positive_Edge = gDelays[i].DrvEndFall;
    } // for i
	// Determine the offset between the MPE and the Channel 0 Drive Start edge used to make comparator measurements.
	compare_offset_fall = Most_Positive_Edge - gDelays[0].DrvStartFall;
	compare_offset_rise = Most_Positive_Edge - gDelays[0].DrvStartRise;

	// Align all drive edges relative to the Most_Positive_Edge(Slowest).
    for (i = 0; i < (16 * dpc_count); i++) {
	  gDelays[i].DrvStartRise = gDelays[i].DrvStartRise - Most_Positive_Edge;
	  gDelays[i].DrvStartFall = gDelays[i].DrvStartFall - Most_Positive_Edge;
	  gDelays[i].DrvEndRise = gDelays[i].DrvEndRise - Most_Positive_Edge;
	  gDelays[i].DrvEndFall = gDelays[i].DrvEndFall - Most_Positive_Edge;
    } // for i

	// Align all compare edges relative to the Most_Positive_Edge(Slowest).
    for (i = 0; i < (16 * dpc_count); i++) {
	  gDelays[i].CmpStartRise = gDelays[i].CmpStartRise - compare_offset_rise;
	  gDelays[i].CmpStartFall = gDelays[i].CmpStartFall - compare_offset_fall;
	  gDelays[i].CmpEndRise = gDelays[i].CmpEndRise - compare_offset_rise;
	  gDelays[i].CmpEndFall = gDelays[i].CmpEndFall - compare_offset_fall;
    } // for i

} // Align_To_Slowest_Drv_Edge
*/
void Summary_Math(void)
{

	short  i;

	// Find the Mean of all Drive Edges
	edges.DrvMeanValue = 0.0;
    for (i = 0; i < (16 * dpc_count); i++) {
		edges.DrvMeanValue = edges.DrvMeanValue + gDelays[i].DrvStartRise;
		edges.DrvMeanValue = edges.DrvMeanValue + gDelays[i].DrvStartFall;
		edges.DrvMeanValue = edges.DrvMeanValue + gDelays[i].DrvEndRise;
		edges.DrvMeanValue = edges.DrvMeanValue + gDelays[i].DrvEndFall;
	} // for i
	edges.DrvMeanValue = edges.DrvMeanValue / (4 * (16 * dpc_count));


	// Find the Maximum(slowest) of all drive edges.
    edges.DrvMaxValue = gDelays[0].DrvStartRise;

    for (i = 0; i < (16 * dpc_count); i++) {
		if (gDelays[i].DrvStartRise > edges.DrvMaxValue) {
			edges.DrvMaxValue = gDelays[i].DrvStartRise;
			strcpy(edges.DrvMaxName, "DrvStartRise");
			edges.DrvMaxChannel = (i % 16) + 1;
			edges.DrvMaxSlot = DPCSlotNum[(i / 16)];
		} // if gDelays[i]
		if (gDelays[i].DrvStartFall > edges.DrvMaxValue) {
		    edges.DrvMaxValue = gDelays[i].DrvStartFall;
			strcpy(edges.DrvMaxName, "DrvStartFall");
			edges.DrvMaxChannel = (i % 16) + 1;
			edges.DrvMaxSlot = DPCSlotNum[(i / 16)];
		} // if gDelays[i]
		if (gDelays[i].DrvEndRise > edges.DrvMaxValue) {
		    edges.DrvMaxValue = gDelays[i].DrvEndRise;
			strcpy(edges.DrvMaxName, "DrvEndRise");
			edges.DrvMaxChannel = (i % 16) + 1;
			edges.DrvMaxSlot = DPCSlotNum[(i / 16)];
		} // if gDelays[i]
		if (gDelays[i].DrvEndFall > edges.DrvMaxValue) {
		    edges.DrvMaxValue = gDelays[i].DrvEndFall;
			strcpy(edges.DrvMaxName, "DrvEndFall");
			edges.DrvMaxChannel = (i % 16) + 1;
			edges.DrvMaxSlot = DPCSlotNum[(i / 16)];
		} // if gDelays[i]
	} // for i

	// Find the Minimum(fastest) of all drive edges.
    edges.DrvMinValue = gDelays[0].DrvStartRise;

    for (i = 0; i < (16 * dpc_count); i++) {
		if (gDelays[i].DrvStartRise < edges.DrvMinValue) {
		    edges.DrvMinValue = gDelays[i].DrvStartRise;
			strcpy(edges.DrvMinName, "DrvStartRise");
			edges.DrvMinChannel = (i % 16) + 1;
			edges.DrvMinSlot = DPCSlotNum[(i / 16)];
		} // if gDelays[i]
		if (gDelays[i].DrvStartFall < edges.DrvMinValue) {
		    edges.DrvMinValue = gDelays[i].DrvStartFall;
			strcpy(edges.DrvMinName, "DrvStartFall");
			edges.DrvMinChannel = (i % 16) + 1;
			edges.DrvMinSlot = DPCSlotNum[(i / 16)];
		} // if gDelays[i]
		if (gDelays[i].DrvEndRise < edges.DrvMinValue) {
		    edges.DrvMinValue = gDelays[i].DrvEndRise;
			strcpy(edges.DrvMinName, "DrvEndRise");
			edges.DrvMinChannel = (i % 16) + 1;
			edges.DrvMinSlot = DPCSlotNum[(i / 16)];
		} // if gDelays[i]
		if (gDelays[i].DrvEndFall < edges.DrvMinValue) {
		    edges.DrvMinValue = gDelays[i].DrvEndFall;
			strcpy(edges.DrvMinName, "DrvEndFall");
			edges.DrvMinChannel = (i % 16) + 1;
			edges.DrvMinSlot = DPCSlotNum[(i / 16)];
		} // if gDelays[i]
    } // for i

	// Find the Mean of all Compare Edges
	edges.CmpMeanValue = 0.0;
    for (i = 0; i < (16 * dpc_count); i++) {
		edges.CmpMeanValue = edges.CmpMeanValue + gDelays[i].CmpStartRise;
		edges.CmpMeanValue = edges.CmpMeanValue + gDelays[i].CmpStartFall;
		edges.CmpMeanValue = edges.CmpMeanValue + gDelays[i].CmpEndRise;
		edges.CmpMeanValue = edges.CmpMeanValue + gDelays[i].CmpEndFall;
	} // for i
	edges.CmpMeanValue = edges.CmpMeanValue / (4 * (16 * dpc_count));

	// Find the Maximum(slowest) of all compare edges.
    edges.CmpMaxValue = gDelays[0].CmpStartRise;

    for (i = 0; i < (16 * dpc_count); i++) {
		if (gDelays[i].CmpStartRise > edges.CmpMaxValue) {
			edges.CmpMaxValue = gDelays[i].CmpStartRise;
			strcpy(edges.CmpMaxName, "CmpStartRise");
			edges.CmpMaxChannel = (i % 16) + 1;
			edges.CmpMaxSlot = DPCSlotNum[(i / 16)];
		} // if gDelays[i]
		if (gDelays[i].CmpStartFall > edges.CmpMaxValue) {
			edges.CmpMaxValue = gDelays[i].CmpStartFall;
			strcpy(edges.CmpMaxName, "CmpStartFall");
			edges.CmpMaxChannel = (i % 16) + 1;
			edges.CmpMaxSlot = DPCSlotNum[(i / 16)];
		} // if gDelays[i]
		if (gDelays[i].CmpEndRise > edges.CmpMaxValue) {
		    edges.CmpMaxValue = gDelays[i].CmpEndRise;
			strcpy(edges.CmpMaxName, "CmpEndRise");
			edges.CmpMaxChannel = (i % 16) + 1;
			edges.CmpMaxSlot = DPCSlotNum[(i / 16)];
		} // if gDelays[i]
		if (gDelays[i].CmpEndFall > edges.CmpMaxValue) {
		    edges.CmpMaxValue = gDelays[i].CmpEndFall;
			strcpy(edges.CmpMaxName, "CmpEndFall");
			edges.CmpMaxChannel = (i % 16) + 1;
			edges.CmpMaxSlot = DPCSlotNum[(i / 16)];
		} // if gDelays[i]
	} // for i
	// Find the Minimum(fastest) of all compare edges.
    edges.CmpMinValue = gDelays[0].CmpStartRise;
    for (i = 0; i < (16 * dpc_count); i++) {
		if (gDelays[i].CmpStartRise < edges.CmpMinValue) {
		    edges.CmpMinValue = gDelays[i].CmpStartRise;
			strcpy(edges.CmpMinName, "CmpStartRise");
			edges.CmpMinChannel = (i % 16) + 1;
			edges.CmpMinSlot = DPCSlotNum[(i / 16)];
		} // if gDelays[i]
		if (gDelays[i].CmpStartFall < edges.CmpMinValue) {
		    edges.CmpMinValue = gDelays[i].CmpStartFall;
			strcpy(edges.CmpMinName, "CmpStartFall");
			edges.CmpMinChannel = (i % 16) + 1;
			edges.CmpMinSlot = DPCSlotNum[(i / 16)];
		} // if gDelays[i]
		if (gDelays[i].CmpEndRise < edges.CmpMinValue) {
		    edges.CmpMinValue = gDelays[i].CmpEndRise;
			strcpy(edges.CmpMinName, "CmpEndRise");
			edges.CmpMinChannel = (i % 16) + 1;
			edges.CmpMinSlot = DPCSlotNum[(i / 16)];
		} // if gDelays[i]
		if (gDelays[i].CmpEndFall < edges.CmpMinValue) {
		    edges.CmpMinValue = gDelays[i].CmpEndFall;
			strcpy(edges.CmpMinName, "CmpEndFall");
			edges.CmpMinChannel = (i % 16) + 1;
			edges.CmpMinSlot = DPCSlotNum[(i / 16)];
		} // if gDelays[i]
    } // for i
} // Summary_Math

void DataLog_The_Results(void)
{
	short	i,intSlot,intPin;
	char	buff[128],strCommand[80];
	double	skew = 0.0;

	data_log_number = 400;
	tester->DLog (data_log_number, "Ddp_AC_Verification", INVALID_FLOAT, U_NULL, "DATA REFERENCED TO Channel 1 DRV EDGE");
	for (i = 0; i < (16 * dpc_count); i++) {
		intSlot = i / 16;
		intSlot = DPCSlotNum[intSlot];
		sprintf(buff,"%u",intSlot);
		strcpy(strCommand, "Slot ");
		strcat(strCommand, buff);
		strcat(strCommand, ", Channel ");
		intPin = (i % 16) + 1;
		sprintf(buff,"%u",intPin);
		strcat (strCommand, buff);
		g_passFlag &= tester->DLog (AUTONUM, "DrvStartRise", gDelays[i].DrvStartRise, DRV_LO_LIMIT_REF, DRV_HI_LIMIT_REF, U_ns, strCommand);
		g_passFlag &= tester->DLog (AUTONUM, "DrvStartFall", gDelays[i].DrvStartFall, DRV_LO_LIMIT_REF, DRV_HI_LIMIT_REF, U_ns, strCommand);
		g_passFlag &= tester->DLog (AUTONUM, "DrvEndRise", gDelays[i].DrvEndRise, DRV_LO_LIMIT_REF, DRV_HI_LIMIT_REF, U_ns, strCommand);
		g_passFlag &= tester->DLog (AUTONUM, "DrvEndFall", gDelays[i].DrvEndFall, DRV_LO_LIMIT_REF, DRV_HI_LIMIT_REF, U_ns, strCommand);
	} // for i
/*
	for (i = 0; i < (16 * dpc_count); i++) {
		intSlot = i / 16;
		intSlot = DPCSlotNum[intSlot];
		sprintf(buff,"%u",intSlot);
		strcpy(strCommand, "Slot ");
		strcat(strCommand, buff);
		strcat(strCommand, ", Channel ");
		intPin = (i % 16) + 1;
		sprintf(buff,"%u",intPin);
		strcat (strCommand, buff);
		g_passFlag &= tester->DLog (AUTONUM, "CmpStartRise", gDelays[i].CmpStartRise, CMP_LO_LIMIT_REF_CAL, CMP_HI_LIMIT_REF_CAL, U_ns, strCommand);
		g_passFlag &= tester->DLog (AUTONUM, "CmpStartFall", gDelays[i].CmpStartFall, CMP_LO_LIMIT_REF_CAL, CMP_HI_LIMIT_REF_CAL, U_ns, strCommand);
		g_passFlag &= tester->DLog (AUTONUM, "CmpEndRise", gDelays[i].CmpEndRise, CMP_LO_LIMIT_REF_CAL, CMP_HI_LIMIT_REF_CAL, U_ns, strCommand);
		g_passFlag &= tester->DLog (AUTONUM, "CmpEndFall", gDelays[i].CmpEndFall, CMP_LO_LIMIT_REF_CAL, CMP_HI_LIMIT_REF_CAL, U_ns, strCommand);
	} // for i
*/
	tester->DLog (AUTONUM, "Ddp_AC_Verification", INVALID_FLOAT, U_NULL, "Channel 1 DrvStart Referenced Data Summary");
	
	strcpy(strCommand, "Slot ");
	sprintf(buff,"%u",edges.DrvMinSlot);
	strcat(strCommand, buff);
	strcat(strCommand, ", Channel ");
	sprintf(buff,"%u",edges.DrvMinChannel);
	strcat (strCommand, buff);
	strcat(strCommand, ", Edge ");
	strcat (strCommand, edges.DrvMinName);
	g_passFlag &= tester->DLog (AUTONUM, "System DrvMinValue",	edges.DrvMinValue, DRV_LO_LIMIT_REF, DRV_HI_LIMIT_REF, U_ns, strCommand);

	strcpy(strCommand, "Slot ");
	sprintf(buff,"%u",edges.DrvMaxSlot);
	strcat(strCommand, buff);
	strcat(strCommand, ", Channel ");
	sprintf(buff,"%u",edges.DrvMaxChannel);
	strcat (strCommand, buff);
	strcat(strCommand, ", Edge ");
	strcat (strCommand, edges.DrvMaxName);
	g_passFlag &= tester->DLog (AUTONUM, "System DrvMaxValue",	edges.DrvMaxValue, DRV_LO_LIMIT_REF, DRV_HI_LIMIT_REF, U_ns, strCommand);
	g_passFlag &= tester->DLog (AUTONUM, "System DrvMeanValue",	edges.DrvMeanValue, DRV_LO_LIMIT_REF, DRV_HI_LIMIT_REF, U_ns, "");
	skew = edges.DrvMaxValue - edges.DrvMinValue;
	g_passFlag &= tester->DLog (AUTONUM, "System AC Drive Skew", skew, DRV_LO_LIMIT_SKEW, DRV_HI_LIMIT_SKEW, U_ns, "+/- 1nS range");

	strcpy(strCommand, "Slot ");
	sprintf(buff,"%u",edges.CmpMinSlot);
	strcat(strCommand, buff);
	strcat(strCommand, ", Channel ");
	sprintf(buff,"%u",edges.CmpMinChannel);
	strcat (strCommand, buff);
	strcat(strCommand, ", Edge ");
	strcat (strCommand, edges.CmpMinName);
	g_passFlag &= tester->DLog (AUTONUM, "System CmpMinValue",	edges.CmpMinValue, CMP_LO_LIMIT_REF, CMP_HI_LIMIT_REF, U_ns, strCommand);

	strcpy(strCommand, "Slot ");
	sprintf(buff,"%u",edges.CmpMaxSlot);
	strcat(strCommand, buff);
	strcat(strCommand, ", Channel ");
	sprintf(buff,"%u",edges.CmpMaxChannel);
	strcat (strCommand, buff);
	strcat(strCommand, ", Edge ");
	strcat (strCommand, edges.CmpMaxName);
	g_passFlag &= tester->DLog (AUTONUM, "System CmpMaxValue",	edges.CmpMaxValue, CMP_LO_LIMIT_REF, CMP_HI_LIMIT_REF, U_ns, strCommand);
	g_passFlag &= tester->DLog (AUTONUM, "System CmpMeanValue", edges.CmpMeanValue, CMP_LO_LIMIT_REF, CMP_HI_LIMIT_REF, U_ns, "");
	skew = edges.CmpMaxValue - edges.CmpMinValue;
	g_passFlag &= tester->DLog (AUTONUM, "System AC Compare Skew", skew, CMP_LO_LIMIT_SKEW, CMP_HI_LIMIT_SKEW, U_ns, "+/- 1nS range");

} // DataLog_The_Results
