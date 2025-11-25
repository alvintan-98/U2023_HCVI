
#include "MSVSDefs.h"
#include "StdAfx.h"

#include "TestExecApi.h"
#include "Ddp_AC_Verify.h"
#include "TDS510A.H"
#include <sys/timeb.h>


#ifndef WIN32
#include "TraceMessage.h"
#include "DLog.h"
#endif
// Local Utilities

BOOL skip_all_level2_tests (void)
{
	BOOL	skip_driver_skew_test = false;
	BOOL	skip_driver_waveshape_test = false;
	char	test_name_buff[128],
			comment_buff[128];

	// Get skip test mode variables
		skip_driver_skew_test = tester->GetModeVarBool ("Skip_Driver_Skew_Test");
		if (skip_driver_skew_test) {
			sprintf (test_name_buff, "Ddp Driver Skew Test");
			sprintf (comment_buff," SKIPPED");
			TraceMessage (strcat(test_name_buff,comment_buff), MESSAGE_TYPE_WARNING);
			tester->DLog(dlogNumber, test_name_buff, comment_buff);
		}
		skip_driver_waveshape_test = tester->GetModeVarBool ("Skip_Driver_Waveshape_Test");
		if (skip_driver_waveshape_test) {
			sprintf (test_name_buff, "Ddp Driver Waveshape Test");
			sprintf (comment_buff," SKIPPED");
			TraceMessage (strcat(test_name_buff,comment_buff), MESSAGE_TYPE_WARNING);
			tester->DLog(dlogNumber, test_name_buff, comment_buff);
		}
	// Skip all tests if you should
		if (skip_driver_skew_test && skip_driver_waveshape_test)
			return true;

	return false;
} // skip_all_level2_tests

BOOL skip_all_level1_tests (void)
{
	BOOL skip_comparator_skew_test = false;
	char	test_name_buff[128],
			comment_buff[128];

	// Get skip test mode variables
		skip_comparator_skew_test = tester->GetModeVarBool ("Skip_Comparator_Skew_Test");
		if (skip_comparator_skew_test) {
			sprintf (test_name_buff, "Ddp Comparator Skew Test");
			sprintf (comment_buff," SKIPPED");
			TraceMessage (strcat(test_name_buff,comment_buff), MESSAGE_TYPE_WARNING);
			tester->DLog(dlogNumber, test_name_buff, comment_buff);
			return TEST_SKIPPED;
		}
	// Skip all tests if you should
		if (skip_comparator_skew_test)
			return true;

	return false;
} // skip_all_level_tests

int init_scope_and_find_load_board (void)
{
	char			EdgeDir[10] = "STARTRISE";
	int				intStatus = 0,
					intAddrGPIB = INTADDRGPIB;
	double			dblVil = 0.0,
					dblVih = 2.4,
					dblMeasDelay;
	StiFlashHeader	dutHeader;
	SCOPE_MEASURE Measure = INIT_TDS510A;




	intStatus = Tds510a(intAddrGPIB, Measure, dblVil, dblVih, DBLTIMEBASE, &dblMeasDelay, EdgeDir);
	if (intStatus != 0) return TEST_ABORTED;
	WaitmSec( 10 );
/*
	// Check for DUT LOAD Board(Logic Analyzer)
	sba->ReadEEPromHeader  (0,dutHeader,INV_EEPROM_DUT_MAIN);
	// If DUT LOAD Board not detected ask
	if (strcmp("974-0220",dutHeader.GetPartNumber()) != 0) {
		intStatus = tester->PromptBox("DUT LOAD Board(974-0220) NOT FOUND, CONTINUE-YES, ABORT-NO",PB_YESNO);
		if (intStatus != PBR_YES)
			return TEST_ABORTED;
	} // if strcmp
*/
	ddp ->SetDutSite(true);		// Enable T0, A0, & A1 clocks at DUT site
//	SETDSQREG( dsq, DSQSlot, DSQ_SBI_CSR, 0x4 );	// Enable T0, A0, & A1 clocks at DUT site

	return TEST_PASSED;

} // init_scope_and_find_load_board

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
		ddp->C0Clock (TSET1, 5);			  // Set C0 = 5 mclk periods(10nS)
		ddp->T0Clock (TSET1, 2);			  // Set T0 = 2 c0clk periods
		ddp->ClockSelect (ALLPINS, DDP_T0);   // Set allpins at T0 rate

		ddp->A0Clock(10);
		ddp->A1Clock(10);
		ddp->SyncAllClocks();


	// Drive Enable Window:
		ddp->Delays (ALLPINS, TSET1, DDP_HIZ, 0.0, 1.0*1e-6, false);
	// Drive Data Window:
		ddp->Delays (ALLPINS, TSET1, DDP_DRIVE, DBLSTARTEDGE, DBLENDEDGE, true);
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

BOOL cal_find_edges_Cmp (const short chan_0base, double *CmpStartRise_location, double *CmpStartFall_location, double *CmpEndRise_location, double *CmpEndFall_location)
{

	char	pattern[16];
	char	edge_type[16];
	double	search_start_location,
			edge_found_location;

	// initialize edge measurements to a failed value of -1.0
		*CmpStartRise_location = *CmpStartFall_location = *CmpEndRise_location = *CmpEndFall_location = CAL_ERROR_VAL;


	// Starting position for a compare window to search for it's start edge
	// using the SuperNode start edge as a test signal.
		search_start_location = 10.0*1e-9;

	//find CmpStartRise edge
		sprintf (pattern, "CompHiAll");
		sprintf (edge_type, "CmpStartRise");
		if (edge_find( SN_CMP_THRESH_LEVEL, chan_0base, DDP_VOH, DDP_CLKE, search_start_location, edge_type, pattern, &edge_found_location ) == FALSE)
			return FALSE;
		*CmpStartRise_location = edge_found_location;

	//find CmpStartFall edge
		sprintf (pattern, "CompLoAll");
		sprintf (edge_type, "CmpStartFall");
		if (edge_find( SN_CMP_THRESH_LEVEL, chan_0base, DDP_VOL, DDP_CLKEC, search_start_location, edge_type, pattern, &edge_found_location ) == FALSE)
			return FALSE;
		*CmpStartFall_location = edge_found_location;

//	if (Measure_Cmp_End_Edges) {
		// Starting position for a compare window to search for it's end edge
		// using the SuperNode start edge as a test signal.
			search_start_location = 25.0 * 1e-9;

		//find CmpEndRise edge
			sprintf (pattern, "CompLoAll");
			sprintf (edge_type, "CmpEndRise");
			if (edge_find( SN_CMP_THRESH_LEVEL, chan_0base, DDP_VOL, DDP_CLKE, search_start_location, edge_type, pattern, &edge_found_location ) == FALSE)
				return FALSE;
			*CmpEndRise_location = edge_found_location;

		//find CmpEndFall edge
			sprintf (pattern, "CompHiAll");
			sprintf (edge_type, "CmpEndFall");
			if (edge_find( SN_CMP_THRESH_LEVEL, chan_0base, DDP_VOH, DDP_CLKEC, search_start_location, edge_type, pattern, &edge_found_location ) == FALSE)
				return FALSE;
			*CmpEndFall_location = edge_found_location;
//	} // if MEASURE_CMP_END_EDGES

	return TRUE;
}	// cal_find_edges_Cmp

BOOL edge_find( const double cmp_thresh, const int chan_0base,
				const DDP_REF reference, const DDP_FORMAT format, const double search_start_location,
				const char *edge_type, const char *pattern,
				double *found_edge )


{
	bool					was_edge_found,
							compare_edge,
							multiplex,
							compare_start_edge,
							compare_end_edge,
							use_Cmp_Cal_Factors;
	char					str_chan_0base[4],
							str_chan_1base[4],
							str_edge_find_fail_message[64],
							str_slot_and_chan[128];
	int						tset_address,
							hw_count_array[MAX_xPOINTS_ON_EDGE],
							hw_vernier_array[MAX_xPOINTS_ON_EDGE],
							search_index,
							search_range,
							dpc_slot_index,
							dpc_chan_0base,
							num_fails;
	double					edge_location,
							num_fails_array[MAX_yPOINTS_ON_EDGE],
							interpolated_edge_location,
							mclock_period;
	EDGE_SEARCH_DIRECTION	edge_search_direction;

multiplex = false;

	// Initialize temp variables.
		mclock_period = 1/MCLOCK_FREQ;
		dpc_slot_index = chan_0base / 16;
		dpc_chan_0base = chan_0base % 16;
		tset_address = 0;

		sprintf (str_chan_0base,"%d",chan_0base);
		sprintf (str_chan_1base,"%d",chan_0base+1);

	// Set up comparator thresholds for all channels to prevent them from triggering.
	// For "Allpins" Vil = 0.0V, Vih = 2.4V.
		ddp->SetRef( "Allpins", DDP_VOL, -1.0, true );
		ddp->SetRef( "Allpins", DDP_VOH, 5.0, true );
	// Set up one comparator threshold of chan_0base or chan_1base to trigger either Voh or Vol.
		if (multiplex)
			ddp->SetRef( str_chan_0base, reference, cmp_thresh, true );
		else
			ddp->SetRef( str_chan_1base, reference, cmp_thresh, true );

	// Set up drive format. 
		ddp->Format( "Allpins", format );
	// Mask failures for all channels.
		ddp->MaskChannels( "Allpins" );
	// Unmask failures for chan_1base.
		ddp->UnMaskChannels(str_chan_1base);

		WaitmSec(5);

	// Determine whether a compare_start edge is to be measured.
		compare_start_edge = false;
		if ((strcmp(edge_type, "CmpStartRise") == 0) || (strcmp(edge_type, "CmpStartFall")==0))
			compare_start_edge = true;

	// Determine whether a drive or compare edge is to be measured.
		compare_edge = false;
		if ((strcmp(edge_type, "CmpStartRise") == 0) || (strcmp(edge_type, "CmpStartFall")==0)
			|| (strcmp(edge_type, "CmpEndRise") == 0) || (strcmp(edge_type, "CmpEndFall")==0))
			compare_edge = true;

	// An edge is found by "walking" the compare window past a Test Signal.
	//
	// Super Node or TDR Test Signal ________________|~~~~~~~~~~~~~~~~~|_____________________
	// Compare_Window				 _____|~~~~|_________________________________
	//					   
	//			   					      ^
	//			  					      |__	'search_start_location' refers to the initial position
	//											of the start edge of the compare window.
	//
	// The 'edge_location' refers to the current position of the start edge of the compare window. 
	// The end edge of the compare window is always COMPARE_WINDOW larger than 'edge_location'. 
	
	// Perform an edge search in coarse increments.
		// Set 'edge_location' to an intial position.
			edge_location = search_start_location;
		// Set 'edge_search_direction' to FORWARD for a compare_start edge. 
		// Set 'edge_search_direction' to BACKWARD for a compare_end, drive_start, or drive_end edge. 
			if (compare_start_edge == true)
				edge_search_direction = FORWARD;
			else
				edge_search_direction = BACKWARD;
		// Do not use comparator calibration factors for any measurements.
			use_Cmp_Cal_Factors = false;
		// Search for the edge.
			was_edge_found = false;
			for ( search_index = 0;search_index < 25;search_index++ ) {
				if (Run_Burst(pattern, edge_location, edge_location + COMPARE_WINDOW, edge_type, chan_0base, use_Cmp_Cal_Factors) == FALSE)
					return FALSE;
				num_fails = ddp->HRAMNumberFailures();
				// Check for compare or drive edge.
				if (compare_edge) {
					// The compare coarse edge search is Fail to Pass. Break if measurement indicates Pass.
						if (num_fails == 0) {
							was_edge_found = true;
							break;
						} // if num_fails == 0
				} 
				else {
					// The drive coarse edge search is Pass to Fail. Break if measurement indicates Fail.
						if (num_fails == NUM_FAILS) {
							was_edge_found = true;
							break;
						} // if num_fails == NUM_FAILS
				} // if compare_edge
				// Move the compare window
					edge_location += (edge_search_direction * COARSE_EDGE_MOVEMENT);
			} // for search_index
		// Abort the test program if 'was_edge_found' is false.
			if (was_edge_found == false){
				strcpy(str_edge_find_fail_message, "Failed to Detect ");
				strcat (str_edge_find_fail_message, edge_type);
				strcat (str_edge_find_fail_message, " edge in 'find_edge' function");
				sprintf(str_slot_and_chan,"Slot %u, Pin %u",DPCSlotNum[dpc_slot_index], (dpc_chan_0base) + 1);
				tester->SetFailed ();
				tester->DLog (AUTONUM, str_edge_find_fail_message, str_slot_and_chan);
				return FALSE;
			} // if was_edge_found == false
		// Get a pointer(dpc) to the hardware address of the DPCs FEDEX CNT and VERNIER registers.
			SETPINREG (dpc, DPCSlotNum[dpc_slot_index], dpc_chan_0base, DPC_TIMING_SET_MEM_ADDR, tset_address);
		// Get the hardware position of the compare window's start edge and convert to a real time.
			hw_count_array[0] = GETPINREG (dpc, DPCSlotNum[dpc_slot_index], dpc_chan_0base, DPC_CMP_START_CNT_DELAY);
			hw_vernier_array[0] = GETPINREG (dpc, DPCSlotNum[dpc_slot_index], dpc_chan_0base, DPC_CMP_START_VER_DELAY);
			edge_location = (hw_count_array[0] * (mclock_period)) + (hw_vernier_array[0] * (VERNLSBNSEC * 1e-9));

	// Perform an edge search in fine increments.
		// Initialize the 'num_fails_array', 'hw_count_array', and 'hw_vernier_array' to zero.
		// The num_fails_array is an array of double(s) corresponding to the 'num_fails' of the
		// FEDEX at different hardware time settings. The hw_count_array is an array of unsigned
		// short(s) which contains the FEDEX COUNT hardware times at which the num_fails occurred.  The
		// hw_vernier_array is an array of unsigned short(s) which contains the FEDEX VERNIER hardware
		// times at which the num_fails occurred.
			for (search_index=0; search_index < MAX_yPOINTS_ON_EDGE; search_index++) {
				num_fails_array[search_index] = 0;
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
			if (compare_end_edge == true) {	
				edge_location -= (8*(VERNLSBNSEC * 1e-9));
				edge_search_direction = FORWARD;
			}
			else {
				edge_location += (8*(VERNLSBNSEC * 1e-9));
				edge_search_direction = BACKWARD;
			} // if compare_end_edge
		// Search for the edge.
			for ( search_index = 0;search_index < MAX_yPOINTS_ON_EDGE;search_index++ ) {
				if (Run_Burst(pattern, edge_location, edge_location + COMPARE_WINDOW, edge_type, chan_0base, use_Cmp_Cal_Factors) == FALSE)
					return FALSE;
				num_fails_array[search_index] = ddp->HRAMNumberFailures();
				// Load  the hw_count_array and hw_vernier_array with the 'END' CNT and VER for
				// a compare_end edge or the 'START' CNT and VER for a compare_start,
				// drive_start, or drive_end edge.
					if (compare_end_edge == true) {	
						hw_count_array[search_index] = GETPINREG (dpc, DPCSlotNum[dpc_slot_index], dpc_chan_0base, DPC_CMP_END_CNT_DELAY);
						hw_vernier_array[search_index] = GETPINREG (dpc, DPCSlotNum[dpc_slot_index], dpc_chan_0base, DPC_CMP_END_VER_DELAY);
					}
					else {
						hw_count_array[search_index] = GETPINREG (dpc, DPCSlotNum[dpc_slot_index], dpc_chan_0base, DPC_CMP_START_CNT_DELAY);
						hw_vernier_array[search_index] = GETPINREG (dpc, DPCSlotNum[dpc_slot_index], dpc_chan_0base, DPC_CMP_START_VER_DELAY);
					} // if compare_end_edge
				// The fine edge search is Pass to Fail. Break if measurement indicates Fail.
					if (num_fails_array[search_index] == NUM_FAILS) {
						search_range = search_index +1;
						break;
					} // if num_fails_array
				// Move the compare window
					edge_location += edge_search_direction * FINE_EDGE_MOVEMENT;
			} // for search_index

	// Interpolate the edge data in 'num_fails_array', 'hw_count_array', and 'hw_vernier_array'
	// to a straight line using	the least squares technique. Use the 50% point as the 'found_edge'.
		if (edge_interpolation(search_range, num_fails_array, hw_count_array, hw_vernier_array, 
			&interpolated_edge_location) == FALSE)
			return FALSE;

	*found_edge = interpolated_edge_location;

	return TRUE;
} //edge_find

BOOL Run_Burst(const char *burst_pattern, double start_edge, double stop_edge, const char *Edge, int chan_0base, bool Cmp_Cal_Factors)
{
	char			buf[16];
	int				bursting;
	double			start,time_diff;
	struct			timeb timebuffer;

	// Clear all failures
		ddp->ClearFails();
	// Clear all fails
		ddp->ClearAFR( "Allpins" );
	// Load edge current edge postion of compare window
		sprintf (buf,"%d",chan_0base+1);
		ddp->Delays( buf, "Tset1", DDP_COMPARE, start_edge, stop_edge, Cmp_Cal_Factors );
	// Run pattern
		ddp->BurstEnableAt(burst_pattern);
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

// edge_interpolation uses data in the 'loc_Num_Fails_Array', 'hw_count_array', and 'hw_vernier_array' to find the 50% point of
// a least squares straight line.
BOOL edge_interpolation(int data_range, double *Num_Fails_Array, int *hw_count_array, int *hw_vernier_array, double *interpolated_edge)
{
	bool	array_size_exceeded;
	int		i,
			j,
			edge_start,
			edge_end,
			numpoints_on_edge;
	double	mclock_period,
			loc_Num_Fails_Array[MAX_yPOINTS_ON_EDGE],
			loc_Time_Array[MAX_xPOINTS_ON_EDGE],
			SumXy=0,
			SumXSqr=0,
			SumX=0,
			SumY=0,
			slope=0,
			intercept=0;

	mclock_period = 1/MCLOCK_FREQ;

	// Map 'Num_Fails_Array' to 'loc_Num_Fails_Array'. This is for debug.
		for (i = 0; i < data_range; i++)
			loc_Num_Fails_Array[i] = Num_Fails_Array[i];

	// The 'num_fails' data in 'loc_Num_Fails_Array' is pass to fail. This means that
	// the array starts with multiple num_fails values of 0, and ends with one num_fails
	// value of 'NUM_FAILS' as determined by 'data_range'. The for loop looks for the first
	// non-zero num_fails value to determine 'edge_start'. edge_start is decremented to
	// include a single num_fails value of 0 in the edge data to be interpolated. The single
	// num_fails value of NUM_FAILS pointed at by 'edge_end' is used in the edge data.
	// The extra zero values in loc_Num_Fails_Array are ignored. 'numpoints_on_edge' is
	// the number of num_fails values on the edge.
		array_size_exceeded = false;
		for (i = 0; i < data_range; i++) {
			if (loc_Num_Fails_Array[i] != 0) {
				if (i == 0)
					edge_start = 0;
				else
					edge_start = i - 1;
				while (loc_Num_Fails_Array[i] != NUM_FAILS) {
					i++;
					if (i > MAX_yPOINTS_ON_EDGE - 1) {
						array_size_exceeded = true;
						break;
					}
				} // while loc_Num_Fails_Array
				// A failure indicates that the edge is not fully contained in the 'loc_Num_Fails_Array'. 
					if (array_size_exceeded) {
						tester->SetFailed ();
						tester->DLog (0,"loc_Num_Fails_Array size was violated in edge_interpolation function","");
						return FALSE;
					} // if array_size_exceeded
				edge_end = i;
				numpoints_on_edge = (edge_end - edge_start) + 1;
				break;
			} // if loc_Num_Fails_Array
		} // for i = 0

	// Map only the 'num_fails' values on the edge to the beginning of 'loc_Num_Fails_Array'.
		i = 0;
		for (j = edge_start; j < (edge_end + 1); j++) {
			loc_Num_Fails_Array[i] = Num_Fails_Array[j];
			i++;
		} // for j=edge_start

	// Convert only the 'hw_count_array' and 'hw_vernier_array' values on the edge to real
	// numbers and map them to the beginning of 'loc_Time_Array'.
		i = 0;
		for (j = edge_start; j < (edge_end + 1); j++) {
			loc_Time_Array[i] = hw_count_array[j] * mclock_period + hw_vernier_array[j] * (VERNLSBNSEC * 1e-9);
			i++;
		} // for j=edge_start

	// Using the 'loc_Num_Fails_Array'(y axis) and the 'loc_Time_Array'(x axis), compute the 
	// slope/intercept of a straight line using the least squares technique.
		for ( i= 0; i< numpoints_on_edge; i++ ) {
			SumX += loc_Time_Array[i];
			SumY += loc_Num_Fails_Array[i];
			SumXy += ( loc_Time_Array[i] * loc_Num_Fails_Array[i] );
			SumXSqr += ( loc_Time_Array[i] * loc_Time_Array[i] );
		} // for i=0

		slope = ( (numpoints_on_edge * SumXy) - (SumX * SumY) ) / ( (numpoints_on_edge * SumXSqr) - (SumX * SumX) );
		intercept = ( (SumXSqr * SumY) - ( SumXy * SumX ) ) / ( (numpoints_on_edge * SumXSqr) - (SumX * SumX) );

	// Obtain the time at which NUM_FAILS = 50%.
		if (slope != 0)
			*interpolated_edge = ((NUM_FAILS/2) - intercept)/slope;
		else
		{
			tester->SetFailed ();
			tester->DLog (0,"slope = 0 in edge_interpolation function","");
			return FALSE;
		} // if slope!=0

	return TRUE;
} // edge_interpolation

void Init_AC_Verify_arrays ( void )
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
} // Init_AC_Verify_arrays

int Init_AC_Verify ( void )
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
				dpcCount;
  DpcSys		*pDPC[ACTUAL_TESTHEAD_SLOTS];
  StiDpcBoard*	dpcBoard;
  StiFlashHeader eeprom;

	dlogNumber = 100;
	tester->DLog (dlogNumber, "Ddp_AC_Verify", INVALID_FLOAT, U_NULL, "STARTED");
	sprintf (buff,DDP_AC_VERIFY_VERSION_NUMBER);
	tester->DLog(AUTONUM,"Ddp_AC_Verify Rev.#",buff);
  	// Can not run this program on Poke Tester
	sba->ReadEEPromHeader  (0,eeprom,INV_EEPROM_BASE);
	if (strcmp("956-0192",eeprom.GetPartNumber()) != 0)	{ 
		tester->SetFailed();
		tester->DLog(AUTONUM,"Ddp_AC_Verify does not run on Poke","");
		return TEST_ABORTED;
	}
	if (ddp->ReadEEPromHeader(DSQSlot,eeprom) == STISTATUS_OK){
		sprintf (buff, "DSQ in SLOT %d S/N: %s.",DSQSlot, eeprom.GetSerialNumber ());
		tester->DLog(0,"Ddp_AC_Verify",buff);
	}

	// Reset all boards and Program Master Clock
		ddp->Reset();
		ddp->MasterClock( DDP_INTERNAL_CLOCK, MCLOCK_FREQ );

	// Get pin card slots, map pin cards, and map channels
		if (dpc_count == 0) {
			tester->SetFailed();
			tester->DLog(dlogNumber,"Ddp_AC_Verify","NO DPC Detected in the system, ABORTING");
			return TEST_ABORTED;
		} // if dpc_count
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
						intStatus = tester->PromptBox("Most Recent Calibration Failed, CONTINUE-YES, ABORT-NO",PB_YESNO);
						if (intStatus == PBR_YES)
							dpcBoard->SetCalibrated(CCV_PASSED);
						else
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
 		  sprintf (slot_num_buff, "%d", DPCSlotNum[i]);
		  tester->DLog (0,"    DPC in SLOT ", slot_num_buff);
		  // Identify board part serial number, part number. version, and revision
		  if (ddp->ReadEEPromHeader(DPCSlotNum[i],eeprom) == STISTATUS_ERROR) {
			tester->SetFailed();
			serial_number	= "xxxxxxxx";
			part_number		= "xxx-xxxx";
			version_number	= "xx";
			board_revision	= "xx";
			sprintf (buff, "S/N %s P/N: %s-%s Rev %s ",serial_number, part_number, version_number, board_revision);
			tester->DLog (0,"    DPC",buff);
		  } // if ddp->ReadEEPromHeader
		  else {
			serial_number	= eeprom.GetSerialNumber();
			part_number		= eeprom.GetPartNumber();
			version_number	= eeprom.GetBoardVersion();
			board_revision	= eeprom.GetBoardRevision();
			sprintf (buff, "DPC S/N %s",serial_number);
			tester->DLog(0, "    DDp_AC_Verify", buff);
			sprintf (buff, "DPC P/N %s", part_number);
			tester->DLog(0, "    DDp_AC_Verify", buff);
			sprintf (buff, "DPC Rev %s ",board_revision);
			tester->DLog(0, "    DDp_AC_Verify", buff);
		  } // else ddp->ReadEEPromHeader
		  DPCThermtest(DPCSlotNum[i],0);
		}
	StiDsqBoard& dsqBoard = (StiDsqBoard&) *dsq->GetBoard(DSQSlot);
	if (tester->GetModeVarBool (APPLY_AC_CAL_FACTORS)) {
		sprintf (buff, "APPLY_AC_CAL_FACTORS ON");
		dsqBoard.SetCalibrated(CCV_PASSED);
	} // if tester->GetModeVarBool
	else {
		sprintf (buff, "APPLY_AC_CAL_FACTORS OFF");
		dsqBoard.SetCalibrated(CCV_NOT_RUN);
	} // else tester->GetModeVarBool
	tester->DLog(AUTONUM, "DDp_AC_Verify",buff);

	GetFilePath(VERIFY_PATTERN_NAME, buff);
	if (ddp->PatternLoad( buff ) != STISTATUS_OK) {			// Load Pattern so we can set levels, delays and formats
		tester->SetFailed();
		tester->DLog (0,"DSQ Calibration","Pattern Load Problem, ABORT");
		return TEST_ABORTED;
	}
	if (ddp->PatternCurrent( buff ) != STISTATUS_OK) {
		tester->SetFailed();
		tester->DLog (0,"DSQ Calibration","Pattern Current Problem, ABORT");
		return TEST_ABORTED;
	}

	return TEST_PASSED;
} // Init_AC_Verify

// Calculate_AC_Drv_Skew' identifies the slowest drive edge(Most_Positive_Edge)
// and the fastest drive edge(Most_Negative_Edge) and takes the difference.
double Calculate_AC_Drv_Skew ( void )
{
 
 short  i;
 double Most_Positive_Edge; // Refers to the slowest drive edge in the system
 double Most_Negative_Edge; // Refers to the fastest drive edge in the system
 double Skew;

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

	// Find the Most_Negative_Edge of all drive edges.
    Most_Negative_Edge = gDelays[0].DrvStartRise;

    for (i = 0; i < (16 * dpc_count); i++) {
	    if (gDelays[i].DrvStartRise < Most_Negative_Edge)
		    Most_Negative_Edge = gDelays[i].DrvStartRise;

		if (gDelays[i].DrvStartFall < Most_Negative_Edge)
		    Most_Negative_Edge = gDelays[i].DrvStartFall;

	    if (gDelays[i].DrvEndRise < Most_Negative_Edge)
		    Most_Negative_Edge = gDelays[i].DrvEndRise;

	    if (gDelays[i].DrvEndFall < Most_Negative_Edge)
		    Most_Negative_Edge = gDelays[i].DrvEndFall;
	} // for i
	Skew = 0;
	Skew = Most_Positive_Edge - Most_Negative_Edge;
	if (tester->GetModeVarBool (APPLY_AC_CAL_FACTORS)) {
		g_passFlag &= tester->DLog (AUTONUM, "MostNegativeDriveEdge", Most_Negative_Edge, DRV_LO_LIMIT_RAW_CAL, DRV_HI_LIMIT_RAW_CAL, U_ns, "+/- 2nS range");
		g_passFlag &= tester->DLog (AUTONUM, "MostPositiveDriveEdge", Most_Positive_Edge, DRV_LO_LIMIT_RAW_CAL, DRV_HI_LIMIT_RAW_CAL, U_ns, "+/- 2nS range");
	} // if GetModeVarBool
	else {
		g_passFlag &= tester->DLog (AUTONUM, "MostNegativeDriveEdge", Most_Negative_Edge, DRV_LO_LIMIT_RAW, DRV_HI_LIMIT_RAW, U_ns, "+/- 2nS range");
		g_passFlag &= tester->DLog (AUTONUM, "MostPositiveDriveEdge", Most_Positive_Edge, DRV_LO_LIMIT_RAW, DRV_HI_LIMIT_RAW, U_ns, "+/- 2nS range");
	} // else GetModeVarBool
	return Skew;

} // Calculate_AC_Drv_Skew

// Calculate_AC_Cmp_Skew' identifies the slowest compare edge(Most_Positive_Edge)
// and the fastest compare edge(Most_Negative_Edge) and takes the difference.
double Calculate_AC_Cmp_Skew ( void )
{
 
 short  i;
 double Most_Positive_Edge; // Refers to the slowest compare edge in the system
 double Most_Negative_Edge; // Refers to the fastest compare edge in the system
 double Skew;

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
	Skew = 0;
	Skew = Most_Positive_Edge - Most_Negative_Edge;
	if (tester->GetModeVarBool (APPLY_AC_CAL_FACTORS)) {
		g_passFlag &= tester->DLog (AUTONUM, "MostNegativeCompareEdge(w/CmpStartRise)", Most_Negative_Edge, CMP_LO_LIMIT_RAW_CAL, CMP_HI_LIMIT_RAW_CAL, U_ns, "+/- 2nS range");
		g_passFlag &= tester->DLog (AUTONUM, "MostPositiveCompareEdge(w/CmpStartRise)", Most_Positive_Edge, CMP_LO_LIMIT_RAW_CAL, CMP_HI_LIMIT_RAW_CAL, U_ns, "+/- 2nS range");
	} // if tester->GetModeVarBool 
	else {
		g_passFlag &= tester->DLog (AUTONUM, "MostNegativeCompareEdge(w/CmpStartRise)", Most_Negative_Edge, CMP_LO_LIMIT_RAW, CMP_HI_LIMIT_RAW, U_ns, "+/- 2nS range");
		g_passFlag &= tester->DLog (AUTONUM, "MostPositiveCompareEdge(w/CmpStartRise)", Most_Positive_Edge, CMP_LO_LIMIT_RAW, CMP_HI_LIMIT_RAW, U_ns, "+/- 2nS range");
	} // else tester->GetModeVarBool
	return Skew;

} // Calculate_AC_Cmp_Skew

int Move_Channel_Probe (PROBE_SIGNAL Signal, short Channel)
{

	char		strCommand[80],
				buff[128];
	short 		intSlot,
				intPin;
	int			intStatus = 0;

	switch (Signal)
	{
		case Channel_1_T0:
			strcpy(strCommand, "Connect TDS510A Scope's Channel 1 Probe to T0_CLK");
			intStatus = tester->PromptBox(strCommand, PB_OKCANCEL);
			if (intStatus == PBR_CANCEL) return intStatus;
			break;
		case Channel_1:
			intSlot = Channel / 16;
			intSlot = DPCSlotNum[intSlot];
			sprintf(buff,"%u",intSlot);
			strcpy(strCommand, "Connect TDS510A Scope's Channel 1 Probe to Slot ");
			strcat(strCommand, buff);
			strcat(strCommand, ", Channel ");
			intPin = (Channel % 16) + 1;
			sprintf(buff,"%u",intPin);
			strcat (strCommand, buff);
			intStatus = tester->PromptBox(strCommand, PB_OKCANCEL);
			if (intStatus == PBR_CANCEL) return intStatus;
			break;
		case Channel_2:
			intSlot = Channel / 16;
			intSlot = DPCSlotNum[intSlot];
			sprintf(buff,"%u",intSlot);
			strcpy(strCommand, "Connect TDS510A Scope's Channel 2 Probe to Slot ");
			strcat(strCommand, buff);
			strcat(strCommand, ", Channel ");
			intPin = (Channel % 16) + 1;
			sprintf(buff,"%u",intPin);
			strcat (strCommand, buff);
			intStatus = tester->PromptBox(strCommand, PB_OKCANCEL);
			if (intStatus == PBR_CANCEL) return intStatus;
			break;
		case Jumper_1:
			intSlot = Channel / 16;
			intSlot = DPCSlotNum[intSlot];
			sprintf(buff,"%u",intSlot);
			strcpy(strCommand, "Connect the 1st end of the jumper to Slot ");
			strcat(strCommand, buff);
			strcat(strCommand, ", Channel 1.");
			intStatus = tester->PromptBox(strCommand, PB_OKCANCEL);
			if (intStatus == PBR_CANCEL) return intStatus;
			break;
		case Jumper_2:
			intSlot = Channel / 16;
			intSlot = DPCSlotNum[intSlot];
			sprintf(buff,"%u",intSlot);
			strcpy(strCommand, "Connect the 2nd end of the jumper to Slot ");
			strcat(strCommand, buff);
			strcat(strCommand, ", Channel ");
			intPin = (Channel % 16) + 1;
			sprintf(buff,"%u",intPin);
			strcat (strCommand, buff);
			intStatus = tester->PromptBox(strCommand, PB_OKCANCEL);
			if (intStatus == PBR_CANCEL) return intStatus;
			break;
	} // switch Signal
	return 0;
} // Move_Channel_Probe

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

	dlogNumber = 400;
	tester->DLog (dlogNumber, "DDp_AC_Verify", INVALID_FLOAT, U_NULL, "DATA REFERENCED TO Channel 1 DRV EDGE");
	if (tester->GetModeVarBool (APPLY_AC_CAL_FACTORS))
		sprintf (buff, "APPLY_AC_CAL_FACTORS ON");
	else 
		sprintf (buff, "APPLY_AC_CAL_FACTORS OFF");

	tester->DLog(AUTONUM, "DDp_AC_Verify",buff);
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
		if (tester->GetModeVarBool (APPLY_AC_CAL_FACTORS)) {
			g_passFlag &= tester->DLog (AUTONUM, "DrvStartRise", gDelays[i].DrvStartRise, DRV_LO_LIMIT_REF_CAL, DRV_HI_LIMIT_REF_CAL, U_ns, strCommand);
			g_passFlag &= tester->DLog (AUTONUM, "DrvStartFall", gDelays[i].DrvStartFall, DRV_LO_LIMIT_REF_CAL, DRV_HI_LIMIT_REF_CAL, U_ns, strCommand);
			g_passFlag &= tester->DLog (AUTONUM, "DrvEndRise", gDelays[i].DrvEndRise, DRV_LO_LIMIT_REF_CAL, DRV_HI_LIMIT_REF_CAL, U_ns, strCommand);
			g_passFlag &= tester->DLog (AUTONUM, "DrvEndFall", gDelays[i].DrvEndFall, DRV_LO_LIMIT_REF_CAL, DRV_HI_LIMIT_REF_CAL, U_ns, strCommand);
		} // if tester->GetModeVarBool
		else {
			g_passFlag &= tester->DLog (AUTONUM, "DrvStartRise", gDelays[i].DrvStartRise, DRV_LO_LIMIT_REF, DRV_HI_LIMIT_REF, U_ns, strCommand);
			g_passFlag &= tester->DLog (AUTONUM, "DrvStartFall", gDelays[i].DrvStartFall, DRV_LO_LIMIT_REF, DRV_HI_LIMIT_REF, U_ns, strCommand);
			g_passFlag &= tester->DLog (AUTONUM, "DrvEndRise", gDelays[i].DrvEndRise, DRV_LO_LIMIT_REF, DRV_HI_LIMIT_REF, U_ns, strCommand);
			g_passFlag &= tester->DLog (AUTONUM, "DrvEndFall", gDelays[i].DrvEndFall, DRV_LO_LIMIT_REF, DRV_HI_LIMIT_REF, U_ns, strCommand);
		} // else tester->GetModeVarBool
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
		if (tester->GetModeVarBool (APPLY_AC_CAL_FACTORS)) {
			g_passFlag &= tester->DLog (AUTONUM, "CmpStartRise", gDelays[i].CmpStartRise, CMP_LO_LIMIT_REF_CAL, CMP_HI_LIMIT_REF_CAL, U_ns, strCommand);
			g_passFlag &= tester->DLog (AUTONUM, "CmpStartFall", gDelays[i].CmpStartFall, CMP_LO_LIMIT_REF_CAL, CMP_HI_LIMIT_REF_CAL, U_ns, strCommand);
			g_passFlag &= tester->DLog (AUTONUM, "CmpEndRise", gDelays[i].CmpEndRise, CMP_LO_LIMIT_REF_CAL, CMP_HI_LIMIT_REF_CAL, U_ns, strCommand);
			g_passFlag &= tester->DLog (AUTONUM, "CmpEndFall", gDelays[i].CmpEndFall, CMP_LO_LIMIT_REF_CAL, CMP_HI_LIMIT_REF_CAL, U_ns, strCommand);
		} // if tester->GetModeVarBool
		else {
			g_passFlag &= tester->DLog (AUTONUM, "CmpStartRise", gDelays[i].CmpStartRise, CMP_LO_LIMIT_REF, CMP_HI_LIMIT_REF, U_ns, strCommand);
			g_passFlag &= tester->DLog (AUTONUM, "CmpStartFall", gDelays[i].CmpStartFall, CMP_LO_LIMIT_REF, CMP_HI_LIMIT_REF, U_ns, strCommand);
			g_passFlag &= tester->DLog (AUTONUM, "CmpEndRise", gDelays[i].CmpEndRise, CMP_LO_LIMIT_REF, CMP_HI_LIMIT_REF, U_ns, strCommand);
			g_passFlag &= tester->DLog (AUTONUM, "CmpEndFall", gDelays[i].CmpEndFall, CMP_LO_LIMIT_REF, CMP_HI_LIMIT_REF, U_ns, strCommand);
		} // else tester->GetModeVarBool
	} // for i
*/
	tester->DLog (AUTONUM, "DDp_AC_Verify", INVALID_FLOAT, U_NULL, "Channel 1 DrvStart Referenced Data Summary");
	if (tester->GetModeVarBool (APPLY_AC_CAL_FACTORS))
		sprintf (buff, "APPLY_AC_CAL_FACTORS ON");
	else
		sprintf (buff, "APPLY_AC_CAL_FACTORS OFF");

	tester->DLog(AUTONUM, "DDp_AC_Verify",buff);
	
	strcpy(strCommand, "Slot ");
	sprintf(buff,"%u",edges.DrvMinSlot);
	strcat(strCommand, buff);
	strcat(strCommand, ", Channel ");
	sprintf(buff,"%u",edges.DrvMinChannel);
	strcat (strCommand, buff);
	strcat(strCommand, ", Edge ");
	strcat (strCommand, edges.DrvMinName);
	if (tester->GetModeVarBool (APPLY_AC_CAL_FACTORS))
		g_passFlag &= tester->DLog (AUTONUM, "System DrvMinValue",	edges.DrvMinValue, DRV_LO_LIMIT_REF_CAL, DRV_HI_LIMIT_REF_CAL, U_ns, strCommand);
	else
		g_passFlag &= tester->DLog (AUTONUM, "System DrvMinValue",	edges.DrvMinValue, DRV_LO_LIMIT_REF, DRV_HI_LIMIT_REF, U_ns, strCommand);

	strcpy(strCommand, "Slot ");
	sprintf(buff,"%u",edges.DrvMaxSlot);
	strcat(strCommand, buff);
	strcat(strCommand, ", Channel ");
	sprintf(buff,"%u",edges.DrvMaxChannel);
	strcat (strCommand, buff);
	strcat(strCommand, ", Edge ");
	strcat (strCommand, edges.DrvMaxName);
	if (tester->GetModeVarBool (APPLY_AC_CAL_FACTORS))
		g_passFlag &= tester->DLog (AUTONUM, "System DrvMaxValue",	edges.DrvMaxValue, DRV_LO_LIMIT_REF_CAL, DRV_HI_LIMIT_REF_CAL, U_ns, strCommand);
	else
		g_passFlag &= tester->DLog (AUTONUM, "System DrvMaxValue",	edges.DrvMaxValue, DRV_LO_LIMIT_REF, DRV_HI_LIMIT_REF, U_ns, strCommand);

	if (tester->GetModeVarBool (APPLY_AC_CAL_FACTORS))
		g_passFlag &= tester->DLog (AUTONUM, "System DrvMeanValue",	edges.DrvMeanValue, DRV_LO_LIMIT_REF_CAL, DRV_HI_LIMIT_REF_CAL, U_ns, "");
	else
		g_passFlag &= tester->DLog (AUTONUM, "System DrvMeanValue",	edges.DrvMeanValue, DRV_LO_LIMIT_REF, DRV_HI_LIMIT_REF, U_ns, "");
	skew = edges.DrvMaxValue - edges.DrvMinValue;
	if (tester->GetModeVarBool (APPLY_AC_CAL_FACTORS))
		g_passFlag &= tester->DLog (AUTONUM, "System AC Drive Skew", skew, DRV_LO_LIMIT_SKEW_CAL, DRV_HI_LIMIT_SKEW_CAL, U_ns, "+/- 1nS range");
	else
		g_passFlag &= tester->DLog (AUTONUM, "System AC Drive Skew", skew, DRV_LO_LIMIT_SKEW, DRV_HI_LIMIT_SKEW, U_ns, "+/- 1nS range");

	strcpy(strCommand, "Slot ");
	sprintf(buff,"%u",edges.CmpMinSlot);
	strcat(strCommand, buff);
	strcat(strCommand, ", Channel ");
	sprintf(buff,"%u",edges.CmpMinChannel);
	strcat (strCommand, buff);
	strcat(strCommand, ", Edge ");
	strcat (strCommand, edges.CmpMinName);
	if (tester->GetModeVarBool (APPLY_AC_CAL_FACTORS))
		g_passFlag &= tester->DLog (AUTONUM, "System CmpMinValue",	edges.CmpMinValue, CMP_LO_LIMIT_REF_CAL, CMP_HI_LIMIT_REF_CAL, U_ns, strCommand);
	else
		g_passFlag &= tester->DLog (AUTONUM, "System CmpMinValue",	edges.CmpMinValue, CMP_LO_LIMIT_REF, CMP_HI_LIMIT_REF, U_ns, strCommand);

	strcpy(strCommand, "Slot ");
	sprintf(buff,"%u",edges.CmpMaxSlot);
	strcat(strCommand, buff);
	strcat(strCommand, ", Channel ");
	sprintf(buff,"%u",edges.CmpMaxChannel);
	strcat (strCommand, buff);
	strcat(strCommand, ", Edge ");
	strcat (strCommand, edges.CmpMaxName);
	if (tester->GetModeVarBool (APPLY_AC_CAL_FACTORS))
		g_passFlag &= tester->DLog (AUTONUM, "System CmpMaxValue",	edges.CmpMaxValue, CMP_LO_LIMIT_REF_CAL, CMP_HI_LIMIT_REF_CAL, U_ns, strCommand);
	else
		g_passFlag &= tester->DLog (AUTONUM, "System CmpMaxValue",	edges.CmpMaxValue, CMP_LO_LIMIT_REF, CMP_HI_LIMIT_REF, U_ns, strCommand);

	if (tester->GetModeVarBool (APPLY_AC_CAL_FACTORS))
		g_passFlag &= tester->DLog (AUTONUM, "System CmpMeanValue", edges.CmpMeanValue, CMP_LO_LIMIT_REF_CAL, CMP_HI_LIMIT_REF_CAL, U_ns, "");
	else 
		g_passFlag &= tester->DLog (AUTONUM, "System CmpMeanValue", edges.CmpMeanValue, CMP_LO_LIMIT_REF, CMP_HI_LIMIT_REF, U_ns, "");

	skew = edges.CmpMaxValue - edges.CmpMinValue;
	if (tester->GetModeVarBool (APPLY_AC_CAL_FACTORS))
		g_passFlag &= tester->DLog (AUTONUM, "System AC Compare Skew", skew, CMP_LO_LIMIT_SKEW_CAL, CMP_HI_LIMIT_SKEW_CAL, U_ns, "+/- 1nS range");
	else 
		g_passFlag &= tester->DLog (AUTONUM, "System AC Compare Skew", skew, CMP_LO_LIMIT_SKEW, CMP_HI_LIMIT_SKEW, U_ns, "+/- 1nS range");
} // DataLog_The_Results
