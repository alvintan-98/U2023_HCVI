/*
 * Copyright (c) 2002 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 

#include "stdafx.h"
#include <sys/timeb.h>
#include "TestExecApi.h"
#include "Fedex_Characterization.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

// GLOBALs for TestScape
DWORD procId;			// needed to connect to the plotter

// GLOBALs for Program
int 			DPCSlotNum[ACTUAL_TESTHEAD_SLOTS];
int				dlogNumber;
DpcSys			*pDPC[ACTUAL_TESTHEAD_SLOTS];
all_delays		gDelays[MAX_CHAN];

// FUNCTIONs
BOOL Fedex_Characterization ();

// Local Utilities
void Init_Fedex_Characterization (void);
int DPCThermtest (int slot, int dlogNumber);
void dd_init (void);
void delay_func_setup (void);
void level_func_setup (void);
BOOL cal_find_edges_Cmp( const int chan_0base, double *CmpStartRise_location, double *CmpStartFall_location, double *CmpEndRise_location, double *CmpEndFall_location, bool Measure_End_Edges );
BOOL Run_Burst(const char *burst_pattern, double start_edge, double stop_edge, const char *Edge, int chan_0base, bool use_Cmp_Cal_Factors);
BOOL edge_interpolation(int index, double *Num_Fails_Array, unsigned short *Time_Array, double *interpolated_edge);
BOOL edge_find( const double cmp_thresh, const int chan_0base,
				const DDP_REF reference, const DDP_FORMAT format, const double search_start_location,
				const char *edge_type, const char *pattern, double *found_edge );

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{   // Executed once when this Program is loaded.
    testExec = testExecutive;   // Do not remove this line.
	procId = GetCurrentProcessId();		// needed to connect to the plotter
    tester = new StiTesterApi(*testExec, *sba); // API
	ddp->Init ();
}

extern "C" TESTAPP_API void RunTest() 
{   // Main Test Program Start 
    Fedex_Characterization ();
}

extern "C" TESTAPP_API BOOL EndTest() 
{   // Executed when RunTest ends
	return TRUE;
}

extern "C" TESTAPP_API void UnLoadTest() 
{   // Executed when this Program is unloaded.
    delete tester;
}

// PROGRAM

/* Fedex Characterization measures the 4 edges of the compare window as seen by the FEDEX chip
   observing a calibrated SuperNode. The differences between the CmpHi and
   CmpLo path for the start and end edges are reported for each of the chip's 4 channels.
*/

/* Assumptions :
	For use on POKE tester w/ Sequencer, DPC FEDEX test bed, and 2 paddle cards.
	100 MHz only
	T0 = C0
	15 channels form SuperNode(SN), one channel used for receiver.
	All drive edges set to 2.4V only. Compare edge threshold set to 1.08V only.(1.2V minus 10% for 5 ohm 
	series resistance in receiver's path.)
	CLKE or CLKEC format. SN driven at time = 0 with Calibration Factors applied.
*/

BOOL Fedex_Characterization ()
{
  bool			Measure_End_Edges;
  char			buff[128],test_name_buff[128],slot_num_buff[32];
  short 		i,j,intSlot;
  int			slot;
  int			dpcCount;
  const char *	serial_number;
  const char *	part_number;
  const char *	version_number;
  const char *	board_revision;
  StiFlashHeader eeprom;
  StiDpcBoard*		dpcBoard;
  int   unit, pin;

	//For use on POKE tester
//		slot = SLOT_10;
		slot = SLOT_11;

	// Initialize gDelays structure. gDelays holds edge measurements
		Init_Fedex_Characterization();

	// DLog beginning of Fedex characterization test and SW revision number
		dlogNumber = 100;
		tester->DLog (dlogNumber, "Fedex Characterization", INVALID_FLOAT, U_NULL, "STARTED");
		sprintf (buff,FEDEX_CHARACTERIZATION_VERSION_NUMBER);
		tester->DLog(AUTONUM,"Fedex Characterization Rev.#",buff);

	// Reset DSQ and Program Master Clock
		ddp->Reset(DDP_DSQ_BOARD);
		ddp->MasterClock( DDP_INTERNAL_CLOCK, MCLOCK_FREQ );


	// dpc_count is a global variable initialized in DDPDLL_API
	// Abort the test program if no DPCs are present
		if (dpc_count == 0) {
			sprintf (buff, "NO DPC Detected in the system, ABORTING");
			TraceMessage (buff, MESSAGE_TYPE_FATAL);
			return FALSE;
		}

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
				dpcBoard = dpc->GetBoard(DPCSlotNum[dpcCount]);
				if (dpcBoard) {
					CCV_STATE  STATUS;
					STATUS = dpcBoard->GetCalibrated();
					if (STATUS != CCV_PASSED) {
						tester->DLog (0, "DPC NOT CALIBRATED", "ABORT");
						return FALSE;
					}
				}
				pDPC[dpcCount] = dpc_cards[dpcCount];
				dpcCount++;
			}
		}
		for (i = 0; i < dpc_count; i++) {
			intSlot = DPCSlotNum[i];
			sprintf (slot_num_buff, "DPC in SLOT %d", intSlot);
			// Identify board serial number, part number. version, and revision
			if (ddp->ReadEEPromHeader(intSlot,eeprom) == STISTATUS_ERROR) {
				tester->SetFailed();
				serial_number	= "xxxxxxxx";
				part_number		= "xxx-xxxx";
				version_number	= "xx";
				board_revision	= "xx";
				sprintf (test_name_buff, "DPC Serial #: %s Part #: %s-%s Rev. #: %s ",serial_number, part_number, version_number, board_revision);
				TraceMessage (test_name_buff, MESSAGE_TYPE_ERROR);
			} // if ddp->ReadEEPromHeader
			else {
				serial_number	= eeprom.GetSerialNumber();
				part_number		= eeprom.GetPartNumber();
				version_number	= eeprom.GetBoardVersion();
				board_revision	= eeprom.GetBoardRevision();
				sprintf (test_name_buff, "DPC Serial #: %s Part #: %s-%s Rev. #: %s ",serial_number, part_number, version_number, board_revision);
				TraceMessage (test_name_buff, MESSAGE_TYPE_INFO);
			} // else ddp->ReadEEPromHeader
			tester->DLog(AUTONUM, test_name_buff, slot_num_buff);
			DPCThermtest(intSlot,AUTONUM);
		}

	for (i = 0; i < dpc_count; i++) {	// For every Board in the Card Cage
		pDPC[i] = (dpc_cards[i]);
		for (j = 1; j <= 16; j++) { 	// Map All 16 Channels
			ddp->DutPin(1,(DPCSlotNum[i]),j, &pin);
			if ( pin > 0 )
				ddp->UnMapDutPin(1, pin);

			// Mapped (Virtual) Pin, Slot Number, Physical Pin
			if (ddp->MapDUTPin( ((i * 16) + j) , (DPCSlotNum[i]), j ) != 0) {
				sprintf (buff, "MapDUTPin Return Error");
				TraceMessage (buff, MESSAGE_TYPE_FATAL);
				return FALSE;
			}
		}
	}
	GetFilePath(FEDEX_CHARACTERIZATION_PATTERN_NAME,buff);
	if (ddp->PatternLoad( buff ) != 0) {
		sprintf (buff, "PatternLoad Return Error");
		TraceMessage (buff, MESSAGE_TYPE_FATAL);
		return FALSE;
	}
	if (ddp->PatternCurrent( buff ) != 0) {
		sprintf (buff, "PatternCurrent Return Error");
		TraceMessage (buff, MESSAGE_TYPE_FATAL);
		return FALSE;
	}

	StiDsqBoard& dsqBoard = (StiDsqBoard&) *dsq->GetBoard(slot);
	if (tester->GetModeVarBool (APPLY_AC_CAL_FACTORS)) {
		sprintf (buff, "APPLY_AC_CAL_FACTORS ON");
		dsqBoard.SetCalibrated(CCV_PASSED);
	}
	else {
		sprintf (buff, "APPLY_AC_CAL_FACTORS OFF");
		dsqBoard.SetCalibrated(CCV_NOT_RUN);
	}
	tester->DLog(AUTONUM, "Fedex Characterization",buff);

	// Set up the levels, delays and formats
	    dd_init();
	// Turn off all pin electronics loads
		ddp->SetUserPinControl( "Allpins", DDP_LOAD_OFF );
	// Close all drive relays to the Super Node(SN)
		ddp->PinRelayState( "Allpins", DDP_DRIVE_SENSE );
	// Set all pins to run under pattern control and intialize them to logic low
		ddp->SetPatternPinControl( "Allpins", DDP_DATA_LOW );
		ddp->SetPatternPinControl( "Allpins", DDP_DRIVER_ON );
	// Open the GND relay on the DUT Load board. Ensures SN is not grounded
		sba->WriteDutBusRegister(1,0x00);
		WaitmSec( 10 );
	//Measure and DLog comparator start and end edges for each channel
		for (i = 0; i < MAX_CHAN; i++) {
			sprintf (buff,"%d",i+1);
			// Release channel under test from pattern control, set to pin control, and initialize to logic low
				ddp->SetUserPinControl( buff, DDP_DATA_LOW );
				ddp->SetUserPinControl( buff, DDP_DRIVER_ON );
				WaitmSec( 10 );
			// Measure start and end edges for channel i
				Measure_End_Edges = true;
				if (cal_find_edges_Cmp( i, &(gDelays[i].CmpStartRise), &(gDelays[i].CmpStartFall), &(gDelays[i].CmpEndRise), &(gDelays[i].CmpEndFall), Measure_End_Edges) == FALSE)
				{
					tester->SetFailed ();
					sprintf (buff,"Slot %d",slot);
					tester->DLog (AUTONUM, "DSQ CMP Edge",buff);
					return FALSE;
				}
			// DLog start and end edges for channel i
				sprintf(buff,"Slot %u, Pin %u",DPCSlotNum[i / 16], (i % 16) + 1);
				tester->DLog ((200 + i), "CmpStartRise", gDelays[i].CmpStartRise, -1.0 * 1e-9, 18.0 * 1e-9, U_ns, buff);
				tester->DLog ((300 + i), "CmpStartFall", gDelays[i].CmpStartFall, -1.0 * 1e-9, 18.0 * 1e-9, U_ns, buff);
				tester->DLog ((400 + i), "CmpEndRise", gDelays[i].CmpEndRise, -1.0 * 1e-9, 18.0 * 1e-9, U_ns, buff);
				tester->DLog ((500 + i), "CmpEndFall", gDelays[i].CmpEndFall, -1.0 * 1e-9, 18.0 * 1e-9, U_ns, buff);
			// Release channel under test from pin control, set to pattern control, and initialize to logic low
				sprintf (buff,"%d",i+1);
				ddp->SetPatternPinControl( buff, DDP_DATA_LOW );	 // cleanup
				ddp->SetPatternPinControl( buff, DDP_DRIVER_ON );	// Release CUT to Pattern Control
				WaitmSec(5);
		}
	// DLog start and end edge deltas for channel i
		for (i = 0; i < MAX_CHAN; i++) {
			sprintf(buff,"Slot %u, Pin %u",DPCSlotNum[i / 16], (i % 16) + 1);
			tester->DLog ((600 + i), "CmpStartRise - CmpStartFall", (gDelays[i].CmpStartRise - gDelays[i].CmpStartFall), 0.0 * 1e-9, 1.2 * 1e-9, U_ns, buff);
			tester->DLog ((700 + i), "CmpEndFall - CmpEndRise", (gDelays[i].CmpEndFall - gDelays[i].CmpEndRise), 0.0 * 1e-9, 1.2 * 1e-9, U_ns, buff);
		}

  return TRUE;
}

// Local Utilities

void Init_Fedex_Characterization ( void )
{
	short	i;

	// Initialize gDelays structure. gDelays holds edge measurements
		for (i = 0; i < MAX_CHAN; i++) {
			gDelays[i].CmpStartRise = 0.0;
			gDelays[i].CmpStartFall = 0.0;
			gDelays[i].CmpEndRise = 0.0;
			gDelays[i].CmpEndFall = 0.0;
		}
	// Stop any pre-existing pattern bursts
		if (ddp->BurstInProgress())
			ddp->ForceIdle();
	return;
} // Init_Fedex_Characterization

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

void dd_init (void)
{
	// Set up the levels, delays and formats
		delay_func_setup(); 				// set the clocks and delays
		level_func_setup(); 				// set the drive, compare, load levels
		ddp->Format (ALLPINS, DDP_NRZ); 	// set non-return to zero format
	// Disable keepalive
		ddp->KeepAliveTset (TSET1); 		// Assign keep alive tset = 1
		ddp->KeepAliveDisable(ALLPINS); 	// Disable keep alive
		ddp->KeepAlive (ALLPINS, DDP_P);	// Set keepalive/idle data to previous
	// Open all relays, Clear all failures, and release all pins from pin control
		ddp->ClearRelays();
		ddp->ClearFails();
		ddp->ClearUserPinControl (ALLPINS);
} // dd_init

void delay_func_setup (void)
{
	// The period and edge delays are programmed as shown below:
	//
	//				   T0					T0					T0
	//				   |  |  |	|  |  |  |	|  |  |  |	|  |  |  | 
	//
	// Tset1 Drive Period  
	// Driver_En   ____|~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~|_________
	// Drive_Data  _______|~~~~~~~~~~~~~~~~~|_____________________
	// Compare_Window _______|~~|_________________________________
	//

	// Set up the clocks 
		ddp->C0Clock (TSET1, 20);			  // Set C0 = 5 mclk periods(10nS)
		ddp->T0Clock (TSET1, 1);			  // Set T0 = 2 c0clk periods
		ddp->ClockSelect (ALLPINS, DDP_T0);   // Set allpins at T0 rate
	// Set up Drive period with TSET 1
		// Drive Enable Window
			ddp->Delays (ALLPINS, TSET1, DDP_HIZ, 0.0, 1.0*1e-6, true);
		// Drive Data Window
			ddp->Delays (ALLPINS, TSET1, DDP_DRIVE, DBLSTARTEDGE, DBLENDEDGE, true);
		// Compare Window
			ddp->Delays (ALLPINS, TSET1, DDP_COMPARE, 100.0*1e-9, 115.0*1e-9, true);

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

} // level_func_setup

BOOL cal_find_edges_Cmp( const int chan_0base, double *CmpStartRise_location, double *CmpStartFall_location, double *CmpEndRise_location, double *CmpEndFall_location, bool Measure_End_Edges )
{

	char	pattern[16];
	char	edge_type[16];
	int		apply_ac_cal_factors;
	double	search_start_location,
			edge_found_location;

	// initialize edge measurements to a failed value of -0.001
		*CmpStartRise_location = *CmpStartFall_location = *CmpEndRise_location = *CmpEndFall_location = CAL_ERROR_VAL;
	// initialize apply_ac_cal_factors variable
		apply_ac_cal_factors = tester->GetModeVarBool (APPLY_AC_CAL_FACTORS);


	// Starting position for a compare window to search for it's start edge
	// using the SuperNode as a test signal.
		search_start_location = DBLSTARTEDGE + 10.0*1e-9;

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

	if (Measure_End_Edges = true) {
		// Starting position for a compare window to search for it's end edge
		// using the SuperNode as a test signal.
			search_start_location = DBLSTARTEDGE + 25.0 * 1e-9;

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
	} // if Measure_End_Edges

	return TRUE;
}	// cal_find_edges_Cmp

BOOL edge_find( const double cmp_thresh, const int chan_0base,
				const DDP_REF reference, const DDP_FORMAT format, const double search_start_location,
				const char *edge_type, const char *pattern,
				double *found_edge )


{
	bool					was_edge_found,
							looking_for_start_edge,
							use_Cmp_Cal_Factors;
	char					str_chan_1base[4],
							str_edge_find_fail_message[64],
							str_slot_and_chan[128];
	unsigned short			tset_address, time_array[REG_POINTS_ON_EDGE];
	int						i,
							index,
							search_index,
							chan,
							apply_ac_cal_factors,
							num_fail_trials,
							num_fails,
							status;
	double					edge_location,
							interpolated_edge_location,
							num_fails_array[POINTS_ON_EDGE],
							period;
	EDGE_SEARCH_DIRECTION	edge_search_direction;
	StiDpcBoard*			dpcBoard;

	period = 1/MCLOCK_FREQ;

	chan = chan_0base % 16;
	tset_address = 0;

	//Set up comparator thresholds for all channels to prevent them from triggering.
		status = ddp->SetRef( "Allpins", DDP_VOL, -1.0, true );
		status = ddp->SetRef( "Allpins", DDP_VOH, 5.0, true );
	//Set up one comparator threshold of chan_0base to trigger either Voh or Vol.
		sprintf (str_chan_1base,"%d",chan_0base+1);
		status = ddp->SetRef( str_chan_1base, reference, cmp_thresh, true );
		WaitmSec(5);

	//Set up drive format. 
		status = ddp->Format( "Allpins", format );
	//Mask failures for all channels.
		status = ddp->MaskChannels( "Allpins" );
	//Unmask failures for chan_0base.
		status = ddp->UnMaskChannels( str_chan_1base );
	
	// Determine if the edge to be found is a start or an end edge.
		looking_for_start_edge = false;
		if ((strcmp(edge_type, "CmpStartRise") == 0) || (strcmp(edge_type, "CmpStartFall")==0))
			looking_for_start_edge = true;

	// An edge is found by "walking" the compare window past a Test Signal.
	//
	// Super Node or TDR Test Signal ________________|~~~~~~~~~~~~~~~~~|_____________________
	// Compare_Window				 _____|~~~~|_________________________________
	//					   
	//			   					      ^
	//			  					      |__	'search_start_location' refers to the initial position
	//											of the start edge of the compare window.
	//
	// The 'edge_location' refers to the current position of the start edge of the compare window. The end edge
	// of the compare window is always COMPARE_WINDOW larger than 'edge_location'. 
	
	// Perform an edge search in coarse increments.
		// Set 'edge_location' to an intial position.
			edge_location = search_start_location;
		// Set 'edge_search_direction' to look for either a start or an end edge.
			was_edge_found = false;
			if (looking_for_start_edge == true)
				edge_search_direction = FORWARD;
			else
				edge_search_direction = BACKWARD;
		// Do not use comparator calibration factors for any measurements.
			use_Cmp_Cal_Factors = false;
		// Search for the edge.
			for ( search_index = 0;search_index < 25;search_index++ ) {
				if (Run_Burst(pattern, edge_location, edge_location + COMPARE_WINDOW, edge_type, chan_0base, use_Cmp_Cal_Factors) == FALSE)
					return FALSE;
				num_fails = ddp->HRAMNumberFailures();
				// The edge search is Fail to Pass. Break if multiple measurements indicate Pass.
					if (num_fails == 0) {
						was_edge_found = true;
						break;
					} // if num_fails==0
				// Move the compare window
					edge_location += (edge_search_direction * COARSE_EDGE_MOVEMENT);
			} // for search_index
		// Abort the test program if 'was_edge_found' is false.
			if (was_edge_found == false){
				strcpy(str_edge_find_fail_message, "Failed to Detect ");
				strcat (str_edge_find_fail_message, edge_type);
				strcat (str_edge_find_fail_message, " edge in 'find_edge' function");
				sprintf(str_slot_and_chan,"Slot %u, Pin %u",DPCSlotNum[chan_0base / 16], (chan_0base % 16) + 1);
				tester->SetFailed ();
				tester->DLog (AUTONUM, str_edge_find_fail_message, str_slot_and_chan);
				return FALSE;
			} // if was_edge_found==false
		// Get the hardware position of the compare window's start edge and convert to a real time.
			SETPINREG (dpc, DPCSlotNum[chan_0base / 16], chan, DPC_TIMING_SET_MEM_ADDR, tset_address);
			time_array[0] = GETPINREG (dpc, DPCSlotNum[chan_0base / 16], chan, DPC_CMP_START_CNT_DELAY);
			time_array[1] = GETPINREG (dpc, DPCSlotNum[chan_0base / 16], chan, DPC_CMP_START_VER_DELAY);
			edge_location = (time_array[0] * (period)) + (time_array[1] * (VERNLSBNSEC * 1e-9));

	// Perform an edge search in fine increments.
		// Initialize the 'num_fails_array' and 'time_array' to zero. The num_fails_array is an array of
		// double(s) corresponding to the 'num_fails' of the FEDEX at different hardware time settings. The
		// time_array is an array of unsigned short(s) which contain the COUNT and VERNIER hardware
		// times at which the num_fails occurred. The time_array is twice the size of the num_fails
		// array as there are a COUNT and VERNIER associated with each num_fail.
			index = 0;
			for (i=0; i < POINTS_ON_EDGE; i++)
				num_fails_array[i] = 0;
			for (i=0; i < POINTS_ON_EDGE*2; i++)
				time_array[i] = 0;
		// Initialize 'edge_location'. Adding 2 LSBs guarantees the edge_location is not along the
		// edge of the Test Signal.
		// Set 'edge_search_direction' to look for either a start or an end edge.
			if (looking_for_start_edge == true) {	
				edge_location += (2*(VERNLSBNSEC * 1e-9));
				edge_search_direction = BACKWARD;
			}
			else {
				edge_location -= (2*(VERNLSBNSEC * 1e-9));
				edge_search_direction = FORWARD;
			} // if looking_for_start_edge
		// Get a pointer to the hardware address of the DPCs CNT and VERNIER
			SETPINREG (dpc, DPCSlotNum[chan_0base / 16], chan, DPC_TIMING_SET_MEM_ADDR, tset_address);
		// Search for the edge.
			for ( search_index = 0;search_index < POINTS_ON_EDGE;search_index++ ) {
				// Measure 'num_fails' multiple times to obtain an average value
					for( num_fail_trials = 0; num_fail_trials < MAX_NUM_FAIL_TRIALS; num_fail_trials++ ) {
						if (Run_Burst(pattern, edge_location, edge_location + COMPARE_WINDOW, edge_type, chan_0base, use_Cmp_Cal_Factors) == FALSE)
							return FALSE;
						num_fails = ddp->HRAMNumberFailures();
						num_fails_array[index] += num_fails;
					} // for num_fail_trials
					num_fails_array[index] = num_fails_array[index] / MAX_NUM_FAIL_TRIALS;

				// Load  time_array with the CNT and VERNIER for either the comparator's start or end edge
					if (looking_for_start_edge == true) {	
						time_array[index*2] = GETPINREG (dpc, DPCSlotNum[chan_0base / 16], chan, DPC_CMP_START_CNT_DELAY);
						time_array[index*2 + 1] = GETPINREG (dpc, DPCSlotNum[chan_0base / 16], chan, DPC_CMP_START_VER_DELAY);
					}
					else {
						time_array[index*2] = GETPINREG (dpc, DPCSlotNum[chan_0base / 16], chan, DPC_CMP_END_CNT_DELAY);
						time_array[index*2 + 1] = GETPINREG (dpc, DPCSlotNum[chan_0base / 16], chan, DPC_CMP_END_VER_DELAY);
					} // if looking_for_start_edge
				// The edge search is Pass to Fail. Break if multiple measurements indicate Fail.
					if (num_fails_array[index] == NUM_FAILS) {	// failing
						index++;
						break;
					}
				// 'Index' counts the number of points along the edge of the Test Signal.
					index++;
				// Move the compare window
					edge_location += edge_search_direction * FINE_EDGE_MOVEMENT;
			} // for search_index

	// Interpolate the edge data in 'num_fails_array' and 'time_array' to a straight line using
	//	the least squares technique. Use the 50% point as the 'found_edge'.
		if (edge_interpolation(index, num_fails_array, time_array, &interpolated_edge_location) == FALSE)
			return FALSE;

	// If comparator cal factors are to be removed from the measurement, subtract out the hardware pin delays.
		apply_ac_cal_factors = tester->GetModeVarBool (APPLY_AC_CAL_FACTORS);
		dpcBoard = (StiDpcBoard*) dpc->GetBoard(DPCSlotNum[chan_0base/16]);
		if (apply_ac_cal_factors) {
			if (looking_for_start_edge == true)	
				*found_edge = interpolated_edge_location - (dpcBoard->GetCalibration()->GetPinDelay (chan_0base, DDP_COMPARE_START));
			else
				*found_edge = interpolated_edge_location - (dpcBoard->GetCalibration()->GetPinDelay (chan_0base, DDP_COMPARE_END));
		}

	return TRUE;
} //edge_find

BOOL Run_Burst(const char *burst_pattern, double start_edge, double stop_edge, const char *Edge, int chan_0base, bool Cmp_Cal_Factors)
{
	char			buff[128];
	int				bursting;
	double			start,time_diff;
	struct			timeb timebuffer;

	// Clear all failures
		ddp->ClearFails();
	// Clear all fails
		ddp->ClearAFR( "Allpins" );
	// Load edge current edge postion of compare window
		ddp->Delays( "Allpins", "Tset1", DDP_COMPARE, start_edge, stop_edge, Cmp_Cal_Factors );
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
			sprintf (buff,"Edge Pattern Time Out %s",Edge);
			strcat (buff,buff);
			tester->DLog (AUTONUM, "DSQ Calibration",buff);
			return FALSE;
		}
	return TRUE;
} //Run_Burst

// edge_interpolation uses data in the 'loc_Num_Fails_Array' and the 'Time_Array' to find the 50% point of
// a least squares straight line.
BOOL edge_interpolation(int index, double *Num_Fails_Array, unsigned short *Time_Array, double *interpolated_edge)
{
	int i, j, edge_start, edge_end, numpoints;
	double loc_Num_Fails_Array[POINTS_ON_EDGE], period, loc_Time_Array[POINTS_ON_EDGE];
	double SumXy=0,SumXSqr=0,SumX=0,SumY=0,m=0,b=0;

	period = 1/MCLOCK_FREQ;
	edge_start = 0;

	// Map 'Num_Fails_Array' to 'loc_Num_Fails_Array'. This is for debug. 
		for (i = 0; i < index; i++)
			loc_Num_Fails_Array[i] = Num_Fails_Array[i];

	// The 'num_fails' data in 'loc_Num_Fails_Array' is pass to fail. This means that the array starts
	//	with multiple num_fails values of 0, and ends with multiple num_fails values of 'NUM_FAILS'.
	//	The for loop looks for the first non-zero num_fails value to determine 'edge_start'. edge_start
	//	is decremented to include a single num_fails value of 0 in the edge data to be interpolated.
	//	A single num_fails value of NUM_FAILS pointed at by 'edge_end' is used in the edge data. The
	//	extra zeros and NUM_FAILS values in loc_Num_Fails_Array are ignored. 'numpoints' is the number of
	//	num_fails values on the edge.
		for (i = 0; i < index; i++) {
			if (loc_Num_Fails_Array[i] != 0) {
				if (i == 0)
					edge_start = 0;
				else
					edge_start = i - 1;
				while (loc_Num_Fails_Array[i] != NUM_FAILS) {
					i++;
					if (i > POINTS_ON_EDGE - 1)
						break;
				} // while loc_Num_Fails_Array
				// A failure indicates that the edge is not fully contained in the 'loc_Num_Fails_Array'. 
					if (i > POINTS_ON_EDGE - 2) {
						tester->SetFailed ();
						tester->DLog (0,"loc_Num_Fails_Array size was violated in edge_interpolation function","");
						return FALSE;
					}
				edge_end = i;
				numpoints = (edge_end - edge_start) + 1;
				break;
			} // if loc_Num_Fails_Array
		} // for i = 0

	// Map only the 'num_fails' values on the edge to the beginning of 'loc_Num_Fails_Array'.
		i = 0;
		for (j = edge_start; j < (edge_end + 1); j++) {
			loc_Num_Fails_Array[i] = Num_Fails_Array[j];
			i++;
		} // for j=edge_start

	// Convert only the 'Time_Array' values on the edge to real numbers and map them to
	//	the beginning of 'loc_Time_Array'.
		i = 0;
		for (j = edge_start; j < (edge_end + 1); j++) {
			loc_Time_Array[i] = Time_Array[j*2] * period + Time_Array[j*2 + 1] * (VERNLSBNSEC * 1e-9);
			i++;
		} // for j=edge_start

	// Using the 'loc_Num_Fails_Array'(y axis) and the 'loc_Time_Array'(x axis), compute the 
	// slope/intercept of a straight line using the least squares technique.
		for ( i= 0; i< numpoints; i++ ) {
			SumX += loc_Time_Array[i];
			SumY += loc_Num_Fails_Array[i];
			SumXy += ( loc_Time_Array[i] * loc_Num_Fails_Array[i] );
			SumXSqr += ( loc_Time_Array[i] * loc_Time_Array[i] );
		} // for i=0

		m = ( (numpoints * SumXy) - (SumX * SumY) ) / ( (numpoints * SumXSqr) - (SumX * SumX) );
		b = ( (SumXSqr * SumY) - ( SumXy * SumX ) ) / ( (numpoints * SumXSqr) - (SumX * SumX) );

	// Obtain the time at which NUM_FAILS = 50%.
		if (m != 0)
			*interpolated_edge = ((NUM_FAILS/2) - b)/m;
		else
		{
			tester->SetFailed ();
			tester->DLog (0,"slope = 0 in edge_interpolation function","");
			return FALSE;
		} // if m!=0

	return TRUE;
} // edge_interpolation



