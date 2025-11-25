// --------------------------------------------------------------------------------------------------------------------
//  Revision History
//    Date     Author      Description
//   072205   McFarland   SPR #102065 - dsq_cal & dsq_vrf passed, although there are fails in the dlist.  Changed Generate_TDRtoSN_Cal_Factors
//                        from a void to a BOOL and added handling for failing status.
// --------------------------------------------------------------------------------------------------------------------
/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */


#include "StdAfx.h"
#include "TestExecApi.h"

#include "Dpc/DpcIDriver.h"
#include "../../Source/Core/DynamicDigital/Include/Pattern.h"
#include "../../Source/Core/DynamicDigital/Include/PatternList.h"

#include "MSVSDefs.h"
#include "DSQCalExtern.h"
#include "StepBusIo.h"
#include "DSQCalibration.h"
#include "LbSupport.h"          // For DcvLoadboardInterface::


// Globals
UINT			g_cageDpcCount=0;
SYS_TYPE		g_thisSystem=SYS_UNKNOWN;
BOOL			multiplex = FALSE;
int 			DPCSlotNum[ACTUAL_TESTHEAD_SLOTS];
int				Iteration;
all_delays		gDelays[MAX_CHAN];
all_delays		gMultplexdDelays[MAX_CHAN];
all_delays		gACCalFactors[MAX_CHAN];
all_delays		gMultplexACCalFactors[MAX_CHAN];
double			cmp_start_lo_limit,cmp_start_hi_limit,cmp_stop_lo_limit,cmp_stop_hi_limit;
double			cmp_start_raw_lo_limit,cmp_start_raw_hi_limit,cmp_stop_raw_lo_limit,cmp_stop_raw_hi_limit;
double			drv_start_lo_limit,drv_start_hi_limit,drv_stop_lo_limit,drv_stop_hi_limit;
double			drv_start_raw_lo_limit,drv_start_raw_hi_limit,drv_stop_raw_lo_limit,drv_stop_raw_hi_limit;

// Local Utilities
BOOL Do_CMP_Channel     ( short ch_num, int dpcSlot, int &testidOffset, BOOL Measure_Cmp_End_Edges );
BOOL Do_Mux_CMP_Channel ( short ch_num, int dpcSlot, int &testidOffset, BOOL Measure_Cmp_End_Edges );
BOOL Do_DRV_Channel     ( short ch_num, int dpcSlot, int &testidOffset );
BOOL Do_Mux_DRV_Channel ( short ch_num, int dpcSlot, int &testidOffset );

void dd_init (BOOL CalFlag);
BOOL Init_DSQ_Cal ( int dsqSlot);
void delay_func_setup (BOOL CalFlag);
void level_func_setup (void);
BOOL cal_find_edges_Cmp( const int chan_0base, double *CmpStartRise_location, double *CmpStartFall_location, double *CmpEndRise_location, double *CmpEndFall_location, BOOL Measure_Cmp_End_Edges );
BOOL cal_find_edges_Drv( int dpcSlot, int chan_0base, double *DrvStartRise_location, double *DrvStartFall_location,
							double *DrvEndRise_location, double *DrvEndFall_location );
BOOL edge_find( const double cmp_thresh, const int chan_0base,
				const DDP_REF reference, const DDP_FORMAT format, const double search_start_location,
				const char *edge_type, const char *pattern, double *found_edge );
void Init_AC_Cal_arrays ( void );
BOOL Init_gDelays ( void );
int DPCThermtest (int dpcSlot);
BOOL Generate_TDRtoSN_Cal_Factors ( int &testidOffset );
void Make_Ac_Cal_Measurements_Positive ( void );
BOOL ReadTMU_many (unsigned short readings, double * result);
BOOL Run_Burst(const char *burst_pattern, double start_edge, double stop_edge, const char *Edge, int chan_0base, bool use_Cmp_Cal_Factors);
BOOL edge_interpolation(int data_range, double *Num_Fails_Array, int *hw_count_array, int *hw_vernier_array, double *interpolated_edge);

void SetMultiplexDelay (const char * TsetName, const DDP_TIMING_EDGE EdgeType, 
		const double StartTime, const double EndTime, int chanNum);
BOOL SetAllMultiplexDelays (const char * TsetName, const DDP_TIMING_EDGE EdgeType, 
		const double StartTime, const double EndTime);

CCV_STATE DSQCalibrate (int dsqSlot)
{
  char			buff[128];
  char			Chan_Name[8];
  UINT			i,j;
  unsigned short num_avg;
  int			dpcSlot;
  double		result;
  double		Ch0CmpHIStart = 0.0;
  double		Ch0CmpHIStop  = 0.0;
  double		clock_divisor;
  double		Ch0CmpLOStart = 0.0;
  double		Ch0CmpLOStop  = 0.0;
  StiFlashHeader eeprom;
  int           channel;
  int           testidOffset = 0;
  int           lastTestidOffset = 0;

  typedef struct
  {
	double	CmpXHi;
	double	CmpXLo;
  } tmu_edges;

  tmu_edges 	gTmuDelayCmp1HIStart[MAX_CHAN];
  tmu_edges 	gTmuDelayCmp1HIStop[MAX_CHAN];

  StiFlashHeader	dutHeader;

	// CODE STARTS HERE
	BOOL DSQ_passFlag = true;			// reinit GLOBALs
	multiplex = FALSE;

	g_thisSystem = tester->GetSysType();
	if (g_thisSystem > SYS_UNKNOWN) {
		g_thisSystem = SYS_UNKNOWN;
	}

	if (!Init_DSQ_Cal ( dsqSlot)) 
	{
        tester->DLogFailMessage(dsqSlot,0,0, "Initialization FAILED", "ABORT");
		return CCV_FAILED;
	}

    tester->DLogTestTitle("dsq_cal: AC Calibration");
    lastTestidOffset = 0;
    testidOffset = 0;

	// AC Calibrate DPC Boards
	if (!tester->GetModeVarBool (SKIP_DSQ_TEST)) 
	{
		BOOL AC_passFlag = true;
		multiplex = FALSE;

		StiDsqBoard& dsqBoard = (StiDsqBoard&) *dsq->GetBoard(dsqSlot);
		dsqBoard.SetCalibrated(CCV_NOT_RUN);
		Init_AC_Cal_arrays ( );
		for (i = 0; i < g_cageDpcCount; i++) 
		{
			dpcSlot = DPCSlotNum[i]; 
			for (j=0;j<16;j++) 
			{
				dpc->SetPinDelay(dpcSlot, j, DDP_DRIVE_START_RISE, 0.0);
				dpc->SetPinDelay(dpcSlot, j, DDP_DRIVE_START_FALL, 0.0);
				dpc->SetPinDelay(dpcSlot, j, DDP_DRIVE_END_RISE, 0.0);
				dpc->SetPinDelay(dpcSlot, j, DDP_DRIVE_END_FALL, 0.0);
				dpc->SetPinDelay(dpcSlot, j, DDP_COMPARE_START, 0.0);
				dpc->SetPinDelay(dpcSlot, j, DDP_COMPARE_END, 0.0);
			}
		}
		// Iteration LOOP compensates for backplane timing between the boards
		// Used to align the edge at Summing Node
		for (Iteration = 0; Iteration < NUM_ITERATIONS; Iteration++) 
		{
            testidOffset = 0;  // reset testidOffset for each iteration
            sprintf (buff, "ITERATION LOOP %d of 4", Iteration+1);
            tester->DLogTestMessage(0, buff);

			Init_gDelays();
			ddp->ClearRelays();
			ddp->PinRelayState( "Allpins", DDP_DRIVE_SENSE );	 // to the Super Node
			ddp->SetPatternPinControl( "Allpins", DDP_DATA_LOW );
			ddp->SetPatternPinControl( "Allpins", DDP_DRIVER_ON );
			ddp->SetUserPinControl( "Allpins", DDP_LOAD_OFF );
			sba->WriteDutBusRegister(1,0x00);	// Open the GND relay on the DUT LOAD BOARD
			WaitmSec( 10 );

			//************** COMPARATOR START & END EDGES **********************
            sprintf (buff, "CMP Edge Raw Data START");
            tester->DLogTestMessage(0, buff);
			for (i = 0; i < (16 * g_cageDpcCount); i++) 
			{
                testidOffset = 0; // Each pin should have same TestID for same measurement
                dpcSlot = DPCSlotNum[i / 16];

				if (!Do_CMP_Channel ( i, dpcSlot, testidOffset, MEASURE_CMP_END_EDGES)) 
				{
					AC_passFlag &= FALSE;
					if (tester->GetModeVarBool (NO_STOP_ON_ERROR) == FALSE)
						return CCV_FAILED;
				}

				if (((i+1)%2) == 0) 
				{			// For mux'able channels, i = 1, 3, ...
					if (Iteration != 0)			// For iterations 1,2 and 3
						SetMultiplexDelay ("Tset1", DDP_DRIVE, 0.0, 100e-9, i);
					if (!Do_Mux_CMP_Channel ( i, dpcSlot, testidOffset, MEASURE_CMP_END_EDGES)) 
					{
						AC_passFlag &= FALSE;
						if (tester->GetModeVarBool (NO_STOP_ON_ERROR) == FALSE)
							return CCV_FAILED;
					}
					else 
					{						// If measured OK reset delay back to non mux'ed
						if (Iteration != 0) 
						{
							sprintf (Chan_Name, "%d", i+1);
							ddp->Delays( Chan_Name, "Tset1", DDP_DRIVE,	0.0,  100.0 * 1e-9 );
						}
					}
				}
			}
            lastTestidOffset = testidOffset;
            
			//************** DRIVER START & END EDGES **********************
            sprintf (buff, "DRV Edge Raw Data START");
            tester->DLogTestMessage(0, buff);
//			sba->WriteDutBusRegister(1,0x02);			// Close GND Relay on DUT LOAD Board
			ddp->ClearRelays();
			// All pins drive LOW
			ddp->PinRelayState( "Allpins", DDP_DRIVE_SENSE );
			ddp->SetUserPinControl( "Allpins", DDP_DATA_LOW );
			ddp->SetUserPinControl( "Allpins", DDP_DRIVER_ON );
			ddp->SetUserPinControl( "Allpins", DDP_LOAD_OFF );
			WaitmSec( 10 );
			for (i = 0; i < (16 * g_cageDpcCount); i++) 
			{
                testidOffset = lastTestidOffset; // Each pin should have same TestID for same measurement
                dpcSlot = DPCSlotNum[i / 16];

				sprintf (Chan_Name, "%d", i+1);
				if (!Do_DRV_Channel ( i, dpcSlot, testidOffset )) 
				{
					AC_passFlag &= FALSE;
					if (tester->GetModeVarBool (NO_STOP_ON_ERROR) == FALSE)
						return CCV_FAILED;
				}
				if (((i+1)%2) == 0) // For mux'able channels
				{			
					if (Iteration != 0)			// For iterations 1,2 and 3
						SetMultiplexDelay ("Tset1", DDP_DRIVE, 0.0, 100e-9, i);
					if (!Do_Mux_DRV_Channel ( i, dpcSlot, testidOffset)) 
					{
						AC_passFlag &= FALSE;
						if (tester->GetModeVarBool (NO_STOP_ON_ERROR) == FALSE)
							return CCV_FAILED;
					}
					else 
					{
						if (Iteration != 0) 
						{
							sprintf (Chan_Name, "%d", i+1);
							ddp->Delays( Chan_Name, "Tset1", DDP_DRIVE,	0.0,  100.0 * 1e-9 );
						}
					}
				}
			}
            lastTestidOffset = testidOffset;

			ddp->SetPatternPinControl( "Allpins", DDP_DATA_LOW );
			ddp->SetPatternPinControl( "Allpins", DDP_DRIVER_ON );
			sba->WriteDutBusRegister(1,0x00);	// Open the GND relay on the DUT LOAD BOARD
			WaitmSec(10);

			//************** Adjust TDRtoSN Delays **********************

            sprintf (buff, "TDRtoSN Cal. Factors START");
            tester->DLogTestMessage(0, buff);

            // SPR #102065, D. McFarland, 7/27/05: Prior to this SPR, failures in Generate_TDRtoSN_Cal_Factors would not be returned and the checker would pass.
            if ( !Generate_TDRtoSN_Cal_Factors(testidOffset) )
            {
					AC_passFlag &= FALSE;
					if (tester->GetModeVarBool (NO_STOP_ON_ERROR) == FALSE)
						return CCV_FAILED;
            }

            // Please do not delete the following code. ( D. McFarland: What's this commented out stuff for? What is it's significance? )
            /*
			if (Iteration == (NUM_ITERATIONS - 1)) {
				for (i = 0; i < (16 * g_cageDpcCount);i++) {
					gACCalFactors[i].DrvStartFall = gACCalFactors[i].DrvStartRise;
					gACCalFactors[i].DrvEndFall = gACCalFactors[i].DrvEndRise;
					if (((i+1)%2) == 0) {
							gMultplexACCalFactors[i/2].DrvStartFall = gMultplexACCalFactors[i/2].DrvStartRise;
							gMultplexACCalFactors[i/2].DrvEndFall = gMultplexACCalFactors[i/2].DrvEndRise;
					}
				}
			}
            */			

			for (i = 0; i < (16 * g_cageDpcCount);) 
			{
				dpcSlot = DPCSlotNum[i/16];
				for (j=0;j<16;j++) 
				{
					dpc->SetPinDelay(dpcSlot, j, DDP_DRIVE_START_RISE, gACCalFactors[i].DrvStartRise);
					dpc->SetPinDelay(dpcSlot, j, DDP_DRIVE_START_FALL, gACCalFactors[i].DrvStartFall);
					dpc->SetPinDelay(dpcSlot, j, DDP_DRIVE_END_RISE, gACCalFactors[i].DrvEndRise);
					dpc->SetPinDelay(dpcSlot, j, DDP_DRIVE_END_FALL, gACCalFactors[i].DrvEndFall);
					if ((j+1)%2 == 0) {
						dpc->SetMultiplexedPinDelay(dpcSlot, j/2, DDP_DRIVE_START_RISE, gMultplexACCalFactors[i/2].DrvStartRise);
						dpc->SetMultiplexedPinDelay(dpcSlot, j/2, DDP_DRIVE_START_FALL, gMultplexACCalFactors[i/2].DrvStartFall);
						dpc->SetMultiplexedPinDelay(dpcSlot, j/2, DDP_DRIVE_END_RISE, gMultplexACCalFactors[i/2].DrvEndRise);
						dpc->SetMultiplexedPinDelay(dpcSlot, j/2, DDP_DRIVE_END_FALL, gMultplexACCalFactors[i/2].DrvEndFall);
					}
					i++;
				}
			}
			dsqBoard.SetCalibrated(CCV_PASSED);
			for (i = 0; i < (16 * g_cageDpcCount); i++) 
			{
				sprintf (Chan_Name, "%d", i+1);
				ddp->Delays( Chan_Name, "Tset1", DDP_DRIVE,	0.0,  100.0 * 1e-9, true );
			}

            lastTestidOffset = testidOffset;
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

        sprintf (buff, "CMP Edges Cal Factors APPLIED START");
        tester->DLogTestMessage(0, buff);
		for (i = 0; i < (16 * g_cageDpcCount); i++) 
		{
            testidOffset = lastTestidOffset;
			dpcSlot = DPCSlotNum[i/16];

			if (!Do_CMP_Channel ( i, dpcSlot, testidOffset, TRUE)) 
			{
				AC_passFlag &= FALSE;
				if (tester->GetModeVarBool (NO_STOP_ON_ERROR) == FALSE)
					return CCV_FAILED;
			}
			if (((i+1)%2) == 0) 
			{
				SetMultiplexDelay ("Tset1", DDP_DRIVE, 0.0, 100e-9, i);
				if (!Do_Mux_CMP_Channel ( i, dpcSlot, testidOffset, TRUE)) 
				{
					AC_passFlag &= FALSE;
					if (tester->GetModeVarBool (NO_STOP_ON_ERROR) == FALSE)
						return CCV_FAILED;
				}
				else 
				{
					ddp->Delays( Chan_Name, "Tset1", DDP_DRIVE,	0.0,  100.0 * 1e-9 );
				}
			}
		}
        lastTestidOffset = testidOffset;

        double driveMakeupLoLimit   = -4e-9; // these limits are made up so that it logs in usual tabular format
        double driveMakeupHiLimit   =  8e-9;
        double compareMakeupLoLimit =  0.0; 
        double compareMakeupHiLimit =  50e-9;
		ddp->SetPatternPinControl( "Allpins", DDP_LOAD_ON );
		if (AC_passFlag) 
		{
			for (i = 0; i < (16 * g_cageDpcCount);) 
			{
				dpcSlot = DPCSlotNum[i/16];
				for (j=0;j<16;j++) 
				{
                    testidOffset = lastTestidOffset; // Each pin should have same TestID for same measurement
                    tester->DLog(DSQCAL_TESTNUM * (++testidOffset), "DSQ Cal Factors", gACCalFactors[i].DrvStartRise, driveMakeupLoLimit, driveMakeupHiLimit, U_s, "DDP_DRIVE_START_RISE", dpcSlot, j+1);
                    tester->DLog(DSQCAL_TESTNUM * (++testidOffset), "DSQ Cal Factors", gACCalFactors[i].DrvStartFall, driveMakeupLoLimit, driveMakeupHiLimit, U_s, "DDP_DRIVE_START_FALL", dpcSlot, j+1);
                    tester->DLog(DSQCAL_TESTNUM * (++testidOffset), "DSQ Cal Factors", gACCalFactors[i].DrvEndRise, driveMakeupLoLimit, driveMakeupHiLimit, U_s, "DDP_DRIVE_END_RISE", dpcSlot, j+1);
                    tester->DLog(DSQCAL_TESTNUM * (++testidOffset), "DSQ Cal Factors", gACCalFactors[i].DrvEndFall, driveMakeupLoLimit, driveMakeupHiLimit, U_s, "DDP_DRIVE_END_FALL", dpcSlot, j+1);
					dpc->SetPinDelay(dpcSlot, j, DDP_COMPARE_START, ((gDelays[i].CmpStartRise + gDelays[i].CmpStartFall)/2));
                    tester->DLog(DSQCAL_TESTNUM * (++testidOffset), "DSQ Cal", (gDelays[i].CmpStartRise + gDelays[i].CmpStartFall)/2, compareMakeupLoLimit, compareMakeupHiLimit, U_s, "DDP_COMPARE_START", dpcSlot, j+1);
					dpc->SetPinDelay(dpcSlot, j, DDP_COMPARE_END, ((gDelays[i].CmpEndRise + gDelays[i].CmpEndFall)/2));
                    tester->DLog(DSQCAL_TESTNUM * (++testidOffset), "DSQ Cal", (gDelays[i].CmpEndRise + gDelays[i].CmpEndFall)/2, compareMakeupLoLimit, compareMakeupHiLimit, U_s, "DDP_COMPARE_END", dpcSlot, j+1);

					if ((j+1)%2 == 0) 
					{
                        tester->DLog(DSQCAL_TESTNUM * (++testidOffset), "DSQ Cal Factors", gMultplexACCalFactors[i/2].DrvStartRise, driveMakeupLoLimit, driveMakeupHiLimit, U_s, "DDP_DRIVE_START_RISE MX", dpcSlot, j+1);
                        tester->DLog(DSQCAL_TESTNUM * (++testidOffset), "DSQ Cal Factors", gMultplexACCalFactors[i/2].DrvStartFall, driveMakeupLoLimit, driveMakeupHiLimit, U_s, "DDP_DRIVE_START_FALL MX", dpcSlot, j+1);
                        tester->DLog(DSQCAL_TESTNUM * (++testidOffset), "DSQ Cal Factors", gMultplexACCalFactors[i/2].DrvEndRise, driveMakeupLoLimit, driveMakeupHiLimit, U_s, "DDP_DRIVE_END_RISE MX", dpcSlot, j+1);
                        tester->DLog(DSQCAL_TESTNUM * (++testidOffset), "DSQ Cal Factors", gMultplexACCalFactors[i/2].DrvEndFall, driveMakeupLoLimit, driveMakeupHiLimit, U_s, "DDP_DRIVE_END_FALL MX", dpcSlot, j+1);
						dpc->SetMultiplexedPinDelay(dpcSlot, j/2, DDP_COMPARE_START, ((gMultplexdDelays[i/2].CmpStartRise + gMultplexdDelays[i/2].CmpStartFall)/2));
                        tester->DLog(DSQCAL_TESTNUM * (++testidOffset), "DSQ Cal", (gMultplexdDelays[i/2].CmpStartRise + gMultplexdDelays[i/2].CmpStartFall)/2, compareMakeupLoLimit, compareMakeupHiLimit, U_s, "DDP_COMPARE_START MX", dpcSlot, j+1);
						dpc->SetMultiplexedPinDelay(dpcSlot, j/2, DDP_COMPARE_END, ((gMultplexdDelays[i/2].CmpEndRise + gMultplexdDelays[i/2].CmpEndFall)/2));
                        tester->DLog(DSQCAL_TESTNUM * (++testidOffset), "DSQ Cal", (gMultplexdDelays[i/2].CmpEndRise + gMultplexdDelays[i/2].CmpEndFall)/2, compareMakeupLoLimit, compareMakeupHiLimit, U_s, "DDP_COMPARE_END MX", dpcSlot, j+1);
					}
					i++;
				}
			}
            lastTestidOffset = testidOffset;
			dsqBoard.SetCalibrated(CCV_PASSED);
		}
		else {
			dsqBoard.SetCalibrated(CCV_FAILED);
		}
		DSQ_passFlag &= AC_passFlag;
	}


	// ***************************************************************************
	// **********  TMU CALIBRATION ***********************************************
	// ***************************************************************************
    tester->DLogTestTitle("dsq_cal: TMU Calibration");
    testidOffset = 0;
    lastTestidOffset = 0;

	if (!tester->GetModeVarBool ("SkipTMUTest")) 
	{
		BOOL TMU_passFlag = true;
		StiDsqBoard& dsqBoard = (StiDsqBoard&) *dsq->GetBoard(dsqSlot);
		CCV_STATE calState;
		calState = dsqBoard.GetCalibrated ();
		if (calState != CCV_PASSED) {
			tester->DLogFailMessage(dsqSlot,0,0, "TMU Calibration Aborting", "DSQ not calibrated");
			return CCV_FAILED;
		}
		dd_init(1);
		if (ddp->BurstInProgress())
			ddp->ForceIdle();
		ddp->ClearRelays ();
		sba->WriteDutBusRegister(1,0x00);	// Open the GND relay on the DUT BOARD
		clock_divisor = C0_DIV_1_MHZ;
		ddp->C0Clock( "Tset1", (const int) clock_divisor );
		clock_divisor = T0_VIV_10KHZ;
		ddp->T0Clock( "Tset1", (const int) clock_divisor );
		ddp->ClockSelect( "Allpins", DDP_T0 );
		ddp->Delays( "Allpins", "Tset1", DDP_HIZ, 0.0, 1.0*1e-6 );
		ddp->Delays ("Allpins", "Tset1", DDP_DRIVE, 0.0, 100.0*1e-9);
		// Close Driver and DUT Relays
		ddp->PinRelayState( "Allpins", DDP_DRIVE_SENSE );
		WaitmSec (10);
		ddp->TMUResetTMU();
		ddp->SetRef (ALLPINS, DDP_VOL, 1.06);	// comparator low level
		ddp->SetRef (ALLPINS, DDP_VOH, 1.06);	// comparator high level
		ddp->SetRef (ALLPINS, DDP_VC,  0.0);	// 0 commutate voltage
		num_avg = NUM_TMU_AVG;
		ddp->Format( "Allpins", DDP_RZ );
		ddp->Format( "1", DDP_LO );

		for (i = 0; i < (16 * g_cageDpcCount); i++) 
		{
            testidOffset = 0;
			dpcSlot = DPCSlotNum[i/16];
            channel = (i%16)+1;
			sprintf (Chan_Name, "%d", i+1);
			ddp->Format( Chan_Name, DDP_LO );	// disable driver on CUT
			ddp->SetUserPinControl( "Allpins", DDP_LOAD_OFF );
			WaitmSec( 5 );

			//*** T1 Ch0_CmpHigh_R START to ChX_CmpH_R, ChX_CmpLow_R  STOP 
			ddp->TMUDelay(
					DDP_TMU_PATTERN_ARM,	// TMU trigger
					const_cast<char *> ("1"),					// START Channel
					DDP_TMU_RISING,			// START Edge
					Chan_Name,				// STOP Channel
					DDP_TMU_RISING,			// STOP Edge
					DDP_TMU_COMP_HIGH,		// START comparator
					DDP_TMU_COMP_HIGH,		// STOP comparator
					0.00,					// hold off time value
					1.0*1e-6,				// expected time (sec)
					false					// calflag
			);
			if (ReadTMU_many (num_avg, &result)) 
			{
				gTmuDelayCmp1HIStart[i].CmpXHi = result;
				if (i == 0) 
				{
					Ch0CmpHIStart = result;
					Ch0CmpHIStop = result;
				}
			}
			else 
			{
				gTmuDelayCmp1HIStart[i].CmpXHi = 0.0;
				if (i == 0) 
				{
					Ch0CmpHIStart = 0.0;
					Ch0CmpHIStop = 0.0;
				}
			}
			TMU_passFlag &= tester->DLog(DSQCAL_TESTNUM * (++testidOffset), "TMU Delay 1", result, TMU_LO_LIMIT, TMU_HI_LIMIT, U_ns, NULL, dpcSlot, channel);

			ddp->TMUDelay(
					DDP_TMU_PATTERN_ARM,	// TMU trigger
					const_cast<char *> ("1"),					// START Channel
					DDP_TMU_RISING,			// START Edge
					Chan_Name,				// STOP Channel
					DDP_TMU_RISING,			// STOP Edge
					DDP_TMU_COMP_HIGH,		// START comparator
					DDP_TMU_COMP_LOW,		// STOP comparator
					0.00,					// hold off time value
					1.0*1e-6,				// expected time (sec)
					false					// calflag
			);
			if (ReadTMU_many (num_avg, &result)) 
			{
				gTmuDelayCmp1HIStart[i].CmpXLo = result;
				if (i == 0) 
				{
					Ch0CmpLOStart = result;
					Ch0CmpLOStop = result;
				}
			}
			else 
			{
				gTmuDelayCmp1HIStart[i].CmpXLo = 0.0;
				if (i == 0) 
				{
					Ch0CmpLOStart = 0.0;
					Ch0CmpLOStop = 0.0;
				}
			}
			TMU_passFlag &= tester->DLog(DSQCAL_TESTNUM * (++testidOffset), "TMU Delay 2", result, TMU_LO_LIMIT, TMU_HI_LIMIT, U_ns, NULL, dpcSlot, channel);

			//**** T2 Ch0_CmpHigh_R STOP to ChX_CmpHigh_R, ChX_CmpLow_R START 
			ddp->TMUDelay(
					DDP_TMU_PATTERN_ARM,	// TMU trigger
					Chan_Name,				// START Channel
					DDP_TMU_RISING,			// START Edge
					const_cast<char *> ("1"),					// STOP Channel
					DDP_TMU_RISING,			// STOP edge
					DDP_TMU_COMP_HIGH,		// START comparator
					DDP_TMU_COMP_HIGH,		// STOP comparator
					0.00,					// hold off time value
					1.0*1e-6,				// expected time (sec)
					false					// calflag
			);
			if (ReadTMU_many (num_avg, &result))
				gTmuDelayCmp1HIStop[i].CmpXHi = result;
			else
				gTmuDelayCmp1HIStop[i].CmpXHi = 0.0;
			TMU_passFlag &= tester->DLog(DSQCAL_TESTNUM * (++testidOffset), "TMU Delay 3", result, TMU_LO_LIMIT, TMU_HI_LIMIT, U_ns, NULL, dpcSlot, channel);

			ddp->TMUDelay(
					DDP_TMU_PATTERN_ARM,	// TMU trigger
					Chan_Name,				// START Channel
					DDP_TMU_RISING,			// START Edge
					const_cast<char *> ("1"),					// STOP Channel
					DDP_TMU_RISING,			// STOP edge
					DDP_TMU_COMP_LOW,		// START comparator
					DDP_TMU_COMP_HIGH,		// STOP comparator
					0.00,					// hold off time value
					1.0*1e-6,				// expected time (sec)
					false					// calflag
			);
			if (ReadTMU_many (num_avg, &result))
				gTmuDelayCmp1HIStop[i].CmpXLo = result;
			else
				gTmuDelayCmp1HIStop[i].CmpXLo = 0.0;
			TMU_passFlag &= tester->DLog(DSQCAL_TESTNUM * (++testidOffset), "TMU Delay 4", result, TMU_LO_LIMIT, TMU_HI_LIMIT, U_ns, NULL, dpcSlot, channel);

			if (i != 0) {
				ddp->Format( Chan_Name, DDP_RZ );
			}
		} // end for i

		if (ddp->BurstInProgress())
			ddp->ForceIdle();					// Stop the Pattern
		if (TMU_passFlag) 
		{
			for (i = 0; i < (16 * g_cageDpcCount);) 
			{
				dpcSlot = DPCSlotNum[i/16];
				dpc->SetTmuBaseDelay(dpcSlot, DDP_HI_START_DELAY, Ch0CmpHIStart*1e9);
				dpc->SetTmuBaseDelay(dpcSlot, DDP_HI_STOP_DELAY, Ch0CmpHIStop*1e9);
				dpc->SetTmuBaseDelay(dpcSlot, DDP_LO_START_DELAY, Ch0CmpLOStart*1e9);
				dpc->SetTmuBaseDelay(dpcSlot, DDP_LO_STOP_DELAY, Ch0CmpLOStop*1e9);
				for (j=0;j<16;j++) 
				{
					dpc->SetTmuDelay(dpcSlot, j, DDP_HI_START_DELAY, gTmuDelayCmp1HIStart[i].CmpXHi*1e9);
					dpc->SetTmuDelay(dpcSlot, j, DDP_HI_STOP_DELAY, gTmuDelayCmp1HIStop[i].CmpXHi*1e9);
					dpc->SetTmuDelay(dpcSlot, j, DDP_LO_START_DELAY, gTmuDelayCmp1HIStart[i].CmpXLo*1e9);
					dpc->SetTmuDelay(dpcSlot, j, DDP_LO_STOP_DELAY, gTmuDelayCmp1HIStop[i].CmpXLo*1e9);
					i++;
				}
			}
		}
		DSQ_passFlag &= TMU_passFlag;
	}

	const char *patPath = tester->GetFilePath(CALAC_PATTERN_NAME);
	ddp->PatternUnLoad(patPath);
    
	if (DSQ_passFlag)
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
		search_start_location = CMP_SEARCH_START_VAL;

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
			search_start_location = CMP_SEARCH_END_VAL;
			if (g_thisSystem == SYS_DMX)
				search_start_location = DMX_CMP_SEARCH_END_VAL;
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
							str_edge_find_fail_message[64];
	int						tset_address,
							hw_count_array[MAX_xPOINTS_ON_EDGE],
							hw_vernier_array[MAX_xPOINTS_ON_EDGE],
							search_index,
							search_range,
							search_stop,
							dpc_slot_index,
							dpc_chan_0base,
							num_fails;
	double					edge_location,
							num_fails_array[MAX_yPOINTS_ON_EDGE*2],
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
			search_stop = EDGE_SEARCH_LIMIT;
			if (g_thisSystem == SYS_DMX)
				search_stop = DMX_EDGE_SEARCH_LIMIT;
			for ( search_index = 0;search_index < search_stop;search_index++ ) {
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
                sprintf (str_edge_find_fail_message, "Failed to Detect %s edge in 'find_edge' function", edge_type);
                tester->DLogFailMessage(DPCSlotNum[dpc_slot_index], dpc_chan_0base + 1, 0,
					"ERROR", str_edge_find_fail_message);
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
			for (search_index=0; search_index < MAX_yPOINTS_ON_EDGE*2; search_index++) {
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
			search_stop = MAX_yPOINTS_ON_EDGE;
			if (g_thisSystem == SYS_DMX)
				search_stop = MAX_yPOINTS_ON_EDGE*2;
			for ( search_index = 0;search_index < search_stop;search_index++ ) {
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
                tester->DLogFailMessage(DPCSlotNum[dpc_slot_index], dpc_chan_0base + 1, 0,
					"ERROR", "Edge Find NumFails < 1000 in Fine Search");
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
		ddp->C0Clock (TSET1, (const int) C0_DIV_5);		// Set C0 = 5 mclk periods
		ddp->T0Clock (TSET1, (const int) T0_DIV_4);		// Set T0 = 4 c0clk periods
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

BOOL cal_find_edges_Drv( int dpcSlot, int chan_0base, double *DrvStartRise_location, double *DrvStartFall_location,
									double *DrvEndRise_location, double *DrvEndFall_location )
{

	char	pattern[16];
	char	edge_type[16];
	double	search_start_location,
			edge_found_location;
	double	tdr_cmp_pos_thsh;

	// initialize edge measurements to a failed value of -1.0
		*DrvStartRise_location = *DrvStartFall_location = *DrvEndRise_location = *DrvEndFall_location = CAL_ERROR_VAL;


	// Starting position for a compare window to search for it's start edge
	// using the TDR start edge as a test signal.
		search_start_location = DRV_SEARCH_START_VAL;
		if (g_thisSystem == SYS_DMX)
			search_start_location = DMX_DRV_SEARCH_START_VAL;

	//find DrvStartRise edge
		sprintf (pattern, "CompLoAll");
		sprintf (edge_type, "DrvStartRise");
		tdr_cmp_pos_thsh = TDR_CMP_POS_THRESH_LEVEL;
		if (g_thisSystem == SYS_DMX)
			tdr_cmp_pos_thsh = DMX_TDR_CMP_POS_THSH_LEVEL;
		if (edge_find( tdr_cmp_pos_thsh, chan_0base, DDP_VOL, DDP_CLKE, search_start_location, edge_type, pattern, &edge_found_location ) == FALSE)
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
		search_start_location = DRV_SEARCH_START_FALL_VAL;
		if (g_thisSystem == SYS_DMX)
			search_start_location = DMX_DRV_SEARCH_START_FALL_VAL;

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
BOOL Generate_TDRtoSN_Cal_Factors ( int &testidOffset )
{
 uint	i;
 BOOL	l_Status = TRUE;
 double Most_Positive_Edge; // Refers to the slowest drive edge in the system
 double Least_Positive_Edge; // Refers to the fastest drive edge in the system
 int    dpcSlot, channel;
 int    lastTestidOffset = testidOffset;

	// Calculate the drv offset between the SN and TDR measurments.
	for (i = 0; i < (16 * g_cageDpcCount); i++) {
		gDelays[i].DrvStartRise -= gDelays[i].CmpStartFall;
		gDelays[i].DrvStartFall -= gDelays[i].CmpStartRise;
		gDelays[i].DrvEndRise -= gDelays[i].CmpStartFall;
		gDelays[i].DrvEndFall -= gDelays[i].CmpStartRise;
        testidOffset = lastTestidOffset; // TestID for all pins should be same
        dpcSlot = DPCSlotNum[i / 16];
        channel = (i % 16) + 1; 

		l_Status &= tester->DLog(DSQCAL_TESTNUM * (++testidOffset), "DrvStartRise", gDelays[i].DrvStartRise, drv_start_lo_limit, drv_start_hi_limit, U_ns, NULL, dpcSlot, channel );
		l_Status &= tester->DLog(DSQCAL_TESTNUM * (++testidOffset), "DrvStartFall", gDelays[i].DrvStartFall, drv_start_lo_limit, drv_start_hi_limit, U_ns, NULL, dpcSlot, channel);
		l_Status &= tester->DLog(DSQCAL_TESTNUM * (++testidOffset), "DrvEndRise", gDelays[i].DrvEndRise, drv_stop_lo_limit, drv_stop_hi_limit, U_ns, NULL, dpcSlot, channel);
		l_Status &= tester->DLog(DSQCAL_TESTNUM * (++testidOffset), "DrvEndFall", gDelays[i].DrvEndFall, drv_stop_lo_limit, drv_stop_hi_limit, U_ns, NULL, dpcSlot, channel);

		if ((i+1)%2 == 0) {			// Even Pins
			gMultplexdDelays[i/2].DrvStartRise -= gMultplexdDelays[i/2].CmpStartFall;
			gMultplexdDelays[i/2].DrvStartFall -= gMultplexdDelays[i/2].CmpStartRise;
			gMultplexdDelays[i/2].DrvEndRise -= gMultplexdDelays[i/2].CmpStartFall;
			gMultplexdDelays[i/2].DrvEndFall -= gMultplexdDelays[i/2].CmpStartRise;
			l_Status &= tester->DLog(DSQCAL_TESTNUM * (++testidOffset), "DrvStartRise MX", gMultplexdDelays[i/2].DrvStartRise, drv_start_lo_limit, drv_start_hi_limit, U_ns, NULL, dpcSlot, channel );
			l_Status &= tester->DLog(DSQCAL_TESTNUM * (++testidOffset), "DrvStartFall MX", gMultplexdDelays[i/2].DrvStartFall, drv_start_lo_limit, drv_start_hi_limit, U_ns, NULL, dpcSlot, channel);
			l_Status &= tester->DLog(DSQCAL_TESTNUM * (++testidOffset), "DrvEndRise MX", gMultplexdDelays[i/2].DrvEndRise, drv_stop_lo_limit, drv_stop_hi_limit, U_ns, NULL, dpcSlot, channel);
			l_Status &= tester->DLog(DSQCAL_TESTNUM * (++testidOffset), "DrvEndFall MX", gMultplexdDelays[i/2].DrvEndFall, drv_stop_lo_limit, drv_stop_hi_limit, U_ns, NULL, dpcSlot, channel);
		}
	}
 // Find the Most_Positive_Edge of all drive edges including multiplexed.
	if (gDelays[0].DrvStartRise >= gMultplexdDelays[0].DrvStartRise)
		Most_Positive_Edge = gDelays[0].DrvStartRise;
	else
		Most_Positive_Edge = gMultplexdDelays[0].DrvStartRise;
	for (i = 0; i < (16 * g_cageDpcCount); i++) {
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
	for (i = 0; i < (16 * g_cageDpcCount); i++) {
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
	for (i = 0; i < (16 * g_cageDpcCount); i++) {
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
	for (i = 0; i < (16 * g_cageDpcCount); i++) {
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
	for (i = 0; i < (16 * g_cageDpcCount); i++) {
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

  return l_Status;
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

int DPCThermtest (int dpcSlot)
{
    char	buff[128];
    double 	temperature;

    temperature = ddp->ReadTemperature(dpcSlot);
    sprintf (buff, "DPC Calibration, Temperature: %f degree C in SLOT %d", temperature, dpcSlot);
    tester->DLogTestMessage(1, buff);

    return TRUE;
}

BOOL Run_Burst(const char *burst_pattern, double start_edge, double stop_edge, const char *Edge, int chan_0base, bool Cmp_Cal_Factors)
{
	char			buff[16];
	int				bursting;
	double			start,time_diff;

	// Clear all failures
		ddp->ClearFails();
	// Clear all fails
		ddp->ClearAFR( "Allpins" );
	// Load edge current edge postion of compare window
		sprintf (buff,"%d",chan_0base+1);
		ddp->Delays( buff, "Tset1", DDP_COMPARE, start_edge, stop_edge, Cmp_Cal_Factors );
	// Run pattern
		ddp->BurstEnableAt(burst_pattern);
		WaitmSec (1);
	// Process pattern timeout
		start = StiIDriver::GetSystemTimeInSeconds() * (double)1e3;
		time_diff = start + PATTERN_TIME_OUT;
		bursting = ddp->BurstInProgress();
		while((start <= time_diff) && bursting) {
			bursting = ddp->BurstInProgress();
			start = StiIDriver::GetSystemTimeInSeconds() * (double)1e3;
		}

		if (start >= time_diff) {
			tester->DLogFailMessage(0,0,0, "Pattern Timeout", burst_pattern);
			return FALSE;
		}
	return TRUE;
} //Run_Burst

// edge_interpolation uses data in the 'loc_Num_Fails_Array', 'hw_count_array', and 'hw_vernier_array' to find the 50% point of
// a least squares straight line.
BOOL edge_interpolation(int data_range, double *Num_Fails_Array, int *hw_count_array, int *hw_vernier_array, double *interpolated_edge)
{
	bool	array_size_exceeded;
	int		i;
	int		j;
	int		edge_start        = 0;
	int		edge_end          = 0;
	int		numpoints_on_edge = 0;
	double	mclock_period,
			loc_Num_Fails_Array[MAX_yPOINTS_ON_EDGE*2],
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
						tester->DLogFailMessage(0,0,0, "Error in DSQCalibrate.cpp",
							"loc_Num_Fails_Array[] size was violated in edge_interpolation function");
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
			tester->DLogFailMessage(0,0,0,
            	"slope = 0 in function", "edge_interpolation()");
			return FALSE;
		} // if slope!=0

	return TRUE;
} // edge_interpolation

BOOL Init_DSQ_Cal ( int dsqSlot)
{
	char			buff[128];
	UINT			i,j;
	int				unit, pin;
	UINT			cage,
					cageSlotOffset;
	StiDpcBoard*	dpcBoard;
	StiFlashHeader	eeprom;


    tester->DLogTestTitle("dsq_cal: Initialize");

	ddp->Init ();
	ddp->UnMap(); // unmap any previous mappings
	cage = dsqSlot/32;
	for (i=1;i<5;i++)
    {
        if (i == (cage+1))
            ddp->SelectCage(i);
        else
            ddp->DeselectCage(i);
    }

	cageSlotOffset = cage*32;
	STISTATUS readStatus = ddp->ReadEEPromHeader(dsqSlot,eeprom);
	if (readStatus == STISTATUS_OK){
		LbLogHeader(dsqSlot, "DSQ", eeprom);
	}

    BOOL testPassed = tester->DLog(0, "DSQ Calibration", readStatus, STISTATUS_OK, STISTATUS_OK, U_INT, "EEPROM Read", dsqSlot, 0);   

	// each cage will only have 21 test head slots
	for (i = 0;i < ACTUAL_TESTHEAD_SLOTS;i++) 
	{
		DPCSlotNum[i] = 0;
	}
	// Reset DSQ and Program Master Clock
	ddp->Reset();
	ddp->MasterClock( DDP_INTERNAL_CLOCK, MCLOCK_FREQ );

	// Get pin card slots and map pins

	// generate DPC count and map pin cards in this cage
	g_cageDpcCount = 0;
	for (i = 0;i < ACTUAL_TESTHEAD_SLOTS;i++) 
	{
		if (dpc->IsDpc(i+cageSlotOffset)) 
		{
			UINT dpcSlot = i+cageSlotOffset;
			ddp->GetUnitMap(1, dpcSlot, &unit);
            if ( unit > 0 )
			   ddp->UnMapPinCard(1, unit);

			ddp->MapPinCard(g_cageDpcCount + 1, dpcSlot );
			DPCSlotNum[g_cageDpcCount] = dpcSlot;
			dpcBoard = (StiDpcBoard*) dpc->GetBoard(dpcSlot);
			if (dpcBoard) 
			{
				CCV_STATE  STATUS;
				STATUS = dpcBoard->GetCalibrated();
				if (STATUS != CCV_PASSED) 
				{
					tester->DLogFailMessage(dpcSlot,0,0,
                    	"DSQ Calibration Aborting", "DPC NOT CALIBRATED");
					return FALSE;
				}
				if (dpc->ReadEEPromHeader(dpcSlot,eeprom)==STISTATUS_OK) 
				{
					dpcBoard->GetCalibration()->SetSbbSerialNumber(eeprom.GetSerialNumber());
				}
				else 
				{
					sprintf (buff, "Cannot read DPC S/N Slot %d",dpcSlot);
					tester->DLogFailMessage(dpcSlot,0,0, "DSQ Calibration Aborting", buff);
					return FALSE;
				}
			}
			g_cageDpcCount++;
		}
	}
	// no DPCs in this system
	if (g_cageDpcCount == 0) 
	{
		tester->DLogFailMessage(dsqSlot,0,0, "DSQ Calibration Aborting", "No DPC Detected");
		return FALSE;
	}

	for (i = 0; i < g_cageDpcCount; i++) 
	{
        // Identify board part serial number, part number. version, and revision
		if (ddp->ReadEEPromHeader(DPCSlotNum[i],eeprom) != STISTATUS_OK)
	    {
			tester->DLogFailMessage(DPCSlotNum[i],0,0,
				"ERROR", "Could not read DPC eeprom");
        }
        else 
        {
		    LbLogHeader(DPCSlotNum[i], "DPC", eeprom);
	    }

		DPCThermtest(DPCSlotNum[i]);
	}

	// For every Board in the Card Cage
	for (i = 0; i < g_cageDpcCount; i++) 	{
 		// Map All 16 Channels
		for (j = 1; j <= 16; j++) 
		{
			ddp->DutPin(1, (DPCSlotNum[i]),j, &pin);
            if ( pin > 0 )
				ddp->UnMapDutPin(1, pin);

			// Mapped (Virtual) Pin, Slot Number, Physical Pin
			ddp->MapDUTPin( ((i * 16) + j) , (DPCSlotNum[i]), j );
		}
	}
    
	const char *patPath = tester->GetFilePath(CALAC_PATTERN_NAME);
	// Load Pattern so we can set levels, delays and formats
	if (ddp->PatternLoad(patPath) != STISTATUS_OK) 
	{
		tester->DLogFailMessage(dsqSlot,0,0, "Pattern Load Problem", "ABORT");
		return FALSE;
	}
	if (ddp->PatternCurrent(patPath) != STISTATUS_OK) 
	{
		tester->DLogFailMessage(dsqSlot,0,0, "Pattern Current Problem", "ABORT");
		return FALSE;
	}
	dd_init(0);		// Set up the levels, delays and formats

	if (tester->GetModeVarBool (FACTORY_TEST_MODE)) 
	{
		tester->DLogMode(DLOG_MODE_IMMEDIATE);
        tester->DLogTestMessage(1, "DSQ Calibration, FACTORY_TEST_MODE ON");
	}
	else
        tester->DLogTestMessage(0, "DSQ Calibration, FACTORY_TEST_MODE OFF");

    sprintf (buff,"DSQ Calibration, NO_STOP_ON_ERROR %s", tester->GetModeVarBool (NO_STOP_ON_ERROR) ? "ON" : "OFF");
    tester->DLogTestMessage(0, buff);
    sprintf (buff,"DSQ Calibration, SKIP_TMU_TEST %s", tester->GetModeVarBool (SKIP_TMU_TEST) ? "ON" : "OFF");
    tester->DLogTestMessage(0, buff);
    sprintf (buff,"DSQ Calibration, SKIP_DSQ_TEST %s", tester->GetModeVarBool (SKIP_DSQ_TEST) ? "ON" : "OFF");
    tester->DLogTestMessage(0, buff);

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
	if (strcmp("956-0192",eeprom.GetPartNumber()) == 0) 
	{
		cmp_start_lo_limit -= POKY_CORRECTION;
		cmp_stop_lo_limit -= POKY_CORRECTION;
		cmp_start_raw_lo_limit -= POKY_CORRECTION;
		cmp_stop_raw_lo_limit -= POKY_CORRECTION;

		drv_start_raw_lo_limit -= POKY_CORRECTION;
		drv_stop_raw_lo_limit -= POKY_CORRECTION;
		g_thisSystem = SYS_POKY;
        tester->DLogTestMessage(1, "DSQ Calibration, Run on POKY Back Plane");
	}
	else if (strcmp("956-0260",eeprom.GetPartNumber()) == 0) 
	{
		cmp_start_hi_limit += CABLE_LIMIT_CORRECTION;
		cmp_stop_hi_limit = CMP_STOP_HI_LIMIT;
		cmp_start_raw_hi_limit += CABLE_LIMIT_CORRECTION;
		cmp_stop_raw_hi_limit += CABLE_LIMIT_CORRECTION;

		drv_start_raw_hi_limit += CABLE_LIMIT_CORRECTION;
		drv_stop_raw_hi_limit += CABLE_LIMIT_CORRECTION;

		g_thisSystem = SYS_DMX;
        tester->DLogTestMessage(1, "DSQ Calibration, Run on DMX Back Plane");
	}

    return testPassed;
}

BOOL Do_CMP_Channel ( short ch_num, int dpcSlot, int &testidOffset, BOOL Measure_Cmp_End_Edges)
{
	char	buff[128];
	BOOL	l_status = TRUE;
    BOOL    findEdge = TRUE;
    int     channel = (ch_num % 16) + 1; // channel number in each slot

	sprintf (buff,"%d",ch_num+1);
	ddp->SetUserPinControl( buff, DDP_DATA_LOW );		// Channel Under Test
	ddp->SetUserPinControl( buff, DDP_DRIVER_ON );
	WaitmSec( 10 );

	findEdge = cal_find_edges_Cmp( ch_num, &(gDelays[ch_num].CmpStartRise), &(gDelays[ch_num].CmpStartFall), &(gDelays[ch_num].CmpEndRise), &(gDelays[ch_num].CmpEndFall), Measure_Cmp_End_Edges);
    tester->DLog(DSQCAL_TESTNUM * (++testidOffset), "DSQ Cal", findEdge, 1, 1, U_NULL, "Finding Compare Edge", dpcSlot, channel);
    if (findEdge == TRUE)
    {
        l_status &= tester->DLog (DSQCAL_TESTNUM * (++testidOffset), "CmpStartRise", gDelays[ch_num].CmpStartRise, cmp_start_raw_lo_limit, cmp_start_raw_hi_limit, U_ns, NULL, dpcSlot, channel);
        l_status &= tester->DLog (DSQCAL_TESTNUM * (++testidOffset), "CmpStartFall", gDelays[ch_num].CmpStartFall, cmp_start_raw_lo_limit, cmp_start_raw_hi_limit, U_ns, NULL, dpcSlot, channel);

        if (Measure_Cmp_End_Edges) {
            l_status &= tester->DLog (DSQCAL_TESTNUM * (++testidOffset), "CmpEndRise", gDelays[ch_num].CmpEndRise, cmp_stop_raw_lo_limit, cmp_stop_raw_hi_limit, U_ns, NULL, dpcSlot, channel);
            l_status &= tester->DLog (DSQCAL_TESTNUM * (++testidOffset), "CmpEndFall", gDelays[ch_num].CmpEndFall, cmp_stop_raw_lo_limit, cmp_stop_raw_hi_limit, U_ns, NULL, dpcSlot, channel);
        }
        else
        {
            testidOffset += 2;
        }
    }
    else
    {
        // Keep testid same in case of failure
        testidOffset += 4; // there are 4 dlog calls in above if clause
		l_status = FALSE;
    }
    
    WaitmSec(5);
    ddp->SetPatternPinControl( buff, DDP_DATA_LOW );    // cleanup
    ddp->SetPatternPinControl( buff, DDP_DRIVER_ON );   // Release CUT to Pattern Control

    return l_status;
}

BOOL Do_Mux_CMP_Channel ( short ch_num, int dpcSlot, int &testidOffset, BOOL Measure_Cmp_End_Edges)
{
    char	buff[128];
    short	reg_read,reg_read1,Pin_Num;
    BOOL	l_status = TRUE;
    BOOL    findEdge = TRUE;
    int     channel = (ch_num % 16) + 1;

    Pin_Num = (ch_num % 16);
    sprintf (buff,"%d",ch_num);
    ddp->SetUserPinControl( buff, DDP_DATA_LOW );		// Odd (Lower) Channel set LOW (One Based)
    ddp->SetUserPinControl( buff, DDP_DRIVER_ON );

    // Force Multiplex Bits for both Odd and Even channels (Zero Based)
    reg_read = GETPINREG(dpc,dpcSlot,Pin_Num-1,DPC_CHAN_CONTROL);
    SETPINREG(dpc,dpcSlot,Pin_Num-1,DPC_CHAN_CONTROL,(reg_read | DPC_CHAN_CONTROL_MULTIPLEX_ENABLE));
    reg_read1 = GETPINREG(dpc,dpcSlot,Pin_Num,DPC_CHAN_CONTROL);
    SETPINREG(dpc,dpcSlot,Pin_Num,DPC_CHAN_CONTROL,(reg_read1 | DPC_CHAN_CONTROL_MULTIPLEX_ENABLE));
    WaitmSec( 10 );

    multiplex = TRUE;
    findEdge = cal_find_edges_Cmp( ch_num, &(gMultplexdDelays[ch_num/2].CmpStartRise), &(gMultplexdDelays[ch_num/2].CmpStartFall), &(gMultplexdDelays[ch_num/2].CmpEndRise), &(gMultplexdDelays[ch_num/2].CmpEndFall), Measure_Cmp_End_Edges);
    tester->DLog(DSQCAL_TESTNUM * (++testidOffset), "DSQ Cal MX", findEdge, TRUE, TRUE, U_NULL, "Finding Compare Edge", dpcSlot, channel);
    if (findEdge == TRUE)
    {
        l_status &= tester->DLog (DSQCAL_TESTNUM * (++testidOffset), "CmpStartRise MX", gMultplexdDelays[ch_num/2].CmpStartRise, cmp_start_raw_lo_limit, cmp_start_raw_hi_limit, U_ns, NULL, dpcSlot, channel);
        l_status &= tester->DLog (DSQCAL_TESTNUM * (++testidOffset), "CmpStartFall MX", gMultplexdDelays[ch_num/2].CmpStartFall, cmp_start_raw_lo_limit, cmp_start_raw_hi_limit, U_ns, NULL, dpcSlot, channel);

        if (Measure_Cmp_End_Edges) 
        {
            l_status &= tester->DLog (DSQCAL_TESTNUM * (++testidOffset), "CmpEndRise MX", gMultplexdDelays[ch_num/2].CmpEndRise, cmp_stop_raw_lo_limit, cmp_stop_raw_hi_limit, U_ns, NULL, dpcSlot, channel);
            l_status &= tester->DLog (DSQCAL_TESTNUM * (++testidOffset), "CmpEndFall MX", gMultplexdDelays[ch_num/2].CmpEndFall, cmp_stop_raw_lo_limit, cmp_stop_raw_hi_limit, U_ns, NULL, dpcSlot, channel);
        }
        else
        {
            testidOffset += 2;
        }
    }
    else
    {
        // Keep testid same in case of failure
        testidOffset += 4; // there are 4 dlog calls in above if clause
		l_status = FALSE;
    }

    // Release channel to Pattern Control
    multiplex = FALSE;
    ddp->SetPatternPinControl( buff, DDP_DATA_LOW );
    ddp->SetPatternPinControl( buff, DDP_DRIVER_ON );
    SETPINREG(dpc,dpcSlot,Pin_Num-1,DPC_CHAN_CONTROL,reg_read);
    SETPINREG(dpc,dpcSlot,Pin_Num,DPC_CHAN_CONTROL,reg_read1);
    WaitmSec(5);

    return l_status;
}

BOOL Do_DRV_Channel ( short ch_num, int dpcSlot, int &testidOffset )
{
    char	buff[128];
    BOOL	l_status = TRUE;
    BOOL    findEdge = TRUE;
    int     channel = (ch_num % 16) + 1;
  
	sprintf (buff,"%d",ch_num+1);
	ddp->SetPatternPinControl( buff, DDP_DATA_LOW );
	ddp->SetPatternPinControl( buff, DDP_DRIVER_ON );
	WaitmSec( 10 );

	findEdge = cal_find_edges_Drv( dpcSlot, ch_num, &(gDelays[ch_num].DrvStartRise), &(gDelays[ch_num].DrvStartFall), &(gDelays[ch_num].DrvEndRise), &(gDelays[ch_num].DrvEndFall));
    tester->DLog(DSQCAL_TESTNUM * (++testidOffset), "DSQ Cal", findEdge, TRUE, TRUE, U_NULL, "Finding Drive Edge", dpcSlot, channel);
    if (findEdge == TRUE)
    {
        ddp->SetUserPinControl( buff, DDP_DATA_LOW );
        ddp->SetUserPinControl( buff, DDP_DRIVER_ON );
        WaitmSec(5);

        l_status &= tester->DLog(DSQCAL_TESTNUM * (++testidOffset), "DrvStartRise", gDelays[ch_num].DrvStartRise, drv_start_raw_lo_limit, drv_start_raw_hi_limit, U_ns,NULL, dpcSlot, channel );
        l_status &= tester->DLog(DSQCAL_TESTNUM * (++testidOffset), "DrvStartFall", gDelays[ch_num].DrvStartFall, drv_start_raw_lo_limit, drv_start_raw_hi_limit, U_ns,NULL, dpcSlot, channel);
        l_status &= tester->DLog(DSQCAL_TESTNUM * (++testidOffset), "DrvEndRise", gDelays[ch_num].DrvEndRise, drv_stop_raw_lo_limit, drv_stop_raw_hi_limit, U_ns,NULL, dpcSlot, channel);
        l_status &= tester->DLog(DSQCAL_TESTNUM * (++testidOffset), "DrvEndFall", gDelays[ch_num].DrvEndFall, drv_stop_raw_lo_limit, drv_stop_raw_hi_limit, U_ns,NULL, dpcSlot, channel);

    }
    else
    {
        // Keep testid same in case of failure
        testidOffset += 4; // there are 4 dlog calls in above if clause
		sba->WriteDutBusRegister(1,0x00);	// Open the GND relay on the DUT LOAD BOARD
		l_status = FALSE;
    }

	return l_status;
}

BOOL Do_Mux_DRV_Channel ( short ch_num, int dpcSlot, int &testidOffset)
{
    char		Chan_Even[16];
    char		Chan_Odd[16];
    short		reg_read,reg_read1,Pin_Num;
    BOOL		l_status = TRUE;
    BOOL        findEdge = TRUE;
    double	    Chan_Ref_1,Chan_Ref_2;
    int         channel = (ch_num % 16) + 1;

    Pin_Num = (ch_num % 16);
    // ODD and EVEN Pin - Pattern Control, drive pattern vector to grounded Summing Node
    sprintf (Chan_Even,"%d",ch_num+1);						// EVEN Channel
    ddp->SetPatternPinControl( Chan_Even, DDP_DATA_LOW );	// Program Driver LOW
    ddp->SetPatternPinControl( Chan_Even, DDP_DRIVER_ON );
    sprintf (Chan_Odd,"%d",ch_num);						// ODD Channel
    ddp->SetPatternPinControl( Chan_Odd, DDP_DATA_LOW );	// Program Driver LOW
    ddp->SetPatternPinControl( Chan_Odd, DDP_DRIVER_ON );

    // Force Multiplex Bits for both Odd and Even channels
    reg_read = GETPINREG(dpc,dpcSlot,Pin_Num-1,DPC_CHAN_CONTROL);		// ODD
    SETPINREG(dpc,dpcSlot,Pin_Num-1,DPC_CHAN_CONTROL,(reg_read | DPC_CHAN_CONTROL_MULTIPLEX_ENABLE));
    reg_read1 = GETPINREG(dpc,dpcSlot,Pin_Num,DPC_CHAN_CONTROL);			// EVEN
    SETPINREG(dpc,dpcSlot,Pin_Num,DPC_CHAN_CONTROL,(reg_read1 | DPC_CHAN_CONTROL_MULTIPLEX_ENABLE));
    sprintf (Chan_Even,"%d",ch_num+1);				// EVEN Program Driver Voltages to zero
    ddp->GetRef(Chan_Even, DDP_VIH, &Chan_Ref_1 );	// Save existing for future restore
    ddp->GetRef(Chan_Even, DDP_VIL, &Chan_Ref_2 );
    ddp->SetRef ( Chan_Even, DDP_VIH, ZERO_V );
    ddp->SetRef ( Chan_Even, DDP_VIL, ZERO_V );
    sprintf (Chan_Odd,"%d",ch_num);					// Odd Channel Disable by programming

    // start/end time to 5 * T0 period
    ddp->Delays (Chan_Odd, "Tset1",   DDP_DRIVE, (1/MCLOCK_FREQ)*C0_T0_DRIVER_DISABLE,  (1/MCLOCK_FREQ)*C0_T0_DRIVER_DISABLE);
    multiplex = TRUE;

    // Measure
    findEdge = cal_find_edges_Drv( dpcSlot, ch_num, &(gMultplexdDelays[ch_num/2].DrvStartRise), &(gMultplexdDelays[ch_num/2].DrvStartFall), &(gMultplexdDelays[ch_num/2].DrvEndRise), &(gMultplexdDelays[ch_num/2].DrvEndFall));
    tester->DLog(DSQCAL_TESTNUM * (++testidOffset), "DSQ Cal MX", findEdge, TRUE, TRUE, U_NULL, "Finding Drive Edge", dpcSlot, channel);
    if (findEdge == TRUE)
    {
        // Clean Up
        sprintf (Chan_Even,"%d",ch_num+1);				// EVEN Channel
        ddp->SetRef ( Chan_Even, DDP_VIH, Chan_Ref_1 );
        ddp->SetRef ( Chan_Even, DDP_VIL, Chan_Ref_2 );
        multiplex = FALSE;
        ddp->SetUserPinControl( "Allpins", DDP_DATA_LOW );
        ddp->SetUserPinControl( "Allpins", DDP_DRIVER_ON );
        SETPINREG(dpc,dpcSlot,Pin_Num-1,DPC_CHAN_CONTROL,reg_read);
        SETPINREG(dpc,dpcSlot,Pin_Num,DPC_CHAN_CONTROL,reg_read1);
        sprintf (Chan_Odd,"%d",ch_num);						// ODD Channel
        ddp->Delays (Chan_Odd,"Tset1",DDP_DRIVE,0.0,100e-9 );
        WaitmSec(5);

        l_status &= tester->DLog(DSQCAL_TESTNUM * (++testidOffset), "DrvStartRise MX", gMultplexdDelays[ch_num/2].DrvStartRise, drv_start_raw_lo_limit, drv_start_raw_hi_limit, U_ns, NULL, dpcSlot, channel );
        l_status &= tester->DLog(DSQCAL_TESTNUM * (++testidOffset), "DrvStartFall MX", gMultplexdDelays[ch_num/2].DrvStartFall, drv_start_raw_lo_limit, drv_start_raw_hi_limit, U_ns, NULL, dpcSlot, channel);
        l_status &= tester->DLog(DSQCAL_TESTNUM * (++testidOffset), "DrvEndRise MX", gMultplexdDelays[ch_num/2].DrvEndRise, drv_stop_raw_lo_limit, drv_stop_raw_hi_limit, U_ns, NULL, dpcSlot, channel);
        l_status &= tester->DLog(DSQCAL_TESTNUM * (++testidOffset), "DrvEndFall MX", gMultplexdDelays[ch_num/2].DrvEndFall, drv_stop_raw_lo_limit, drv_stop_raw_hi_limit, U_ns, NULL, dpcSlot, channel);

    }
    else
    {
        // Keep testid same in case of failure
        testidOffset += 4; // there are 4 dlog calls in above if clause
        sba->WriteDutBusRegister(1,0x00);	// Open the GND relay on the DUT LOAD BOARD
		l_status = FALSE;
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
  DpcPinReg			regS = DPC_DRV_START_RISING_CNT_DELAY;
  DpcPinReg			regE = DPC_DRV_END_RISING_CNT_DELAY;

	ddp->TsetNameToNumber (TsetName, &TsetNumber);
	Mclk_Period = 1e9/MCLOCK_FREQ;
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
		case DDP_HIZ:
		case DDP_TERMINATE:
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
		case DDP_HIZ:
		case DDP_TERMINATE:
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
  UINT				chanNum,dpcslot;
  double			Mclk_Period = 0.0;
  double			startTimeVal = 0.0, stopTimeVal = 0.0;
  double			startTimeValF = 0.0, stopTimeValF = 0.0;
  DDP_TIMING_BITS	timingBits;
  DpcPinReg			regS, regE;

	ddp->TsetNameToNumber (TsetName, &TsetNumber);
	Mclk_Period = 1e9/MCLOCK_FREQ;
	regS = DPC_DRV_START_RISING_CNT_DELAY;
	regE = DPC_DRV_END_RISING_CNT_DELAY;
	for (chanNum = 0; chanNum < (8 * g_cageDpcCount); chanNum++) {
		dpcslot = DPCSlotNum[chanNum/16];
		//dpc->GetDpcBoard(dpcslot)->Dpin(DPCSlotNum[chanNum/16])->SetMultiplexStatus(TRUE);
		switch (EdgeType) {
			case DDP_DRIVE:
				startTimeVal = StartTime + gMultplexACCalFactors[chanNum].DrvStartRise;
				stopTimeVal = EndTime + gMultplexACCalFactors[chanNum].DrvEndRise;
				startTimeValF = StartTime + gMultplexACCalFactors[chanNum].DrvStartFall;
				stopTimeValF = EndTime + gMultplexACCalFactors[chanNum].DrvEndFall;
				break;
			case DDP_COMPARE:
			case DDP_HIZ:
			case DDP_TERMINATE:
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

