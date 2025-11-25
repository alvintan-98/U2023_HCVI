/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

// =========================================================================
// New/Empty test program file.
// 
// Use this file as the starting point for creating Device Test program.
// ========================================================================= 

#include "stdafx.h"
#include "TestExecApi.h"
#include "AC_Brd_Verification.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

#include "TDS510A.h"
#include "DSQCalExtern.h"
#include <sys/timeb.h>

// GLOBLAs
// TestScape
DWORD procId;			// needed to connect to the plotter
// Program
char	*gTsetNames[16] = { "Tset1", "Tset2", "Tset3", "Tset4",
							"Tset5", "Tset6", "Tset7", "Tset8",
							"Tset9", "Tset10", "Tset11", "Tset12",
							"Tset13", "Tset14", "Tset15", "Tset16" };
int 			DPCSlotNum[ACTUAL_TESTHEAD_SLOTS];	//!!!!
int				dlogNumber;
int				g_passFlag = 1;
DpcSys			*pDPC[ACTUAL_TESTHEAD_SLOTS];
all_delays		gDelays[MAX_CHAN];
all_edge_rates	gRates[MAX_CHAN];
edge_skew		edges;
BOOL			multiplex = FALSE;
StiDpcBoard*		dpcBoard;

// FUNCTIONs
BOOL AC_Brd_Verification ();

// Local Utilities
void dd_init (void);
void delay_func_setup (void);
void level_func_setup (void);
int cal_find_edges_Cmp2( int chan_0base, double *delay_start_rise, double *delay_start_fall, double *delay_end_rise, double *delay_end_fall, BOOL Measure_Cmp_End_Edges );
BOOL edge_find( const double cmp_thresh, const int chan_0base,
				const DDP_REF reference, const DDP_FORMAT format, const double search_start_location,
				const char *edge_type, const char *pattern, double *found_edge );
BOOL Run_Burst(const char *burst_pattern, double start_edge, double stop_edge, const char *Edge, int chan_0base, bool use_Cmp_Cal_Factors);
BOOL edge_interpolation(int data_range, double *Num_Fails_Array, int *hw_count_array, int *hw_vernier_array, double *interpolated_edge);
void Init_AC_Cal (void);
double Slot_AC_Drv_Skew (int channel);
double System_AC_Drv_Skew (void);
double Slot_AC_Cmp_Skew (int channel);
double System_AC_Cmp_Skew (void);
int Move_Channel_Probe (PROBE_SIGNAL Scope_Channel, int Channel);
int DPCThermtest (int slot, int dlogNumber);
void Align_To_Channel1(void);
void Summary_Math(void);
void DataLog_The_Results(void);
void Correct_Drv_Measurements(int i, int intSlot, int intPin);
void Correct_Cmp_Measurements(int i, int intSlot, int intPin);
void plot_edge(int chan_0base, int index, double *Num_Fails_Array, unsigned short *Time_Array);

extern "C" TESTAPP_API void InitializeSystem(StiDeviceTestObject* testExecutive)
{   // Executed once when this Program is loaded.
    testExec = testExecutive;   // Do not remove this line.
	procId = GetCurrentProcessId();		// needed to connect to the plotter
    tester = new StiTesterApi(*testExec, *sba); // API
	ddp->Init ();
}

extern "C" TESTAPP_API void RunTest() 
{   // Main Test Program Start 
    AC_Brd_Verification ();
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

BOOL AC_Brd_Verification ()
{
  char			buff[128],test_name_buff[128],slot_num_buff[32];
  short 		i,j,intSlot,intPin;
  int			slot;
  int			intAddrGPIB = INTADDRGPIB;
  int			intStatus = 0,timeout;
  int			dpcCount;
  double		dblVil = 0.0;
  double		dblVih = 2.4;
  //JCG
  double		dblMeasDelay;
  SCOPE_MEASURE Measure = INIT_TDS510A;
  PROBE_SIGNAL  Signal = Channel_1;
  char			EdgeDir[10] = "STARTRISE";
  double		AC_Drv_Skew;
  double		AC_Cmp_Skew;
  StiFlashHeader dutHeader;
  const char *	serial_number;
  const char *	part_number;
  const char *	version_number;
  const char *	board_revision;
  StiFlashHeader eeprom;
  int			bursting;
  char strCommand[256];
  char strChannel[50];
  double offset = 0;
  double mean;
  double cmp_thresh;
  StiDpcBoard*		dpcBoard;
  FILE * stream;
  int				unit, pin;

	slot = SLOT_11;
	Measure = INIT_TDS510A;		// Initialize Digital Scope
	intStatus = Tds510a(intAddrGPIB, Measure, dblVil, dblVih, DBLTIMEBASE, &dblMeasDelay, EdgeDir);
	if (intStatus != 0) return FALSE;

	WaitmSec( 5000 );
	Init_AC_Cal();
	dlogNumber = 100;
	tester->DLog (dlogNumber, "AC_Brd_Verification", INVALID_FLOAT, U_NULL, "STARTED");
	sprintf (buff,AC_BRD_VERIFICATION_VERSION_NUMBER);
	tester->DLog(AUTONUM,"AC Brd Verification Rev.#",buff);
	for (i = 0;i < ACTUAL_TESTHEAD_SLOTS;i++) {
		DPCSlotNum[i] = 0;
		pDPC[i] = NULL;
	}
	// Reset DSQ and Program Master Clock
	ddp->Reset(DDP_DSQ_BOARD);
	ddp->MasterClock( DDP_INTERNAL_CLOCK, MCLOCK_FREQ );
	SETDSQREG( dsq, slot, DSQ_SBI_CSR, 0x4 );	// Enable T0, A0, & A1 clocks at DUT site

	// Get pin card slots and map pins
	if (dpc_count == 0) {
		sprintf (buff, "NO DPC Detected in the system, ABORTING");
		TraceMessage (buff, MESSAGE_TYPE_FATAL);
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
					sprintf (buff,"DPC S/N: %s",eeprom.GetSerialNumber());
					tester->DLog(0,"DPC Calibration",buff);
				}
				else {
					sprintf (buff,"Can't read DPC S/N Slot %d",DPCSlotNum[dpcCount]);
					tester->DLog (0,"DSQ Calibration",buff);
				}
			}
			pDPC[dpcCount] = dpc_cards[dpcCount];
			dpcCount++;
		}
	}
	for (i = 0; i < dpc_count; i++) {
	  intSlot = DPCSlotNum[i];
 	  sprintf (slot_num_buff, "DPC in SLOT %d", intSlot);
	  // Identify board part serial number, part number. version, and revision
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
			ddp->DutPin(1, (DPCSlotNum[i]),j, &pin);
                                        if ( pin > 0 )
                                                ddp->UnMapDutPin(1, pin);


			// Mapped (Virtual) Pin, Slot Number, Physical Pin
			ddp->MapDUTPin( ((i * 16) + j) , (DPCSlotNum[i]), j );
		}
	}
	GetFilePath(CALAC_PATTERN_NAME,buff);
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
    // Check for DUT LOAD Board(Logic Analyzer)
	sba->ReadEEPromHeader  (0,dutHeader,INV_EEPROM_DUT_MAIN);
	// If DUT LOAD Board not detected ask
	if (strcmp("974-0220",dutHeader.GetPartNumber()) != 0) {
		intStatus = tester->PromptBox("Logic Analyzer Board(974-0220) Not Found, CONTINUE-YES, ABORT-NO",PB_YESNO);
		if (intStatus != PBR_YES)
			return FALSE;
	}
//***********************************************************************************************************

	//Test use of AC Cal factors to deskew DPC
/*
  StiDsqBoard& dsqBoard = (StiDsqBoard&) *dsq->GetBoard(slot);

	dsqBoard.SetCalibrated(NOT_RUN);

    dd_init();		// Set up the levels, delays and formats
	ddp->ClearRelays();
	ddp->PinRelayState( "6", DDP_DRIVE_SENSE );
	ddp->PinRelayState( "14", DDP_DRIVE_SENSE );
	ddp->SetUserPinControl( "Allpins", DDP_LOAD_OFF );
	ddp->Format (ALLPINS, DDP_CLKE); 	// set return to zero format
	WaitmSec(10);
	ddp->BurstEnableAt( "Loop_DriveAll" );
//	tester->PromptBox("UnCalibrated, Continue ?", PB_OK);
	ddp->PinRelayState( "Allpins", DDP_DRIVE_SENSE );
    ddp->ForceIdle();
*/

/*
	dsqBoard.SetCalibrated(CCV_PASSED);
	
    dd_init();		// Set up the levels, delays and formats
    ddp->ClearRelays();
	ddp->PinRelayState( "6", DDP_DRIVE_SENSE );
	ddp->PinRelayState( "14", DDP_DRIVE_SENSE );
	ddp->SetUserPinControl( "Allpins", DDP_LOAD_OFF );
	ddp->Format (ALLPINS, DDP_CLKE); 	// set return to zero format
	WaitmSec(10);
	ddp->BurstEnableAt( "Loop_DriveAll" );
//	tester->PromptBox("Calibrated, Continue ?", PB_OK);
//	ddp->PinRelayState( "Allpins", DDP_DRIVE_SENSE );
    ddp->ForceIdle();
    ddp->ForceIdle();
	return FALSE;

*/
//***********************************************************************************************************

	StiDsqBoard& dsqBoard = (StiDsqBoard&) *dsq->GetBoard(slot);
	if (tester->GetModeVarBool (APPLY_AC_CAL_FACTORS)) {
		sprintf (buff, "APPLY_AC_CAL_FACTORS ON");
		dsqBoard.SetCalibrated(CCV_PASSED);
	}
	else {
		sprintf (buff, "APPLY_AC_CAL_FACTORS OFF");
		dsqBoard.SetCalibrated(CCV_NOT_RUN);
	}
	tester->DLog(AUTONUM, "AC Brd Verification",buff);
	
 	if (tester->GetModeVarBool (APPLY_LOGIC_ANALYZER_OFFSETS))
		sprintf (buff, "APPLY_LOGIC_ANALYZER_OFFSETS ON");
	else
		sprintf (buff, "APPLY_LOGIC_ANALYZER_OFFSETS OFF");
	tester->DLog(AUTONUM, "AC Brd Verification",buff);

	//Externally measure and calculate the AC Drive Skew
    dd_init();		// Set up the levels, delays and formats
    ddp->ClearRelays();
	ddp->SetUserPinControl( "Allpins", DDP_LOAD_OFF );
	//JCG

/*

		int index, foundHigh, foundLow;
		unsigned short cmpHigh[100];
		unsigned short cmpLow[100];
		double voltPosPECL, voltNegPECL;

		stream = fopen("diff_offset.txt","w");
		fprintf (stream, "\t%s\t\t\t%s\t\n\n", "ref", "V_diff");

		ovi->BoardInit(2);
		ddp->ClearRelays(); 
		ovi->SetVoltage (2, 1, 0.0, 50*1e-6, -50*1e-6, OVI_RANGE_50UA );
		ovi->SetVoltage (2, 2, 0.0, 50*1e-6, -50*1e-6, OVI_RANGE_50UA );
		ovi->ConnectAnalogBus(2,1,VI_RELAY_CLOSE,VI_RELAY_FORCE);
		ovi->ConnectAnalogBus(2,2,VI_RELAY_CLOSE,VI_RELAY_FORCE);

		ovi->GateOn(2, 1); // Analog 1 - negative PECL
		ovi->GateOn(2, 2); // Analog 3 - positive PECL

//		voltNegPECL = 2.146;
//		for (voltNegPECL = 1.306;voltNegPECL < 2.40;voltNegPECL += 0.01) {
		for (voltNegPECL = 0.006;voltNegPECL < 2.40;voltNegPECL += 0.01) {
			WaitmSec(100);
			tester->DLog (AUTONUM, "voltPosPECL 1.94 -> 2.34V(0.01 incr.), voltNegPECL = ", (voltNegPECL - 0.006), 0.0, 3.0, U_V, "");
			ovi->SetVoltage (2, 1, voltNegPECL, 50*1e-6, -50*1e-6, OVI_RANGE_50UA ); // negative PECL
			for (index = 0;index < 100;index++) {
				cmpHigh[index] = 0;
				cmpLow[index] = 0;
			}
			index = 0;
			foundLow = 0;
			foundHigh = 0;
			for (voltPosPECL = 0.006;voltPosPECL < 5.0;voltPosPECL += 0.01) {
				ovi->SetVoltage (2, 2, voltPosPECL, 50*1e-6, -50*1e-6, OVI_RANGE_50UA ); // positive PECL
				WaitmSec(100);
				ddp->GetCompHigh("2",&(cmpHigh[index]));
				ddp->GetCompLow("2",&(cmpLow[index]));
				if ((cmpHigh[index] == 1)  && (foundHigh == 0)) {
					foundHigh = 1;
					g_passFlag &= tester->DLog (AUTONUM, "CmpHigh = 0->1 @ V_diff", (voltPosPECL - voltNegPECL), -1.0, 1.0, U_V, "");
					fprintf (stream, "%16.10lf\t%16.10lf\n", (voltNegPECL - 0.006), (voltPosPECL - voltNegPECL));
				}
				if ((cmpLow[index] == 1)  && (foundLow == 0)) {
					foundLow = 1;
					g_passFlag &= tester->DLog (AUTONUM, "CmpLow = 0->1 @ V_diff", (voltPosPECL - voltNegPECL), -1.0, 1.0, U_V, "");
				}
				if ((cmpHigh[index] == 1) && (cmpLow[index] == 1))
					break;
				index++;
			}
		}

		for (index = 0;index < 100;index++) {
			cmpHigh[index] = 1;
			cmpLow[index] = 1;
		}
		index = 0;
		foundLow = 0;
		foundHigh = 0;
		voltNegPECL = 2.146;
		tester->DLog (AUTONUM, "voltPosPECL 2.34 -> 1.94V(0.01 decr.), voltNegPECL = 2.14V", INVALID_FLOAT, U_NULL, "");
		ovi->SetVoltage (2, 1, voltNegPECL, 50*1e-6, -50*1e-6, OVI_RANGE_50UA ); // negative PECL
		for (voltPosPECL = 2.346;voltPosPECL > 1.94;voltPosPECL -= 0.01) {
			ovi->SetVoltage (2, 2, voltPosPECL, 50*1e-6, -50*1e-6, OVI_RANGE_50UA ); // positive PECL
			WaitmSec(100);
			ddp->GetCompHigh("2",&(cmpHigh[index]));
			ddp->GetCompLow("2",&(cmpLow[index]));
			if ((cmpHigh[index] == 0)  && (foundHigh == 0)) {
				foundHigh = 1;
				g_passFlag &= tester->DLog (AUTONUM, "CmpHigh = 1->0 @ V_diff", (voltPosPECL - voltNegPECL), -1.0, 1.0, U_V, "");
			}
			if ((cmpLow[index] == 0)  && (foundLow == 0)) {
				foundLow = 1;
				g_passFlag &= tester->DLog (AUTONUM, "CmpLow = 1->0 @ V_diff", (voltPosPECL - voltNegPECL), -1.0, 1.0, U_V, "");
			}
			if ((cmpHigh[index] == 0) && (cmpLow[index] == 0))
				break;
			index++;
		}

		for (index = 0;index < 100;index++) {
			cmpHigh[index] = 1;
			cmpLow[index] = 1;
		}
		index = 0;
		foundLow = 0;
		foundHigh = 0;
		voltPosPECL = 2.146;
		tester->DLog (AUTONUM, "voltNegPECL 1.94 -> 2.34V(0.01 incr.), voltPosPECL = 2.14V", INVALID_FLOAT, U_NULL, "");
		ovi->SetVoltage (2, 2, voltPosPECL, 50*1e-6, -50*1e-6, OVI_RANGE_50UA ); // positive PECL
		for (voltNegPECL = 1.946;voltNegPECL < 2.35;voltNegPECL += 0.01) {
			ovi->SetVoltage (2, 1, voltNegPECL, 50*1e-6, -50*1e-6, OVI_RANGE_50UA ); // negative PECL
			WaitmSec(100);
			ddp->GetCompHigh("2",&(cmpHigh[index]));
			ddp->GetCompLow("2",&(cmpLow[index]));
			if ((cmpHigh[index] == 0)  && (foundHigh == 0)) {
				foundHigh = 1;
				g_passFlag &= tester->DLog (AUTONUM, "CmpHigh = 1->0 @ V_diff", (voltNegPECL - voltPosPECL), -1.0, 1.0, U_V, "");
			}
			if ((cmpLow[index] == 0)  && (foundLow == 0)) {
				foundLow = 1;
				g_passFlag &= tester->DLog (AUTONUM, "CmpLow = 1->0 @ V_diff", (voltNegPECL - voltPosPECL), -1.0, 1.0, U_V, "");
			}
			if ((cmpHigh[index] == 0) && (cmpLow[index] == 0))
				break;
			index++;
		}

		for (index = 0;index < 100;index++) {
			cmpHigh[index] = 0;
			cmpLow[index] = 0;
		}
		index = 0;
		foundLow = 0;
		foundHigh = 0;
		voltPosPECL = 2.146;
		tester->DLog (AUTONUM, "voltNegPECL 2.34 -> 1.94V(0.01 decr.), voltPosPECL = 2.14V", INVALID_FLOAT, U_NULL, "");
		ovi->SetVoltage (2, 2, voltPosPECL, 50*1e-6, -50*1e-6, OVI_RANGE_50UA ); // positive PECL
		for (voltNegPECL = 2.346;voltNegPECL > 1.94;voltNegPECL -= 0.01) {
			ovi->SetVoltage (2, 1, voltNegPECL, 50*1e-6, -50*1e-6, OVI_RANGE_50UA ); // negative PECL
			WaitmSec(100);
			ddp->GetCompHigh("2",&(cmpHigh[index]));
			ddp->GetCompLow("2",&(cmpLow[index]));
			if ((cmpHigh[index] == 1)  && (foundHigh == 0)) {
				foundHigh = 1;
				g_passFlag &= tester->DLog (AUTONUM, "CmpHigh = 0->1 @ V_diff", (voltNegPECL - voltPosPECL), -1.0, 1.0, U_V, "");
			}
			if ((cmpLow[index] == 1)  && (foundLow == 0)) {
				foundLow = 1;
				g_passFlag &= tester->DLog (AUTONUM, "CmpLow = 0->1 @ V_diff", (voltNegPECL - voltPosPECL), -1.0, 1.0, U_V, "");
			}
			if ((cmpHigh[index] == 1) && (cmpLow[index] == 1))
				break;
			index++;
		}

		ovi->GateOff(2,1);
		ovi->GateOff(2,2);

		ovi->SetVoltage (2, 1, 0.0, 50*1e-6, -50*1e-6, OVI_RANGE_50UA );
		ovi->SetVoltage (2, 2, 0.0, 50*1e-6, -50*1e-6, OVI_RANGE_50UA );
		ovi->ConnectAnalogBus(2,1,VI_RELAY_OPEN,VI_RELAY_FORCE);
		ovi->ConnectAnalogBus(2,2,VI_RELAY_OPEN,VI_RELAY_FORCE);

		fclose(stream);

*/

//goto compare;
	Measure = CONFIG_DELAY;

	//JCG
		intStatus = Tds510a(intAddrGPIB, Measure, dblVil, dblVih, DBLTIMEBASE, &dblMeasDelay, EdgeDir);
		if (intStatus != 0) return FALSE;
	WaitmSec( 10 );
/*	
//********************************************************************
	//For Test only
	ddp->Format (ALLPINS, DDP_CLKEC); 	// set CLKE format
	ddp->BurstEnableAt( "Loop_DriveAll" );

	ddp->PinRelayState( "9", DDP_DRIVE_SENSE );
	ddp->PinRelayState( "25", DDP_DRIVE_SENSE );
	
    ddp->ClearRelays();
	ddp->ForceIdle();
//********************************************************************
*/	
	Measure = MEAS_DELAY;
	intStatus = Move_Channel_Probe (Channel_1, 0);
	if (intStatus == PBR_CANCEL)
		return FALSE;
	dlogNumber = 200;
	sprintf (buff,"Error  2 nS");
	tester->DLog (dlogNumber, "Starting to Measure DRV Edges relative to T0 Clk",buff);
	for (i = 0; i < (16*dpc_count); i++) {

	  ddp->ClearRelays();
  	  intStatus = Move_Channel_Probe (Channel_2, i);
	  if (intStatus == PBR_CANCEL)
		  return FALSE;
  	  sprintf(strChannel,"%u",i+1);
			ddp->PinRelayState( "Allpins", DDP_DRIVE_SENSE );
			ddp->SetUserPinControl( "Allpins", DDP_DATA_LOW );
			ddp->SetUserPinControl( "Allpins", DDP_DRIVER_ON );
			ddp->SetUserPinControl( "Allpins", DDP_LOAD_OFF );
//    	    ddp->PinRelayState( strChannel, DDP_DRIVE_SENSE );
			ddp->SetPatternPinControl( strChannel, DDP_DATA_LOW );
			ddp->SetPatternPinControl( strChannel, DDP_DRIVER_ON );
  	  ddp->Format (ALLPINS, DDP_CLKE); 	// set CLKE format
	  WaitmSec(10);
	  ddp->BurstEnableAt( "Loop_DriveAll" );
	  bursting = ddp->BurstInProgress();
	  timeout = 0;
	  while( (!bursting) && (timeout < 10001)) {
	    bursting = ddp->BurstInProgress();
		timeout++;
	  }
	  if (timeout > 10000) {
		  strcpy(strCommand, "TimeOut -> Burst did not start. Exiting");
		  tester->PromptBox(strCommand, PB_OK);
		  intStatus = intBurstTimeOutErr;
		  if (intStatus != 0) return FALSE;
	  }
STARTRISE:
	  strcpy(EdgeDir, "STARTRISE");
break;
	  intStatus = Tds510a(intAddrGPIB, Measure, dblVil, dblVih, DBLTIMEBASE, &(gDelays[i].DrvStartRise),EdgeDir);
	  if (intStatus != 0) {
		  if (intStatus == intAcquireErr) {
			  ddp->ForceIdle();
  			  return FALSE;
		  }
		  if (intStatus == intNoSigDetect) {
			strcpy(strCommand, "No Signal was detected. Check both probe's connections, and try again(YES), continue(NO), or exit(CANCEL).");
		    intStatus = tester->PromptBox(strCommand, PB_YESNOCANCEL);
			if (intStatus == PBR_YES) {
				intStatus = Move_Channel_Probe (Channel_1, 0);
				if (intStatus == PBR_CANCEL) return FALSE;
				intStatus = Move_Channel_Probe (Channel_2, i);
				if (intStatus == PBR_CANCEL) return FALSE;
				goto STARTRISE;
			}
			if (intStatus == PBR_NO) {
				gDelays[i].DrvStartRise = CAL_ERROR_VAL;				
				tester->PromptBox("The DrvStartRise edge's data will be set to -0.001.", PB_OK);
			}
			if (intStatus == PBR_CANCEL) {
			  ddp->ForceIdle();
  			  return FALSE;
			}
		  }
	  }
ENDFALL:
	  strcpy(EdgeDir, "ENDFALL");
	  intStatus = Tds510a(intAddrGPIB, Measure, dblVil, dblVih, DBLTIMEBASE, &(gDelays[i].DrvEndFall),EdgeDir);
	  if (intStatus != 0) {
		  if (intStatus == intAcquireErr) {
			  ddp->ForceIdle();
  			  return FALSE;
		  }
		  if (intStatus == intNoSigDetect) {
			strcpy(strCommand, "No Signal was detected. Check both probe's connections, and try again(YES), continue(NO), or exit(CANCEL).");
		    intStatus = tester->PromptBox(strCommand, PB_YESNOCANCEL);
			if (intStatus == PBR_YES) {
				intStatus = Move_Channel_Probe (Channel_1, 0);
				if (intStatus == PBR_CANCEL) return FALSE;
				intStatus = Move_Channel_Probe (Channel_2, i);
				if (intStatus == PBR_CANCEL) return FALSE;
				goto ENDFALL;
			}
			if (intStatus == PBR_NO) {
				gDelays[i].DrvEndFall = CAL_ERROR_VAL;				
				tester->PromptBox("The DrvEndFall edge's data will be set to -0.001.", PB_OK);
			}
			if (intStatus == PBR_CANCEL) {
			  ddp->ForceIdle();
  			  return FALSE;
			}
		  }
	  }
      ddp->ForceIdle();
	  bursting = ddp->BurstInProgress();
	  timeout = 0;
	  while( (bursting) && (timeout < 10001)) {
	    bursting = ddp->BurstInProgress();
		timeout++;
	  }
	  if (timeout > 10000) {
		  strcpy(strCommand, "TimeOut -> Burst did not stop. Exiting");
		  tester->PromptBox(strCommand, PB_OK);
		  intStatus = intBurstTimeOutErr;
		  if (intStatus != 0) return FALSE;
	  }
	  ddp->Format (ALLPINS, DDP_CLKEC); 	// set CLKEC format
	  ddp->BurstEnableAt( "Loop_DriveAll" );
	  bursting = ddp->BurstInProgress();
	  timeout = 0;
	  while( (!bursting) && (timeout < 10001)) {
	    bursting = ddp->BurstInProgress();
		timeout++;
	  }
	  if (timeout > 10000) {
		  strcpy(strCommand, "TimeOut -> Burst did not start. Exiting");
		  tester->PromptBox(strCommand, PB_OK);
		  intStatus = intBurstTimeOutErr;
		  if (intStatus != 0) return FALSE;
	  }
ENDRISE:
	  strcpy(EdgeDir, "ENDRISE");
	  intStatus = Tds510a(intAddrGPIB, Measure, dblVil, dblVih, DBLTIMEBASE, &(gDelays[i].DrvEndRise),EdgeDir);
	  if (intStatus != 0) {
		  if (intStatus == intAcquireErr) {
			  ddp->ForceIdle();
  			  return FALSE;
			}
		  if (intStatus == intNoSigDetect) {
			strcpy(strCommand, "No Signal was detected. Check both probe's connections, and try again(YES), continue(NO), or exit(CANCEL).");
		    intStatus = tester->PromptBox(strCommand, PB_YESNOCANCEL);
			if (intStatus == PBR_YES) {
				intStatus = Move_Channel_Probe (Channel_1, 0);
				if (intStatus == PBR_CANCEL) return FALSE;
				intStatus = Move_Channel_Probe (Channel_2, i);
				if (intStatus == PBR_CANCEL) return FALSE;
				goto ENDRISE;
			}
			if (intStatus == PBR_NO) {
				gDelays[i].DrvEndRise = CAL_ERROR_VAL;				
				tester->PromptBox("The DrvEndRise edge's data will be set to -0.001.", PB_OK);
			}
			if (intStatus == PBR_CANCEL) {
			  ddp->ForceIdle();
  			  return FALSE;
			}
		  }
	  }
STARTFALL:
	  strcpy(EdgeDir, "STARTFALL");
	  intStatus = Tds510a(intAddrGPIB, Measure, dblVil, dblVih, DBLTIMEBASE, &(gDelays[i].DrvStartFall),EdgeDir);
	  if (intStatus != 0) {
		  if (intStatus == intAcquireErr) {
			  ddp->ForceIdle();
  			  return FALSE;
			}
		  if (intStatus == intNoSigDetect) {
			strcpy(strCommand, "No Signal was detected. Check both probe's connections, and try again(YES), continue(NO), or exit(CANCEL).");
		    intStatus = tester->PromptBox(strCommand, PB_YESNOCANCEL);
			if (intStatus == PBR_YES) {
				intStatus = Move_Channel_Probe (Channel_1, 0);
				if (intStatus == PBR_CANCEL) return FALSE;
				intStatus = Move_Channel_Probe (Channel_2, i);
				if (intStatus == PBR_CANCEL) return FALSE;
				goto STARTFALL;
			}
			if (intStatus == PBR_NO) {
				gDelays[i].DrvStartFall = CAL_ERROR_VAL;				
				tester->PromptBox("The DrvStartFall edge's data will be set to -0.001.", PB_OK);
			}
			if (intStatus == PBR_CANCEL) {
			  ddp->ForceIdle();
  			  return FALSE;
			}
		  }
	  }
	  ddp->ForceIdle();
	  bursting = ddp->BurstInProgress();
	  timeout = 0;
	  while( (bursting) && (timeout < 10001)) {
	    bursting = ddp->BurstInProgress();
		timeout++;
	  }
	  if (timeout > 10000) {
		  strcpy(strCommand, "TimeOut -> Burst did not stop. Exiting");
		  tester->PromptBox(strCommand, PB_OK);
		  intStatus = intBurstTimeOutErr;
		  if (intStatus != 0) return FALSE;
	  }
	  intSlot = i / 16;
	  intSlot = DPCSlotNum[intSlot];
	  sprintf(buff,"%u",intSlot);
	  strcpy(strCommand, "Slot ");
	  strcat(strCommand, buff);
	  strcat(strCommand, ", Channel ");
	  intPin = (i % 16) + 1;
	  sprintf(buff,"%u",intPin);
	  strcat (strCommand, buff);

	  if (tester->GetModeVarBool (APPLY_LOGIC_ANALYZER_OFFSETS)) {
		if ((intSlot == 9) || (intSlot == 10) || (intSlot == 12) || (intSlot == 13) || (intSlot == 20))
			Correct_Drv_Measurements(i, intSlot, intPin);
	  }

	  g_passFlag &= tester->DLog (AUTONUM, "DrvStartRise", gDelays[i].DrvStartRise, 10e-9, 30e-9, U_ns, strCommand);
	  g_passFlag &= tester->DLog (AUTONUM, "DrvStartFall", gDelays[i].DrvStartFall, 10e-9, 30e-9, U_ns, strCommand);
	  g_passFlag &= tester->DLog (AUTONUM, "DrvEndRise", gDelays[i].DrvEndRise, 10e-9, 30e-9, U_ns, strCommand);
	  g_passFlag &= tester->DLog (AUTONUM, "DrvEndFall", gDelays[i].DrvEndFall, 10e-9, 30e-9, U_ns, strCommand);

	  intSlot = i / 16;
	  if (i == ((intSlot+1)*16 - 1)) {
	  	mean = 0;
		for (j = intSlot*16; j < (intSlot+1)*16; j++) {
		mean = mean + gDelays[j].DrvStartRise;
		mean = mean + gDelays[j].DrvStartFall;
		mean = mean + gDelays[j].DrvEndRise;
		mean = mean + gDelays[j].DrvEndFall;
		}
		mean = mean / 64;
		g_passFlag &= tester->DLog (AUTONUM, "Per Slot Mean Drive Edge", mean, 10e-9, 30e-9, U_ns, "");
		AC_Drv_Skew = Slot_AC_Drv_Skew(i);
		g_passFlag &= tester->DLog (AUTONUM, "Per Slot AC Drive Skew", AC_Drv_Skew, 0e-9, 2e-9, U_ns, "");
	  }
	}
	strcpy(strCommand, "Disconnect the TDS510A Scope's probes from the DUT load board");
	tester->PromptBox(strCommand, PB_OK);
    ddp->ClearRelays();
	AC_Drv_Skew = System_AC_Drv_Skew();
	g_passFlag &= tester->DLog (AUTONUM, "System AC Drive Skew", AC_Drv_Skew, 0e-9, 2e-9, U_ns, "+/- 1nS range");


//compare:
	ddp->ForceIdle();
	stream = fopen("num_fails.txt","w");
	fprintf (stream, "%s\t\t%s\t\t%s\n\n", "index", "num_fails", "time");

/*
//************************************************************************************
	// PV vs. Cal Test
	int slot_num;
	for (i = 0; i < (16 * dpc_count);) {
			slot_num = DPCSlotNum[i/16];
			for (j=0;j<16;j++) {
				dpc->SetPinDelay(slot_num, j, DDP_COMPARE_START, 0.0);
				dpc->SetPinDelay(slot_num, j, DDP_COMPARE_END, 0.0);
				i++;
			}
		}
	// PV vs. Cal Test
//************************************************************************************
*/

//	SETDSQREG( dsq, 11, DSQ_SBI_CSR, 0x4 );	// Enable T0, A0, & A1 clocks at DUT site
	
//	ddp->A0Clock(10);
//	ddp->A1Clock(10);
			ddp->ClearRelays();
			ddp->PinRelayState( "Allpins", DDP_DRIVE_SENSE );	 // to the Super Node
			// DEBUG
//			ddp->PrintChannelMap ( "Allpins", DDP_DUMP_RELAY);
			// DEBUG
			ddp->SetPatternPinControl( "Allpins", DDP_DATA_LOW );
			ddp->SetPatternPinControl( "Allpins", DDP_DRIVER_ON );
			ddp->SetUserPinControl( "Allpins", DDP_LOAD_OFF );
			sba->WriteDutBusRegister(1,0x00);	// Open the GND relay on the DUT LOAD BOARD
			WaitmSec( 10 );
//double drv_edge;
//for ( drv_edge = 0.0*1e-9; drv_edge < ((17*(16.0 / 76)) * 1e-9); drv_edge += ((1*(16.0 / 76)) * 1e-9) )
//{	
//  ddp->Delays (ALLPINS, TSET1, DDP_DRIVE, drv_edge, DBLENDEDGE, true);
			//************** COMPARATOR START & END EDGES **********************
			//ddp->PrintRunTimeStatus();
//			ddp->PrintDpcSlot(18, DDP_DUMP_ALL);
			cmp_thresh = 1.08;
//			for (i = 0; i < 4; i++) {
			for (i = 0; i < (16 * dpc_count); i++) {
//				fprintf (stream, "\t\t\t\t\t\t%s\t%2d\n\n", "Channel", i);
				sprintf (buff,"%d",i+1);
				ddp->SetUserPinControl( buff, DDP_DATA_LOW );		// Channel Under Test
				ddp->SetUserPinControl( buff, DDP_DRIVER_ON );
				WaitmSec( 10 );
				if (!cal_find_edges_Cmp2( i, &(gDelays[i].CmpStartRise), &(gDelays[i].CmpStartFall), &(gDelays[i].CmpEndRise), &(gDelays[i].CmpEndFall), TRUE) ||
					(g_passFlag == 0)) {
					tester->SetFailed ();
					g_passFlag = 0;
					sprintf (buff,"Slot %d",slot);
					tester->DLog (AUTONUM, "DSQ CMP Edge",buff);
					return FALSE;
				}
				sprintf(buff,"Slot %u, Pin %u",DPCSlotNum[i / 16], (i % 16) + 1);
				g_passFlag &= tester->DLog (AUTONUM, "CmpStartRise", gDelays[i].CmpStartRise, -25.0 * 1e-9, 30.0 * 1e-9, U_ns, buff);
				g_passFlag &= tester->DLog (AUTONUM, "CmpStartFall", gDelays[i].CmpStartFall, -25.0 * 1e-9, 30.0 * 1e-9, U_ns, buff);
				g_passFlag &= tester->DLog (AUTONUM, "CmpEndRise", gDelays[i].CmpEndRise, -25.0 * 1e-9, 30.0 * 1e-9, U_ns, buff);
				g_passFlag &= tester->DLog (AUTONUM, "CmpEndFall", gDelays[i].CmpEndFall, -25.0 * 1e-9, 30.0 * 1e-9, U_ns, buff);
				sprintf (buff,"%d",i+1);
				ddp->SetPatternPinControl( buff, DDP_DATA_LOW );	 // cleanup
				ddp->SetPatternPinControl( buff, DDP_DRIVER_ON );	// Release CUT to Pattern Control
				WaitmSec(5);
			}
//			}
//			for (i = 0; i < 4; i++)
//			for (i = 0; i < (16 * dpc_count); i++)
//				fprintf (stream, "%s\t\t%2d\t%16.10lf\n", "CmpStartFall ", i , (gDelays[i].CmpStartFall * 1e9));
//			for (i = 0; i < 4; i++)
//			for (i = 0; i < (16 * dpc_count); i++)
//				fprintf (stream, "%s\t\t%2d\t%16.10lf\n", "CmpEndRise ", i , (gDelays[i].CmpEndRise * 1e9));
//			for (i = 0; i < 4; i++)
//			for (i = 0; i < (16 * dpc_count); i++)
//				fprintf (stream, "%s\t\t%2d\t%16.10lf\n", "CmpStartRise ", i , (gDelays[i].CmpStartRise * 1e9));
//			for (i = 0; i < 4; i++)
//			for (i = 0; i < (16 * dpc_count); i++)
//				fprintf (stream, "%s\t\t%2d\t%16.10lf\n", "CmpEndFall ", i , (gDelays[i].CmpEndFall * 1e9));

		  AC_Cmp_Skew = System_AC_Cmp_Skew();
		  g_passFlag &= tester->DLog (AUTONUM, "System AC Cmp Skew", AC_Cmp_Skew, 0e-9, 2e-9, U_ns, "");

//		for (i = 0; i < 4; i++) {
		  for (i = 0; i < (16 * dpc_count); i++) {
				sprintf(buff,"Slot %u, Pin %u",DPCSlotNum[i / 16], (i % 16) + 1);
				g_passFlag &= tester->DLog (AUTONUM, "Abs(CmpStartRise - CmpStartFall)", fabs(gDelays[i].CmpStartRise - gDelays[i].CmpStartFall), 0.0 * 1e-9, 1.0 * 1e-9, U_ns, buff);
				g_passFlag &= tester->DLog (AUTONUM, "Abs(CmpEndRise - CmpEndFall)", fabs(gDelays[i].CmpEndRise - gDelays[i].CmpEndFall), 0.0 * 1e-9, 1.0 * 1e-9, U_ns, buff);
		}

	fclose(stream);
	return TRUE;
//**********************************************************

	//Internally measure and calculate the AC Compare Skew
	ddp->SetPatternPinControl( "Allpins", DDP_LOAD_OFF );
	intStatus = Move_Channel_Probe (Jumper_1, 0);
    if (intStatus == PBR_CANCEL)
		return FALSE;
	dlogNumber = 300;
	sprintf (buff,"Error +/- 1 nS");
	tester->DLog (dlogNumber, "Starting to Measure CMP Edges relative to Channel 1's drive start edge",buff);
	ddp->ClearRelays();
	ddp->PinRelayState( "Allpins", DDP_DRIVE_SENSE );	 // to the Super Node
	ddp->SetUserPinControl( "Allpins", DDP_DATA_LOW );
	ddp->SetUserPinControl( "Allpins", DDP_DRIVER_ON );
//	cmp_thresh = 1.2;
	cmp_thresh = 0.6;
	for (i = 1; i < 2; i++) {
//	for (i = 0; i < (16 * dpc_count); i++) {
COMPARE_EDGE:
		if (i == 0)
		  intStatus = Move_Channel_Probe (Jumper_2, 1);
		else
		  intStatus = Move_Channel_Probe (Jumper_2, i);
		if (intStatus == PBR_CANCEL)
			return FALSE;

	    sprintf(strChannel,"%u",i+1);

		if (i == 0) {
//			ddp->SetUserPinControl( "1", DDP_DRIVER_OFF );	// Do we need this ?????
		    ddp->SetPatternPinControl( "2", DDP_DATA_LOW ); 	// cleanup
		    ddp->SetPatternPinControl( "2", DDP_DRIVER_ON );
		}
		else {
		    ddp->SetPatternPinControl( "1", DDP_DATA_LOW ); 	// cleanup
 			ddp->SetPatternPinControl( "1", DDP_DRIVER_ON );
//			ddp->SetUserPinControl( strChannel, DDP_DRIVER_OFF );	// Do we need this ?????
		}
		WaitmSec(10);
		intStatus = cal_find_edges_Cmp2( i, &(gDelays[i].CmpStartRise), &(gDelays[i].CmpStartFall), &(gDelays[i].CmpEndRise), &(gDelays[i].CmpEndFall), TRUE );
  	    if (intStatus != 0) {
		  if (intStatus == intNoSigDetect) {
			strcpy(strCommand, "No Signal was detected. Check the jumper's connections, and try again(YES), continue(NO), or exit(CANCEL).");
		    intStatus = tester->PromptBox(strCommand, PB_YESNOCANCEL);
			if (intStatus == PBR_YES) {
				intStatus = Move_Channel_Probe (Jumper_1, 0);
				if (intStatus == PBR_CANCEL)
					return FALSE;
				goto COMPARE_EDGE;
			}
			if (intStatus == PBR_NO) {
				gDelays[i].CmpStartRise = CAL_ERROR_VAL;				
				gDelays[i].CmpStartFall = CAL_ERROR_VAL;				
				gDelays[i].CmpEndRise = CAL_ERROR_VAL;				
				gDelays[i].CmpEndFall = CAL_ERROR_VAL;				
				tester->PromptBox("The CmpStartRise, CmpStartFall, CmpEndRise, and CmpEndFall edge's data will be set to -0.001.", PB_OK);
			}
			if (intStatus == PBR_CANCEL) {
			  ddp->ForceIdle();
  			  return FALSE;
			}
		  }
		}
		if (i == 0) {
			if (gDelays[0].DrvStartFall > gDelays[1].DrvStartFall) {
			  offset = gDelays[0].DrvStartFall - gDelays[1].DrvStartFall;
			  gDelays[0].CmpStartFall = gDelays[0].CmpStartFall - offset;
			  gDelays[0].CmpEndFall = gDelays[0].CmpEndFall - offset;
			}
			if (gDelays[0].DrvStartFall < gDelays[1].DrvStartFall) {
			  offset = gDelays[1].DrvStartFall - gDelays[0].DrvStartFall;
			  gDelays[0].CmpStartFall = gDelays[0].CmpStartFall + offset;
			  gDelays[0].CmpEndFall = gDelays[0].CmpEndFall + offset;
			}
			if (gDelays[0].DrvStartRise > gDelays[1].DrvStartRise) {
			  offset = gDelays[0].DrvStartRise - gDelays[1].DrvStartRise;
			  gDelays[0].CmpStartRise = gDelays[0].CmpStartRise - offset;
			  gDelays[0].CmpEndRise = gDelays[0].CmpEndRise - offset;
			}
			if (gDelays[0].DrvStartRise < gDelays[1].DrvStartRise) {
			  offset = gDelays[1].DrvStartRise - gDelays[0].DrvStartRise;
			  gDelays[0].CmpStartRise = gDelays[0].CmpStartRise + offset;
			  gDelays[0].CmpEndRise = gDelays[0].CmpEndRise + offset;
			}
		}
		intSlot = i / 16;
	    intSlot = DPCSlotNum[intSlot];
	    sprintf(buff,"%u",intSlot);
	    strcpy(strCommand, "Slot ");
	    strcat(strCommand, buff);
	    strcat(strCommand, ", Channel ");
	    intPin = (i % 16) + 1;
	    sprintf(buff,"%u",intPin);
	    strcat (strCommand, buff);
/*
		if (tester->GetModeVarBool (APPLY_LOGIC_ANALYZER_OFFSETS)) {
			if ((intSlot == 9) || (intSlot == 10) || (intSlot == 12) || (intSlot == 13) || (intSlot == 20))
				Correct_Cmp_Measurements(i, intSlot, intPin);
		}
*/
		if (tester->GetModeVarBool (APPLY_AC_CAL_FACTORS)) {
			g_passFlag &= tester->DLog (AUTONUM, "CmpStartRise", gDelays[i].CmpStartRise, -3e-9, 3e-9, U_ns, strCommand);
			g_passFlag &= tester->DLog (AUTONUM, "CmpStartFall", gDelays[i].CmpStartFall, -3e-9, 3e-9, U_ns, strCommand);
			g_passFlag &= tester->DLog (AUTONUM, "CmpEndRise", gDelays[i].CmpEndRise, -3e-9, 3e-9, U_ns, strCommand);
			g_passFlag &= tester->DLog (AUTONUM, "CmpEndFall", gDelays[i].CmpEndFall, -3e-9, 3e-9, U_ns, strCommand);
		}
		else {
			g_passFlag &= tester->DLog (AUTONUM, "CmpStartRise", gDelays[i].CmpStartRise, 24.5e-9, 27.5e-9, U_ns, strCommand);
			g_passFlag &= tester->DLog (AUTONUM, "CmpStartFall", gDelays[i].CmpStartFall, 24.5e-9, 27.5e-9, U_ns, strCommand);
			g_passFlag &= tester->DLog (AUTONUM, "CmpEndRise", gDelays[i].CmpEndRise, 24.5e-9, 27.5e-9, U_ns, strCommand);
			g_passFlag &= tester->DLog (AUTONUM, "CmpEndFall", gDelays[i].CmpEndFall, 24.5e-9, 27.5e-9, U_ns, strCommand);
		}
 	    intSlot = i / 16;
	    if (i == ((intSlot+1)*16 - 1)) {
	  	  mean = 0;
		  for (j = intSlot*16; j < (intSlot+1)*16; j++) {
		    mean = mean + gDelays[j].CmpStartRise;
		    mean = mean + gDelays[j].CmpStartFall;
		    mean = mean + gDelays[j].CmpEndRise;
		    mean = mean + gDelays[j].CmpEndFall;
		  }
		  mean = mean / 64;
 		  if (tester->GetModeVarBool (APPLY_AC_CAL_FACTORS)) 
		    g_passFlag &= tester->DLog (AUTONUM, "Per Slot Mean Cmp Edge", mean, -2e-9, 2e-9, U_ns, "");
		  else
 		    g_passFlag &= tester->DLog (AUTONUM, "Per Slot Mean Cmp Edge", mean, 24.5e-9, 27.5e-9, U_ns, "");
		  AC_Cmp_Skew = Slot_AC_Cmp_Skew(i);
		  g_passFlag &= tester->DLog (AUTONUM, "Per Slot AC Cmp Skew", AC_Cmp_Skew, 0e-9, 2e-9, U_ns, "");
		}
		ddp->SetUserPinControl( "Allpins", DDP_DATA_LOW );
		ddp->SetUserPinControl( "Allpins", DDP_DRIVER_ON );
	ddp->SetPatternPinControl( "Allpins", DDP_LOAD_ON );
    ddp->ClearRelays();
	AC_Cmp_Skew = System_AC_Cmp_Skew();
	g_passFlag &= tester->DLog (AUTONUM, "System AC Compare Skew", AC_Cmp_Skew, 0e-9, 2e-9, U_ns, "+/- 1nS range");

	Align_To_Channel1();
	Summary_Math();
	DataLog_The_Results();

	dlogNumber = 100;
	if (g_passFlag == 0) {
	  tester->SetFailed();
	  strcpy(buff,"AC Board Verification Finished but FAILED");
	  TraceMessage (buff, MESSAGE_TYPE_ERROR);
	  tester->DLog (dlogNumber, "AC_Brd_Verification", INVALID_FLOAT, U_NULL, "FINISHED");
	} // if g_test_failed
	else {
	  strcpy(buff,"AC Board Verification Finished and PASSED");
	  TraceMessage (buff, MESSAGE_TYPE_INFO);
	  tester->DLog (dlogNumber, "AC_Brd_Verification", INVALID_FLOAT, U_NULL, "FINISHED");
	} // else g_test_failed

// EXIT:
//********************************************************************
 // JCG 10/09/01
/*
char strTestType[15] = "nwidth";
double dblMeas;
strcpy(strTestType, "nwidth");
ddp->PinRelayState( "Allpins", DDP_DRIVE_SENSE );
ddp->Format (ALLPINS, DDP_CLKEC); 	// set CLKEC format
ddp->BurstEnableAt( "Loop_DriveAll" );
intStatus = ConfigTds510aForMeas(intAddrGPIB, dblVil, dblVih, DBLTIMEBASE, strTestType);
intStatus = AcquireTds510aMeas(intAddrGPIB, &dblMeas);
ddp->ForceIdle();
strcpy(strTestType, "pwidth");
ddp->Format (ALLPINS, DDP_CLKE); 	// set CLKEC format
ddp->BurstEnableAt( "Loop_DriveAll" );
intStatus = ConfigTds510aForMeas(intAddrGPIB, dblVil, dblVih, DBLTIMEBASE, strTestType);
intStatus = AcquireTds510aMeas(intAddrGPIB, &dblMeas);
ddp->ForceIdle();
*/
 // JCG 10/09/01
//********************************************************************

	}
/*	
	double xTime;
	short iterations = 20;
	GetXTime();
	for (i = 0; i < iterations; i++)
	{

	}
	xTime = GetXTime();
	xTime /= iterations;
*/

	return TRUE;
}

// Local Utilities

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
	ddp->ClearRelays(); 					// Open all relays
	ddp->ClearFails();						// Clear all failures
	ddp->ClearUserPinControl (ALLPINS);
} // dd_init

void delay_func_setup (void)
{
//  StiDpcBoard*		dpcBoard;
//  double			delay_1,delay_2;
//  CCV_STATE			cal_STATUS;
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
/*
		dpcBoard = (StiDpcBoard*) dpc->GetBoard(DPCSlotNum[0]);
		delay_1 = dpcBoard->GetCalibration()->GetPinDelay (0, DDP_DRIVE_START_RISE);
		delay_2 = dpcBoard->GetCalibration()->GetPinDelay (0, DDP_DRIVE_START_FALL);

		StiDsqBoard& dsqBoard = (StiDsqBoard&) *dsq->GetBoard(10);
		cal_STATUS = dsqBoard.GetCalibrated();
		dsqBoard.SetCalibrated(CCV_PASSED);
*/		
  // Set up the clocks 
	ddp->A0Clock(10);
	ddp->A1Clock(10);
	ddp->C0Clock (TSET1, 10);			  // Set C0 = 5 mclk periods(10nS)
	ddp->T0Clock (TSET1, 1);			  // Set T0 = 2 c0clk periods
	ddp->SyncAllClocks();
//		ddp->C0Clock (TSET1, 5);			  // Set C0 = 5 mclk periods(10nS)
//		ddp->T0Clock (TSET1, 2);			  // Set T0 = 2 c0clk periods
//		ddp->C0Clock (TSET1, 5);			  // Set C0 = 5 mclk periods
//		ddp->T0Clock (TSET1, 4);			  // Set T0 = 4 c0clk periods
		ddp->ClockSelect (ALLPINS, DDP_T0);   // Set allpins at T0 rate
	// Set up Drive period with TSET 1
		// Drive Enable Window: start = 0ns, width = 11mclk's; stop = 11mclk's
			ddp->Delays (ALLPINS, TSET1, DDP_HIZ, 0.0, 1.0*1e-6, false);	// WAS 11, made it 12 no diff to receive test 20 bit lsbf.
		// Drive Data Window:	start = 1mclk, width = 6mclk's; stop = 7mclk's
			ddp->Delays (ALLPINS, TSET1, DDP_DRIVE, DBLSTARTEDGE, DBLENDEDGE);
//			ddp->Delays (ALLPINS, TSET1, DDP_DRIVE, 10.0*1e-9, 110.0*1e-9, true);
		// Compare Window: start = 2mclk's, width = 1mclk's; stop = 3mclk's
			ddp->Delays (ALLPINS, TSET1, DDP_COMPARE, 10.0*1e-9, 15.0*1e-9);
//			ddp->Delays (ALLPINS, TSET1, DDP_COMPARE, 70.0*1e-9, 90.0*1e-9, true);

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
		ddp->SetRef (ALLPINS, DDP_VS,4, true);		// was 4, fixed receive test 20 bit lsbf
} // level_func_setup

void Init_AC_Cal ( void )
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
	}
	if (ddp->BurstInProgress())
		ddp->ForceIdle();
	return;
}

// Slot_AC_Drv_Skew' identifies the slowest drive edge(Most_Positive_Edge)
// and the fastest drive edge(Most_Negative_Edge) and takes the difference.
double Slot_AC_Drv_Skew ( int channel )
{
 
 short  i, intSlot;
 double Most_Positive_Edge; // Refers to the slowest drive edge in the system
 double Most_Negative_Edge; // Refers to the fastest drive edge in the system
 double Skew;

    intSlot = channel / 16;

	// Find the Most_Positive_Edge of all drive edges.
    Most_Positive_Edge = gDelays[intSlot*16].DrvStartRise;

	for (i = intSlot*16; i < (intSlot+1)*16; i++) {
		if (gDelays[i].DrvStartRise > Most_Positive_Edge)
		    Most_Positive_Edge = gDelays[i].DrvStartRise;

		if (gDelays[i].DrvStartFall > Most_Positive_Edge)
		    Most_Positive_Edge = gDelays[i].DrvStartFall;

	    if (gDelays[i].DrvEndRise > Most_Positive_Edge)
		    Most_Positive_Edge = gDelays[i].DrvEndRise;

	    if (gDelays[i].DrvEndFall > Most_Positive_Edge)
		    Most_Positive_Edge = gDelays[i].DrvEndFall;
	}

	// Find the Most_Negative_Edge of all drive edges.
    Most_Negative_Edge = gDelays[intSlot*16].DrvStartRise;

	for (i = intSlot*16; i < (intSlot+1)*16; i++) {
	    if (gDelays[i].DrvStartRise < Most_Negative_Edge)
		    Most_Negative_Edge = gDelays[i].DrvStartRise;

		if (gDelays[i].DrvStartFall < Most_Negative_Edge)
		    Most_Negative_Edge = gDelays[i].DrvStartFall;

	    if (gDelays[i].DrvEndRise < Most_Negative_Edge)
		    Most_Negative_Edge = gDelays[i].DrvEndRise;

	    if (gDelays[i].DrvEndFall < Most_Negative_Edge)
		    Most_Negative_Edge = gDelays[i].DrvEndFall;
  }
	Skew = 0;
	Skew = Most_Positive_Edge - Most_Negative_Edge;
	g_passFlag &= tester->DLog (AUTONUM, "MostNegativeDriveEdge", Most_Negative_Edge, 10e-9, 30e-9, U_ns, "+/- 2nS range");
	g_passFlag &= tester->DLog (AUTONUM, "MostPositiveDriveEdge", Most_Positive_Edge, 10e-9, 30e-9, U_ns, "+/- 2nS range");
	return Skew;

} // Slot_AC_Drv_Skew

// System_AC_Drv_Skew' identifies the slowest drive edge(Most_Positive_Edge)
// and the fastest drive edge(Most_Negative_Edge) and takes the difference.
double System_AC_Drv_Skew ( void )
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
	}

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
  }
	Skew = 0;
	Skew = Most_Positive_Edge - Most_Negative_Edge;
	g_passFlag &= tester->DLog (AUTONUM, "MostNegativeDriveEdge", Most_Negative_Edge, 10e-9, 30e-9, U_ns, "+/- 2nS range");
	g_passFlag &= tester->DLog (AUTONUM, "MostPositiveDriveEdge", Most_Positive_Edge, 10e-9, 30e-9, U_ns, "+/- 2nS range");
	return Skew;

} // System_AC_Drv_Skew

// Slot_AC_Cmp_Skew' identifies the slowest compare edge(Most_Positive_Edge)
// and the fastest compare edge(Most_Negative_Edge) and takes the difference.
double Slot_AC_Cmp_Skew ( int channel )
{
 
 short  i,intSlot;
 double Most_Positive_Edge; // Refers to the slowest compare edge in the system
 double Most_Negative_Edge; // Refers to the fastest compare edge in the system
 double Skew;

    intSlot = channel / 16;

	// Find the Most_Positive_Edge of all compare edges.
    Most_Positive_Edge = gDelays[intSlot*16].CmpStartRise;

	for (i = intSlot*16; i < (intSlot+1)*16; i++) {
		if (gDelays[i].CmpStartRise > Most_Positive_Edge)
			Most_Positive_Edge = gDelays[i].CmpStartRise;

		if (gDelays[i].CmpStartFall > Most_Positive_Edge)
			Most_Positive_Edge = gDelays[i].CmpStartFall;

		if (gDelays[i].CmpEndRise > Most_Positive_Edge)
			Most_Positive_Edge = gDelays[i].CmpEndRise;

		if (gDelays[i].CmpEndFall > Most_Positive_Edge)
			Most_Positive_Edge = gDelays[i].CmpEndFall;
	}

	// Find the Most_Negative_Edge of all compare edges.
    Most_Negative_Edge = gDelays[intSlot*16].CmpStartRise;

	for (i = intSlot*16; i < (intSlot+1)*16; i++) {
	    if (gDelays[i].CmpStartRise < Most_Negative_Edge)
		    Most_Negative_Edge = gDelays[i].CmpStartRise;
	    if (gDelays[i].CmpStartFall < Most_Negative_Edge)
		    Most_Negative_Edge = gDelays[i].CmpStartFall;
	    if (gDelays[i].CmpEndRise < Most_Negative_Edge)
		    Most_Negative_Edge = gDelays[i].CmpEndRise;
	    if (gDelays[i].CmpEndFall < Most_Negative_Edge)
		    Most_Negative_Edge = gDelays[i].CmpEndFall;
    }
	Skew = 0;
	Skew = Most_Positive_Edge - Most_Negative_Edge;
	if (tester->GetModeVarBool (APPLY_AC_CAL_FACTORS)) {
		g_passFlag &= tester->DLog (AUTONUM, "MostNegativeCompareEdge(w/CmpStartRise)", Most_Negative_Edge, -2e-9, 2e-9, U_ns, "+/- 2nS range");
		g_passFlag &= tester->DLog (AUTONUM, "MostPositiveCompareEdge(w/CmpStartRise)", Most_Positive_Edge, -2e-9, 2e-9, U_ns, "+/- 2nS range");
	}
	else {
		g_passFlag &= tester->DLog (AUTONUM, "MostNegativeCompareEdge(w/CmpStartRise)", Most_Negative_Edge, 24.5e-9, 27e-9, U_ns, "+/- 2nS range");
		g_passFlag &= tester->DLog (AUTONUM, "MostPositiveCompareEdge(w/CmpStartRise)", Most_Positive_Edge, 24.5e-9, 27e-9, U_ns, "+/- 2nS range");
	}
	return Skew;

} // Slot_AC_Cmp_Skew

// System_AC_Cmp_Skew' identifies the slowest compare edge(Most_Positive_Edge)
// and the fastest compare edge(Most_Negative_Edge) and takes the difference.
double System_AC_Cmp_Skew ( void )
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
	}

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
    }
	Skew = 0;
	Skew = Most_Positive_Edge - Most_Negative_Edge;
	if (tester->GetModeVarBool (APPLY_AC_CAL_FACTORS)) {
		g_passFlag &= tester->DLog (AUTONUM, "MostNegativeCompareEdge", Most_Negative_Edge, -2e-9, 2e-9, U_ns, "+/- 2nS range");
		g_passFlag &= tester->DLog (AUTONUM, "MostPositiveCompareEdge", Most_Positive_Edge, -2e-9, 2e-9, U_ns, "+/- 2nS range");
	}
	else {
		g_passFlag &= tester->DLog (AUTONUM, "MostNegativeCompareEdge", Most_Negative_Edge, 24.5e-9, 27e-9, U_ns, "+/- 2nS range");
		g_passFlag &= tester->DLog (AUTONUM, "MostPositiveCompareEdge", Most_Positive_Edge, 24.5e-9, 27e-9, U_ns, "+/- 2nS range");
	}
	return Skew;

} // System_AC_Cmp_Skew

int Move_Channel_Probe (PROBE_SIGNAL Signal, int Channel)
{

	short 		intSlot,intPin;
	char			strCommand[80];
	int			intStatus = 0;
	char			buff[128];

	switch (Signal)
	{
		case Channel_1:
			strcpy(strCommand, "Connect TDS510A Scope's Channel 1 Probe to T0_CLK");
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
	}
	return 0;
}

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
/*
	if (tester->GetModeVarBool (SKIP_THERMAL_TEST)) {
		sprintf (buff,"...DPC Thermometer Test in SLOT %d SKIPPED", slot);
		TraceMessage (buff, MESSAGE_TYPE_WARNING);
		return TEST_SKIPPED;
	} // if tester->GetModeVarBool 
*/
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
	}
	edges.DrvMeanValue = edges.DrvMeanValue / (4 * (16 * dpc_count));


	// Find the Maximum(slowest) of all drive edges.
    edges.DrvMaxValue = gDelays[0].DrvStartRise;

    for (i = 0; i < (16 * dpc_count); i++) {
		if (gDelays[i].DrvStartRise > edges.DrvMaxValue) {
			edges.DrvMaxValue = gDelays[i].DrvStartRise;
			strcpy(edges.DrvMaxName, "DrvStartRise");
			edges.DrvMaxChannel = (i % 16) + 1;
			edges.DrvMaxSlot = DPCSlotNum[(i / 16)];
		}
		if (gDelays[i].DrvStartFall > edges.DrvMaxValue) {
		    edges.DrvMaxValue = gDelays[i].DrvStartFall;
			strcpy(edges.DrvMaxName, "DrvStartFall");
			edges.DrvMaxChannel = (i % 16) + 1;
			edges.DrvMaxSlot = DPCSlotNum[(i / 16)];
		}
		if (gDelays[i].DrvEndRise > edges.DrvMaxValue) {
		    edges.DrvMaxValue = gDelays[i].DrvEndRise;
			strcpy(edges.DrvMaxName, "DrvEndRise");
			edges.DrvMaxChannel = (i % 16) + 1;
			edges.DrvMaxSlot = DPCSlotNum[(i / 16)];
		}
		if (gDelays[i].DrvEndFall > edges.DrvMaxValue) {
		    edges.DrvMaxValue = gDelays[i].DrvEndFall;
			strcpy(edges.DrvMaxName, "DrvEndFall");
			edges.DrvMaxChannel = (i % 16) + 1;
			edges.DrvMaxSlot = DPCSlotNum[(i / 16)];
		}
	}

	// Find the Minimum(fastest) of all drive edges.
    edges.DrvMinValue = gDelays[0].DrvStartRise;

    for (i = 0; i < (16 * dpc_count); i++) {
		if (gDelays[i].DrvStartRise < edges.DrvMinValue) {
		    edges.DrvMinValue = gDelays[i].DrvStartRise;
			strcpy(edges.DrvMinName, "DrvStartRise");
			edges.DrvMinChannel = (i % 16) + 1;
			edges.DrvMinSlot = DPCSlotNum[(i / 16)];
		}
		if (gDelays[i].DrvStartFall < edges.DrvMinValue) {
		    edges.DrvMinValue = gDelays[i].DrvStartFall;
			strcpy(edges.DrvMinName, "DrvStartFall");
			edges.DrvMinChannel = (i % 16) + 1;
			edges.DrvMinSlot = DPCSlotNum[(i / 16)];
		}
		if (gDelays[i].DrvEndRise < edges.DrvMinValue) {
		    edges.DrvMinValue = gDelays[i].DrvEndRise;
			strcpy(edges.DrvMinName, "DrvEndRise");
			edges.DrvMinChannel = (i % 16) + 1;
			edges.DrvMinSlot = DPCSlotNum[(i / 16)];
		}
		if (gDelays[i].DrvEndFall < edges.DrvMinValue) {
		    edges.DrvMinValue = gDelays[i].DrvEndFall;
			strcpy(edges.DrvMinName, "DrvEndFall");
			edges.DrvMinChannel = (i % 16) + 1;
			edges.DrvMinSlot = DPCSlotNum[(i / 16)];
		}
    }

	// Find the Mean of all Compare Edges
	edges.CmpMeanValue = 0.0;
    for (i = 0; i < (16 * dpc_count); i++) {
		edges.CmpMeanValue = edges.CmpMeanValue + gDelays[i].CmpStartRise;
		edges.CmpMeanValue = edges.CmpMeanValue + gDelays[i].CmpStartFall;
		edges.CmpMeanValue = edges.CmpMeanValue + gDelays[i].CmpEndRise;
		edges.CmpMeanValue = edges.CmpMeanValue + gDelays[i].CmpEndFall;
	}
	edges.CmpMeanValue = edges.CmpMeanValue / (4 * (16 * dpc_count));

	// Find the Maximum(slowest) of all compare edges.
    edges.CmpMaxValue = gDelays[0].CmpStartRise;

    for (i = 0; i < (16 * dpc_count); i++) {
		if (gDelays[i].CmpStartRise > edges.CmpMaxValue) {
			edges.CmpMaxValue = gDelays[i].CmpStartRise;
			strcpy(edges.CmpMaxName, "CmpStartRise");
			edges.CmpMaxChannel = (i % 16) + 1;
			edges.CmpMaxSlot = DPCSlotNum[(i / 16)];
		}
		if (gDelays[i].CmpStartFall > edges.CmpMaxValue) {
			edges.CmpMaxValue = gDelays[i].CmpStartFall;
			strcpy(edges.CmpMaxName, "CmpStartFall");
			edges.CmpMaxChannel = (i % 16) + 1;
			edges.CmpMaxSlot = DPCSlotNum[(i / 16)];
		}
		if (gDelays[i].CmpEndRise > edges.CmpMaxValue) {
		    edges.CmpMaxValue = gDelays[i].CmpEndRise;
			strcpy(edges.CmpMaxName, "CmpEndRise");
			edges.CmpMaxChannel = (i % 16) + 1;
			edges.CmpMaxSlot = DPCSlotNum[(i / 16)];
		}
		if (gDelays[i].CmpEndFall > edges.CmpMaxValue) {
		    edges.CmpMaxValue = gDelays[i].CmpEndFall;
			strcpy(edges.CmpMaxName, "CmpEndFall");
			edges.CmpMaxChannel = (i % 16) + 1;
			edges.CmpMaxSlot = DPCSlotNum[(i / 16)];
		}
	}
	// Find the Minimum(fastest) of all compare edges.
    edges.CmpMinValue = gDelays[0].CmpStartRise;
    for (i = 0; i < (16 * dpc_count); i++) {
		if (gDelays[i].CmpStartRise < edges.CmpMinValue) {
		    edges.CmpMinValue = gDelays[i].CmpStartRise;
			strcpy(edges.CmpMinName, "CmpStartRise");
			edges.CmpMinChannel = (i % 16) + 1;
			edges.CmpMinSlot = DPCSlotNum[(i / 16)];
		}
		if (gDelays[i].CmpStartFall < edges.CmpMinValue) {
		    edges.CmpMinValue = gDelays[i].CmpStartFall;
			strcpy(edges.CmpMinName, "CmpStartFall");
			edges.CmpMinChannel = (i % 16) + 1;
			edges.CmpMinSlot = DPCSlotNum[(i / 16)];
		}
		if (gDelays[i].CmpEndRise < edges.CmpMinValue) {
		    edges.CmpMinValue = gDelays[i].CmpEndRise;
			strcpy(edges.CmpMinName, "CmpEndRise");
			edges.CmpMinChannel = (i % 16) + 1;
			edges.CmpMinSlot = DPCSlotNum[(i / 16)];
		}
		if (gDelays[i].CmpEndFall < edges.CmpMinValue) {
		    edges.CmpMinValue = gDelays[i].CmpEndFall;
			strcpy(edges.CmpMinName, "CmpEndFall");
			edges.CmpMinChannel = (i % 16) + 1;
			edges.CmpMinSlot = DPCSlotNum[(i / 16)];
		}
    }
}

void DataLog_The_Results(void)
{
	short	i,intSlot,intPin;
	char	buff[128],strCommand[80];
	double	skew = 0.0;

	dlogNumber = 400;
	tester->DLog (dlogNumber, "AC_Brd_Verification", INVALID_FLOAT, U_NULL, "Drv Data Referenced To Channel1's DrvStartRise EDGE");
	if (tester->GetModeVarBool (APPLY_AC_CAL_FACTORS)) {
		sprintf (buff, "APPLY_AC_CAL_FACTORS ON");
	}
	else {
		sprintf (buff, "APPLY_AC_CAL_FACTORS OFF");
	}
	tester->DLog(AUTONUM, "AC Brd Verification",buff);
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
		g_passFlag &= tester->DLog (AUTONUM, "DrvStartRise", gDelays[i].DrvStartRise, -3e-9, 0e-9, U_ns, strCommand);
		g_passFlag &= tester->DLog (AUTONUM, "DrvStartFall", gDelays[i].DrvStartFall, -3e-9, 0e-9, U_ns, strCommand);
		g_passFlag &= tester->DLog (AUTONUM, "DrvEndRise", gDelays[i].DrvEndRise, -3e-9, 0e-9, U_ns, strCommand);
		g_passFlag &= tester->DLog (AUTONUM, "DrvEndFall", gDelays[i].DrvEndFall, -3e-9, 0e-9, U_ns, strCommand);
	}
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
			g_passFlag &= tester->DLog (AUTONUM, "CmpStartRise", gDelays[i].CmpStartRise, -2e-9, 2e-9, U_ns, strCommand);
			g_passFlag &= tester->DLog (AUTONUM, "CmpStartFall", gDelays[i].CmpStartFall, -2e-9, 2e-9, U_ns, strCommand);
			g_passFlag &= tester->DLog (AUTONUM, "CmpEndRise", gDelays[i].CmpEndRise, -2e-9, 2e-9, U_ns, strCommand);
			g_passFlag &= tester->DLog (AUTONUM, "CmpEndFall", gDelays[i].CmpEndFall, -2e-9, 2e-9, U_ns, strCommand);
		}
		else {
			g_passFlag &= tester->DLog (AUTONUM, "CmpStartRise", gDelays[i].CmpStartRise, 25.5e-9, 28e-9, U_ns, strCommand);
			g_passFlag &= tester->DLog (AUTONUM, "CmpStartFall", gDelays[i].CmpStartFall, 25.5e-9, 28e-9, U_ns, strCommand);
			g_passFlag &= tester->DLog (AUTONUM, "CmpEndRise", gDelays[i].CmpEndRise, 25.5e-9, 28e-9, U_ns, strCommand);
			g_passFlag &= tester->DLog (AUTONUM, "CmpEndFall", gDelays[i].CmpEndFall, 25.5e-9, 28e-9, U_ns, strCommand);
		}
	}
*/
	tester->DLog (AUTONUM, "AC_Brd_Verification", INVALID_FLOAT, U_NULL, "REFERENCED DATA SUMMARY");
	if (tester->GetModeVarBool (APPLY_AC_CAL_FACTORS)) {
		sprintf (buff, "APPLY_AC_CAL_FACTORS ON");
	}
	else {
		sprintf (buff, "APPLY_AC_CAL_FACTORS OFF");
	}
	tester->DLog(AUTONUM, "AC Brd Verification",buff);
	
	strcpy(strCommand, "Slot ");
	sprintf(buff,"%u",edges.DrvMinSlot);
	strcat(strCommand, buff);
	strcat(strCommand, ", Channel ");
	sprintf(buff,"%u",edges.DrvMinChannel);
	strcat (strCommand, buff);
	strcat(strCommand, ", Edge ");
	strcat (strCommand, edges.DrvMinName);
	g_passFlag &= tester->DLog (AUTONUM, "DrvMinValue",	edges.DrvMinValue, -3e-9, 0e-9, U_ns, strCommand);

	strcpy(strCommand, "Slot ");
	sprintf(buff,"%u",edges.DrvMaxSlot);
	strcat(strCommand, buff);
	strcat(strCommand, ", Channel ");
	sprintf(buff,"%u",edges.DrvMaxChannel);
	strcat (strCommand, buff);
	strcat(strCommand, ", Edge ");
	strcat (strCommand, edges.DrvMaxName);
	g_passFlag &= tester->DLog (AUTONUM, "DrvMaxValue",	edges.DrvMaxValue, -3e-9, 0e-9, U_ns, strCommand);

	g_passFlag &= tester->DLog (AUTONUM, "DrvMeanValue",	edges.DrvMeanValue, -3e-9, 0e-9, U_ns, "");
	skew = edges.DrvMaxValue - edges.DrvMinValue;
	g_passFlag &= tester->DLog (AUTONUM, "AC Drive Skew", skew, 0e-9, 2e-9, U_ns, "+/- 1nS range");

	strcpy(strCommand, "Slot ");
	sprintf(buff,"%u",edges.CmpMinSlot);
	strcat(strCommand, buff);
	strcat(strCommand, ", Channel ");
	sprintf(buff,"%u",edges.CmpMinChannel);
	strcat (strCommand, buff);
	strcat(strCommand, ", Edge ");
	strcat (strCommand, edges.CmpMinName);
	if (tester->GetModeVarBool (APPLY_AC_CAL_FACTORS)) {
		g_passFlag &= tester->DLog (AUTONUM, "CmpMinValue",	edges.CmpMinValue, -2e-9, 2e-9, U_ns, strCommand);
	}
	else {
		g_passFlag &= tester->DLog (AUTONUM, "CmpMinValue",	edges.CmpMinValue, 25.5e-9, 28e-9, U_ns, strCommand);
	}
	strcpy(strCommand, "Slot ");
	sprintf(buff,"%u",edges.CmpMaxSlot);
	strcat(strCommand, buff);
	strcat(strCommand, ", Channel ");
	sprintf(buff,"%u",edges.CmpMaxChannel);
	strcat (strCommand, buff);
	strcat(strCommand, ", Edge ");
	strcat (strCommand, edges.CmpMaxName);
	if (tester->GetModeVarBool (APPLY_AC_CAL_FACTORS)) {
		g_passFlag &= tester->DLog (AUTONUM, "CmpMaxValue",	edges.CmpMaxValue, -2e-9, 2e-9, U_ns, strCommand);
	}
	else {
		g_passFlag &= tester->DLog (AUTONUM, "CmpMaxValue",	edges.CmpMaxValue, 25.5e-9, 28e-9, U_ns, strCommand);
	}

	if (tester->GetModeVarBool (APPLY_AC_CAL_FACTORS)) {
	g_passFlag &= tester->DLog (AUTONUM, "CmpMeanValue", edges.CmpMeanValue, -2e-9, 2e-9, U_ns, "");
	}
	else {
	g_passFlag &= tester->DLog (AUTONUM, "CmpMeanValue", edges.CmpMeanValue, 25.5e-9, 28e-9, U_ns, "");
	}

	skew = edges.CmpMaxValue - edges.CmpMinValue;
	g_passFlag &= tester->DLog (AUTONUM, "AC Compare Skew", skew, 0e-9, 2e-9, U_ns, "+/- 1nS range");
}

void Correct_Drv_Measurements(int i, int intSlot, int intPin)
{

	double Logic_Analyzer_Offset[5][16]= {
		{ 0.600*1e-9,0.609*1e-9,0.670*1e-9,0.663*1e-9,0.619*1e-9,0.676*1e-9,0.676*1e-9,0.701*1e-9,0.695*1e-9,0.682*1e-9,0.740*1e-9,0.733*1e-9,0.723*1e-9,0.701*1e-9,0.685*1e-9,0.730*1e-9 }, // Slot 9
		{ 0.430*1e-9,0.302*1e-9,0.307*1e-9,0.334*1e-9,0.323*1e-9,0.459*1e-9,0.383*1e-9,0.416*1e-9,0.456*1e-9,0.433*1e-9,0.574*1e-9,0.512*1e-9,0.513*1e-9,0.648*1e-9,0.532*1e-9,0.434*1e-9 }, // Slot 10
		{ 0.000*1e-9,0.062*1e-9,0.071*1e-9,0.088*1e-9,0.011*1e-9,0.063*1e-9,0.126*1e-9,0.161*1e-9,0.204*1e-9,0.129*1e-9,0.021*1e-9,0.202*1e-9,0.234*1e-9,0.264*1e-9,0.188*1e-9,0.224*1e-9 }, // Slot 12
		{ 0.747*1e-9,0.773*1e-9,0.732*1e-9,0.758*1e-9,0.740*1e-9,0.690*1e-9,0.614*1e-9,0.622*1e-9,0.651*1e-9,0.693*1e-9,0.588*1e-9,0.638*1e-9,0.613*1e-9,0.589*1e-9,0.631*1e-9,0.557*1e-9 }, // Slot 13
		{ 0.533*1e-9,0.552*1e-9,0.499*1e-9,0.529*1e-9,0.487*1e-9,0.608*1e-9,0.582*1e-9,0.600*1e-9,0.637*1e-9,0.488*1e-9,0.530*1e-9,0.651*1e-9,0.670*1e-9,0.695*1e-9,0.707*1e-9,0.721*1e-9 }	 // Slot 20
	};

	int j,k;

	if (intSlot == 9)
		j = 0;
	if (intSlot == 10)
		j = 1;
	if (intSlot == 12)
		j = 2;
	if (intSlot == 13)
		j = 3;
	if (intSlot == 20)
		j = 4;

	k = intPin - 1;

	gDelays[i].DrvStartRise = gDelays[i].DrvStartRise + Logic_Analyzer_Offset[j][k];
	gDelays[i].DrvStartFall = gDelays[i].DrvStartFall + Logic_Analyzer_Offset[j][k];
	gDelays[i].DrvEndRise = gDelays[i].DrvEndRise + Logic_Analyzer_Offset[j][k];
	gDelays[i].DrvEndFall = gDelays[i].DrvEndFall + Logic_Analyzer_Offset[j][k];

} // Correct_Drv_Measurements

void Correct_Cmp_Measurements(int i, int intSlot, int intPin)
{

	double Logic_Analyzer_Offset[5][16]= {
		{ 0.600*1e-9,0.609*1e-9,0.670*1e-9,0.663*1e-9,0.619*1e-9,0.676*1e-9,0.676*1e-9,0.701*1e-9,0.695*1e-9,0.682*1e-9,0.740*1e-9,0.733*1e-9,0.723*1e-9,0.701*1e-9,0.685*1e-9,0.730*1e-9 }, // Slot 9
		{ 0.430*1e-9,0.302*1e-9,0.307*1e-9,0.334*1e-9,0.323*1e-9,0.459*1e-9,0.383*1e-9,0.416*1e-9,0.456*1e-9,0.433*1e-9,0.574*1e-9,0.512*1e-9,0.513*1e-9,0.648*1e-9,0.532*1e-9,0.434*1e-9 }, // Slot 10
		{ 0.000*1e-9,0.062*1e-9,0.071*1e-9,0.088*1e-9,0.011*1e-9,0.063*1e-9,0.126*1e-9,0.161*1e-9,0.204*1e-9,0.129*1e-9,0.021*1e-9,0.202*1e-9,0.234*1e-9,0.264*1e-9,0.188*1e-9,0.224*1e-9 }, // Slot 12
		{ 0.747*1e-9,0.773*1e-9,0.732*1e-9,0.758*1e-9,0.740*1e-9,0.690*1e-9,0.614*1e-9,0.622*1e-9,0.651*1e-9,0.693*1e-9,0.588*1e-9,0.638*1e-9,0.613*1e-9,0.589*1e-9,0.631*1e-9,0.557*1e-9 }, // Slot 13
		{ 0.533*1e-9,0.552*1e-9,0.499*1e-9,0.529*1e-9,0.487*1e-9,0.608*1e-9,0.582*1e-9,0.600*1e-9,0.637*1e-9,0.488*1e-9,0.530*1e-9,0.651*1e-9,0.670*1e-9,0.695*1e-9,0.707*1e-9,0.721*1e-9 }	 // Slot 20
	};

	int j,k;

	if (intSlot == 9)
		j = 0;
	if (intSlot == 10)
		j = 1;
	if (intSlot == 12)
		j = 2;
	if (intSlot == 13)
		j = 3;
	if (intSlot == 20)
		j = 4;

	k = intPin - 1;

	gDelays[i].CmpStartRise = gDelays[i].CmpStartRise + Logic_Analyzer_Offset[j][k];
	gDelays[i].CmpStartFall = gDelays[i].CmpStartFall + Logic_Analyzer_Offset[j][k];
	gDelays[i].CmpEndRise = gDelays[i].CmpEndRise + Logic_Analyzer_Offset[j][k];
	gDelays[i].CmpEndFall = gDelays[i].CmpEndFall + Logic_Analyzer_Offset[j][k];

} // Correct_Cmp_Measurements

void plot_edge(int chan_0base, int index, double *Num_Fails_Array, unsigned short *Time_Array)
{

	char	buf[80];

	sprintf(buf,"Slot %u, Pin %u",DPCSlotNum[chan_0base / 16], (chan_0base % 16) + 1);
//	g_passFlag &= tester->DLog (AUTONUM, "CmpStartFall", edge_dly, -25.0 * 1e-9, 30.0 * 1e-9, U_ns, buf);

}

BOOL cal_find_edges_Cmp2 (const int chan_0base, double *CmpStartRise_location, double *CmpStartFall_location, double *CmpEndRise_location, double *CmpEndFall_location, BOOL Measure_Cmp_End_Edges)
{

	char	pattern[16];
	char	edge_type[16];
	double	search_start_location,
			edge_found_location;

	// initialize edge measurements to a failed value of -1.0
		*CmpStartRise_location = *CmpStartFall_location = *CmpEndRise_location = *CmpEndFall_location = CAL_ERROR_VAL;


	// Starting position for a compare window to search for it's start edge
	// using the SuperNode start edge as a test signal.
		search_start_location = -15.0*1e-9;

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
			search_start_location = 10.0 * 1e-9;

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

	g_passFlag = 1;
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
			use_Cmp_Cal_Factors = true;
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
			dpcBoard = (StiDpcBoard*) dpc->GetBoard(DPCSlotNum[dpc_chan_0base/16]);
			edge_location = edge_location + (2*VERNIER_LSB_VALUE) - (dpcBoard->GetCalibration()->GetPinDelay (dpc_chan_0base, DDP_COMPARE_START));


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

	if (compare_start_edge == true)
		*found_edge = interpolated_edge_location - (dpcBoard->GetCalibration()->GetPinDelay (dpc_chan_0base, DDP_COMPARE_START));
	if (compare_end_edge == true)	
		*found_edge = interpolated_edge_location - (dpcBoard->GetCalibration()->GetPinDelay (dpc_chan_0base, DDP_COMPARE_END));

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

//		bursting = ddp->BurstEnableAt("TestLoop");
//		ddp->ForceIdle();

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


