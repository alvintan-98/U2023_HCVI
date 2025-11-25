/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#include "StdAfx.h"

#include "TestExecApi.h"

#include "../../Source/IDrivers/Dpc/DpcIDriver.h"
#include "../../Source/Core/DynamicDigital/Include/Pattern.h"
#include "../../Source/Core/DynamicDigital/Include/PatternList.h"

#include "MSVSDefs.h"
#include "DSQCalExtern.h"
#include <sys/timeb.h>

#include "DSQCalibration.h"

// Globals
BOOL			poky = FALSE;
BOOL			multiplex = FALSE;
int 			DPCSlotNum[ACTUAL_TESTHEAD_SLOTS];
int				dlogNumber,Iteration;
BOOL			g_DSQ_passFlag = TRUE;
BOOL			g_AC_passFlag = TRUE;
BOOL			g_TMU_passFlag = TRUE;
DpcSys			*pDPC[ACTUAL_TESTHEAD_SLOTS];
all_delays		gDelays[MAX_CHAN];
all_delays		gMultplexdDelays[MAX_CHAN];
all_delays		gACCalFactors[MAX_CHAN];
all_delays		gMultplexACCalFactors[MAX_CHAN];
double			cmp_start_lo_limit,cmp_start_hi_limit,cmp_stop_lo_limit,cmp_stop_hi_limit;
double			cmp_start_raw_lo_limit,cmp_start_raw_hi_limit,cmp_stop_raw_lo_limit,cmp_stop_raw_hi_limit;
double			drv_start_lo_limit,drv_start_hi_limit,drv_stop_lo_limit,drv_stop_hi_limit;
double			drv_start_raw_lo_limit,drv_start_raw_hi_limit,drv_stop_raw_lo_limit,drv_stop_raw_hi_limit;

// Local Utilities
BOOL Do_CMP_Channel ( short ch_num, int slot, BOOL Measure_Cmp_End_Edges);
BOOL Do_Mux_CMP_Channel ( short ch_num, int slot, BOOL Measure_Cmp_End_Edges);
BOOL Do_DRV_Channel ( short ch_num, int slot);
BOOL Do_Mux_DRV_Channel ( short ch_num, int slot);
void dd_init (BOOL CalFlag);
BOOL Init_DSQ_Cal ( int slot);
void delay_func_setup (BOOL CalFlag);
void level_func_setup (void);
BOOL cal_find_edges_Cmp( const int chan_0base, double *CmpStartRise_location, double *CmpStartFall_location, double *CmpEndRise_location, double *CmpEndFall_location, BOOL Measure_Cmp_End_Edges );
BOOL cal_find_edges_Drv( int slot, int chan_0base, double *DrvStartRise_location, double *DrvStartFall_location,
							double *DrvEndRise_location, double *DrvEndFall_location );
BOOL edge_find( const double cmp_thresh, const int chan_0base,
				const DDP_REF reference, const DDP_FORMAT format, const double search_start_location,
				const char *edge_type, const char *pattern, double *found_edge );
void Init_AC_Cal_arrays ( void );
BOOL Init_gDelays ( void );
int DPCThermtest (int slot, int dlogNumber);
void Generate_TDRtoSN_Cal_Factors ( void );
int DPCThermtest (int slot, int dlogNumber);
void Make_Ac_Cal_Measurements_Positive ( void );
BOOL ReadTMU_many (unsigned short readings, double * result);
BOOL Run_Burst(const char *burst_pattern, double start_edge, double stop_edge, const char *Edge, int chan_0base, bool use_Cmp_Cal_Factors);
BOOL edge_interpolation(int data_range, double *Num_Fails_Array, int *hw_count_array, int *hw_vernier_array, double *interpolated_edge);
BOOL DsqDLog (int testINumber, const char* testName, double value, double min, double max, STI_UNITS units, const char* comment = "None", BOOL display = TRUE);

void SetMultiplexDelay (const char * TsetName, const DDP_TIMING_EDGE EdgeType, 
		const double StartTime, const double EndTime, int chanNum);
BOOL SetAllMultiplexDelays (const char * TsetName, const DDP_TIMING_EDGE EdgeType, 
		const double StartTime, const double EndTime);

UINT DSQCalibrate (int slot)
{
  char			buff[128];
  char			Chan_Name[8];
  short 		i,j;
  unsigned short num_avg;
  int			slot_num;
  int			intStatus, testNum = 0;
  double		result;
  double		Ch0CmpHIStart;
  double		Ch0CmpHIStop;
  double		clock_divisor;
  double		Ch0CmpLOStart;
  double		Ch0CmpLOStop;
  StiFlashHeader eeprom;

  typedef struct
  {
	double	CmpXHi;
	double	CmpXLo;
  } tmu_edges;

  tmu_edges 	gTmuDelayCmp1HIStart[MAX_CHAN];
  tmu_edges 	gTmuDelayCmp1HIStop[MAX_CHAN];

  StiFlashHeader	dutHeader;


	// CODE STARTS HERE
	g_DSQ_passFlag = TRUE;			// reinit GLOBALs
	g_AC_passFlag = TRUE;
	g_TMU_passFlag = TRUE;
	poky = FALSE;
	multiplex = FALSE;
	if (!Init_DSQ_Cal ( slot)) {
		tester->SetFailed ();
		tester->DLog (0, "DSQ Calibration", "Initialization FAILED, ABORT");
		return CCV_FAILED;
	}
	// AC Calibrate DPC Boards
	if (!tester->GetModeVarBool (SKIP_DSQ_TEST)) {
		multiplex = FALSE;
		// Check for DUT LOAD Board only on Katana tester
		if (!poky) {
			sba->ReadEEPromHeader  (0,dutHeader,INV_EEPROM_DUT_MAIN);
			// If DUT LOAD Board not detected ask
			if (strcmp("974-0219",dutHeader.GetPartNumber()) != 0) {
				intStatus = tester->PromptBox("DD AC CAL LOAD BOARD (974-0219)  NOT FOUND, CONTINUE-YES, ABORT-NO",PB_YESNO);
				if (intStatus != PBR_YES) {
					tester->SetFailed ();
					tester->DLog (0, "DSQ Calibration", "ABORTED");
					return CCV_ABORTED;
				}
			}
		}
		StiDsqBoard& dsqBoard = (StiDsqBoard&) *dsq->GetBoard(slot);
		dsqBoard.SetCalibrated(CCV_NOT_RUN);
		Init_AC_Cal_arrays ( );
		for (i = 0; i < (16 * dpc_count);) {
			slot_num = DPCSlotNum[i/16];
			for (j=0;j<16;j++) {
				dpc->SetPinDelay(slot_num, j, DDP_DRIVE_START_RISE, 0.0);
				dpc->SetPinDelay(slot_num, j, DDP_DRIVE_START_FALL, 0.0);
				dpc->SetPinDelay(slot_num, j, DDP_DRIVE_END_RISE, 0.0);
				dpc->SetPinDelay(slot_num, j, DDP_DRIVE_END_FALL, 0.0);
				dpc->SetPinDelay(slot_num, j, DDP_COMPARE_START, 0.0);
				dpc->SetPinDelay(slot_num, j, DDP_COMPARE_END, 0.0);
				i++;
			}
		}
		// Iteration LOOP compensates for backplane timing between the boards
		// Used to align the edge at Summing Node
		for (Iteration = 0; Iteration < NUM_ITERATIONS; Iteration++) {
			tester->DLog (AUTONUM,"ITERATION LOOP",Iteration+1,U_INT);
			Init_gDelays();
			ddp->ClearRelays();
			ddp->PinRelayState( "Allpins", DDP_DRIVE_SENSE );	 // to the Super Node
			ddp->SetPatternPinControl( "Allpins", DDP_DATA_LOW );
			ddp->SetPatternPinControl( "Allpins", DDP_DRIVER_ON );
			ddp->SetUserPinControl( "Allpins", DDP_LOAD_OFF );
			sba->WriteDutBusRegister(1,0x00);	// Open the GND relay on the DUT LOAD BOARD
			WaitmSec( 10 );
			//************** COMPARATOR START & END EDGES **********************
			testNum = ((Iteration * 3) + 1) * 1000;
			tester->DLog (testNum, "    CMP Edge Raw Data","START");
			for (i = 0; i < (16 * dpc_count); i++) {
				if (!Do_CMP_Channel ( i, slot, MEASURE_CMP_END_EDGES)) {
					g_AC_passFlag &= FALSE;
					tester->SetFailed ();
					tester->DLog (0, "DSQ Calibration", "FAILED");
					if (tester->GetModeVarBool (NO_STOP_ON_ERROR) == FALSE)
						return CCV_FAILED;
				}
				if (((i+1)%2) == 0) {			// For mux'able channels
					if (Iteration != 0)			// For iterations 1,2 and 3
						SetMultiplexDelay ("Tset1", DDP_DRIVE, 0.0, 100e-9, i);
					if (!Do_Mux_CMP_Channel ( i, slot, MEASURE_CMP_END_EDGES)) {
						g_AC_passFlag &= FALSE;
						tester->SetFailed ();
						tester->DLog (0, "DSQ Calibration", "FAILED");
						if (tester->GetModeVarBool (NO_STOP_ON_ERROR) == FALSE)
							return CCV_FAILED;
					}
					else {						// If measured OK reset delay back to non mux'ed
						if (Iteration != 0) {
							sprintf (Chan_Name, "%d", i+1);
							ddp->Delays( Chan_Name, "Tset1", DDP_DRIVE,	0.0,  100.0 * 1e-9 );
						}
					}
				}
			}
			//************** DRIVER START & END EDGES **********************
			testNum = ((Iteration * 3) + 2) * 1000;
			tester->DLog (testNum, "    DRV Edges Raw Data","START");
			sba->WriteDutBusRegister(1,0x02);			// Close GND Relay on DUT LOAD Board
			ddp->ClearRelays();
			// All pins drive LOW
			ddp->PinRelayState( "Allpins", DDP_DRIVE_SENSE );
			ddp->SetUserPinControl( "Allpins", DDP_DATA_LOW );
			ddp->SetUserPinControl( "Allpins", DDP_DRIVER_ON );
			ddp->SetUserPinControl( "Allpins", DDP_LOAD_OFF );
			WaitmSec( 10 );
			for (i = 0; i < (16 * dpc_count); i++) {
				sprintf (Chan_Name, "%d", i+1);
				if (!Do_DRV_Channel ( i, slot)) {
					g_AC_passFlag &= FALSE;
					tester->SetFailed ();
					tester->DLog (0, "DSQ Calibration", "FAILED");
					if (tester->GetModeVarBool (NO_STOP_ON_ERROR) == FALSE)
						return CCV_FAILED;
				}
				if (((i+1)%2) == 0) {			// For mux'able channels
					if (Iteration != 0)			// For iterations 1,2 and 3
						SetMultiplexDelay ("Tset1", DDP_DRIVE, 0.0, 100e-9, i);
					if (!Do_Mux_DRV_Channel ( i, slot)) {
						g_AC_passFlag &= FALSE;
						tester->SetFailed ();
						tester->DLog (0, "DSQ Calibration", "FAILED");
						if (tester->GetModeVarBool (NO_STOP_ON_ERROR) == FALSE)
							return CCV_FAILED;
					}
					else {
						if (Iteration != 0) {
							sprintf (Chan_Name, "%d", i+1);
							ddp->Delays( Chan_Name, "Tset1", DDP_DRIVE,	0.0,  100.0 * 1e-9 );
						}
					}
				}
			}
			ddp->SetPatternPinControl( "Allpins", DDP_DATA_LOW );
			ddp->SetPatternPinControl( "Allpins", DDP_DRIVER_ON );
			sba->WriteDutBusRegister(1,0x00);	// Open the GND relay on the DUT LOAD BOARD
			WaitmSec(10);
			//************** Adjust TDRtoSN Delays **********************
			if (g_AC_passFlag == FALSE) {
				if (tester->GetModeVarBool (NO_STOP_ON_ERROR) == FALSE) {
					tester->SetFailed ();
					tester->DLog (0, "DSQ Calibration", "FAILED");
					if (tester->GetModeVarBool (NO_STOP_ON_ERROR) == FALSE)
						return CCV_FAILED;
				}
			}
			testNum = ((Iteration * 3) + 3) * 1000;
			tester->DLog (testNum, "    TDRtoSN Cal. Factors", "START" );
			Generate_TDRtoSN_Cal_Factors();
// Please do not delete the following code.
/*
			if (Iteration == (NUM_ITERATIONS - 1)) {
				for (i = 0; i < (16 * dpc_count);i++) {
					gACCalFactors[i].DrvStartFall = gACCalFactors[i].DrvStartRise;
					gACCalFactors[i].DrvEndFall = gACCalFactors[i].DrvEndRise;
					if (((i+1)%2) == 0) {
							gMultplexACCalFactors[i/2].DrvStartFall = gMultplexACCalFactors[i/2].DrvStartRise;
							gMultplexACCalFactors[i/2].DrvEndFall = gMultplexACCalFactors[i/2].DrvEndRise;
					}
				}
			}
*/			
			for (i = 0; i < (16 * dpc_count);) {
				slot_num = DPCSlotNum[i/16];
				for (j=0;j<16;j++) {
					dpc->SetPinDelay(slot_num, j, DDP_DRIVE_START_RISE, gACCalFactors[i].DrvStartRise);
					dpc->SetPinDelay(slot_num, j, DDP_DRIVE_START_FALL, gACCalFactors[i].DrvStartFall);
					dpc->SetPinDelay(slot_num, j, DDP_DRIVE_END_RISE, gACCalFactors[i].DrvEndRise);
					dpc->SetPinDelay(slot_num, j, DDP_DRIVE_END_FALL, gACCalFactors[i].DrvEndFall);
					if ((j+1)%2 == 0) {
						dpc->SetMultiplexedPinDelay(slot_num, j/2, DDP_DRIVE_START_RISE, gMultplexACCalFactors[i/2].DrvStartRise);
						dpc->SetMultiplexedPinDelay(slot_num, j/2, DDP_DRIVE_START_FALL, gMultplexACCalFactors[i/2].DrvStartFall);
						dpc->SetMultiplexedPinDelay(slot_num, j/2, DDP_DRIVE_END_RISE, gMultplexACCalFactors[i/2].DrvEndRise);
						dpc->SetMultiplexedPinDelay(slot_num, j/2, DDP_DRIVE_END_FALL, gMultplexACCalFactors[i/2].DrvEndFall);
					}
					i++;
				}
			}
			dsqBoard.SetCalibrated(CCV_PASSED);
			for (i = 0; i < (16 * dpc_count); i++) {
				sprintf (Chan_Name, "%d", i+1);
				ddp->Delays( Chan_Name, "Tset1", DDP_DRIVE,	0.0,  100.0 * 1e-9, true );
			}
		}		// End of 4 Iterations
		//************** Re-Run COMPARATOR START & END EDGES **********************
		Init_gDelays();
		ddp->ClearRelays();
		ddp->PinRelayState( "Allpins", DDP_DRIVE_SENSE );	 // to the Super Node
		ddp->SetPatternPinControl( "Allpins", DDP_DATA_LOW );
		ddp->SetPatternPinControl( "Allpins", DDP_DRIVER_ON );
		ddp->SetUserPinControl( "Allpins", DDP_LOAD_OFF );
		sba->WriteDutBusRegister(1,0x00);	// Open the GND relay on the DUT LOAD BOARD
		WaitmSec( 10 );
		testNum = ((NUM_ITERATIONS * 3) + 1) * 1000;
		tester->DLog (testNum, "   CMP Edges Cal Factors APPLIED","START");
		for (i = 0; i < (16 * dpc_count); i++) {
			if (!Do_CMP_Channel ( i, slot, TRUE)) {
				g_AC_passFlag &= FALSE;
				tester->SetFailed ();
				tester->DLog (0, "DSQ Calibration", "FAILED");
				if (tester->GetModeVarBool (NO_STOP_ON_ERROR) == FALSE)
					return CCV_FAILED;
			}
			if (((i+1)%2) == 0) {
				SetMultiplexDelay ("Tset1", DDP_DRIVE, 0.0, 100e-9, i);
				if (!Do_Mux_CMP_Channel ( i, slot, TRUE)) {
					g_AC_passFlag &= FALSE;
					tester->SetFailed ();
					tester->DLog (0, "DSQ Calibration", "FAILED");
					if (tester->GetModeVarBool (NO_STOP_ON_ERROR) == FALSE)
						return CCV_FAILED;
				}
				else {
					ddp->Delays( Chan_Name, "Tset1", DDP_DRIVE,	0.0,  100.0 * 1e-9 );
				}
			}
		}
		ddp->SetPatternPinControl( "Allpins", DDP_LOAD_ON );
		if (g_AC_passFlag) {
			for (i = 0; i < (16 * dpc_count);) {
				slot_num = DPCSlotNum[i/16];
				for (j=0;j<16;j++) {
					sprintf (buff, "Slot %d, Chan. %d",slot_num,j+1);
					tester->DLog (0, "    DDP_DRIVE_START_RISE", gACCalFactors[i].DrvStartRise, gACCalFactors[i].DrvStartRise, gACCalFactors[i].DrvStartRise, U_ns, buff);
					tester->DLog (0, "    DDP_DRIVE_START_FALL", gACCalFactors[i].DrvStartFall, gACCalFactors[i].DrvStartFall, gACCalFactors[i].DrvStartFall, U_ns, buff);
					tester->DLog (0, "    DDP_DRIVE_END_RISE", gACCalFactors[i].DrvEndRise, gACCalFactors[i].DrvEndRise, gACCalFactors[i].DrvEndRise, U_ns, buff);
					tester->DLog (0, "    DDP_DRIVE_END_FALL", gACCalFactors[i].DrvEndFall, gACCalFactors[i].DrvEndFall, gACCalFactors[i].DrvEndFall, U_ns, buff);
					dpc->SetPinDelay(slot_num, j, DDP_COMPARE_START, ((gDelays[i].CmpStartRise + gDelays[i].CmpStartFall)/2));
					tester->DLog (0, "    DDP_COMPARE_START", ((gDelays[i].CmpStartRise + gDelays[i].CmpStartFall)/2), ((gDelays[i].CmpStartRise + gDelays[i].CmpStartFall)/2), ((gDelays[i].CmpStartRise + gDelays[i].CmpStartFall)/2), U_ns, buff);
					dpc->SetPinDelay(slot_num, j, DDP_COMPARE_END, ((gDelays[i].CmpEndRise + gDelays[i].CmpEndFall)/2));
					tester->DLog (0, "    DDP_COMPARE_END", ((gDelays[i].CmpEndRise + gDelays[i].CmpEndFall)/2), ((gDelays[i].CmpEndRise + gDelays[i].CmpEndFall)/2), ((gDelays[i].CmpEndRise + gDelays[i].CmpEndFall)/2), U_ns, buff);
					if ((j+1)%2 == 0) {
						tester->DLog (0, "    DDP_DRIVE_START_RISE MX", gMultplexACCalFactors[i/2].DrvStartRise, gMultplexACCalFactors[i/2].DrvStartRise, gMultplexACCalFactors[i/2].DrvStartRise, U_ns, buff);
						tester->DLog (0, "    DDP_DRIVE_START_FALL MX", gMultplexACCalFactors[i/2].DrvStartFall, gMultplexACCalFactors[i/2].DrvStartFall, gMultplexACCalFactors[i/2].DrvStartFall, U_ns, buff);
						tester->DLog (0, "    DDP_DRIVE_END_RISE MX", gMultplexACCalFactors[i/2].DrvEndRise, gMultplexACCalFactors[i/2].DrvEndRise, gMultplexACCalFactors[i/2].DrvEndRise, U_ns, buff);
						tester->DLog (0, "    DDP_DRIVE_END_FALL MX", gMultplexACCalFactors[i/2].DrvEndFall, gMultplexACCalFactors[i/2].DrvEndFall, gMultplexACCalFactors[i/2].DrvEndFall, U_ns, buff);
						dpc->SetMultiplexedPinDelay(slot_num, j/2, DDP_COMPARE_START, ((gMultplexdDelays[i/2].CmpStartRise + gMultplexdDelays[i/2].CmpStartFall)/2));
						tester->DLog (0, "    DDP_COMPARE_START MX", ((gMultplexdDelays[i/2].CmpStartRise + gMultplexdDelays[i/2].CmpStartFall)/2), ((gMultplexdDelays[i/2].CmpStartRise + gMultplexdDelays[i/2].CmpStartFall)/2), ((gMultplexdDelays[i/2].CmpStartRise + gMultplexdDelays[i/2].CmpStartFall)/2), U_ns, buff);
						dpc->SetMultiplexedPinDelay(slot_num, j/2, DDP_COMPARE_END, ((gMultplexdDelays[i/2].CmpEndRise + gMultplexdDelays[i/2].CmpEndFall)/2));
						tester->DLog (0, "    DDP_COMPARE_END MX", ((gMultplexdDelays[i/2].CmpEndRise + gMultplexdDelays[i/2].CmpEndFall)/2), ((gMultplexdDelays[i/2].CmpEndRise + gMultplexdDelays[i/2].CmpEndFall)/2), ((gMultplexdDelays[i/2].CmpEndRise + gMultplexdDelays[i/2].CmpEndFall)/2), U_ns, buff);
					}
					i++;
				}
			}
			dsqBoard.SetCalibrated(CCV_PASSED);
			tester->DLog (0, "    DSQ AC Calibrate", "PASSED");
		}
		else {
			tester->SetFailed ();
			tester->DLog (0, "    DSQ AC Calibrate", "FAILED");
			dsqBoard.SetCalibrated(CCV_FAILED);
		}
	}
	g_DSQ_passFlag &= g_AC_passFlag;
	// ***************************************************************************
	// **********  TMU CALIBRATION ***********************************************
	// ***************************************************************************
	if (!tester->GetModeVarBool ("SkipTMUTest")) {
		g_TMU_passFlag = TRUE;
		tester->DLog (dlogNumber+7000, "TMU Calibration");

		StiDsqBoard& dsqBoard = (StiDsqBoard&) *dsq->GetBoard(slot);
		CCV_STATE calState;
		calState = dsqBoard.GetCalibrated ();
		if (calState != CCV_PASSED) {
			tester->SetFailed ();
			tester->DLog (0,"DSQ-TMU-Calibration","DSQ NOT CALIBRATED, ABORT");
			return CCV_FAILED;
		}
		dd_init(1);
		if (ddp->BurstInProgress())
			ddp->ForceIdle();
		ddp->ClearRelays ();
		sba->WriteDutBusRegister(1,0x00);	// Open the GND relay on the DUT BOARD
		clock_divisor = C0_DIV_1_MHZ;
		ddp->C0Clock( "Tset1", clock_divisor );
		clock_divisor = T0_VIV_10KHZ;
		ddp->T0Clock( "Tset1", clock_divisor );
		ddp->ClockSelect( "Allpins", DDP_T0 );
		ddp->Delays( "Allpins", "Tset1", DDP_HIZ, 0.0, 1.0*1e-6 );
		ddp->Delays ("Allpins", "Tset1", DDP_DRIVE, 0.0, 100.0*1e-9);
		// Close Driver and DUT Relays
		ddp->PinRelayState( "Allpins", DDP_DRIVE_SENSE );
		WaitmSec (10);
		ddp->TMUResetTMU();
		ddp->SetRef (ALLPINS, DDP_VOL, 1.06);	// comparator low level
		ddp->SetRef (ALLPINS, DDP_VOH, 1.06);	// comparator high level
		ddp->SetRef (ALLPINS, DDP_VC,  0.0);	// 2.0 commutate voltage
		num_avg = NUM_TMU_AVG;
		ddp->Format( "Allpins", DDP_CLK );
		ddp->Format( "1", DDP_LO );
		for (i = 0; i < (16 * dpc_count); i++) {
			sprintf (Chan_Name, "%d", i+1);
			sprintf (buff,"Slot %d, Pin %d",DPCSlotNum[i / 16],(i-(i/16)*16)+1);
			ddp->Format( Chan_Name, DDP_LO );	// disable driver on CUT
			ddp->SetUserPinControl( "Allpins", DDP_LOAD_OFF );
			WaitmSec( 5 );
			//*** T1 Ch0_CmpHigh_R START to ChX_CmpH_R, ChX_CmpLow_R  STOP 
			ddp->TMUDelay(
					DDP_TMU_PATTERN_ARM,	// TMU trigger
					"1",					// START Channel
					DDP_TMU_RISING,			// START Edge
					Chan_Name,				// STOP Channel
					DDP_TMU_RISING,			// STOP Edge
					DDP_TMU_COMP_HIGH,		// START comparator
					DDP_TMU_COMP_HIGH,		// STOP comparator
					0.00,					// hold off time value
					1.0*1e-6,				// expected time (sec)
					false					// calflag
			);
			WaitmSec (5);
			sprintf (buff,"V. Pin %d",i+1);
			if (ReadTMU_many (num_avg, &result)) {
				gTmuDelayCmp1HIStart[i].CmpXHi = result;
				if (i == 0) {
					Ch0CmpHIStart = result;
					Ch0CmpHIStop = result;
				}
			}
			else {
				gTmuDelayCmp1HIStart[i].CmpXHi = 0.0;
				if (i == 0) {
					Ch0CmpHIStart = 0.0;
					Ch0CmpHIStop = 0.0;
				}
			}
			g_TMU_passFlag &= DsqDLog (AUTONUM, "TMU Delay 1", result, TMU_LO_LIMIT, TMU_HI_LIMIT, U_ns, buff);
			ddp->TMUDelay(
					DDP_TMU_PATTERN_ARM,	// TMU trigger
					"1",					// START Channel
					DDP_TMU_RISING,			// START Edge
					Chan_Name,				// STOP Channel
					DDP_TMU_RISING,			// STOP Edge
					DDP_TMU_COMP_HIGH,		// START comparator
					DDP_TMU_COMP_LOW,		// STOP comparator
					0.00,					// hold off time value
					1.0*1e-6,				// expected time (sec)
					false					// calflag
			);
			WaitmSec (5);
			if (ReadTMU_many (num_avg, &result)) {
				gTmuDelayCmp1HIStart[i].CmpXLo = result;
				if (i == 0) {
					Ch0CmpLOStart = result;
					Ch0CmpLOStop = result;
				}
			}
			else {
				gTmuDelayCmp1HIStart[i].CmpXLo = 0.0;
				if (i == 0) {
					Ch0CmpLOStart = 0.0;
					Ch0CmpLOStop = 0.0;
				}
			}
			g_TMU_passFlag &= DsqDLog (AUTONUM, "TMU Delay 2", result, TMU_LO_LIMIT, TMU_HI_LIMIT, U_ns, buff);
			//**** T2 Ch0_CmpHigh_R STOP to ChX_CmpHigh_R, ChX_CmpLow_R START 
			ddp->TMUDelay(
					DDP_TMU_PATTERN_ARM,	// TMU trigger
					Chan_Name,				// START Channel
					DDP_TMU_RISING,			// START Edge
					"1",					// STOP Channel
					DDP_TMU_RISING,			// STOP edge
					DDP_TMU_COMP_HIGH,		// START comparator
					DDP_TMU_COMP_HIGH,		// STOP comparator
					0.00,					// hold off time value
					1.0*1e-6,				// expected time (sec)
					false					// calflag
			);
			WaitmSec (5);
			if (ReadTMU_many (num_avg, &result))
				gTmuDelayCmp1HIStop[i].CmpXHi = result;
			else
				gTmuDelayCmp1HIStop[i].CmpXHi = 0.0;
			g_TMU_passFlag &= DsqDLog (AUTONUM, "TMU Delay 3", result, TMU_LO_LIMIT, TMU_HI_LIMIT, U_ns, buff);
			ddp->TMUDelay(
					DDP_TMU_PATTERN_ARM,	// TMU trigger
					Chan_Name,				// START Channel
					DDP_TMU_RISING,			// START Edge
					"1",					// STOP Channel
					DDP_TMU_RISING,			// STOP edge
					DDP_TMU_COMP_LOW,		// START comparator
					DDP_TMU_COMP_HIGH,		// STOP comparator
					0.00,					// hold off time value
					1.0*1e-6,				// expected time (sec)
					false					// calflag
			);
			WaitmSec (5);
			if (ReadTMU_many (num_avg, &result))
				gTmuDelayCmp1HIStop[i].CmpXLo = result;
			else
				gTmuDelayCmp1HIStop[i].CmpXLo = 0.0;
			g_TMU_passFlag &= DsqDLog (AUTONUM, "TMU Delay 4", result, TMU_LO_LIMIT, TMU_HI_LIMIT, U_ns, buff);
			if (i != 0) {
				ddp->Format( Chan_Name, DDP_CLK );
			}
		}
		if (ddp->BurstInProgress())
			ddp->ForceIdle();					// Stop the Pattern
		if (g_TMU_passFlag) {
			for (i = 0; i < (16 * dpc_count);) {
				slot_num = DPCSlotNum[i/16];
				dpc->SetTmuBaseDelay(slot_num, DDP_HI_START_DELAY, Ch0CmpHIStart*1e9);
				dpc->SetTmuBaseDelay(slot_num, DDP_HI_STOP_DELAY, Ch0CmpHIStop*1e9);
				dpc->SetTmuBaseDelay(slot_num, DDP_LO_START_DELAY, Ch0CmpLOStart*1e9);
				dpc->SetTmuBaseDelay(slot_num, DDP_LO_STOP_DELAY, Ch0CmpLOStop*1e9);
				for (j=0;j<16;j++) {
					dpc->SetTmuDelay(slot_num, j, DDP_HI_START_DELAY, gTmuDelayCmp1HIStart[i].CmpXHi*1e9);
					dpc->SetTmuDelay(slot_num, j, DDP_HI_STOP_DELAY, gTmuDelayCmp1HIStop[i].CmpXHi*1e9);
					dpc->SetTmuDelay(slot_num, j, DDP_LO_START_DELAY, gTmuDelayCmp1HIStart[i].CmpXLo*1e9);
					dpc->SetTmuDelay(slot_num, j, DDP_LO_STOP_DELAY, gTmuDelayCmp1HIStop[i].CmpXLo*1e9);
					i++;
				}
			}
		}
		if (g_TMU_passFlag)
			tester->DLog (0, "DSQ TMU Calibration", "PASSED");
		else
			tester->DLog (0, "DSQ TMU Calibration", "FAILED");
	}
	g_DSQ_passFlag &= g_TMU_passFlag;
	if (g_DSQ_passFlag)
		tester->DLog (0,"DSQ Calibration", "PASSED");
	else {
		tester->SetFailed ();
		tester->DLog (0,"DSQ Calibration", "FAILED");
	}
	GetFilePath(CALAC_PATTERN_NAME, buff);
	ddp->PatternUnLoad( buff );			// Load Pattern so we can set levels, delays and formats
	if (g_DSQ_passFlag && g_TMU_passFlag)
		return CCV_PASSED;
	else
		return CCV_FAILED;
}

void Init_AC_Cal_arrays ( void )
{
 short	i;

	for (i = 0; i < MAX_CHAN; i++) {
		gDelays[i].DrvStartRise = 0.0;
		gDelays[i].DrvStartFall = 0.0;
		gDelays[i].DrvEndRise = 0.0;
		gDelays[i].DrvEndFall = 0.0;
		gDelays[i].DrvEnable = 0.0;
		gDelays[i].DrvDisable = 0.0;
		gDelays[i].CmpStartRise = 0.0;
		gDelays[i].CmpStartFall = 0.0;
		gDelays[i].CmpEndRise = 0.0;
		gDelays[i].CmpEndFall = 0.0;
		gDelays[i].DrvStartRise2 = 0.0;
		gDelays[i].DrvStartFall2 = 0.0;
		gDelays[i].DrvEndRise2 = 0.0;
		gDelays[i].DrvEndFall2 = 0.0;
		gDelays[i].DrvEnable2 = 0.0;
		gDelays[i].DrvDisable2 = 0.0;
		gDelays[i].CmpStart2 = 0.0;
		gDelays[i].CmpEnd2 = 0.0;

		gACCalFactors[i].DrvStartRise = 0.0;
		gACCalFactors[i].DrvStartFall = 0.0;
		gACCalFactors[i].DrvEndRise = 0.0;
		gACCalFactors[i].DrvEndFall = 0.0;
		gACCalFactors[i].DrvEnable = 0.0;
		gACCalFactors[i].DrvDisable = 0.0;
		gACCalFactors[i].CmpStartRise = 0.0;
		gACCalFactors[i].CmpStartFall = 0.0;
		gACCalFactors[i].CmpEndRise = 0.0;
		gACCalFactors[i].CmpEndFall = 0.0;
		gACCalFactors[i].DrvStartRise2 = 0.0;
		gACCalFactors[i].DrvStartFall2 = 0.0;
		gACCalFactors[i].DrvEndRise2 = 0.0;
		gACCalFactors[i].DrvEndFall2 = 0.0;
		gACCalFactors[i].DrvEnable2 = 0.0;
		gACCalFactors[i].DrvDisable2 = 0.0;
		gACCalFactors[i].CmpStart2 = 0.0;
		gACCalFactors[i].CmpEnd2 = 0.0;
	}
	if (ddp->BurstInProgress())
		ddp->ForceIdle();
}

BOOL Init_gDelays ( void )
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

		gMultplexdDelays[i].DrvStartRise = 0.0;
		gMultplexdDelays[i].DrvStartFall = 0.0;
		gMultplexdDelays[i].DrvEndRise = 0.0;
		gMultplexdDelays[i].DrvEndFall = 0.0;
		gMultplexdDelays[i].CmpStartRise = 0.0;
		gMultplexdDelays[i].CmpStartFall = 0.0;
		gMultplexdDelays[i].CmpEndRise = 0.0;
		gMultplexdDelays[i].CmpEndFall = 0.0;
	}
	return TRUE;
}

/****************************************************************************
			cal_find_edges_Cmp

	Slide compare of selected channel 10ns coarse steps until #fails < 500 (1000/2)
		for CompHi, fails > 500 for CompLo.
	Back up delay 15ns, then slide ahead 250ps, up to +20ns.  This brackets
		the coarse search by 5ns on each side of the 10ns window.

	Return CAL_ERROR_VAL for any value with an error.

		NOTE: Based on 5 MHz T0 = 200ns period.
****************************************************************************/

BOOL cal_find_edges_Cmp (const int chan_0base, double *CmpStartRise_location, double *CmpStartFall_location, double *CmpEndRise_location, double *CmpEndFall_location, BOOL Measure_Cmp_End_Edges)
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

	if (Measure_Cmp_End_Edges) {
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
	} // if MEASURE_CMP_END_EDGES

	return TRUE;
}	// cal_find_edges_Cmp

BOOL edge_find( const double cmp_thresh, const int chan_0base,
				const DDP_REF reference, const DDP_FORMAT format, const double search_start_location,
				const char *edge_type, const char *pattern,
				double *found_edge )


{
	bool					was_edge_found,
							compare_edge,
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
							if (edge_location == search_start_location)
								was_edge_found = false;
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
			search_range = 0;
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
			if (search_index == 0) {
				tester->SetFailed ();
				tester->DLog (AUTONUM,"    Edge Find", "NumFails < 1000 in Fine Search");
				return FALSE;
			}
	// Interpolate the edge data in 'num_fails_array', 'hw_count_array', and 'hw_vernier_array'
	// to a straight line using	the least squares technique. Use the 50% point as the 'found_edge'.
		if (edge_interpolation(search_range, num_fails_array, hw_count_array, hw_vernier_array, 
			&interpolated_edge_location) == FALSE)
			return FALSE;

	*found_edge = interpolated_edge_location;

	return TRUE;
} //edge_find

// Local Utilities

void dd_init (BOOL CalFlag)
{
	// Set up the levels, delays and formats
	delay_func_setup(CalFlag); 				// set the clocks and delays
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

void delay_func_setup (BOOL CalFlag)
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
		ddp->C0Clock (TSET1, C0_DIV_5);		// Set C0 = 5 mclk periods
		ddp->T0Clock (TSET1, T0_DIV_4);		// Set T0 = 4 c0clk periods
		ddp->ClockSelect (ALLPINS, DDP_T0);	// Set allpins at T0 rate

	// Set up Drive period with TSET 1
		// Drive Enable Window: start = 0ns, width = 11mclk's; stop = 11mclk's
			ddp->Delays (ALLPINS, TSET1, DDP_HIZ, 0.0, 1.0*1e-6, CalFlag);	// WAS 11, made it 12 no diff to receive test 20 bit lsbf.
		// Drive Data Window:	start = 1mclk, width = 6mclk's; stop = 7mclk's
			ddp->Delays (ALLPINS, TSET1, DDP_DRIVE,   0, 100.0*1e-9,CalFlag);
		// Compare Window: start = 2mclk's, width = 1mclk's; stop = 3mclk's
			ddp->Delays (ALLPINS, TSET1, DDP_COMPARE, 70.0*1e-9, 90.0*1e-9,CalFlag);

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
		ddp->SetRef (ALLPINS, DDP_VC,  2.0,  true);	// 2.0 commutate voltage

	// Set slew reference levels
		ddp->SetRef (ALLPINS, DDP_VS, 4, true);		// was 4, fixed receive test 20 bit lsbf
} // level_func_setup

  /****************************************************************************
			cal_find_edges_Drv

	Apply short at super node.
	Turn on single channel's driver & comparator (CLKE format).
	Drive a positive pulse.

	Pulse Start edge will initially be Vih/2 (50 Ohm drives 50 Ohm).
	Pulse goes to ground after round trip to super node.
		Measure this falling edge as Start-Rise delay / 2.

	Pulse End edge will initially be -(Vih/2), pulling current out of line.
	Pulse goes back up to ground after round trip.
		Measure this rising edge as End-Fall delay / 2.

	Repeat above scheme with CLKEC format to obtain Start-Fall & End-Rise delays / 2

	Return CAL_ERROR_VAL for any value with an error.

		NOTE: Based on 5 MHz T0 = 200nS period.

****************************************************************************/

BOOL cal_find_edges_Drv( int slot, int chan_0base, double *DrvStartRise_location, double *DrvStartFall_location,
									double *DrvEndRise_location, double *DrvEndFall_location )
{

	char	pattern[16];
	char	edge_type[16];
	double	search_start_location,
			edge_found_location;

	// initialize edge measurements to a failed value of -1.0
		*DrvStartRise_location = *DrvStartFall_location = *DrvEndRise_location = *DrvEndFall_location = CAL_ERROR_VAL;


	// Starting position for a compare window to search for it's start edge
	// using the TDR start edge as a test signal.
			search_start_location = 35.0 * 1e-9;

	//find DrvStartRise edge
		sprintf (pattern, "CompLoAll");
		sprintf (edge_type, "DrvStartRise");
		if (edge_find( TDR_CMP_POS_THRESH_LEVEL, chan_0base, DDP_VOL, DDP_CLKE, search_start_location, edge_type, pattern, &edge_found_location ) == FALSE)
			return FALSE;
		*DrvStartRise_location = edge_found_location;

	//find DrvStartFall edge
		sprintf (pattern, "CompHiAll");
		sprintf (edge_type, "DrvStartFall");
		if (edge_find( TDR_CMP_NEG_THRESH_LEVEL, chan_0base, DDP_VOH, DDP_CLKEC, search_start_location, edge_type, pattern, &edge_found_location ) == FALSE)
			return FALSE;
		*DrvStartFall_location = edge_found_location;

	// Starting position for a compare window to search for it's start edge
	// using the TDR end edge as a test signal.
			search_start_location = 135.0 * 1e-9;

	//find DrvEndRise edge
		sprintf (pattern, "CompLoAll");
		sprintf (edge_type, "DrvEndRise");
		if (edge_find( TDR_CMP_POS_THRESH_LEVEL, chan_0base, DDP_VOL, DDP_CLKEC, search_start_location, edge_type, pattern, &edge_found_location ) == FALSE)
			return FALSE;
		*DrvEndRise_location = edge_found_location - 100.0 * 1e-9;

	//find DrvEndFall edge
		sprintf (pattern, "CompHiAll");
		sprintf (edge_type, "DrvEndFall");
		if (edge_find( TDR_CMP_NEG_THRESH_LEVEL, chan_0base, DDP_VOH, DDP_CLKE, search_start_location, edge_type, pattern, &edge_found_location ) == FALSE)
			return FALSE;
		*DrvEndFall_location = edge_found_location - 100.0 * 1e-9;

	return TRUE;
}	// cal_find_edges_Drv

// Generate_TDRtoSN_Cal_Factors
// Identifies the slowest drive edge(Most_Positive_Edge) in the drive gDelays arrays.
// All drive edges are subtracted from the Most_Positive_Edge and loaded back into the gDelays arrays.
// These delays are then added to the drive gACCalFactors array.
void Generate_TDRtoSN_Cal_Factors ( void )
{
 short  i;
 BOOL	l_Status = TRUE;
 double Most_Positive_Edge; // Refers to the slowest drive edge in the system
 double Least_Positive_Edge; // Refers to the fastest drive edge in the system
 char	buff[128];

	// Calculate the drv offset between the SN and TDR measurments.
	for (i = 0; i < (16 * dpc_count); i++) {
		gDelays[i].DrvStartRise -= gDelays[i].CmpStartFall;
		gDelays[i].DrvStartFall -= gDelays[i].CmpStartRise;
		gDelays[i].DrvEndRise -= gDelays[i].CmpStartFall;
		gDelays[i].DrvEndFall -= gDelays[i].CmpStartRise;

		sprintf(buff,"Slot %u, Pin %u",DPCSlotNum[i / 16], (i % 16) + 1);
		l_Status &= DsqDLog (AUTONUM, "DrvStartRise", gDelays[i].DrvStartRise, drv_start_lo_limit, drv_start_hi_limit, U_ns,buff );
		l_Status &= DsqDLog (AUTONUM, "DrvStartFall", gDelays[i].DrvStartFall, drv_start_lo_limit, drv_start_hi_limit, U_ns,buff);
		l_Status &= DsqDLog (AUTONUM, "DrvEndRise", gDelays[i].DrvEndRise, drv_stop_lo_limit, drv_stop_hi_limit, U_ns,buff);
		l_Status &= DsqDLog (AUTONUM, "DrvEndFall", gDelays[i].DrvEndFall, drv_stop_lo_limit, drv_stop_hi_limit, U_ns,buff);
		if ((i+1)%2 == 0) {			// Even Pins
			gMultplexdDelays[i/2].DrvStartRise -= gMultplexdDelays[i/2].CmpStartFall;
			gMultplexdDelays[i/2].DrvStartFall -= gMultplexdDelays[i/2].CmpStartRise;
			gMultplexdDelays[i/2].DrvEndRise -= gMultplexdDelays[i/2].CmpStartFall;
			gMultplexdDelays[i/2].DrvEndFall -= gMultplexdDelays[i/2].CmpStartRise;
			sprintf(buff,"Slot %u, Pin %u",DPCSlotNum[i / 16], (i % 16) + 1);
			l_Status &= DsqDLog (AUTONUM, "DrvStartRise MX", gMultplexdDelays[i/2].DrvStartRise, drv_start_lo_limit, drv_start_hi_limit, U_ns,buff );
			l_Status &= DsqDLog (AUTONUM, "DrvStartFall MX", gMultplexdDelays[i/2].DrvStartFall, drv_start_lo_limit, drv_start_hi_limit, U_ns,buff);
			l_Status &= DsqDLog (AUTONUM, "DrvEndRise MX", gMultplexdDelays[i/2].DrvEndRise, drv_stop_lo_limit, drv_stop_hi_limit, U_ns,buff);
			l_Status &= DsqDLog (AUTONUM, "DrvEndFall MX", gMultplexdDelays[i/2].DrvEndFall, drv_stop_lo_limit, drv_stop_hi_limit, U_ns,buff);
		}
	}
 // Find the Most_Positive_Edge of all drive edges including multiplexed.
	if (gDelays[0].DrvStartRise >= gMultplexdDelays[0].DrvStartRise)
		Most_Positive_Edge = gDelays[0].DrvStartRise;
	else
		Most_Positive_Edge = gMultplexdDelays[0].DrvStartRise;
	for (i = 0; i < (16 * dpc_count); i++) {
		if (gDelays[i].DrvStartRise > Most_Positive_Edge)
			Most_Positive_Edge = gDelays[i].DrvStartRise;
		if (gDelays[i].DrvStartFall > Most_Positive_Edge)
			Most_Positive_Edge = gDelays[i].DrvStartFall;
		if (gDelays[i].DrvEndRise > Most_Positive_Edge)
			Most_Positive_Edge = gDelays[i].DrvEndRise;
		if (gDelays[i].DrvEndFall > Most_Positive_Edge)
			Most_Positive_Edge = gDelays[i].DrvEndFall;
		if ((i+1)%2 == 0) {			// Even Pins
			if (gMultplexdDelays[i/2].DrvStartRise > Most_Positive_Edge)
				Most_Positive_Edge = gMultplexdDelays[i/2].DrvStartRise;
			if (gMultplexdDelays[i/2].DrvStartFall > Most_Positive_Edge)
				Most_Positive_Edge = gMultplexdDelays[i/2].DrvStartFall;
			if (gMultplexdDelays[i/2].DrvEndRise > Most_Positive_Edge)
				Most_Positive_Edge = gMultplexdDelays[i/2].DrvEndRise;
			if (gMultplexdDelays[i/2].DrvEndFall > Most_Positive_Edge)
				Most_Positive_Edge = gMultplexdDelays[i/2].DrvEndFall;
		}
	}
	 // Shift and align all drive edges positive using the Most_Positive_Edge.
	for (i = 0; i < (16 * dpc_count); i++) {
		gDelays[i].DrvStartRise = Most_Positive_Edge - gDelays[i].DrvStartRise;
		gDelays[i].DrvStartFall = Most_Positive_Edge - gDelays[i].DrvStartFall;
		gDelays[i].DrvEndRise = Most_Positive_Edge - gDelays[i].DrvEndRise;
		gDelays[i].DrvEndFall = Most_Positive_Edge - gDelays[i].DrvEndFall;
		if ((i+1)%2 == 0) {			// Even Pins
			gMultplexdDelays[i/2].DrvStartRise = Most_Positive_Edge - gMultplexdDelays[i/2].DrvStartRise;
			gMultplexdDelays[i/2].DrvStartFall = Most_Positive_Edge - gMultplexdDelays[i/2].DrvStartFall;
			gMultplexdDelays[i/2].DrvEndRise = Most_Positive_Edge - gMultplexdDelays[i/2].DrvEndRise;
			gMultplexdDelays[i/2].DrvEndFall = Most_Positive_Edge - gMultplexdDelays[i/2].DrvEndFall;
		}
	}
	// Add positive drive edges to gACCalFactors
	for (i = 0; i < (16 * dpc_count); i++) {
		gACCalFactors[i].DrvStartRise = gACCalFactors[i].DrvStartRise + gDelays[i].DrvStartRise;
		gACCalFactors[i].DrvStartFall = gACCalFactors[i].DrvStartFall + gDelays[i].DrvStartFall;
		gACCalFactors[i].DrvEndRise = gACCalFactors[i].DrvEndRise + gDelays[i].DrvEndRise;
		gACCalFactors[i].DrvEndFall = gACCalFactors[i].DrvEndFall + gDelays[i].DrvEndFall;
		if ((i+1)%2 == 0) {			// Even Pins
			gMultplexACCalFactors[i/2].DrvStartRise = gMultplexACCalFactors[i/2].DrvStartRise + gMultplexdDelays[i/2].DrvStartRise;
			gMultplexACCalFactors[i/2].DrvStartFall = gMultplexACCalFactors[i/2].DrvStartFall + gMultplexdDelays[i/2].DrvStartFall;
			gMultplexACCalFactors[i/2].DrvEndRise = gMultplexACCalFactors[i/2].DrvEndRise + gMultplexdDelays[i/2].DrvEndRise;
			gMultplexACCalFactors[i/2].DrvEndFall = gMultplexACCalFactors[i/2].DrvEndFall + gMultplexdDelays[i/2].DrvEndFall;
		}
	}
	// Find the Least_Positive_Edge of all gACCalFactors.
	if (gACCalFactors[0].DrvStartRise <= gMultplexACCalFactors[0].DrvStartRise)
	    Least_Positive_Edge = gACCalFactors[0].DrvStartRise;
	else
		Least_Positive_Edge = gMultplexACCalFactors[0].DrvStartRise;
	for (i = 0; i < (16 * dpc_count); i++) {
		if (gACCalFactors[i].DrvStartRise < Least_Positive_Edge)
			Least_Positive_Edge = gACCalFactors[i].DrvStartRise;
		if (gACCalFactors[i].DrvStartFall < Least_Positive_Edge)
			Least_Positive_Edge = gACCalFactors[i].DrvStartFall;
		if (gACCalFactors[i].DrvEndRise < Least_Positive_Edge)
			Least_Positive_Edge = gACCalFactors[i].DrvEndRise;
		if (gACCalFactors[i].DrvEndFall < Least_Positive_Edge)
			Least_Positive_Edge = gACCalFactors[i].DrvEndFall;
		if ((i+1)%2 == 0) {			// Even Pins
			if (gMultplexACCalFactors[i/2].DrvStartRise < Least_Positive_Edge)
				Least_Positive_Edge = gMultplexACCalFactors[i/2].DrvStartRise;
			if (gMultplexACCalFactors[i/2].DrvStartFall < Least_Positive_Edge)
				Least_Positive_Edge = gMultplexACCalFactors[i/2].DrvStartFall;
			if (gMultplexACCalFactors[i/2].DrvEndRise < Least_Positive_Edge)
				Least_Positive_Edge = gMultplexACCalFactors[i/2].DrvEndRise;
			if (gMultplexACCalFactors[i/2].DrvEndFall < Least_Positive_Edge)
				Least_Positive_Edge = gMultplexACCalFactors[i/2].DrvEndFall;
		}
	}
	 // Normalize gACCalFactors to zero using the Least_Positive_Edge.
	for (i = 0; i < (16 * dpc_count); i++) {
		gACCalFactors[i].DrvStartRise -= Least_Positive_Edge;
		gACCalFactors[i].DrvStartFall -= Least_Positive_Edge;
		gACCalFactors[i].DrvEndRise -= Least_Positive_Edge;
		gACCalFactors[i].DrvEndFall -= Least_Positive_Edge;
		if ((i+1)%2 == 0) {			// Even Pins
			gMultplexACCalFactors[i/2].DrvStartRise -= Least_Positive_Edge;
			gMultplexACCalFactors[i/2].DrvStartFall -= Least_Positive_Edge;
			gMultplexACCalFactors[i/2].DrvEndRise -= Least_Positive_Edge;
			gMultplexACCalFactors[i/2].DrvEndFall -= Least_Positive_Edge;
		}
	}
} // Generate_TDRtoSN_Cal_Factors

BOOL ReadTMU_many (unsigned short readings, double * result)
{
 short			j,num_readings = 0;
 unsigned short	error_code;
 double			temp_result = 0.00,loc_result = 0.00;

	// Pattern used is a single run providing ARM and single pulse
	if (readings <= 0)
		num_readings = NUM_TMU_AVG;
	else
		num_readings = readings;
	for (j = 0; j < num_readings; j++) {		// average readings
		ddp->BurstEnableAt( "Tset_One" );
		temp_result = 0.0;
		WaitmSec (5);
		if (ddp->TMUMeasure( &temp_result, 10.0*1e-3 ) != 0) {
			ddp->TMULastError ( &error_code );
			*result = 0.0;
			return FALSE;
		}
		else {
			loc_result += temp_result;
			ddp->ForceIdle ();
			ddp->TMUArm ();
		}
	}
	ddp->ForceIdle();						// Stop the Pattern
	*result = (double) (loc_result / (double)num_readings);
	return TRUE;
}

int DPCThermtest (int slot, int dlogNumber)
{
 char		buff[128];
 double 	temperature;

	temperature = ddp->ReadTemperature(slot);
	sprintf (buff, "DPC in SLOT %d", slot);
	tester->DLog(dlogNumber, "    DPC Temperature", temperature, U_deg_C, buff);
	return TRUE;
} // DPCThermtest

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
		WaitmSec (1);
	// Process pattern timeout
		ftime( &timebuffer );
		start = (double)timebuffer.time*1e3 +  (double)timebuffer.millitm;
		time_diff = start + PATTERN_TIME_OUT;
		bursting = ddp->BurstInProgress();
//		if (!bursting)
//			return FALSE;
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

BOOL Init_DSQ_Cal ( int slot)
{
  char				buff[128], slot_num_buff[32];
  const char	*	serial_number;
  const char	*	part_number;
  const char	*	version_number;
  const char	*	board_revision;
  short				i,j;
  int				dlogNumber;
  int				dpcCount;
  int				unit, pin;

  StiDpcBoard*		dpcBoard;
  StiFlashHeader	eeprom;

	ddp->Init ();
	dlogNumber = 100;
	tester->DLog (0, "DSQ_Calibrate", "STARTED");
	if (ddp->ReadEEPromHeader(slot,eeprom) == STISTATUS_OK){
		sprintf (buff, "DSQ in SLOT %d S/N: %s.",slot, eeprom.GetSerialNumber ());
		tester->DLog(0,"DSQ Calibration",buff);
	}
	for (i = 0;i < ACTUAL_TESTHEAD_SLOTS;i++) {
		DPCSlotNum[i] = 0;
		pDPC[i] = NULL;
	}
	// Reset DSQ and Program Master Clock
	ddp->Reset();
	ddp->MasterClock( DDP_INTERNAL_CLOCK, MCLOCK_FREQ );
	// Get pin card slots and map pins
	if (dpc_count == 0) {
		tester->DLog(dlogNumber,"DPC Calibration","NO DPC Detected in the system, ABORT");
		return FALSE;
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
					tester->DLog (0, "DPC NOT CALIBRATED", "ABORT");
					return FALSE;
				}
				if (dpc->ReadEEPromHeader(DPCSlotNum[dpcCount],eeprom)==STISTATUS_OK) {
					dpcBoard->GetCalibration()->SetSbbSerialNumber(eeprom.GetSerialNumber());
				}
				else {
					tester->SetFailed ();
					sprintf (buff,"Can't read DPC S/N Slot %d",DPCSlotNum[dpcCount]);
					tester->DLog (0,"    DSQ Calibration",buff);
					return FALSE;
				}
			}
			pDPC[dpcCount] = dpc_cards[dpcCount];
			dpcCount++;
		}
	}
	tester->DLog(0,"    Program Rev.#",DSQ_CAL_VERSION_NUMBER);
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
		tester->DLog(0, "    DSQ Calibration", buff);
		sprintf (buff, "DPC P/N %s", part_number);
		tester->DLog(0, "    DSQ Calibration", buff);
		sprintf (buff, "DPC Rev %s ",board_revision);
		tester->DLog(0, "    DSQ Calibration", buff);
	  } // else ddp->ReadEEPromHeader
	  DPCThermtest(DPCSlotNum[i],0);
	}
	for (i = 0; i < dpc_count; i++) {	// For every Board in the Card Cage
		pDPC[i] = (dpc_cards[i]);
		for (j = 1; j <= 16; j++) { 	// Map All 16 Channels
			ddp->DutPin(1, (DPCSlotNum[i]),j, &pin);
                                        if ( pin > 0 )
                                                ddp->UnMapDutPin(1, pin);


			// Mapped (Virtual) Pin, Slot Number, Physical Pin
			ddp->MapDUTPin( ((i * 16) + j) , (DPCSlotNum[i]), j );
		}
	}
	GetFilePath(CALAC_PATTERN_NAME, buff);
	if (ddp->PatternLoad( buff ) != STISTATUS_OK) {			// Load Pattern so we can set levels, delays and formats
		tester->DLog (0,"DSQ Calibration","Pattern Load Problem, ABORT");
		return FALSE;
	}
	if (ddp->PatternCurrent( buff ) != STISTATUS_OK) {
		tester->DLog (0,"DSQ Calibration","Pattern Current Problem, ABORT");
		return FALSE;
	}
	dd_init(0);		// Set up the levels, delays and formats
	if (tester->GetModeVarBool (FACTORY_TEST_MODE)) {
		tester->DLog(0, "    DSQ Calibration","FACTORY_TEST_MODE ON");
		tester->DLogMode(DLOG_MODE_IMMEDIATE);
	}
	else
		tester->DLog(0, "    DSQ Calibration","FACTORY_TEST_MODE OFF");
	if (tester->GetModeVarBool (NO_STOP_ON_ERROR) == FALSE)
		tester->DLog(0, "    DSQ Calibration","NO_STOP_ON_ERROR OFF");
	else
		tester->DLog(0, "    DSQ Calibration","NO_STOP_ON_ERROR ON");
	if (tester->GetModeVarBool (SKIP_TMU_TEST))
		tester->DLog (0, "    DSQ Calibration","SKIP_TMU_TEST ON");
	else
		tester->DLog (0, "    DSQ Calibration", "SKIP_TMU_TEST OFF");
	if (tester->GetModeVarBool (SKIP_DSQ_TEST))
		tester->DLog (0, "    DSQ Calibration","SKIP_DSQ_TEST ON");
	else
		tester->DLog (0, "    DSQ Calibration", "SKIP_DSQ_TEST OFF");
	cmp_start_lo_limit = CMP_START_LO_LIMIT;
	cmp_start_hi_limit = CMP_START_HI_LIMIT;
	cmp_stop_lo_limit = CMP_STOP_LO_LIMIT;
	cmp_stop_hi_limit = CMP_STOP_HI_LIMIT;
	cmp_start_raw_lo_limit = CMP_START_RAW_LO_LIMIT;
	cmp_start_raw_hi_limit = CMP_START_RAW_HI_LIMIT;
	cmp_stop_raw_lo_limit = CMP_STOP_RAW_LO_LIMIT;
	cmp_stop_raw_hi_limit = CMP_STOP_RAW_HI_LIMIT;

	drv_start_lo_limit = DRV_START_LO_LIMIT;
	drv_start_hi_limit = DRV_START_HI_LIMIT;
	drv_stop_lo_limit = DRV_STOP_LO_LIMIT;
	drv_stop_hi_limit = DRV_STOP_HI_LIMIT;
	drv_start_raw_lo_limit = DRV_START_RAW_LO_LIMIT;
	drv_start_raw_hi_limit = DRV_START_RAW_HI_LIMIT;
	drv_stop_raw_lo_limit = DRV_STOP_RAW_LO_LIMIT;
	drv_stop_raw_hi_limit = DRV_STOP_RAW_HI_LIMIT;
	// See if POKY tester is used
	sba->ReadEEPromHeader  (0,eeprom,INV_EEPROM_BASE);
	if (strcmp("956-0164",eeprom.GetPartNumber()) != 0) {	// If NOT KATANA
		cmp_start_lo_limit -= POKY_CORRECTION;
		cmp_stop_lo_limit -= POKY_CORRECTION;
		cmp_start_raw_lo_limit -= POKY_CORRECTION;
		cmp_stop_raw_lo_limit -= POKY_CORRECTION;

		drv_start_raw_lo_limit -= POKY_CORRECTION;
		drv_stop_raw_lo_limit -= POKY_CORRECTION;
		poky = true;
	}
	return TRUE;
}

BOOL Do_CMP_Channel ( short ch_num, int slot, BOOL Measure_Cmp_End_Edges)
{
  char	buff[128];
  short	Ch_Num;
  BOOL	l_status;

		l_status = TRUE;
		Ch_Num = ch_num;
		sprintf (buff,"%d",Ch_Num+1);
		ddp->SetUserPinControl( buff, DDP_DATA_LOW );		// Channel Under Test
		ddp->SetUserPinControl( buff, DDP_DRIVER_ON );
		WaitmSec( 10 );
		if (!cal_find_edges_Cmp( Ch_Num, &(gDelays[Ch_Num].CmpStartRise), &(gDelays[Ch_Num].CmpStartFall), &(gDelays[Ch_Num].CmpEndRise), &(gDelays[Ch_Num].CmpEndFall), Measure_Cmp_End_Edges)) {
			tester->SetFailed ();
			sprintf(buff,"Slot %u, Pin %u",DPCSlotNum[Ch_Num / 16], (Ch_Num % 16) + 1);
			tester->DLog (AUTONUM, "DSQ CMP Edge",buff);
			return FALSE;
		}
		sprintf(buff,"Slot %u, Pin %u",DPCSlotNum[Ch_Num / 16], (Ch_Num % 16) + 1);
		l_status &= DsqDLog (AUTONUM, "    CmpStartRise", gDelays[Ch_Num].CmpStartRise, cmp_start_raw_lo_limit, cmp_start_raw_hi_limit, U_ns, buff);
		l_status &= DsqDLog (AUTONUM, "    CmpStartFall", gDelays[Ch_Num].CmpStartFall, cmp_start_raw_lo_limit, cmp_start_raw_hi_limit, U_ns, buff);
		if (Measure_Cmp_End_Edges) {
			l_status &= DsqDLog (AUTONUM, "    CmpEndRise", gDelays[Ch_Num].CmpEndRise, cmp_stop_raw_lo_limit, cmp_stop_raw_hi_limit, U_ns, buff);
			l_status &= DsqDLog (AUTONUM, "    CmpEndFall", gDelays[Ch_Num].CmpEndFall, cmp_stop_raw_lo_limit, cmp_stop_raw_hi_limit, U_ns, buff);
		}
		sprintf (buff,"%d",Ch_Num+1);
		WaitmSec(5);
		ddp->SetPatternPinControl( buff, DDP_DATA_LOW );	 // cleanup
		ddp->SetPatternPinControl( buff, DDP_DRIVER_ON );	// Release CUT to Pattern Control
		if (!l_status) {
			tester->SetFailed ();
			sprintf(buff,"Slot %u, Pin %u",DPCSlotNum[Ch_Num / 16], (Ch_Num % 16) + 1);
			tester->DLog (AUTONUM, "    COMPARATOR FAILED", buff);
		}
		return l_status;;
}

BOOL Do_Mux_CMP_Channel ( short ch_num, int slot, BOOL Measure_Cmp_End_Edges)
{
  char	buff[128];
  short	Ch_Num,reg_read,reg_read1,Pin_Num;
  BOOL	l_status;

		l_status = TRUE;
		Ch_Num = ch_num;									// Zero Based, MUST be 1, 3, 5, ... 127
		Pin_Num = (Ch_Num % 16);
		sprintf (buff,"%d",Ch_Num);
		ddp->SetUserPinControl( buff, DDP_DATA_LOW );		// Odd (Lower) Channel set LOW (One Based)
		ddp->SetUserPinControl( buff, DDP_DRIVER_ON );
		// Force Multiplex Bits for both Odd and Even channels (Zero Based)
		reg_read = GETPINREG(dpc,DPCSlotNum[(Ch_Num-1)/16],Pin_Num-1,DPC_CHAN_CONTROL);
		SETPINREG(dpc,DPCSlotNum[(Ch_Num-1)/16],Pin_Num-1,DPC_CHAN_CONTROL,(reg_read | DPC_CHAN_CONTROL_MULTIPLEX_ENABLE));
		reg_read1 = GETPINREG(dpc,DPCSlotNum[Ch_Num/16],Pin_Num,DPC_CHAN_CONTROL);
		SETPINREG(dpc,DPCSlotNum[Ch_Num/16],Pin_Num,DPC_CHAN_CONTROL,(reg_read1 | DPC_CHAN_CONTROL_MULTIPLEX_ENABLE));
		WaitmSec( 10 );
		sprintf(buff,"Slot %u, Pin %u",DPCSlotNum[Ch_Num / 16], (Ch_Num % 16) + 1);
		multiplex = TRUE;
		if (!cal_find_edges_Cmp( Ch_Num, &(gMultplexdDelays[Ch_Num/2].CmpStartRise), &(gMultplexdDelays[Ch_Num/2].CmpStartFall), &(gMultplexdDelays[Ch_Num/2].CmpEndRise), &(gMultplexdDelays[Ch_Num/2].CmpEndFall), Measure_Cmp_End_Edges)) {
			tester->SetFailed ();
			tester->DLog (AUTONUM, "DSQ Mux CMP Edge Failure",buff);
			return FALSE;
		}
		multiplex = FALSE;
		l_status &= DsqDLog (AUTONUM, "    CmpStartRise MX", gMultplexdDelays[Ch_Num/2].CmpStartRise, cmp_start_raw_lo_limit, cmp_start_raw_hi_limit, U_ns, buff);
		l_status &= DsqDLog (AUTONUM, "    CmpStartFall MX", gMultplexdDelays[Ch_Num/2].CmpStartFall, cmp_start_raw_lo_limit, cmp_start_raw_hi_limit, U_ns, buff);
		if (Measure_Cmp_End_Edges) {
			l_status &= DsqDLog (AUTONUM, "    CmpEndRise MX", gMultplexdDelays[Ch_Num/2].CmpEndRise, cmp_stop_raw_lo_limit, cmp_stop_raw_hi_limit, U_ns, buff);
			l_status &= DsqDLog (AUTONUM, "    CmpEndFall MX", gMultplexdDelays[Ch_Num/2].CmpEndFall, cmp_stop_raw_lo_limit, cmp_stop_raw_hi_limit, U_ns, buff);
		}
		sprintf (buff,"%d",Ch_Num);
		// Release channel to Pattern Control
		ddp->SetPatternPinControl( buff, DDP_DATA_LOW );
		ddp->SetPatternPinControl( buff, DDP_DRIVER_ON );
		SETPINREG(dpc,DPCSlotNum[(Ch_Num-1)/16],Pin_Num-1,DPC_CHAN_CONTROL,reg_read);
		SETPINREG(dpc,DPCSlotNum[Ch_Num/16],Pin_Num,DPC_CHAN_CONTROL,reg_read1);
		WaitmSec(5);
		if (!l_status) {
			tester->SetFailed ();
			sprintf(buff,"Slot %u, Pin %u",DPCSlotNum[Ch_Num / 16], (Ch_Num % 16) + 1);
			tester->DLog (AUTONUM, "COMPARATOR FAILED", buff );
		}
		return l_status;
}

BOOL Do_DRV_Channel ( short ch_num, int slot)
{
  char	Chan_Num[16],buff[128];
  short	Ch_Num;
  BOOL	l_status;
  
	l_status = TRUE;
	Ch_Num = ch_num;
	sprintf (Chan_Num,"%d",Ch_Num+1);
	ddp->SetPatternPinControl( Chan_Num, DDP_DATA_LOW );
	ddp->SetPatternPinControl( Chan_Num, DDP_DRIVER_ON );
	WaitmSec( 10 );
	if (!cal_find_edges_Drv( DPCSlotNum[Ch_Num/16], Ch_Num, &(gDelays[Ch_Num].DrvStartRise), &(gDelays[Ch_Num].DrvStartFall),
						&(gDelays[Ch_Num].DrvEndRise), &(gDelays[Ch_Num].DrvEndFall))) {
		tester->SetFailed ();
		sprintf (buff,"Slot %d, Pin %d",slot, Ch_Num%16);
		tester->DLog (AUTONUM, "DSQ DRV Edge",buff);
		sba->WriteDutBusRegister(1,0x00);	// Open the GND relay on the DUT LOAD BOARD
		return FALSE;
		}
	ddp->SetUserPinControl( Chan_Num, DDP_DATA_LOW );
	ddp->SetUserPinControl( Chan_Num, DDP_DRIVER_ON );
	WaitmSec(5);
	sprintf(buff,"Slot %u, Pin %u",DPCSlotNum[Ch_Num / 16], (Ch_Num % 16) + 1);
	l_status &= DsqDLog (AUTONUM, "    DrvStartRise", gDelays[Ch_Num].DrvStartRise, drv_start_raw_lo_limit, drv_start_raw_hi_limit, U_ns,buff );
	l_status &= DsqDLog (AUTONUM, "    DrvStartFall", gDelays[Ch_Num].DrvStartFall, drv_start_raw_lo_limit, drv_start_raw_hi_limit, U_ns,buff);
	l_status &= DsqDLog (AUTONUM, "    DrvEndRise", gDelays[Ch_Num].DrvEndRise, drv_stop_raw_lo_limit, drv_stop_raw_hi_limit, U_ns,buff);
	l_status &= DsqDLog (AUTONUM, "    DrvEndFall", gDelays[Ch_Num].DrvEndFall, drv_stop_raw_lo_limit, drv_stop_raw_hi_limit, U_ns,buff);
	if (!l_status) {
		tester->SetFailed ();
		sprintf(buff,"Slot %u, Pin %u",DPCSlotNum[Ch_Num / 16], (Ch_Num % 16) + 1);
		tester->DLog (AUTONUM, "DRIVER FAILED", buff );
	}
	return l_status;
}

BOOL Do_Mux_DRV_Channel ( short ch_num, int slot)
{
  char		buff[128],Chan_Name[16];
  short		Ch_Num,reg_read,reg_read1,Pin_Num;
  BOOL		l_status;
  double	Chan_Ref_1,Chan_Ref_2;
  
	l_status = TRUE;
	Ch_Num = ch_num;
	Pin_Num = (Ch_Num % 16);
	// ODD and EVEN Pin - Pattern Control, drive pattern vector to grounded Summing Node
	sprintf (Chan_Name,"%d",Ch_Num+1);						// EVEN Channel
	ddp->SetPatternPinControl( Chan_Name, DDP_DATA_LOW );	// Program Driver LOW
	ddp->SetPatternPinControl( Chan_Name, DDP_DRIVER_ON );
	sprintf (Chan_Name,"%d",Ch_Num);						// ODD Channel
	ddp->SetPatternPinControl( Chan_Name, DDP_DATA_LOW );	// Program Driver LOW
	ddp->SetPatternPinControl( Chan_Name, DDP_DRIVER_ON );
	// Force Multiplex Bits for both Odd and Even channels
	reg_read = GETPINREG(dpc,DPCSlotNum[(Ch_Num-1)/16],Pin_Num-1,DPC_CHAN_CONTROL);		// ODD
	SETPINREG(dpc,DPCSlotNum[(Ch_Num-1)/16],Pin_Num-1,DPC_CHAN_CONTROL,(reg_read | DPC_CHAN_CONTROL_MULTIPLEX_ENABLE));
	reg_read1 = GETPINREG(dpc,DPCSlotNum[Ch_Num/16],Pin_Num,DPC_CHAN_CONTROL);			// EVEN
	SETPINREG(dpc,DPCSlotNum[Ch_Num/16],Pin_Num,DPC_CHAN_CONTROL,(reg_read1 | DPC_CHAN_CONTROL_MULTIPLEX_ENABLE));
	sprintf (Chan_Name,"%d",Ch_Num+1);				// EVEN Program Driver Voltages to zero
	ddp->GetRef(Chan_Name, DDP_VIH, &Chan_Ref_1 );	// Save existing for future restore
	ddp->GetRef(Chan_Name, DDP_VIL, &Chan_Ref_2 );
	ddp->SetRef ( Chan_Name, DDP_VIH, ZERO_V );
	ddp->SetRef ( Chan_Name, DDP_VIL, ZERO_V );
	sprintf (Chan_Name,"%d",Ch_Num);					// Odd Channel Disable by programming
														// start/end time to 5 * T0 period
	ddp->Delays (Chan_Name, "Tset1",   DDP_DRIVE, (1/MCLOCK_FREQ)*C0_T0_DRIVER_DISABLE,  (1/MCLOCK_FREQ)*C0_T0_DRIVER_DISABLE);
	multiplex = TRUE;
	// Measure
	if (!cal_find_edges_Drv( DPCSlotNum[Ch_Num/16], Ch_Num, &(gMultplexdDelays[Ch_Num/2].DrvStartRise), &(gMultplexdDelays[Ch_Num/2].DrvStartFall),
					&(gMultplexdDelays[Ch_Num/2].DrvEndRise), &(gMultplexdDelays[Ch_Num/2].DrvEndFall))) {
		tester->SetFailed ();
		sprintf (buff,"Slot %d Pin %d",slot, Pin_Num);
		tester->DLog (AUTONUM, "    DSQ DRV Edge MX",buff);
		sba->WriteDutBusRegister(1,0x00);	// Open the GND relay on the DUT LOAD BOARD
		return FALSE;
	}
	// Clean Up
	sprintf (Chan_Name,"%d",Ch_Num+1);				// EVEN Channel
	ddp->SetRef ( Chan_Name, DDP_VIH, Chan_Ref_1 );
	ddp->SetRef ( Chan_Name, DDP_VIL, Chan_Ref_2 );
	multiplex = FALSE;
	ddp->SetUserPinControl( "Allpins", DDP_DATA_LOW );
	ddp->SetUserPinControl( "Allpins", DDP_DRIVER_ON );
	SETPINREG(dpc,DPCSlotNum[(Ch_Num-1)/16],Pin_Num-1,DPC_CHAN_CONTROL,reg_read);
	SETPINREG(dpc,DPCSlotNum[Ch_Num/16],Pin_Num,DPC_CHAN_CONTROL,reg_read1);
	sprintf (buff,"%d",Ch_Num);						// ODD Channel
	ddp->Delays (buff,"Tset1",DDP_DRIVE,0.0,100e-9 );
	WaitmSec(5);
	sprintf(buff,"Slot %u, Pin %u",DPCSlotNum[Ch_Num / 16], (Ch_Num % 16) + 1);
	l_status &= DsqDLog (AUTONUM, "    DrvStartRise MX", gMultplexdDelays[Ch_Num/2].DrvStartRise, drv_start_raw_lo_limit, drv_start_raw_hi_limit, U_ns,buff );
	l_status &= DsqDLog (AUTONUM, "    DrvStartFall MX", gMultplexdDelays[Ch_Num/2].DrvStartFall, drv_start_raw_lo_limit, drv_start_raw_hi_limit, U_ns,buff);
	l_status &= DsqDLog (AUTONUM, "    DrvEndRise MX", gMultplexdDelays[Ch_Num/2].DrvEndRise, drv_stop_raw_lo_limit, drv_stop_raw_hi_limit, U_ns,buff);
	l_status &= DsqDLog (AUTONUM, "    DrvEndFall MX", gMultplexdDelays[Ch_Num/2].DrvEndFall, drv_stop_raw_lo_limit, drv_stop_raw_hi_limit, U_ns,buff);
	if (!l_status) {
		tester->SetFailed ();
		sprintf(buff,"Slot %u, Pin %u",DPCSlotNum[Ch_Num / 16], (Ch_Num % 16) + 1);
		tester->DLog (AUTONUM, "DRIVER MX FAILED", buff );
	}
	return l_status;
}

void SetMultiplexDelay (const char * TsetName, const DDP_TIMING_EDGE EdgeType, 
		const double StartTime, const double EndTime, int chanNum)
{
  int				TsetNumber;
  int				dpcslot;
  double			Mclk_Period = 0.0;
  double			startTimeVal = 0.0, stopTimeVal = 0.0;
  double			startTimeValF = 0.0, stopTimeValF = 0.0;
  DDP_TIMING_BITS	timingBits;
  DpcPinReg			regS, regE;

	ddp->TsetNameToNumber (TsetName, &TsetNumber);
	Mclk_Period = 1e9/MCLOCK_FREQ;
	dpcslot = DPCSlotNum[chanNum/16];
	dpcslot = DPCSlotNum[chanNum/16];
	//dpc->GetDpcBoard(dpcslot)->Dpin(DPCSlotNum[chanNum/16])->SetMultiplexStatus(TRUE);
	switch (EdgeType) {
		case DDP_DRIVE:
			startTimeVal = StartTime + gMultplexACCalFactors[(chanNum-1)/2].DrvStartRise;
			stopTimeVal = EndTime + gMultplexACCalFactors[(chanNum-1)/2].DrvEndRise;
			startTimeValF = StartTime + gMultplexACCalFactors[(chanNum-1)/2].DrvStartFall;
			stopTimeValF = EndTime + gMultplexACCalFactors[(chanNum-1)/2].DrvEndFall;
			break;
		case DDP_COMPARE:
            startTimeVal = StartTime;
            stopTimeVal  = EndTime;
			break;
	}
	switch (EdgeType) {
		case DDP_DRIVE:
			regS = DPC_DRV_START_RISING_CNT_DELAY;
			regE = DPC_DRV_END_RISING_CNT_DELAY;
			break;
		case DDP_COMPARE:
            regS = DPC_CMP_START_CNT_DELAY;
            regE = DPC_CMP_END_CNT_DELAY;
			break;
	}
	dpc->GetDpcBoard(dpcslot)->Dpin(dpcslot)->CvtTimingValueToBits (startTimeVal, Mclk_Period, &timingBits);
	SETPINREG (dpc, dpcslot, chanNum%16, regS, timingBits.count);
	SETPINREG (dpc, dpcslot, chanNum%16, (regS+1), timingBits.vernier);
	dpc->GetDpcBoard(dpcslot)->Dpin(dpcslot)->CvtTimingValueToBits (stopTimeVal, Mclk_Period, &timingBits);
	SETPINREG (dpc, dpcslot, chanNum%16, regE, timingBits.count);
	SETPINREG (dpc, dpcslot, chanNum%16, (regE+1), timingBits.vernier);
    if (EdgeType == DDP_DRIVE) {
		dpc->GetDpcBoard(dpcslot)->Dpin(dpcslot)->CvtTimingValueToBits (startTimeValF, Mclk_Period, &timingBits);
		SETPINREG (dpc, dpcslot, chanNum%16, (regS+2), timingBits.count);
		SETPINREG (dpc, dpcslot, chanNum%16, (regS+3), timingBits.vernier);
		dpc->GetDpcBoard(dpcslot)->Dpin(dpcslot)->CvtTimingValueToBits (stopTimeValF, Mclk_Period, &timingBits);
		SETPINREG (dpc, dpcslot, chanNum%16, (regE+2), timingBits.count);
		SETPINREG (dpc, dpcslot, chanNum%16, (regE+3), timingBits.vernier);
	}
}

BOOL SetAllMultiplexDelays (const char * TsetName, const DDP_TIMING_EDGE EdgeType, 
		const double StartTime, const double EndTime)
{
  int				TsetNumber;
  int				chanNum,dpcslot;
  double			Mclk_Period = 0.0;
  double			startTimeVal = 0.0, stopTimeVal = 0.0;
  double			startTimeValF = 0.0, stopTimeValF = 0.0;
  DDP_TIMING_BITS	timingBits;
  DpcPinReg			regS, regE;

	ddp->TsetNameToNumber (TsetName, &TsetNumber);
	Mclk_Period = 1e9/MCLOCK_FREQ;
	regS = DPC_DRV_START_RISING_CNT_DELAY;
	regE = DPC_DRV_END_RISING_CNT_DELAY;
	for (chanNum = 0; chanNum < (8 * dpc_count); chanNum++) {
		dpcslot = DPCSlotNum[chanNum/16];
		//dpc->GetDpcBoard(dpcslot)->Dpin(DPCSlotNum[chanNum/16])->SetMultiplexStatus(TRUE);
		switch (EdgeType) {
			case DDP_DRIVE:
				startTimeVal = StartTime + gMultplexACCalFactors[chanNum].DrvStartRise;
				stopTimeVal = EndTime + gMultplexACCalFactors[chanNum].DrvEndRise;
				startTimeValF = StartTime + gMultplexACCalFactors[chanNum].DrvStartFall;
				stopTimeValF = EndTime + gMultplexACCalFactors[chanNum].DrvEndFall;
				break;
		}
		dpc->GetDpcBoard(dpcslot)->Dpin(dpcslot)->CvtTimingValueToBits (startTimeVal, Mclk_Period, &timingBits);
		SETPINREG (dpc, dpcslot, chanNum%16, regS, timingBits.count);
		SETPINREG (dpc, dpcslot, chanNum%16, (regS+1), timingBits.vernier);
		dpc->GetDpcBoard(dpcslot)->Dpin(dpcslot)->CvtTimingValueToBits (stopTimeVal, Mclk_Period, &timingBits);
		SETPINREG (dpc, dpcslot, chanNum%16, regE, timingBits.count);
		SETPINREG (dpc, dpcslot, chanNum%16, (regE+1), timingBits.vernier);
		dpc->GetDpcBoard(dpcslot)->Dpin(dpcslot)->CvtTimingValueToBits (startTimeValF, Mclk_Period, &timingBits);
		SETPINREG (dpc, dpcslot, chanNum%16, (regS+2), timingBits.count);
		SETPINREG (dpc, dpcslot, chanNum%16, (regS+3), timingBits.vernier);
		dpc->GetDpcBoard(dpcslot)->Dpin(dpcslot)->CvtTimingValueToBits (stopTimeValF, Mclk_Period, &timingBits);
		SETPINREG (dpc, dpcslot, chanNum%16, (regE+2), timingBits.count);
		SETPINREG (dpc, dpcslot, chanNum%16, (regE+3), timingBits.vernier);
	}

	return TRUE;
}

BOOL DsqDLog (int testINumber, const char* testName, double value, double min, double max, STI_UNITS units, const char* comment, BOOL display)
{
  BOOL l_status = TRUE;

  if ((tester->GetModeVarBool (VERBOSE_MODE)) && display) {
	  l_status = tester->DLog (AUTONUM, testName, value, min, max, units, comment);
  }
  else {
	if ((value > max) || (value < min)) {
		l_status = FALSE;
		tester->DLogMode(DLOG_MODE_IMMEDIATE);
		tester->DLog (AUTONUM, testName, value, min, max, units, comment);
	}
  }
	return l_status;
}