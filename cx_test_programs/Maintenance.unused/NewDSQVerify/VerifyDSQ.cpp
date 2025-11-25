/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */
#include "StdAfx.h"

#ifdef WIN32
#include "TestExecApi.h"
#endif

#include "LbSupport.h"          // For DcvLoadboardInterface::
#include <sys/timeb.h>
#include "MSVSDefs.h"

double	MCLK_FREQ;

#ifndef WIN32

#include "Dpc/Dpc.h"
#include "Dsq/Dsq.h"
#include "Ddp/Ddp.h"
#include "Sba/Sba.h"
#include "Ovi/Ovi.h"
#include "MeterMan/MeterMan.h"

#include "Ddp/DdpIDriver.h"
#include "Dpc/DpcIDriver.h"
#include "Dsq/DsqIDriver.h"
#include "Ovi/OviIDriver.h"
#include "Sba/SbaIDriver.h"
#include "MeterMan/MeterManIDriver.h"

#include "TraceMessage.h"
#include "DLog.h"
#include "TestExec.h"
#endif

#include "DSQVerify.h"
#include "SetDcvDlog.h"         // For setDcvDlogPntrs
#include "TestIDRegistry.hxx"   // For localRegistry

#ifndef WIN32
UNIX_STATIC FILE		*Cal_Log_File;

UNIX_STATIC Ddp*        ddp      = NULL;    // Dynamic Digital API object
UNIX_STATIC Dpc*        dpc      = NULL;    // Dynamic Digital Pin Card object
UNIX_STATIC Dsq*        dsq      = NULL;    // Dynamic Digital Pin Card object
UNIX_STATIC Sba*        sba      = NULL;  
UNIX_STATIC Ovi*        ovi      = NULL;
UNIX_STATIC MeterMan*	meterMan   = NULL;

UNIX_STATIC UINT		g_firstBoardSlot = 0;
UNIX_STATIC UINT		g_firstOviBoard  = 0;
UNIX_STATIC StiTesterApi* tester = NULL;

static void TraceMessage ( char *message, TRACE_MESSAGE_TYPE TypeID )
{
    StiTraceForEnvision ( message, STITRACE_DRIVER_CHECKER, STITRACE_STATUS_DEBUG );
}

static void WaitmSec(UINT mSec)
{
	dsq->WaitmSec(mSec);
}

static char e_dir[128];
static char e_path[256];

static char * GetSysPath(char * fileName) 
{
	char dir[512];
	char path[512];
	EnvisionGetCalibrationDir(dir);
	sprintf(path,"%s%s",dir,fileName);
	strcpy(fileName,path);
	return fileName;
}

void InitializeTest() 
{   // Executed before RunTest.
    // WatchDog Thread.

	setDcvDlogPntrs(localRegistry);
	DcvLoadboardInterface::Initialize();
	tester->DLogSetChansPerSlot(16+1);

    int i;
    for (i = 0 ; i < ACTUAL_TESTHEAD_SLOTS ; i++)
        if (! g_firstBoardSlot)
            if (dpc->IsDpc(i))
                g_firstBoardSlot = i;
    for (i = 0 ; i < ACTUAL_TESTHEAD_SLOTS ; i++)
        if (! g_firstOviBoard)
            if (ovi->IsOvi(i))
                g_firstOviBoard = i;
}

BOOL VerifyDSQ (int slot);

DRIVER_API BOOL DsqVerify(int slot, VERIFY_TYPE type, unsigned long * abort_flag)
{
	//Unix version of call
	int i, flag; 
	char buf[2048];

	ddp=new Ddp;
	dsq=new Dsq;
	dpc=new Dpc;
	ovi=new Ovi;
	sba=new Sba;
	BOOL result;
	result = TRUE;
	InitializeTest();
	EnvisionGetCalibrationDir(e_dir);
	sprintf(e_path, "%sDSQCalibration.var", e_dir);
	tester->SetModeVarFile (e_path);
	ddp->Init();
		
	if (slot!=0){
		if (GetSlotType(slot)==TH_SLOT_DSQ){
			result = VerifyDSQ(slot);
		}else
			result = 0;
	}else{
		sprintf(buf,"");
		for (i=0;i< OEM_TESTHEAD_SLOTS;i++){
			if (GetSlotType(i)==TH_SLOT_DSQ){
				if (abort_flag != NULL){
					if (*abort_flag != 0){
						TraceMessage("Aborted.\n", MESSAGE_TYPE_INFO );
						result = 2;
						break;
					}
				}
				flag = VerifyDSQ(i);
				result = result & flag;
				if (flag)
					sprintf(&buf[strlen(buf)], "Slot %d passed.", i);
				else
					sprintf(&buf[strlen(buf)], "Slot %d failed.", i);		
			}
		}
	TraceMessage(buf, MESSAGE_TYPE_INFO);
	}	
		
	delete ddp;
	delete dsq;
	delete dpc;
	delete ovi;
	delete sba;
	return result;
}

#endif

// GLOBALs

UNIX_STATIC BOOL		g_test_failed = false;
UNIX_STATIC UINT		g_HP53131_address;
UNIX_STATIC bool		g_passFlag = true;
UNIX_STATIC char			*gTsetNames[16] = { "Tset1", "Tset2", "Tset3", "Tset4",
							"Tset5", "Tset6", "Tset7", "Tset8",
							"Tset9", "Tset10", "Tset11", "Tset12",
							"Tset13", "Tset14", "Tset15", "Tset16" };
UNIX_STATIC int 			DPCSlotNum[ACTUAL_TESTHEAD_SLOTS];
UNIX_STATIC int				dlogNumber;
UNIX_STATIC DpcSys			*pDPC[ACTUAL_TESTHEAD_SLOTS];
UNIX_STATIC all_delays		g_Delays[MAX_CHAN];

// Local Utilities
UNIX_STATIC void dd_init (void);
UNIX_STATIC BOOL Init_AC_Cal ( void );
UNIX_STATIC void delay_func_setup (void);
UNIX_STATIC void level_func_setup (void);
UNIX_STATIC BOOL cal_find_edges_Cmp( int slot, int chan_0base, double *delay_start_rise, 
							double *delay_start_fall, double *delay_end_rise, double *delay_end_fall );
UNIX_STATIC BOOL cal_find_edges_Drv( int slot, int chan_0base, double *start_rise, double *start_fall,
							double *end_rise, double *end_fall );
UNIX_STATIC void Make_Ac_Cal_Measurements_Positive ( void );
UNIX_STATIC BOOL readTMUavg( double *mean, double *spread, double *std_dev);

// GPIB
UNIX_STATIC BOOL HP53132A_init ( void );
UNIX_STATIC void HP53132A_NPW_setup( void );
UNIX_STATIC void HP53132A_PPW_setup( void );
UNIX_STATIC void HP53132A_Freq_setup( void );
UNIX_STATIC void HP53132A_readMean( double *result);
UNIX_STATIC void HP53132A_Read( double *result );

BOOL VerifyDSQ(int slot) {
  char			buff[128];
//  char			Chan_Name[128];
  char			Pin_Name[128];
  short 		i,j,k;
  unsigned short	error_code=0;
  int			dpcCount,slot_num;
  int			intStatus, testNum = 0;;
  double		error_value,HP_result;

  StiDpcBoard		dpcBoard;
  StiFlashHeader	dutHeader;
  StiFlashHeader	eeProm;

  // TMU Verify Var's
  struct
  {
	int				start_chan;
	int				stop_chan;
	DDP_TMU_COMP	start_comp;
	DDP_TMU_COMP	stop_comp;
	double			result;
  } rr_error, rr_spread, rr_stddev,		// rise-rise
	ff_error, ff_spread, ff_stddev,		// fall-fall
	rf_error, rf_spread, rf_stddev,
	fr_error, fr_spread, fr_stddev,
	ppw_error, ppw_spread, ppw_stddev,
	npw_error, npw_spread, npw_stddev;

  BOOL			failflag = false;
  char			ChanNameStart[32];
  char			ChanNameStop[32];
  char			*gCompType[2] = { "CompLo", "CompHi" };
  int			i_status;
  int			num_read1,num_read2;
  double		rise_rise_lim,fall_fall_lim,rise_fall_lim;
  double		fall_rise_lim,pos_pw_lim,neg_pw_lim,jitter_lim,freq_acc_lim,freq_ppm_lim;
  double		c0_div,t0_div,complevel_lo,complevel_hi;
  double		mean1,mean2,min1,min2,max1,max2,error;
  double		result,spread,stddev;
  double		pulse_width;
  double		mclk_period,max_freq,gate_time,limit;

  all_delays		ref_Delays[MAX_CHAN];

	// CODE STARTS HERE
	ddp->Init ();			// Reinitialize everything, once per test
	g_passFlag = 1;			// reinit pass flag
	dlogNumber = 100;
	tester->DLog (dlogNumber, "DSQ Verification", INVALID_FLOAT, U_NULL, "STARTED");
	for (i = 0;i < ACTUAL_TESTHEAD_SLOTS;i++) {
		DPCSlotNum[i] = 0;
		pDPC[i] = NULL;
	}
	// Reset DSQ, DPCs and Program Master Clock
	ddp->Reset();
	ddp->MasterClock( DDP_INTERNAL_CLOCK, MCLOCK_FREQ );
	// Get pin card slots and map pins
	if (dpc_count == 0) {
		sprintf (buff, "NO DPC Detected in the system, ABORTING");
		TraceMessage (buff, MESSAGE_TYPE_FATAL);
		return FALSE;
	}
	if (ddp->ReadEEPromHeader(slot,eeProm) == STISTATUS_OK)
		sprintf (buff, "DSQ in SLOT %d S/N: %s.",slot, eeProm.GetSerialNumber ());
		tester->DLog(0,"DSQ Verify",buff);
	for (i = 0;i < ACTUAL_TESTHEAD_SLOTS;i++)
		pDPC[i] = dpc_cards[i];
	dpcCount = 0;
	for (i = 0;i < ACTUAL_TESTHEAD_SLOTS;i++) {
		if (dpc->IsDpc(i)) {
			if (ddp->MapPinCard(dpcCount + 1, i ) != STISTATUS_OK) {
				tester->SetFailed ();
				tester->DLog (dlogNumber, "Map Pin Card", INVALID_FLOAT, U_NULL, "FAILED");
				return FALSE;
			}
			DPCSlotNum[dpcCount] = i;
			dpcBoard = (StiDpcBoard&) *dpc->GetBoard(DPCSlotNum[dpcCount]);
			if (&dpcBoard) {
				dpcBoard.SetCalibrated(NOT_RUN);
				if (dpc->ReadEEPromHeader(DPCSlotNum[dpcCount],eeProm)==STISTATUS_OK) {
					dpcBoard.GetCalibration()->SetSbbSerialNumber(eeProm.GetSerialNumber());
					sprintf (buff,"DPC Slot %d S/N: %s", DPCSlotNum[dpcCount], eeProm.GetSerialNumber());
					tester->DLog(0,"DSQ Calibration",buff);
				}
				else {
					tester->SetFailed ();
					tester->DLog (dlogNumber, "Map Pin Card", INVALID_FLOAT, U_NULL, "FAILED");
					return FALSE;
				}
			}
			pDPC[dpcCount] = dpc_cards[dpcCount];
			dpcCount++;
		}
	}

	sprintf (buff,DSQ_VER_VERSION_NUMBER);
	tester->DLog(0,"DSQ Verify Rev.#",buff);
	for (i = 0; i < dpc_count; i++) {	// For every Board in the Card Cage
		pDPC[i] = (dpc_cards[i]);
		for (j = 1; j <= 16; j++) { 	// Map All 16 Channels
			// Mapped (Virtual) Pin, Slot Number, Physical Pin
			if (ddp->MapDUTPin( ((i * 16) + j) , (DPCSlotNum[i]), j ) != STISTATUS_OK) {
				tester->SetFailed ();
				tester->DLog (dlogNumber, "Map DUT Pin", INVALID_FLOAT, U_NULL, "FAILED");
				return FALSE;
			}
		}
	}
	// Before we start - get and save the cal. constants
	for (i = 0; i < (16 * dpc_count);) {
		slot_num = DPCSlotNum[i/16];
		dpcBoard = (StiDpcBoard&) *dpc->GetBoard(slot_num);
		for (j=0;j<16;j++) {
			ref_Delays[i].CmpStartRise = dpcBoard.GetCalibration()->GetPinDelay (j, DDP_COMPARE_START);
			ref_Delays[i].CmpEndRise = dpcBoard.GetCalibration()->GetPinDelay (j, DDP_COMPARE_END);
			ref_Delays[i].DrvStartRise = dpcBoard.GetCalibration()->GetPinDelay (j, DDP_DRIVE_START_RISE);
			ref_Delays[i].DrvStartFall = dpcBoard.GetCalibration()->GetPinDelay (j, DDP_DRIVE_START_FALL);
			ref_Delays[i].DrvEndRise = dpcBoard.GetCalibration()->GetPinDelay (j, DDP_DRIVE_END_RISE);
			ref_Delays[i].DrvEndFall = dpcBoard.GetCalibration()->GetPinDelay (j, DDP_DRIVE_END_FALL);
			i++;
		}
	}
	const char *patPath = tester->GetFilePath(DSQ_VERIFY_PATTERN_NAME);
	ddp->PatternLoad(patPath);			// Load Pattern so we can set levels, delays and formats
	ddp->PatternCurrent(patPath);
	dd_init();		// Set up the levels, delays and formats
	if (tester->GetModeVarBool (FACTORY_TEST_MODE)) {
		tester->DLog(0, "DSQ Calibration","FACTORY_TEST_MODE ON");
		tester->DLogMode (DLOG_MODE_IMMEDIATE);
	}
	else
		tester->DLog(0, "DSQ Calibration","FACTORY_TEST_MODE OFF");
	if (tester->GetModeVarBool (SKIP_TMU_TEST))
		tester->DLog(0, "DSQ Calibration","SKIP_TMU_TEST ON");
	else
		tester->DLog(0, "DSQ Calibration","SKIP_TMU_TEST OFF");
	if (tester->GetModeVarBool (SKIP_DSQ_TEST))
		tester->DLog(0, "DSQ Calibration","SKIP_DSQ_TEST ON");
	else
		tester->DLog(0, "DSQ Calibration","SKIP_DSQ_TEST OFF");
	// Run AC Calibrate DPC Boards
	// Check for DUT LOAD Board
	sba->ReadEEPromHeader  (0,dutHeader,INV_EEPROM_DUT_MAIN);
	// If DUT LOAD Board not detected ask
	if (strcmp("974-0219",dutHeader.GetPartNumber()) != 0) {
		intStatus = tester->PromptBox("DUT LOAD Board NOT FOUND, CONTINUE-YES, ABORT-NO",PB_YESNO);
		if (intStatus != PBR_YES)
			return false;
	}
	StiDsqBoard& dsqBoard = (StiDsqBoard&) *dsq->GetBoard(slot);
	if (dsqBoard.GetCalibrated() == NOT_RUN) {			// We do not verify without calibration
		tester->SetFailed ();
		tester->DLog (dlogNumber, "DSQ NOT CALIBRATED", INVALID_FLOAT, U_NULL, "ABORT");
		return FALSE;
	}
	Init_AC_Cal ( );									// Clean tables and stop any pattern (JIC)
	ddp->ClearRelays();
	ddp->PinRelayState( "Allpins", DDP_DRIVE_SENSE );	 // to the Super Node
	ddp->SetUserPinControl( "Allpins", DDP_LOAD_OFF );
	sba->WriteDutBusRegister(1,0x00);	// Open the GND relay on the DUT LAD BOARD
	WaitmSec( 10 );
	if (!tester->GetModeVarBool ("SkipDSQVerify")) {
		//************** COMPARATOR START & END EDGES **********************
		testNum = 1000;
		sprintf (buff,"Error +/ 5 nS");
		tester->DLog (testNum, "CMP Edges",buff);
		for (i = 0; i < (16 * dpc_count); i++) {
			sprintf (buff,"%d",i+1);
			ddp->SetUserPinControl( buff, DDP_DATA_LOW );		// Channel Under Test
			ddp->SetUserPinControl( buff, DDP_DRIVER_ON );
			WaitmSec( 10 );
			if (!cal_find_edges_Cmp( slot, i, &(g_Delays[i].CmpStartRise), &(g_Delays[i].CmpStartFall), &(g_Delays[i].CmpEndRise), &(g_Delays[i].CmpEndFall))) {
				g_passFlag = FALSE;
				tester->SetFailed ();
				sprintf (buff,"Slot %d",slot);
				tester->DLog (AUTONUM, "DSQ CMP Edge",buff);
				return FALSE;
			}
			if ((g_Delays[i].CmpStartRise < 20e-9) || (g_Delays[i].CmpStartFall > 30e-9) ||
				(g_Delays[i].CmpEndRise < 20e-9) || (g_Delays[i].CmpEndFall > 30e-9)){
				sprintf (Pin_Name,"V. Pin %d",i+1);
				g_passFlag &= tester->DLog (AUTONUM, "CMP Start Edge", g_Delays[i].CmpStartRise, 20e-9, 30e-9, U_ns, Pin_Name);
				g_passFlag &= tester->DLog (AUTONUM, "CMP Start Edge", g_Delays[i].CmpStartFall, 20e-9, 30e-9, U_ns, Pin_Name);
				g_passFlag &= tester->DLog (AUTONUM, "CMP Stop  Edge", g_Delays[i].CmpEndRise, 20e-9, 30e-9, U_ns, Pin_Name);
				g_passFlag &= tester->DLog (AUTONUM, "CMP Stop  Edge", g_Delays[i].CmpEndFall, 20e-9, 30e-9, U_ns, Pin_Name);
			}
			sprintf (buff,"%d",i+1);
			ddp->SetPatternPinControl( buff, DDP_DRIVER_ON );	// Release CUT to Pattern Control
			ddp->SetPatternPinControl( buff, DDP_DATA_LOW );	 // cleanup
			ddp->SetPatternPinControl( buff, DDP_DRIVER_ON );
			WaitmSec(5);
		}
		//************** DRIVER START & END EDGES **********************
		testNum = 2000;
		sprintf (buff,"Error +/ 7 nS");
		tester->DLog (testNum, "DRV Start Edge",buff);
		ddp->ClearRelays();
		ddp->PinRelayState( "Allpins", DDP_IDLE );
		sba->WriteDutBusRegister(1,0x02);			// Close GND Relay on DUT LOAD Board
		for (i = 0; i < (16 * dpc_count); i++) {
			sprintf (buff,"%d",i+1);
			ddp->PinRelayState( "Allpins", DDP_IDLE );
			ddp->PinRelayState( buff, DDP_DRIVE_SENSE );	 // drive & comparator
			ddp->SetUserPinControl( "Allpins", DDP_LOAD_OFF );
			WaitmSec( 10 );
			if (!cal_find_edges_Drv( DPCSlotNum[i/16], i, &(g_Delays[i].DrvStartRise), &(g_Delays[i].DrvStartFall),&(g_Delays[i].DrvEndRise),&(g_Delays[i].DrvEndFall)) ) {
				tester->SetFailed ();
				sprintf (buff,"Slot %d, Pin %d",DPCSlotNum[i/16], (i - 16*(dpc_count-1)));
				tester->DLog (AUTONUM, "DSQ DRV Edge",buff);
				return FALSE;
			}
			if ((g_Delays[i].DrvStartRise < -7e-9) || (g_Delays[i].DrvStartRise > 7e-9) || 
				(g_Delays[i].DrvStartFall < -7e-9) || (g_Delays[i].DrvStartFall > 7e-9) ||
				(g_Delays[i].DrvEndRise < -7e-9) || (g_Delays[i].DrvEndRise > 7e-9) ||
				(g_Delays[i].DrvEndFall < -7e-9) || (g_Delays[i].DrvEndFall > 7e-9)) {
				sprintf (Pin_Name,"V. Pin %d",i+1);
				g_passFlag &= tester->DLog (AUTONUM, "DRV Start Rise Edge", g_Delays[i].DrvStartRise, -7e-9, 7e-9, U_ns,Pin_Name );
				g_passFlag &= tester->DLog (AUTONUM, "DRV Start Fall  Edge", g_Delays[i].DrvStartFall, -7e-9, 7e-9, U_ns,Pin_Name);
				g_passFlag &= tester->DLog (AUTONUM, "DRV Stop Rise Edge", g_Delays[i].DrvEndRise, -7e-9, 7e-9, U_ns,Pin_Name);
				g_passFlag &= tester->DLog (AUTONUM, "DRV Stop Fall Edge", g_Delays[i].DrvEndFall, -7e-9, 7e-9, U_ns,Pin_Name);
			}
			ddp->OnePinRelay ( "Allpins", i+1, DDP_DRIVER_CONNECT, DDP_RELAY_OPEN );
			ddp->OnePinRelay ( "Allpins", i+1, DDP_DUT_CONNECT, DDP_RELAY_OPEN );
			WaitmSec(5);
		}
		sba->WriteDutBusRegister(1,0x00);	// Open the GND relay on the DUT LAD BOARD
		WaitmSec(10);
		//************** Adjust Drive delays **********************
		if (!g_passFlag) {
				return g_passFlag;
		}
		Make_Ac_Cal_Measurements_Positive();
		for (i = 0; i < (16 * dpc_count);) {
			slot_num = DPCSlotNum[i/16];
			for (j=0;j<16;j++) {
				sprintf (Pin_Name,"V. Pin %d",i+1);
				dpc->SetPinDelay (slot_num, j, DDP_DRIVE_START_RISE, g_Delays[i].DrvStartRise);
				g_passFlag &= tester->DLog (AUTONUM, "DRV Start Rise Edge", g_Delays[i].DrvStartRise, -7e-9, 7e-9, U_ns,Pin_Name );
				dpc->SetPinDelay (slot_num, j, DDP_DRIVE_START_FALL, g_Delays[i].DrvStartFall);
				g_passFlag &= tester->DLog (AUTONUM, "DRV Start Fall  Edge", g_Delays[i].DrvStartFall, -7e-9, 7e-9, U_ns,Pin_Name);
				dpc->SetPinDelay (slot_num, j, DDP_DRIVE_END_RISE, g_Delays[i].DrvEndRise);
				g_passFlag &= tester->DLog (AUTONUM, "DRV Stop Rise Edge", g_Delays[i].DrvEndRise, -7e-9, 7e-9, U_ns,Pin_Name);
				dpc->SetPinDelay (slot_num, j, DDP_DRIVE_END_FALL, g_Delays[i].DrvEndFall);
				g_passFlag &= tester->DLog (AUTONUM, "DRV Stop Fall Edge", g_Delays[i].DrvEndFall, -7e-9, 7e-9, U_ns,Pin_Name);
				i++;
			}
		}
		dsqBoard.SetCalibrated(PASSED);
		// add positive shifted drv edges in DPC_Cal_Data to Tset delays
		for (i = 0; i < 16; i++)
			ddp->Delays( "Allpins", gTsetNames[i],   DDP_DRIVE,	0.0*1e-9,  100.0*1e-9, true );
		ddp->ClearRelays();
		ddp->PinRelayState( "Allpins", DDP_DRIVE_SENSE ); 	// to the Super Node
		ddp->SetUserPinControl( "Allpins", DDP_LOAD_OFF );
		//************** Re-Run COMPARATOR START & END EDGES **********************
		testNum = 3000;
		sprintf (buff,"Error +/ 5 nS");
		tester->DLog (testNum, "CMP Edges",buff);
		for (i = 0; i < (16 * dpc_count); i++) {
			sprintf (buff,"%d",i+1);
			ddp->SetUserPinControl( buff, DDP_DATA_LOW );
			ddp->SetUserPinControl( buff, DDP_DRIVER_ON );
			WaitmSec(10);
			if ( !cal_find_edges_Cmp( slot, i, &(g_Delays[i].CmpStartRise), &(g_Delays[i].CmpStartFall), &(g_Delays[i].CmpEndRise), &(g_Delays[i].CmpEndFall)) ) {
				tester->SetFailed ();
				sprintf (buff,"Slot %d",slot);
				tester->DLog (AUTONUM, "DSQ CMP Edge",buff);
				return FALSE;
			}
			sprintf (Pin_Name,"V. Pin %d",i+1);
			g_passFlag &= tester->DLog (AUTONUM, "CMP Start Rise Edge", g_Delays[i].CmpStartRise, 10e-9, 40e-9, U_ns, Pin_Name);
			g_passFlag &= tester->DLog (AUTONUM, "CMP Start FallEdge", g_Delays[i].CmpStartFall, 10e-9, 40e-9, U_ns, Pin_Name);
			g_passFlag &= tester->DLog (AUTONUM, "CMP Stop Rise Edge", g_Delays[i].CmpEndRise, 10e-9, 40e-9, U_ns, Pin_Name);
			g_passFlag &= tester->DLog (AUTONUM, "CMP Stop Fall Edge", g_Delays[i].CmpEndFall, 10e-9, 40e-9, U_ns, Pin_Name);
			sprintf (buff,"%d",i+1);
			ddp->SetPatternPinControl( buff, DDP_DATA_LOW ); 	// cleanup
			ddp->SetPatternPinControl( buff, DDP_DRIVER_ON );
		}
		ddp->SetPatternPinControl( "Allpins", DDP_LOAD_ON );
		// Switch back to last calibration results
		for (i = 0; i < (16 * dpc_count);) {
			slot_num = DPCSlotNum[i/16];
			for (j=0;j<16;j++) {
				dpc->SetPinDelay (slot_num, j, DDP_DRIVE_START_RISE, ref_Delays[i].DrvStartRise);
				dpc->SetPinDelay (slot_num, j, DDP_DRIVE_START_FALL, ref_Delays[i].DrvStartFall);
				dpc->SetPinDelay (slot_num, j, DDP_DRIVE_END_RISE, ref_Delays[i].DrvEndRise);
				dpc->SetPinDelay (slot_num, j, DDP_DRIVE_END_FALL, ref_Delays[i].DrvEndFall);
				i++;
			}
		}
		// Calculate and DLOG Errors
		testNum = 4000;
		tester->DLog (testNum, "DSQ Verify", "Verify Results");
		for (i = 0; i < (16 * dpc_count);) {				// Virtual pins
			slot_num = DPCSlotNum[i/16];
			dpcBoard = (StiDpcBoard&) *dpc->GetBoard(slot_num);
			for (j=0;j<16;j++) {								// For every board check 16 pins x 6 sets
				sprintf (Pin_Name, "Slot %d Pin %d",slot_num,j+1);
				error_value = dpcBoard.GetCalibration()->GetPinDelay (j, DDP_COMPARE_START);
				error_value -= g_Delays[i].CmpStartRise;
				g_passFlag &= tester->DLog (AUTONUM, "CMP Start Edge", error_value, -2e-9, 2e-9, U_ns, Pin_Name);
				error_value = dpcBoard.GetCalibration()->GetPinDelay (j, DDP_COMPARE_END);
				error_value -= g_Delays[i].CmpEndRise;
				g_passFlag &= tester->DLog (AUTONUM, "CMP End Edge", error_value, -2e-9, 2e-9, U_ns, Pin_Name);
				error_value = dpcBoard.GetCalibration()->GetPinDelay (j, DDP_DRIVE_START_RISE);
				error_value -= g_Delays[i].DrvStartRise;
				g_passFlag &= tester->DLog (AUTONUM, "DRV Start Rise", error_value, -2e-9, 2e-9, U_ns, Pin_Name);
				error_value = dpcBoard.GetCalibration()->GetPinDelay (j, DDP_DRIVE_START_FALL);
				error_value -= g_Delays[i].DrvStartFall;
				g_passFlag &= tester->DLog (AUTONUM, "DRV Start Fall", error_value, -2e-9, 2e-9, U_ns, Pin_Name);
				error_value = dpcBoard.GetCalibration()->GetPinDelay (j, DDP_DRIVE_END_RISE);
				error_value -= g_Delays[i].DrvEndRise;
				g_passFlag &= tester->DLog (AUTONUM, "DRV End Rise", error_value, -2e-9, 2e-9, U_ns, Pin_Name);
				error_value = dpcBoard.GetCalibration()->GetPinDelay (j, DDP_DRIVE_END_FALL);
				error_value -= g_Delays[i].DrvEndFall;
				g_passFlag &= tester->DLog (AUTONUM, "DRV End Fall", error_value, -2e-9, 2e-9, U_ns, Pin_Name);
				i++;
			}
		}
		const char *patPath = tester->GetFilePath(DSQ_VERIFY_PATTERN_NAME);
		ddp->PatternUnLoad(patPath);
		if (g_passFlag)
			tester->DLog (0,"DSQ Verify","PASSED");
	}
	// ************************************************************
	// ********************* TMU VERIFICATION *********************
	// ************************************************************
	if (!tester->GetModeVarBool ("SkipTMUVerify") && tester->GetModeVarBool ("FactoryModeON")) {
		testNum = 2000;
//		if (!HP53132A_init ()) {
//			tester->DLog (testNum, "TMU_Verify","Meter not found - not RUN");
//			return g_passFlag;
//		}
		ddp->ForceIdle ();
		sba->WriteDutBusRegister(1,0x00);	// Open the GND relay on the DUT LOAD BOARD
		sba->WriteDutBusRegister(1,0x08);	// Close the relay to SMA connector
		WaitmSec (10);
		const char *patPath = tester->GetFilePath(TMU_VERIFY_PATTERN_NAME);
		ddp->PatternLoad(patPath);			//default = use LVM
		ddp->PatternCurrent(patPath);
		dd_init();					// Set up the levels, delays and formats
		// I trust my definitions rather than mode variables...
		rise_rise_lim = RISE_RISE_LIMIT;
		fall_fall_lim = FALL_FALL_LIMIT;
		rise_fall_lim = RISE_FALL_LIMIT;
		fall_rise_lim = FALL_RISE_LIMIT;
		pos_pw_lim = POS_PW_LIMIT;
		neg_pw_lim = NEG_PW_LIMIT;
		jitter_lim = JITTER_LIMIT;
		freq_acc_lim = FREQ_ACC_LIMIT;
		freq_ppm_lim = FREQ_PPM_LIMIT;
		if (tester->GetModeVarBool (FACTORY_TEST_MODE)) {
			rise_rise_lim *= FACTORY_MODE_CORRECTION;
			fall_fall_lim *= FACTORY_MODE_CORRECTION;
			rise_fall_lim *= FACTORY_MODE_CORRECTION;
			fall_rise_lim *= FACTORY_MODE_CORRECTION;
			pos_pw_lim *= FACTORY_MODE_CORRECTION;
			neg_pw_lim *= FACTORY_MODE_CORRECTION;
			jitter_lim *= FACTORY_MODE_CORRECTION;
			freq_acc_lim *= FACTORY_MODE_CORRECTION;
			freq_ppm_lim *= FACTORY_MODE_CORRECTION;
		}
		ddp->Delays( "Allpins", "Tset1", DDP_HIZ, 0.0, 4e-4 );	// 1 sec: driver always on
		ddp->PinRelayState( "Allpins", DDP_DRIVE_SENSE ); 	// to the Super Node
		ddp->Delays( "Allpins", "Tset1", DDP_DRIVE, 0.0, 50e-6 );
		ddp->Delays( "Allpins", "Tset1", DDP_COMPARE, 0.0, 100.0*1e-9 );
		c0_div = 100;						// 1 MHz (100 MHz MCLK_FREQ)
		t0_div = 1;						// 10 KHz
		ddp->C0Clock( "Tset1", c0_div );
		ddp->T0Clock( "Tset1", t0_div );
		ddp->Delays( "Allpins", "Tset1", DDP_HIZ, 0.0, 4e-4 );	// 1 sec: driver always on
		ddp->SetRef( "Allpins", DDP_VIH, 2.4 );
		ddp->SetRef( "Allpins", DDP_VIL, 0.0 );
		complevel_lo = 0.9;//1.08;
		complevel_hi = 0.9;//1.08;
		ddp->SetRef( "Allpins", DDP_VOL, complevel_lo );
		ddp->SetRef( "Allpins", DDP_VOH, complevel_hi );
		ddp->PinRelayState( "Allpins", DDP_DRIVE_SENSE ); 	// to the Super Node
		sprintf( buff, "Comparator Relative Delays" );
		if (tester->GetModeVarBool ("FactoryModeON")) {
			sprintf( buff, "   All should be near 0.0ns" );
			TraceMessage (buff, MESSAGE_TYPE_INFO);
		}
		//**********************************************************************
		//*********** RISING - RISING AND FALLING - FALLING DELAYS *************
		//**********************************************************************
		if (tester->GetModeVarBool ("FactoryModeON")) {
			sprintf( buff, "RISE-RISE & FALL-FALL DELAYS                meas      spread     stddev" );
			TraceMessage (buff, MESSAGE_TYPE_INFO);
			sprintf( buff, "limits, r-r, f-f: %7.3f, %7.3f", rise_rise_lim, fall_fall_lim );
			TraceMessage (buff, MESSAGE_TYPE_INFO);
		}
		rr_error.result = 0.0;
		rr_spread.result = 0.0;
		rr_stddev.result = 0.0;
		ff_error.result = 0.0;
		ff_spread.result = 0.0;
		ff_stddev.result = 0.0;
		ddp->ForceIdle();
		mean1 = min1 = max1 = 0.0;
		mean2 = min2 = max2 = 0.0;
		num_read1 = num_read2 = 0;
		ddp->Format( "Allpins", DDP_RZ );
		WaitmSec ( 5 );					// Just in Case
		ddp->TMUResetTMU ();
		for (i = 0; i < (16 * dpc_count); i++) {	// chan[i] CompHigh/CompLow to Start
			sprintf (ChanNameStart, "%d",i+1);
			ddp->Format( ChanNameStart, DDP_LO );
			for (j = 0; j <(16 * dpc_count); j++) {	// chan[j] CompHigh/CompLow to Stop
				sprintf (ChanNameStop, "%d",j+1);
				ddp->Format( ChanNameStop, DDP_LO );
				ddp->SetUserPinControl( "Allpins", DDP_LOAD_OFF );
				WaitmSec (10);
				//******* RISING-RISING chan[i] CompHi = START,chan[j] CompHigh to STOP ***********
				i_status = ddp->TMUDelay (
					DDP_TMU_PATTERN_ARM,	// TMU trigger
					ChanNameStart,			// START Channel
					DDP_TMU_RISING,			// start event
					ChanNameStop,			// STOP Channel 
					DDP_TMU_RISING,			// STOP Edge
					DDP_TMU_COMP_HIGH,		// START comparator
					DDP_TMU_COMP_HIGH,		// STOP comparator
					0.000000,				// hold off time value
					1.0e-9	 				// expected time
				);
				mean1 = 0.0;
				for (k = 0; k < NUM_TMU_AVG;k++) {
					ddp->BurstEnableAt( "One_Of_4" );
					WaitmSec (1);
					if (ddp->TMUMeasure( &result, 1e-3, true ) != 0) {
						ddp->TMULastError ( &error_code );
						tester->SetFailed ();
						sprintf( buff, "RISE/RISE Start %2d Stop %2d FAILED",i+1,j+1);
						tester->DLog (AUTONUM, "TMU Measure Error", error_code, U_HEX16, buff);
					}
					mean1 += result;
					ddp->ForceIdle ();
					ddp->TMUArm ();
				}
				result = mean1/(double)NUM_TMU_AVG;
				result *= 1.0e9;			//convert to ns
				spread *= 1.0e9;
				stddev *= 1.0e9;
				sprintf( buff, "Start %2d Stop %2d",i+1,j+1);
				g_passFlag &= tester->DLog (AUTONUM, "TMU RISE-Hi/Hi", result*1.0e-9, -rise_rise_lim*1.0e-9, rise_rise_lim*1.0e-9, U_ns, buff );
				if (g_passFlag == false) {
					sprintf( buff, "Chan %2d CompHiRISE - Chan %2d CompHiRISE: %7.3f ns %7.3f ns %7.3f ns",
									(i + 1), (j + 1), result, spread, stddev );
					if (tester->GetModeVarBool ("FactoryModeON"))
						TraceMessage (buff, MESSAGE_TYPE_FATAL);
				}
				ddp->ForceIdle ();					// Clean Up
				WaitmSec (10);
				ddp->TMUResetTMU ();
				//******* RISING-RISING chan[i] CompHi = START,chan[j] CompLow to STOP ***********
				i_status = ddp->TMUDelay (
					DDP_TMU_PATTERN_ARM,	// TMU trigger
					ChanNameStart,			// START Channel
					DDP_TMU_RISING,			// start edge event
					ChanNameStop,			// STOP Channel 1,2,3,..lastchan
					DDP_TMU_RISING,			// stop edge event
					DDP_TMU_COMP_HIGH,		// comparator to start measure
					DDP_TMU_COMP_LOW,		// comparator to stop measure
					0.000000,				// hold off time value
					1.0e-9	 				// expected time
				);
				mean1 = 0.0;
				for (k = 0; k < NUM_TMU_AVG;k++) {
					ddp->BurstEnableAt( "One_Of_4" );
					WaitmSec (1);
					if (ddp->TMUMeasure( &result, 1e-3, true ) != 0) {
						ddp->TMULastError ( &error_code );
						tester->SetFailed ();
						sprintf( buff, "RISE/RISE Start %2d Stop %2d FAILED",i+1,j+1);
						tester->DLog (AUTONUM, "TMU Verify", buff);
					}
					mean1 += result;
					ddp->ForceIdle ();
					ddp->TMUArm ();
				}
				result *= 1.0e9;					// convert to ns
				spread *= 1.0e9;
				stddev *= 1.0e9;
				sprintf( buff, "Start %2d Stop %2d",i+1,j+1);
				g_passFlag &= tester->DLog (AUTONUM, "TMU RISE-Hi/Lo", result*1e-9, -rise_rise_lim*1e-9, rise_rise_lim*1e-9, U_ns, buff );
				ddp->ForceIdle ();					// Clean Up
				WaitmSec (10);
				ddp->TMUResetTMU ();
				//******* RISING-RISING chan[i] CompLo = START,chan[j] CompHigh to STOP ***********
			i_status = ddp->TMUDelay (
				DDP_TMU_PROG_ARM,		// TMU trigger
				ChanNameStart,			// START Channel
				DDP_TMU_RISING,			// start event
				ChanNameStop,			// STOP Channel 
				DDP_TMU_RISING,			// STOP Edge
				DDP_TMU_COMP_LOW,		// START comparator
				DDP_TMU_COMP_HIGH,		// STOP comparator
				0.000000,				// hold off time value
				1.0e-9, 				// expected time
				true					// calflag
			);
			WaitmSec (5);				// ARM to take place
			i_status &= readTMUavg( &result, &spread, &stddev );
			if (i_status == 0) {
				result *= 1.0e9;		//convert to ns
				spread *= 1.0e9;
				stddev *= 1.0e9;
				sprintf( buff, "Start %2d Stop %2d",i+1,j+1);
				g_passFlag &= tester->DLog (AUTONUM, "TMU RISE-RISE", result, NEGATIVE_TMU_MEASURE_LIMIT, rise_rise_lim, U_ns, buff );
				if (g_passFlag == false) {
					sprintf( buff, "Chan %2d CompLoRISE - Chan %2d CompHiRISE: %7.3f ns %7.3f ns %7.3f ns",
								(i + 1), (j + 1), result, spread, stddev );
					if (tester->GetModeVarBool ("FactoryModeON"))
						TraceMessage (buff, MESSAGE_TYPE_FATAL);
				}
				if (result > max1)
					max1 = result;
				if (result < min1)
					min1 = result;
				mean1 += result;
				++num_read1;
				if (fabs(result) > fabs(rr_error.result)) {
					rr_error.result = result;
					rr_error.start_chan = (i + 1);
					rr_error.stop_chan = (j + 1);
					rr_error.start_comp = DDP_TMU_COMP_LOW;
					rr_error.stop_comp = DDP_TMU_COMP_HIGH;
				}
				if (fabs(spread) > fabs(rr_spread.result)) {
					rr_spread.result = spread;
					rr_spread.start_chan = (i + 1);
					rr_spread.stop_chan = (j + 1);
					rr_spread.start_comp = DDP_TMU_COMP_LOW;
					rr_spread.stop_comp = DDP_TMU_COMP_HIGH;
				}
				if (fabs(stddev) > fabs(rr_stddev.result)) {
					rr_stddev.result = stddev;
					rr_stddev.start_chan = (i + 1);
					rr_stddev.stop_chan = (j + 1);
					rr_stddev.start_comp = DDP_TMU_COMP_LOW;
					rr_stddev.stop_comp = DDP_TMU_COMP_HIGH;
				}
			}
/*
// DEBUG
			//******* RISING-RISING chan[i] CompLow = START,chan[j] CompLow to STOP ***********
			ddp->TMUResetTMU ();
			WaitmSec (10);
			i_status = ddp->TMUDelay (
				DDP_TMU_PROG_ARM,		// TMU trigger
				ChanNameStart,			// Channel 1 to START
				DDP_TMU_RISING,			// edge start event for the 1st channel
				ChanNameStop,			// Channel 1,2,3,..lastchan to STOP
				DDP_TMU_RISING,			// edge start event for the 2nd channel
				DDP_TMU_COMP_LOW,		// comparator to start measure
				DDP_TMU_COMP_LOW,		// comparator to stop measure
				0.000000,				// hold off time value
				1.0e-9, 				// expected time
				true					// calflag
			);
			WaitmSec (10);
			i_status &= readTMUavg( &result, &spread, &stddev );
			if (i_status == 0)  {
				result *= 1.0e9;					// convert to ns
				spread *= 1.0e9;
				stddev *= 1.0e9;
				sprintf( buff, "Start %2d Stop %2d",i+1,j+1);
				g_passFlag &= tester->DLog (AUTONUM, "TMU RISE-RISE", result, NEGATIVE_TMU_MEASURE_LIMIT, rise_rise_lim, U_ns, buff );
				if (!g_passFlag) {
					sprintf( buff, "Chan %2d CompLoRISE - Chan %2d CompLoRISE: %7.3f ns %7.3f ns %7.3f ns",
												(i + 1), (j + 1), result, spread, stddev);
					if (tester->GetModeVarBool ("FactoryModeON"))
						TraceMessage (buff, MESSAGE_TYPE_FATAL);
				}
				if (result > max1)
					max1 = result;
				if (result < min1)
					min1 = result;
				mean1 += result;
				++num_read1;
				if (fabs(result) > fabs(rr_error.result)) {
					rr_error.result = result;
					rr_error.start_chan = (i + 1);
					rr_error.stop_chan = (j + 1);
					rr_error.start_comp = DDP_TMU_COMP_LOW;
					rr_error.stop_comp = DDP_TMU_COMP_LOW;
				}
				if (fabs(spread) > fabs(rr_spread.result)) {
					rr_spread.result = spread;
					rr_spread.start_chan = (i + 1);
					rr_spread.stop_chan = (j + 1);
					rr_spread.start_comp = DDP_TMU_COMP_LOW;
					rr_spread.stop_comp = DDP_TMU_COMP_LOW;
				}
				if (fabs(stddev) > fabs(rr_stddev.result)) {
					rr_stddev.result = stddev;
					rr_stddev.start_chan = (i + 1);
					rr_stddev.stop_chan = (j + 1);
					rr_stddev.start_comp = DDP_TMU_COMP_LOW;
					rr_stddev.stop_comp = DDP_TMU_COMP_LOW;
				}
			}
			//******* FALLING-FALLING chan[i] CompHi = START,chan[j] CompHigh to STOP ***********
			ddp->TMUResetTMU ();
			WaitmSec (10);
			i_status = ddp->TMUDelay (
				DDP_TMU_PROG_ARM,	// TMU trigger
				ChanNameStart,		// START Channel
				DDP_TMU_FALLING,	// start event
				ChanNameStop,		// STOP Channel 
				DDP_TMU_FALLING,	// STOP Edge
				DDP_TMU_COMP_HIGH,	// START comparator
				DDP_TMU_COMP_HIGH,	// STOP comparator
				0.000000,			// hold off time value
				1.0e-9, 			// expected time
				true				// calflag
			);
			WaitmSec (10);
			i_status &= readTMUavg( &result, &spread, &stddev );
			if (i_status == 0) {
				result *= 1.0e9;			//convert to ns
				spread *= 1.0e9;
				stddev *= 1.0e9;
				sprintf( buff, "Start %2d Stop %2d",i+1,j+1);
				g_passFlag &= tester->DLog (AUTONUM, "TMU FALL-FALL", result, NEGATIVE_TMU_MEASURE_LIMIT, fall_fall_lim, U_ns, buff );
				if ( !g_passFlag ) {
					sprintf( buff, "Chan %2d CompHiFALL - Chan %2d CompHiFALL: %7.3f ns %7.3f ns %7.3f ns",
												(i + 1), (j + 1), result, spread, stddev);
					if (tester->GetModeVarBool ("FactoryModeON"))
						TraceMessage (buff, MESSAGE_TYPE_FATAL);
				}
				if (result > max2)
					max2 = result;
				if (result < min2)
					min2 = result;
				mean2 += result;
				++num_read2;
				if (fabs(result) > fabs(ff_error.result)) {
					ff_error.result = result;
					ff_error.start_chan = (i + 1);
					ff_error.stop_chan = (j + 1);
					ff_error.start_comp = DDP_TMU_COMP_HIGH;
					ff_error.stop_comp = DDP_TMU_COMP_HIGH;
				}
				if (fabs(spread) > fabs(ff_spread.result)) {
					ff_spread.result = spread;
					ff_spread.start_chan = (i + 1);
					ff_spread.stop_chan = (j + 1);
					ff_spread.start_comp = DDP_TMU_COMP_HIGH;
					ff_spread.stop_comp = DDP_TMU_COMP_HIGH;
				}
				if (fabs(stddev) > fabs(ff_stddev.result)) {
					ff_stddev.result = stddev;
					ff_stddev.start_chan = (i + 1);
					ff_stddev.stop_chan = (j + 1);
					ff_stddev.start_comp = DDP_TMU_COMP_HIGH;
					ff_stddev.stop_comp = DDP_TMU_COMP_HIGH;
				}
			}
			//******* FALLING-FALLING chan[i] CompLo = START,chan[j] CompHigh to STOP ***********
			ddp->TMUResetTMU ();
			WaitmSec (10);
			i_status = ddp->TMUDelay (
				DDP_TMU_PROG_ARM,		// TMU trigger
				ChanNameStart,			// START Channel
				DDP_TMU_FALLING,		// start event
				ChanNameStop,			// STOP Channel 
				DDP_TMU_FALLING,		// STOP Edge
				DDP_TMU_COMP_LOW,		// START comparator
				DDP_TMU_COMP_HIGH,		// STOP comparator
				0.000000,				// hold off time value
				1.0e-9, 				// expected time
				true					// calflag
			);
			WaitmSec (10);
			i_status &= readTMUavg( &result, &spread, &stddev );
			if (i_status == 0) {
				result *= 1.0e9;			//convert to ns
				spread *= 1.0e9;
				stddev *= 1.0e9;
				sprintf( buff, "Start %2d Stop %2d",i+1,j+1);
				g_passFlag &= tester->DLog (AUTONUM, "TMU FALL-FALL", result, NEGATIVE_TMU_MEASURE_LIMIT, fall_fall_lim, U_ns, buff );
				if ( !g_passFlag ) {
					sprintf( buff, "Chan %2d CompHiFALL - Chan %2d CompHiFALL: %7.3f ns %7.3f ns %7.3f ns",
												(i + 1), (j + 1), result, spread, stddev);
					if (tester->GetModeVarBool ("FactoryModeON"))
						TraceMessage (buff, MESSAGE_TYPE_FATAL);
				}
				if (result > max2)
					max2 = result;
				if (result < min2)
					min2 = result;
				mean2 += result;
				++num_read2;
				if (fabs(result) > fabs(ff_error.result)) {
					ff_error.result = result;
					ff_error.start_chan = (i + 1);
					ff_error.stop_chan = (j + 1);
					ff_error.start_comp = DDP_TMU_COMP_LOW;
					ff_error.stop_comp = DDP_TMU_COMP_HIGH;
				}
				if (fabs(spread) > fabs(ff_spread.result)) {
					ff_spread.result = spread;
					ff_spread.start_chan = (i + 1);
					ff_spread.stop_chan = (j + 1);
					ff_spread.start_comp = DDP_TMU_COMP_LOW;
					ff_spread.stop_comp = DDP_TMU_COMP_HIGH;
				}
				if (fabs(stddev) > fabs(ff_stddev.result)) {
					ff_stddev.result = stddev;
					ff_stddev.start_chan = (i + 1);
					ff_stddev.stop_chan = (j + 1);
					ff_stddev.start_comp = DDP_TMU_COMP_LOW;
					ff_stddev.stop_comp = DDP_TMU_COMP_HIGH;
				}
			}
			//******* FALLING-FALLING chan[i] CompHi = START,chan[j] CompLow to STOP ***********
			ddp->TMUResetTMU ();
			WaitmSec (10);
			i_status = ddp->TMUDelay (
				DDP_TMU_PROG_ARM,		// TMU trigger
				ChanNameStart,			// Channel 1 to START
				DDP_TMU_FALLING,		// edge start event for the 1st channel
				ChanNameStop,			// Channel 1,2,3,..lastchan to STOP
				DDP_TMU_FALLING,		// edge start event for the 2nd channel
				DDP_TMU_COMP_HIGH,		// comparator to start measure
				DDP_TMU_COMP_LOW,		// comparator to stop measure
				0.000000,				// hold off time value
				1.0e-9, 				// expected time
				true					// calflag
			);
			WaitmSec (10);
			i_status &= readTMUavg( &result, &spread, &stddev );
			if (i_status == 0) {
				result *= 1.0e9;					// convert to ns
				spread *= 1.0e9;
				stddev *= 1.0e9;
				sprintf( buff, "Start %2d Stop %2d",i+1,j+1);
				g_passFlag &= tester->DLog (AUTONUM, "TMU FALL-FALL", result, NEGATIVE_TMU_MEASURE_LIMIT, fall_fall_lim, U_ns, buff );
				if ( !g_passFlag ) {
					sprintf( buff, "Chan %2d CompHiFALL - Chan %2d CompHiFALL: %7.3f ns %7.3f ns %7.3f ns",
												(i + 1), (j + 1), result, spread, stddev);
					if (tester->GetModeVarBool ("FactoryModeON"))
						TraceMessage (buff, MESSAGE_TYPE_FATAL);
				}
				if (result > max2)
					max2 = result;
				if (result < min2)
					min2 = result;
				mean2 += result;
				++num_read2;
				if (fabs(result) > fabs(ff_error.result)) {
					ff_error.result = result;
					ff_error.start_chan = (i + 1);
					ff_error.stop_chan = (j + 1);
					ff_error.start_comp = DDP_TMU_COMP_HIGH;
					ff_error.stop_comp = DDP_TMU_COMP_LOW;
				}
				if (fabs(spread) > fabs(ff_spread.result)) {
					ff_spread.result = spread;
					ff_spread.start_chan = (i + 1);
					ff_spread.stop_chan = (j + 1);
					ff_spread.start_comp = DDP_TMU_COMP_HIGH;
					ff_spread.stop_comp = DDP_TMU_COMP_LOW;
				}
				if (fabs(stddev) > fabs(ff_stddev.result)) {
					ff_stddev.result = stddev;
					ff_stddev.start_chan = (i + 1);
					ff_stddev.stop_chan = (j + 1);
					ff_stddev.start_comp = DDP_TMU_COMP_HIGH;
					ff_stddev.stop_comp = DDP_TMU_COMP_LOW;
				}
			}
			//******* FALLING-FALLING chan[i] CompLow = START,chan[j] CompLow to STOP ***********
			ddp->TMUResetTMU ();
			WaitmSec (10);
			i_status = ddp->TMUDelay (
				DDP_TMU_PROG_ARM,		// TMU trigger
				ChanNameStart,			// Channel 1 to START
				DDP_TMU_FALLING,		// edge start event for the 1st channel
				ChanNameStop,			// Channel 1,2,3,..lastchan to STOP
				DDP_TMU_FALLING,		// edge start event for the 2nd channel
				DDP_TMU_COMP_LOW,		// comparator to start measure
				DDP_TMU_COMP_LOW,		// comparator to stop measure
				0.000000,				// hold off time value
				1.0e-9, 				// expected time
				true					// calflag
			);
			WaitmSec (10);
			i_status &= readTMUavg( &result, &spread, &stddev );
			if (i_status == 0) {
			result *= 1.0e9;					// convert to ns
				spread *= 1.0e9;
				stddev *= 1.0e9;
				sprintf( buff, "Start %2d Stop %2d",i+1,j+1);
				g_passFlag &= tester->DLog (AUTONUM, "TMU FALL-FALL", result, NEGATIVE_TMU_MEASURE_LIMIT, fall_fall_lim, U_ns, buff );
				if ( !g_passFlag ) {
					sprintf( buff, "Chan %2d CompHiFALL - Chan %2d CompHiFALL: %7.3f ns %7.3f ns %7.3f ns",
												(i + 1), (j + 1), result, spread, stddev);
					if (tester->GetModeVarBool ("FactoryModeON"))
						TraceMessage (buff, MESSAGE_TYPE_FATAL);
				}
				if (result > max2)
					max2 = result;
				if (result < min2)
					min2 = result;
				mean2 += result;
				++num_read2;
				if (fabs(result) > fabs(ff_error.result)) {
					ff_error.result = result;
					ff_error.start_chan = (i + 1);
					ff_error.stop_chan = (j + 1);
					ff_error.start_comp = DDP_TMU_COMP_LOW;
					ff_error.stop_comp = DDP_TMU_COMP_LOW;
				}
				if (fabs(spread) > fabs(ff_spread.result)) {
					ff_spread.result = spread;
					ff_spread.start_chan = (i + 1);
					ff_spread.stop_chan = (j + 1);
					ff_spread.start_comp = DDP_TMU_COMP_LOW;
					ff_spread.stop_comp = DDP_TMU_COMP_LOW;
				}
				if (fabs(stddev) > fabs(ff_stddev.result)) {
					ff_stddev.result = stddev;
					ff_stddev.start_chan = (i + 1);
					ff_stddev.stop_chan = (j + 1);
					ff_stddev.start_comp = DDP_TMU_COMP_LOW;
					ff_stddev.stop_comp = DDP_TMU_COMP_LOW;
				}
			}
*/
			if (j != i)									// Don't touch START Channel
				ddp->Format( ChanNameStop, DDP_RZ );
			WaitmSec (50);
		}		// chan[i], chan[j], next j
	}
	mean1 = mean1 / num_read1;
	mean2 = mean2 / num_read2;
	//*********** RISE - FALL & FALL - RISE DELAYS *************
	sprintf( buff, "**** RISE - FALL & FALL - RISE DELAYS   (meas - HP)   spread    stddev" );
	if (tester->GetModeVarBool ("FactoryModeON"))
		TraceMessage (buff, MESSAGE_TYPE_FATAL);
	sprintf( buff, "limits, r-f, f-r: %7.3f, %7.3f", rise_fall_lim, fall_rise_lim );
	if (tester->GetModeVarBool ("FactoryModeON"))
		TraceMessage (buff, MESSAGE_TYPE_FATAL);
	HP53132A_PPW_setup();
	HP53132A_readMean( &HP_result );
	HP_result *= 1.0e9; 					// convert to ns
	rf_error.result = 0.0;
	rf_spread.result = 0.0;
	rf_stddev.result = 0.0;
	fr_error.result = 0.0;
	fr_spread.result = 0.0;
	fr_stddev.result = 0.0;
	mean1 = min1 = max1 = 0.0;
	mean2 = min2 = max2 = 0.0;
	num_read1 = num_read2 = 0;
  	ddp->Format( "Allpins", DDP_RZ );
	for (i = 0; i < (16 * dpc_count); i++) {	// chan[i] CompHigh/CompLow to Start
		sprintf (ChanNameStart,"%d",i+1);
		for (j = 0; j <(16 * dpc_count); j++) {			// chan[j] CompHigh/CompLow to Stop
			sprintf (ChanNameStop,"%d",j+1);
			ddp->ForceIdle();
			ddp->Format( ChanNameStart, DDP_LO );		// disable driver on this channel
			ddp->Format( ChanNameStop, DDP_LO );
			ddp->SetUserPinControl( "Allpins", DDP_LOAD_OFF );
			ddp->BurstEnableAt( "All_4" ); 	// loop forever: drive 1's on all channels
			WaitmSec ( 10 );
			//******************  RISING - FALLING ******************************
			if (j == 0) { 			//*** only read HP once per 'i' ***
				HP53132A_PPW_setup();
				HP53132A_readMean( &HP_result );
				HP_result *= 1.0e9; 					// convert to ns
				sprintf( buff, "%s START, %s STOP HP53132A Pos PW: %7.3f", ChanNameStart,ChanNameStop, HP_result );
			}
			//******* RISING-FALLING chan[i] CompHi = START,chan[j] CompHigh to STOP ***********
			i_status = ddp->TMUDelay (
				DDP_TMU_PROG_ARM,		// TMU trigger
				ChanNameStart,			// START Channel
				DDP_TMU_RISING,			// start event
				ChanNameStop,			// STOP Channel 
				DDP_TMU_FALLING,		// STOP Edge
				DDP_TMU_COMP_HIGH,		// START comparator
				DDP_TMU_COMP_HIGH,		// STOP comparator
				0.000000,				// hold off time value
				1.0e-9, 				// expected time
				true					// calflag
			);
			i_status &= readTMUavg( &result, &spread, &stddev );
			if (i_status == 0) {
				result *= 1.0e9;			//convert to ns
				error = result - HP_result;
				spread *= 1.0e9;
				stddev *= 1.0e9;
				g_passFlag &= tester->DLog (AUTONUM, "TMU RISE-FALL", fabs(error), NEGATIVE_TMU_MEASURE_LIMIT, rise_fall_lim, U_ns );
				if (g_passFlag == false) {
					sprintf( buff, "Chan %2d CompHiRISE - Chan %2d CompHiFALL: %7.3f ns %7.3f ns %7.3f ns",
									(i + 1), (j + 1), error, spread, stddev);
					if (tester->GetModeVarBool ("FactoryModeON"))
						TraceMessage (buff, MESSAGE_TYPE_FATAL);
				}
				if (error > max1)
					max1 = error;
				if (error < min1)
					min1 = error;
				mean1 += error;
				++num_read1;
				if (fabs(error) > fabs(rf_error.result)) {
					rf_error.result = error;
					rf_error.start_chan = (i + 1);
					rf_error.stop_chan = (j + 1);
					rf_error.start_comp = DDP_TMU_COMP_HIGH;
					rf_error.stop_comp = DDP_TMU_COMP_HIGH;
				}
				if (fabs(spread) > fabs(rf_spread.result)) {
					rf_spread.result = spread;
					rf_spread.start_chan = (i + 1);
					rf_spread.stop_chan = (j + 1);
					rf_spread.start_comp = DDP_TMU_COMP_HIGH;
					rf_spread.stop_comp = DDP_TMU_COMP_HIGH;
				}
				if (fabs(stddev) > fabs(rf_stddev.result)) {
					rf_stddev.result = stddev;
					rf_stddev.start_chan = (i + 1);
					rf_stddev.stop_chan = (j + 1);
					rf_stddev.start_comp = DDP_TMU_COMP_HIGH;
					rf_stddev.stop_comp = DDP_TMU_COMP_HIGH;
				}
			}
			//******* RISING-FALLING chan[i] CompLo = START,chan[j] CompHigh to STOP ***********
			i_status = ddp->TMUDelay (
				DDP_TMU_PROG_ARM,		// TMU trigger
				ChanNameStart,			// START Channel
				DDP_TMU_RISING,			// start event
				ChanNameStop,			// STOP Channel 
				DDP_TMU_FALLING,		// STOP Edge
				DDP_TMU_COMP_LOW,		// START comparator
				DDP_TMU_COMP_HIGH,		// STOP comparator
				0.000000,				// hold off time value
				1.0e-9, 				// expected time
				true					// calflag
			);
			i_status &= readTMUavg( &result, &spread, &stddev );
			if (i_status == 0) {
				result *= 1.0e9;			//convert to ns
				error = result - HP_result;
				spread *= 1.0e9;
				stddev *= 1.0e9;
				g_passFlag &= tester->DLog (AUTONUM, "TMU RISE-FALL", fabs(error), NEGATIVE_TMU_MEASURE_LIMIT, rise_fall_lim, U_ns );
				if (g_passFlag == false) {
					sprintf( buff, "Chan %2d CompLoRISE - Chan %2d CompHiFALL: %7.3f ns %7.3f ns %7.3f ns",
									(i + 1), (j + 1), error, spread, stddev);
					if (tester->GetModeVarBool ("FactoryModeON"))
						TraceMessage (buff, MESSAGE_TYPE_FATAL);
				}
				if (error > max1)
					max1 = error;
				if (error < min1)
					min1 = error;
					mean1 += error;
					++num_read1;
				if (fabs(error) > fabs(rf_error.result)) {
					rf_error.result = error;
					rf_error.start_chan = (i + 1);
					rf_error.stop_chan = (j + 1);
					rf_error.start_comp = DDP_TMU_COMP_LOW;
					rf_error.stop_comp = DDP_TMU_COMP_HIGH;
				}
				if (fabs(spread) > fabs(rf_spread.result)) {
					rf_spread.result = spread;
					rf_spread.start_chan = (i + 1);
					rf_spread.stop_chan = (j + 1);
					rf_spread.start_comp = DDP_TMU_COMP_LOW;
					rf_spread.stop_comp = DDP_TMU_COMP_HIGH;
				}
				if (fabs(stddev) > fabs(rf_stddev.result)) {
					rf_stddev.result = stddev;
					rf_stddev.start_chan = (i + 1);
					rf_stddev.stop_chan = (j + 1);
					rf_stddev.start_comp = DDP_TMU_COMP_LOW;
					rf_stddev.stop_comp = DDP_TMU_COMP_HIGH;
				}
			}
			else			// error
				sprintf( buff, "Chan %2d CompLoRISE - Chan %2d CompHiFALL error", (i + 1), (j + 1) );
			//******* RISING-FALLING chan[i] CompHi = START,chan[j] CompLow to STOP ***********
			i_status = ddp->TMUDelay (
				DDP_TMU_PROG_ARM,		// TMU trigger
				ChanNameStart,			// START Channel
				DDP_TMU_RISING,			// start event
				ChanNameStop,			// STOP Channel 
				DDP_TMU_FALLING,		// STOP Edge
				DDP_TMU_COMP_HIGH,		// START comparator
				DDP_TMU_COMP_LOW,		// STOP comparator
				0.000000,				// hold off time value
				1.0e-9, 				// expected time
				true					// calflag
			);
			i_status &= readTMUavg( &result, &spread, &stddev );
			if (i_status == 0) {
				result *= 1.0e9;			//convert to ns
				error = result - HP_result;
				spread *= 1.0e9;
				stddev *= 1.0e9;
				g_passFlag &= tester->DLog (AUTONUM, "TMU RISE-FALL", fabs(error), NEGATIVE_TMU_MEASURE_LIMIT, rise_fall_lim, U_ns );
				if (g_passFlag == false) {
					sprintf( buff, "Chan %2d CompHiRISE - Chan %2d CompLoFALL: %7.3f ns %7.3f ns %7.3f ns",
									(i + 1), (j + 1), error, spread, stddev);
					if (tester->GetModeVarBool ("FactoryModeON"))
						TraceMessage (buff, MESSAGE_TYPE_FATAL);
				}
				if (error > max1)
					max1 = error;
				if (error < min1)
					min1 = error;
				mean1 += error;
				++num_read1;
				if (fabs(error) > fabs(rf_error.result)) {
					rf_error.result = error;
					rf_error.start_chan = (i + 1);
					rf_error.stop_chan = (j + 1);
					rf_error.start_comp = DDP_TMU_COMP_HIGH;
					rf_error.stop_comp = DDP_TMU_COMP_LOW;
				}
				if (fabs(spread) > fabs(rf_spread.result)) {
					rf_spread.result = spread;
					rf_spread.start_chan = (i + 1);
					rf_spread.stop_chan = (j + 1);
					rf_spread.start_comp = DDP_TMU_COMP_HIGH;
					rf_spread.stop_comp = DDP_TMU_COMP_LOW;
				}
				if (fabs(stddev) > fabs(rf_stddev.result)) {
					rf_stddev.result = stddev;
					rf_stddev.start_chan = (i + 1);
					rf_stddev.stop_chan = (j + 1);
					rf_stddev.start_comp = DDP_TMU_COMP_HIGH;
					rf_stddev.stop_comp = DDP_TMU_COMP_LOW;
				}
			}
			else			// error
				sprintf( buff, "Chan %2d CompHiRISE - Chan %2d CompLoFALL error", (i + 1), (j + 1) );
			//******* RISING-FALLING chan[i] CompLow = START,chan[j] CompLow to STOP ***********
			i_status = ddp->TMUDelay (
				DDP_TMU_PROG_ARM,		// TMU trigger
				ChanNameStart,			// START Channel
				DDP_TMU_RISING,			// start event
				ChanNameStop,			// STOP Channel 
				DDP_TMU_FALLING,		// STOP Edge
				DDP_TMU_COMP_LOW,		// START comparator
				DDP_TMU_COMP_LOW,		// STOP comparator
				0.000000,				// hold off time value
				1.0e-9, 				// expected time
				true					// calflag
			);
			i_status &= readTMUavg( &result, &spread, &stddev );
			if (i_status == 0) {
				result *= 1.0e9;			//convert to ns
				error = result - HP_result;
				spread *= 1.0e9;
				stddev *= 1.0e9;
				g_passFlag &= tester->DLog (AUTONUM, "TMU RISE-FALL", fabs(error), NEGATIVE_TMU_MEASURE_LIMIT, rise_fall_lim, U_ns );
				if (g_passFlag == false) {
					sprintf( buff, "Chan %2d CompLoRISE - Chan %2d CompLoFALL: %7.3f ns %7.3f ns %7.3f ns",
									(i + 1), (j + 1), error, spread, stddev);
					if (tester->GetModeVarBool ("FactoryModeON"))
						TraceMessage (buff, MESSAGE_TYPE_FATAL);
				}
				if (error > max1)
					max1 = error;
				if (error < min1)
					min1 = error;
				mean1 += error;
				++num_read1;
				if (fabs(error) > fabs(rf_error.result)) {
					rf_error.result = error;
					rf_error.start_chan = (i + 1);
					rf_error.stop_chan = (j + 1);
					rf_error.start_comp = DDP_TMU_COMP_LOW;
					rf_error.stop_comp = DDP_TMU_COMP_LOW;
				}
				if (fabs(spread) > fabs(rf_spread.result)) {
					rf_spread.result = spread;
					rf_spread.start_chan = (i + 1);
					rf_spread.stop_chan = (j + 1);
					rf_spread.start_comp = DDP_TMU_COMP_LOW;
					rf_spread.stop_comp = DDP_TMU_COMP_LOW;
				}
				if (fabs(stddev) > fabs(rf_stddev.result)) {
					rf_stddev.result = stddev;
					rf_stddev.start_chan = (i + 1);
					rf_stddev.stop_chan = (j + 1);
					rf_stddev.start_comp = DDP_TMU_COMP_LOW;
					rf_stddev.stop_comp = DDP_TMU_COMP_LOW;
				}
			}
			else			// error
				sprintf( buff, "Chan %2d CompLoRISE - Chan %2d CompLoFALL error", (i + 1), (j + 1) );
			//******************  FALLING - RISING ******************************
			ddp->ForceIdle();
			ddp->Format( "Allpins", DDP_RZC );			// complement = invert for Neg PW
			ddp->Format( ChanNameStart, DDP_LO );		// disable driver on this channel
			ddp->Format( ChanNameStop, DDP_LO );
			ddp->BurstEnableAt( "All_4" ); 	// loop forever: drive 1's on all channels
			WaitmSec ( 1 );
			if (j == 0) { 			//*** only read HP once per 'i' ***
				HP53132A_NPW_setup();
				HP53132A_readMean( &HP_result );
				HP_result *= 1.0e9; 					// convert to ns
				sprintf( buff, "%s START, %s STOP HP53132A Neg PW: %7.3f", ChanNameStart,
								ChanNameStop, HP_result );
			}
			//******* FALLING-RISING chan[i] CompHi = START,chan[j] CompHigh to STOP ***********
			i_status = ddp->TMUDelay (
				DDP_TMU_PROG_ARM,		// TMU trigger
				ChanNameStart,			// START Channel
				DDP_TMU_FALLING,		// start event
				ChanNameStop,			// STOP Channel 
				DDP_TMU_RISING,			// STOP Edge
				DDP_TMU_COMP_HIGH,		// START comparator
				DDP_TMU_COMP_HIGH,		// STOP comparator
				0.000000,				// hold off time value
				1.0e-9, 				// expected time
				true					// calflag
			);
			i_status &= readTMUavg( &result, &spread, &stddev );
			if (i_status == 0) {
				result *= 1.0e9;			//convert to ns
				error = result - HP_result;
				spread *= 1.0e9;
				stddev *= 1.0e9;
				g_passFlag &= tester->DLog (AUTONUM, "TMU RISE-FALL", fabs(error), NEGATIVE_TMU_MEASURE_LIMIT, fall_rise_lim, U_ns );
				if (g_passFlag == false) {
					sprintf( buff, "Chan %2d CompHiFALL - Chan %2d CompHiRISE: %7.3f ns %7.3f ns %7.3f ns",
								(i + 1), (j + 1), error, spread, stddev);
					if (tester->GetModeVarBool ("FactoryModeON"))
						TraceMessage (buff, MESSAGE_TYPE_FATAL);
				}
				if (error > max2)
					max2 = error;
				if (error < min2)
					min2 = error;
				mean2 += error;
				++num_read2;
				if (fabs(error) > fabs(rf_error.result)) {
					fr_error.result = error;
					fr_error.start_chan = (i + 1);
					fr_error.stop_chan = (j + 1);
					fr_error.start_comp = DDP_TMU_COMP_HIGH;
					fr_error.stop_comp = DDP_TMU_COMP_HIGH;
				}
				if (fabs(spread) > fabs(fr_spread.result)) {
					fr_spread.result = spread;
					fr_spread.start_chan = (i + 1);
					fr_spread.stop_chan = (j + 1);
					fr_spread.start_comp = DDP_TMU_COMP_HIGH;
					fr_spread.stop_comp = DDP_TMU_COMP_HIGH;
				}
				if (fabs(spread) > fabs(fr_stddev.result)) {
					fr_stddev.result = stddev;
					fr_stddev.start_chan = (i + 1);
					fr_stddev.stop_chan = (j + 1);
					fr_stddev.start_comp = DDP_TMU_COMP_HIGH;
					fr_stddev.stop_comp = DDP_TMU_COMP_HIGH;
				}
			}
			else			// error
				sprintf( buff, "Chan %2d CompHiFALL - Chan %2d CompHiRISE error", (i + 1), (j + 1) );
			//******* FALLING-RISING chan[i] CompLo = START,chan[j] CompHigh to STOP ***********
			i_status = ddp->TMUDelay (
				DDP_TMU_PROG_ARM,		// TMU trigger
				ChanNameStart,			// START Channel
				DDP_TMU_FALLING,		// start event
				ChanNameStop,			// STOP Channel 
				DDP_TMU_RISING,			// STOP Edge
				DDP_TMU_COMP_LOW,		// START comparator
				DDP_TMU_COMP_HIGH,		// STOP comparator
				0.000000,				// hold off time value
				1.0e-9, 				// expected time
				true					// calflag
			);
			i_status &= readTMUavg( &result, &spread, &stddev );
			if (i_status == 0) {
				result *= 1.0e9;			//convert to ns
				error = result - HP_result;
				spread *= 1.0e9;
				stddev *= 1.0e9;
				g_passFlag &= tester->DLog (AUTONUM, "TMU RISE-FALL", fabs(error), NEGATIVE_TMU_MEASURE_LIMIT, fall_rise_lim, U_ns );
				if (g_passFlag == false) {
					sprintf( buff, "Chan %2d CompLoFALL - Chan %2d CompHiRISE: %7.3f ns %7.3f ns %7.3f ns",
									(i + 1), (j + 1), error, spread, stddev);
					if (tester->GetModeVarBool ("FactoryModeON"))
						TraceMessage (buff, MESSAGE_TYPE_FATAL);
				}
				if (error > max2)
					max2 = error;
				if (error < min2)
					min2 = error;
				mean2 += error;
				++num_read2;
				if (fabs(error) > fabs(fr_error.result)) {
					fr_error.result = error;
					fr_error.start_chan = (i + 1);
					fr_error.stop_chan = (j + 1);
					fr_error.start_comp = DDP_TMU_COMP_LOW;
					fr_error.stop_comp = DDP_TMU_COMP_HIGH;
				}
				if (fabs(spread) > fabs(fr_spread.result)) {
					fr_spread.result = spread;
					fr_spread.start_chan = (i + 1);
					fr_spread.stop_chan = (j + 1);
					fr_spread.start_comp = DDP_TMU_COMP_LOW;
					fr_spread.stop_comp = DDP_TMU_COMP_HIGH;
				}
				if (fabs(spread) > fabs(fr_stddev.result)) {
					fr_stddev.result = stddev;
					fr_stddev.start_chan = (i + 1);
					fr_stddev.stop_chan = (j + 1);
					fr_stddev.start_comp = DDP_TMU_COMP_LOW;
					fr_stddev.stop_comp = DDP_TMU_COMP_HIGH;
				}
			}
			else			// error
				sprintf( buff, "Chan %2d CompLoFALL - Chan %2d CompHiRISE error", (i + 1), (j + 1) );
			//******* FALLING-RISING chan[i] CompHi = START,chan[j] CompLow to STOP ***********
			i_status = ddp->TMUDelay (
				DDP_TMU_PROG_ARM,		// TMU trigger
				ChanNameStart,			// START Channel
				DDP_TMU_FALLING,		// start event
				ChanNameStop,			// STOP Channel 
				DDP_TMU_RISING,			// STOP Edge
				DDP_TMU_COMP_HIGH,		// START comparator
				DDP_TMU_COMP_LOW,		// STOP comparator
				0.000000,				// hold off time value
				1.0e-9, 				// expected time
				true					// calflag
			);
			i_status &= readTMUavg( &result, &spread, &stddev );
			if (i_status == 0) {
				result *= 1.0e9;			//convert to ns
				error = result - HP_result;
				spread *= 1.0e9;
				stddev *= 1.0e9;
				g_passFlag &= tester->DLog (AUTONUM, "TMU RISE-FALL", fabs(error), NEGATIVE_TMU_MEASURE_LIMIT, fall_rise_lim, U_ns );
				if (g_passFlag == false) {
					sprintf( buff, "Chan %2d CompHiFALL - Chan %2d CompLoRISE: %7.3f ns %7.3f ns %7.3f ns",
									(i + 1), (j + 1), error, spread, stddev);
					if (tester->GetModeVarBool ("FactoryModeON"))
						TraceMessage (buff, MESSAGE_TYPE_FATAL);
				}
				if (error > max2)
					max2 = error;
				if (error < min2)
					min2 = error;
				mean2 += error;
				++num_read2;
				if (fabs(error) > fabs(fr_error.result)) {
					fr_error.result = error;
					fr_error.start_chan = (i + 1);
					fr_error.stop_chan = (j + 1);
					fr_error.start_comp = DDP_TMU_COMP_HIGH;
					fr_error.stop_comp = DDP_TMU_COMP_LOW;
				}
				if (fabs(spread) > fabs(fr_spread.result)) {
					fr_spread.result = spread;
					fr_spread.start_chan = (i + 1);
					fr_spread.stop_chan = (j + 1);
					fr_spread.start_comp = DDP_TMU_COMP_HIGH;
					fr_spread.stop_comp = DDP_TMU_COMP_LOW;
				}	
				if (fabs(spread) > fabs(fr_stddev.result)) {
					fr_stddev.result = stddev;
					fr_stddev.start_chan = (i + 1);
					fr_stddev.stop_chan = (j + 1);
					fr_stddev.start_comp = DDP_TMU_COMP_HIGH;
					fr_stddev.stop_comp = DDP_TMU_COMP_LOW;
				}
			}
			//******* FALLING-RISING chan[i] CompLow = START,chan[j] CompLow to STOP ***********
			i_status = ddp->TMUDelay (
				DDP_TMU_PROG_ARM,		// TMU trigger
				ChanNameStart,			// START Channel
				DDP_TMU_FALLING,		// start event
				ChanNameStop,			// STOP Channel 
				DDP_TMU_RISING,			// STOP Edge
				DDP_TMU_COMP_LOW,		// START comparator
				DDP_TMU_COMP_LOW,		// STOP comparator
				0.000000,				// hold off time value
				1.0e-9, 				// expected time
				true					// calflag
			);
			i_status &= readTMUavg( &result, &spread, &stddev );
			if (i_status == 0) {
				result *= 1.0e9;			//convert to ns
				error = result - HP_result;
				spread *= 1.0e9;
				stddev *= 1.0e9;
				g_passFlag &= tester->DLog (AUTONUM, "TMU RISE-FALL", fabs(error), NEGATIVE_TMU_MEASURE_LIMIT, fall_rise_lim, U_ns );
				if (g_passFlag == false) {
					sprintf( buff, "Chan %2d CompLoFALL - Chan %2d CompLoRISE: %7.3f ns %7.3f ns %7.3f ns",
									(i + 1), (j + 1), error, spread, stddev);
					if (tester->GetModeVarBool ("FactoryModeON"))
						TraceMessage (buff, MESSAGE_TYPE_FATAL);
				}
				if (error > max2)
					max2 = error;
				if (error < min2)
					min2 = error;
				mean2 += error;
				++num_read2;
				if (fabs(error) > fabs(fr_error.result)) {
					fr_error.result = error;
					fr_error.start_chan = (i + 1);
					fr_error.stop_chan = (j + 1);
					fr_error.start_comp = DDP_TMU_COMP_LOW;
					fr_error.stop_comp = DDP_TMU_COMP_LOW;
				}
				if (fabs(spread) > fabs(fr_spread.result)) {
					fr_spread.result = spread;
					fr_spread.start_chan = (i + 1);
					fr_spread.stop_chan = (j + 1);
					fr_spread.start_comp = DDP_TMU_COMP_LOW;
					fr_spread.stop_comp = DDP_TMU_COMP_LOW;
				}
				if (fabs(spread) > fabs(fr_stddev.result)) {
					fr_stddev.result = stddev;
					fr_stddev.start_chan = (i + 1);
					fr_stddev.stop_chan = (j + 1);
					fr_stddev.start_comp = DDP_TMU_COMP_LOW;
					fr_stddev.stop_comp = DDP_TMU_COMP_LOW;
				}
			}
		}
	}
	mean1 = (mean1 / num_read1);
	mean2 = (mean2 / num_read2);
	sprintf( buff, "RISING - FALLING Worst Reading: %7.3f Chan %2d %s - Chan %2d %s",rf_error.result,
					rf_error.start_chan, gCompType[rf_error.start_comp],rf_error.stop_chan, gCompType[rf_error.stop_comp] );
	if (tester->GetModeVarBool ("FactoryModeON"))
		TraceMessage (buff, MESSAGE_TYPE_FATAL);
	sprintf( buff, "RISING - FALLING  min, max, mean:  %7.3f ns  %7.3f ns  %7.3f ns",min1, max1, mean1 );
	if (tester->GetModeVarBool ("FactoryModeON"))
		TraceMessage (buff, MESSAGE_TYPE_FATAL);
	sprintf( buff, "RISING - FALLING Worst spread:  %7.3f Chan %2d %s - Chan %2d %s",rf_spread.result,
					rf_spread.start_chan, gCompType[rf_spread.start_comp],rf_spread.stop_chan, gCompType[rf_spread.stop_comp] );
	if (tester->GetModeVarBool ("FactoryModeON"))
		TraceMessage (buff, MESSAGE_TYPE_FATAL);
	sprintf( buff, "RISING - FALLING Worst std dev: %7.3f Chan %2d %s - Chan %2d %s",rf_stddev.result,
					rf_stddev.start_chan, gCompType[rf_stddev.start_comp],rf_stddev.stop_chan, gCompType[rf_stddev.stop_comp] );
	if (tester->GetModeVarBool ("FactoryModeON"))
		TraceMessage (buff, MESSAGE_TYPE_FATAL);
	sprintf( buff, "FALLING - RISING Worst Reading: %7.3f Chan %2d %s - Chan %2d %s",fr_error.result,
					fr_error.start_chan, gCompType[fr_error.start_comp],fr_error.stop_chan, gCompType[fr_error.stop_comp] );
	if (tester->GetModeVarBool ("FactoryModeON"))
		TraceMessage (buff, MESSAGE_TYPE_FATAL);
	sprintf( buff, "FALLING - RISING  min, max, mean:  %7.3f ns  %7.3f ns  %7.3f ns",
					min2, max2, mean2 );
	if (tester->GetModeVarBool ("FactoryModeON"))
		TraceMessage (buff, MESSAGE_TYPE_FATAL);
	sprintf( buff, "FALLING - RISING Worst spread:  %7.3f Chan %2d %s - Chan %2d %s",ff_spread.result,
					fr_spread.start_chan, gCompType[fr_spread.start_comp],fr_spread.stop_chan, gCompType[fr_spread.stop_comp] );
	if (tester->GetModeVarBool ("FactoryModeON"))
		TraceMessage (buff, MESSAGE_TYPE_FATAL);
	sprintf( buff, "FALLING - RISING Worst std dev: %7.3f Chan %2d %s - Chan %2d %s",ff_stddev.result,
				fr_stddev.start_chan, gCompType[fr_stddev.start_comp],fr_stddev.stop_chan, gCompType[fr_stddev.stop_comp] );
	if (tester->GetModeVarBool ("FactoryModeON"))
		TraceMessage (buff, MESSAGE_TYPE_FATAL);
	//************** Variable Pulsewidth ********************
		i = 3;										// chan 1
		ddp->ForceIdle();
		c0_div = 100;						// 1 MHz (100 MHz MCLK_FREQ)
		t0_div = 100;						// 10 KHz
		ddp->C0Clock( "Tset1", c0_div );
		ddp->T0Clock( "Tset1", t0_div );
		complevel_lo = 2.0; 			// used for Rohde&Schwarz testing or debug
		complevel_hi = 2.0;
		ddp->SetRef( "Allpins", DDP_VOL, complevel_lo );
		ddp->SetRef( "Allpins", DDP_VOH, complevel_hi );
		ddp->Format( "Allpins", DDP_RZ );
		ddp->Format( ChanNameStart, DDP_LO );		// disable driver on these channel
		ddp->SetUserPinControl( "Allpins", DDP_LOAD_OFF );
		sprintf( buff, "ACAM 3.2us range" );
		for (j = 1; j <= 10; j++) {
			ddp->ForceIdle();
			pulse_width = ((3.1e-6 / 10.0) * j);
			ddp->Delays( "Allpins", "Tset1", DDP_DRIVE, 0.0, pulse_width );
			ddp->BurstEnableAt( "All_4" ); 	// loop forever: drive 1's on all channels
			WaitmSec ( 2 );
			HP53132A_PPW_setup();
			HP53132A_readMean( &HP_result );
			HP_result *= 1.0e9; 					// convert to ns
			i_status = ddp->TMUPulse(
				DDP_TMU_PROG_ARM,			// TMU trigger
				ChanNameStop,			// START channel
				DDP_TMU_RISING,			// edge start event for the 1st channel
				DDP_TMU_FALLING,			// edge start event for the 2nd channel
				DDP_TMU_COMP_HIGH,			// comparator to start measure
				DDP_TMU_COMP_HIGH,			// comparator to stop measure
				0.000000,				// hold off time value
				pulse_width,			// expected time
				true					// calflag
			);
			i_status &= readTMUavg( &result, &spread, &stddev );
			if (i_status == 0) {
				result *= 1.0e9;					// convert to ns
				spread *= 1.0e9;
				stddev *= 1.0e9;
				error = (result - HP_result);

				sprintf( buff, "Pos PW: Ch%2d CmpHi: %8.3fns HP53132A: %6.2fns err: %7.3fns spread: %7.3fns stddev: %7.3fns",
								(i + 1), result, HP_result, error, spread, stddev);
				if (tester->GetModeVarBool ("FactoryModeON"))
					TraceMessage (buff, MESSAGE_TYPE_FATAL);
			}
		}	// for j,  3.2us ACAM range
		sprintf( buff, "ACAM 6.5ms range" );
		ddp->ForceIdle();
		for (j = 1; j < 10; j++) {
			ddp->ForceIdle();
			ddp->Format( "Allpins", DDP_NRZ );
			c0_div = 1000;						// 100 KHz (100 MHz MCLK_FREQ)
			mclk_period = (1/MCLK_FREQ) * c0_div;
			pulse_width = (6.4e-3 / 10.0) * j;
			t0_div = pulse_width / mclk_period; 	// T0 period is pulse width
			ddp->C0Clock( "Tset1", c0_div );
			ddp->T0Clock( "Tset1", t0_div );
			ddp->BurstEnableAt( "All_Alt4" );	// loop forever: drive 1's on all channels
			WaitmSec ( 2 );
			HP53132A_PPW_setup();
			HP53132A_readMean( &HP_result );
			HP_result *= 1.0e9; 					// convert to ns
			i_status = ddp->TMUPulse(
				DDP_TMU_PROG_ARM,			// TMU trigger
				ChanNameStart,			// START channel
				DDP_TMU_RISING,			// edge start event for the 1st channel
				DDP_TMU_FALLING,			// edge start event for the 2nd channel
				DDP_TMU_COMP_HIGH,			// comparator to start measure
				DDP_TMU_COMP_HIGH,			// comparator to stop measure
				0.000000,				// hold off time value
				pulse_width,			// expected time
				true					// calflag
			);
			i_status &= readTMUavg( &result, &spread, &stddev );
			if (i_status == 0) {
				result *= 1.0e9;					// convert to ns
				spread *= 1.0e9;
				stddev *= 1.0e9;
				error = (result - HP_result);
				sprintf( buff, "Pos PW: Ch%2d CmpHi: %10.3fns HP53132A: %7.2fns err: %7.3fns spread: %7.3fns stddev: %7.3fns",
								(i + 1), result, HP_result, error, spread, stddev);
				if (tester->GetModeVarBool ("FactoryModeON"))
					TraceMessage (buff, MESSAGE_TYPE_FATAL);
			}
		}	// for j,  6.5ms ACAM range
		//************ POS/NEG Pulsewidth, all channels, single comparator ***********
		ddp->ForceIdle();
		c0_div = 100;						// 1 MHz (100 MHz MCLK_FREQ)
		t0_div = 100;						// 10 KHz
		ddp->C0Clock( "Tset1", c0_div );
		ddp->T0Clock( "Tset1", t0_div );
		ddp->Delays( "Allpins", "Tset1", DDP_DRIVE, 0.0, 100.0*1e-9 );
		ppw_error.result = 0.0;
		ppw_spread.result = 0.0;
		ppw_stddev.result = 0.0;
		npw_error.result = 0.0;
		npw_spread.result = 0.0;
		npw_stddev.result = 0.0;
		sprintf( buff, "POS/NEG PULSEWIDTHS       reading   HP53132A    error       spread        stddev       spread" );
		sprintf( buff, "limits, posPW, negPW: %7.3f, %7.3f", pos_pw_lim, neg_pw_lim );
		for (i = 0; i < (16 * dpc_count); i++) {		// Chan[i], CompHi/CompLo Pos/Neg pulsewidth
			ddp->ForceIdle();
			ddp->Format( "Allpins", DDP_RZ );
			ddp->Format( ChanNameStop, DDP_LO );		// disable driver on this channel
			ddp->SetUserPinControl( "Allpins", DDP_LOAD_OFF );
			ddp->BurstEnableAt( "All_4" ); 	// loop forever: drive 1's on all channels
			WaitmSec ( 1 );
			HP53132A_PPW_setup();				// POSITIVE PW
			HP53132A_readMean( &HP_result );
			HP_result *= 1.0e9; 					// convert to ns
			//****************	Pos PW CompHi  ****************
			i_status = ddp->TMUPulse(
				DDP_TMU_PROG_ARM,		// TMU trigger
				ChanNameStart,			// START channel
				DDP_TMU_RISING,			// edge start event for the 1st channel
				DDP_TMU_FALLING,		// edge start event for the 2nd channel
				DDP_TMU_COMP_HIGH,		// comparator to start measure
				DDP_TMU_COMP_HIGH,		// comparator to stop measure
				0.000000,				// hold off time value
				100.0e-9,				// expected time
				true					// calflag
			);
			i_status &= readTMUavg( &result, &spread, &stddev );
			if (i_status == 0) {
				result *= 1.0e9;					// convert to ns
				spread *= 1.0e9;
				stddev *= 1.0e9;
				error = (result - HP_result);

				g_passFlag &= tester->DLog (AUTONUM, "TMU RISE-FALL", fabs(error), NEGATIVE_TMU_MEASURE_LIMIT, pos_pw_lim, U_ns );
				if (g_passFlag == false) {
					sprintf( buff, "Pos PW: Chan %2d CompHi: %7.3f ns %6.2f ns %7.3f ns %7.3f ns %7.3f ns",
										(i + 1), result, HP_result, error, spread, stddev);
					if (tester->GetModeVarBool ("FactoryModeON"))
						TraceMessage (buff, MESSAGE_TYPE_FATAL);
				}
				if (fabs(error) > fabs(ppw_error.result)) {
					ppw_error.result = error;
					ppw_error.start_chan = (i + 1);
					ppw_error.stop_chan = (j + 1);
					ppw_error.start_comp = DDP_TMU_COMP_HIGH;
				}
				if (fabs(spread) > fabs(ppw_spread.result)) {
					ppw_spread.result = spread;
					ppw_spread.start_chan = (i + 1);
					ppw_spread.stop_chan = (j + 1);
					ppw_spread.start_comp = DDP_TMU_COMP_HIGH;
				}
				if (fabs(stddev) > fabs(ppw_stddev.result)) {
					ppw_stddev.result = stddev;
					ppw_stddev.start_chan = (i + 1);
					ppw_stddev.stop_chan = (j + 1);
					ppw_stddev.start_comp = DDP_TMU_COMP_HIGH;
				}
			}
			//****************	Pos PW CompLo  ****************
			i_status = ddp->TMUPulse(
				DDP_TMU_PROG_ARM,		// TMU trigger
				ChanNameStop,			// START channel
				DDP_TMU_RISING,			// edge start event for the 1st channel
				DDP_TMU_FALLING,		// edge start event for the 2nd channel
				DDP_TMU_COMP_LOW,		// comparator to start measure
				DDP_TMU_COMP_LOW,		// comparator to stop measure
				0.000000,				// hold off time value
				100.0e-9,				// expected time
				true					// calflag
			);
			i_status &= readTMUavg( &result, &spread, &stddev );
			if (i_status == 0) {
				result *= 1.0e9;					// convert to ns
				spread *= 1.0e9;
				stddev *= 1.0e9;
				error = (result - HP_result);
				g_passFlag &= tester->DLog (AUTONUM, "TMU RISE-FALL", fabs(error), NEGATIVE_TMU_MEASURE_LIMIT, pos_pw_lim, U_ns );
				if (g_passFlag == false) {
					sprintf( buff, "Pos PW: Chan %2d CompLo: %7.3f ns %6.2f ns %7.3f ns %7.3f ns %7.3f ns",
									(i + 1), result, HP_result, error, spread, stddev);
					if (tester->GetModeVarBool ("FactoryModeON"))
						TraceMessage (buff, MESSAGE_TYPE_FATAL);
				}
				if (fabs(error) > fabs(ppw_error.result)) {
					ppw_error.result = error;
					ppw_error.start_chan = (i + 1);
					ppw_error.stop_chan = (j + 1);
					ppw_error.start_comp = DDP_TMU_COMP_LOW;
				}
				if (fabs(spread) > fabs(ppw_spread.result)) {
					ppw_spread.result = spread;
					ppw_spread.start_chan = (i + 1);
					ppw_spread.stop_chan = (j + 1);
					ppw_spread.start_comp = DDP_TMU_COMP_LOW;
				}
				if (fabs(stddev) > fabs(ppw_stddev.result)) {
					ppw_stddev.result = stddev;
					ppw_stddev.start_chan = (i + 1);
					ppw_stddev.stop_chan = (j + 1);
					ppw_stddev.start_comp = DDP_TMU_COMP_LOW;
				}
			}
			//****************	Neg PW CompHi  ****************
			ddp->ForceIdle();
			ddp->Format( "Allpins", DDP_RZC );			// invert for negative pulse
			ddp->Format( ChanNameStart, DDP_LO );		// disable driver on this channel
			ddp->BurstEnableAt( "All_4" ); 	// loop forever: drive 1's on all channels
			WaitmSec ( 1 );
			HP53132A_NPW_setup();					// NEGATIVE PW
			HP53132A_readMean( &HP_result );
			HP_result *= 1.0e9; 					// convert to ns
			i_status = ddp->TMUPulse(
				DDP_TMU_PROG_ARM,		// TMU trigger
				ChanNameStop,			// START channel
				DDP_TMU_FALLING,		// edge start event for the 1st channel
				DDP_TMU_RISING,			// edge start event for the 2nd channel
				DDP_TMU_COMP_HIGH,		// comparator to start measure
				DDP_TMU_COMP_HIGH,		// comparator to stop measure
				0.000000,				// hold off time value
				100.0e-9,				// expected time
				true					// calflag
			);
			i_status &= readTMUavg( &result, &spread, &stddev );
			if (i_status == 0) {
				result *= 1.0e9;					// convert to ns
				spread *= 1.0e9;
				stddev *= 1.0e9;
				error = (result - HP_result);
				g_passFlag &= tester->DLog (AUTONUM, "TMU RISE-FALL", fabs(error), NEGATIVE_TMU_MEASURE_LIMIT, neg_pw_lim, U_ns );
				if (g_passFlag == false) {
					sprintf( buff, "Neg PW: Chan %2d CompHi: %7.3f ns %6.2f ns %7.3f ns %7.3f ns %7.3f ns",
										(i + 1), result, HP_result, error, spread, stddev);
					if (tester->GetModeVarBool ("FactoryModeON"))
						TraceMessage (buff, MESSAGE_TYPE_FATAL);
				}
				if (fabs(error) > fabs(npw_error.result)) {
					npw_error.result = error;
					npw_error.start_chan = (i + 1);
					npw_error.stop_chan = (j + 1);
					npw_error.start_comp = DDP_TMU_COMP_HIGH;
				}
				if (fabs(spread) > fabs(npw_spread.result)) {
					npw_spread.result = spread;
					npw_spread.start_chan = (i + 1);
					npw_spread.stop_chan = (j + 1);
					npw_spread.start_comp = DDP_TMU_COMP_HIGH;
				}
				if (fabs(stddev) > fabs(npw_stddev.result)) {
					npw_stddev.result = stddev;
					npw_stddev.start_chan = (i + 1);
					npw_stddev.stop_chan = (j + 1);
					npw_stddev.start_comp = DDP_TMU_COMP_HIGH;
				}
			}
			//****************	Neg PW CompLo  ****************
			i_status = ddp->TMUPulse(
				DDP_TMU_PROG_ARM,		// TMU trigger
				ChanNameStart,			// START channel
				DDP_TMU_FALLING,		// edge start event for the 1st channel
				DDP_TMU_RISING,			// edge start event for the 2nd channel
				DDP_TMU_COMP_LOW,		// comparator to start measure
				DDP_TMU_COMP_LOW,		// comparator to stop measure
				0.000000,				// hold off time value
				100.0e-9,				// expected time
				true					// calflag
			);
			i_status &= readTMUavg( &result, &spread, &stddev );
			if (i_status == 0) {
				result *= 1.0e9;					// convert to ns
				spread *= 1.0e9;
				stddev *= 1.0e9;
				error = (result - HP_result);
				g_passFlag &= tester->DLog (AUTONUM, "TMU RISE-FALL", fabs(error), NEGATIVE_TMU_MEASURE_LIMIT, neg_pw_lim, U_ns );
				if (g_passFlag == false) {
					sprintf( buff, "Neg PW: Chan %2d CompLo: %7.3f ns %6.2f ns %7.3f ns %7.3f ns %7.3f ns",
									(i + 1), result, HP_result, error, spread, stddev);
					if (tester->GetModeVarBool ("FactoryModeON"))
						TraceMessage (buff, MESSAGE_TYPE_FATAL);
				}
				if (fabs(error) > fabs(npw_error.result)) {
					npw_error.result = error;
					npw_error.start_chan = (i + 1);
					npw_error.stop_chan = (j + 1);
					npw_error.start_comp = DDP_TMU_COMP_LOW;
				}
				if (fabs(spread) > fabs(npw_spread.result)) {
					npw_spread.result = spread;
					npw_spread.start_chan = (i + 1);
					npw_spread.stop_chan = (j + 1);
					npw_spread.start_comp = DDP_TMU_COMP_LOW;
				}
				if (fabs(stddev) > fabs(npw_stddev.result)) {
					npw_stddev.result = stddev;
					npw_stddev.start_chan = (i + 1);
					npw_stddev.stop_chan = (j + 1);
					npw_stddev.start_comp = DDP_TMU_COMP_LOW;
				}
			}
		}
		sprintf( buff, "Positive PW Worst Reading: %7.3f Chan %2d %s",ppw_error.result,
							ppw_error.start_chan, gCompType[ppw_error.start_comp] );
		if (tester->GetModeVarBool ("FactoryModeON"))
			TraceMessage (buff, MESSAGE_TYPE_FATAL);
		sprintf( buff, "Positive PW Worst spread:  %7.3f Chan %2d %s",ppw_spread.result,
							ppw_spread.start_chan, gCompType[ppw_spread.start_comp] );
		if (tester->GetModeVarBool ("FactoryModeON"))
			TraceMessage (buff, MESSAGE_TYPE_FATAL);
		sprintf( buff, "Positive PW Worst std dev: %7.3f Chan %2d %s",ppw_stddev.result,ppw_stddev.
							start_chan, gCompType[ppw_stddev.start_comp] );
		if (tester->GetModeVarBool ("FactoryModeON"))
			TraceMessage (buff, MESSAGE_TYPE_FATAL);
		sprintf( buff, "Negative PW Worst Reading: %7.3f Chan %2d %s",npw_error.result,
							npw_error.start_chan, gCompType[npw_error.start_comp] );
		if (tester->GetModeVarBool ("FactoryModeON"))
			TraceMessage (buff, MESSAGE_TYPE_FATAL);
		sprintf( buff, "Negative PW Worst spread:  %7.3f Chan %2d %s",npw_spread.result,
							npw_spread.start_chan, gCompType[npw_spread.start_comp] );
		if (tester->GetModeVarBool ("FactoryModeON"))
			TraceMessage (buff, MESSAGE_TYPE_FATAL);
		sprintf( buff, "Negative PW Worst std dev: %7.3f Chan %2d %s",
							npw_stddev.result,npw_stddev.start_chan, gCompType[npw_stddev.start_comp] );
		if (tester->GetModeVarBool ("FactoryModeON"))
			TraceMessage (buff, MESSAGE_TYPE_FATAL);
		//****************	Frequency (one channel only) *********************
		sprintf( buff, "limits: accuracy, PPM: %9.3f, %9.3f PPM",
					freq_acc_lim, freq_ppm_lim );
		if (tester->GetModeVarBool ("FactoryModeON"))
			TraceMessage (buff, MESSAGE_TYPE_FATAL);
		i = 2;			// channel 3
		ddp->ForceIdle();
		ddp->Format( "Allpins", DDP_RZ );
		ddp->Format( ChanNameStop, DDP_LO );		// disable driver on this channel
		ddp->SetUserPinControl( "Allpins", DDP_LOAD_OFF );
		WaitmSec ( 2 );
		ddp->C0Clock( "Tset1", 5 ); 		// 20 MHz (100 MHz MCLK_FREQ)
		ddp->T0Clock( "Tset1", 4 ); 		//	5 MHz
		ddp->BurstEnableAt( "All_4" ); 	// loop forever: drive 1's on all channels
		HP53132A_Freq_setup();
		HP53132A_Read( &HP_result );
		max_freq = 5.0e6;		// 5 MHz
		gate_time = 1.0e-3; 	// 1 msec
		limit = (((freq_acc_lim * 1.0e-9) / gate_time) + (freq_ppm_lim * 1.0e-6)) * max_freq;
		i_status = ddp->TMUFrequency (
						DDP_TMU_PROG_ARM,		// TMU arm source
						ChanNameStart,			// selected channel
						DDP_TMU_RISING,			// edge enabling event
						gate_time,				// gate time
						DDP_TMU_COMP_HIGH,		// comparator
						max_freq ); 			// expected freq

		i_status &= ddp->TMUMeasure( &result, 1.0, true );
		error = result - HP_result;
		if (i_status == 0) {
				g_passFlag &= tester->DLog (AUTONUM, "TMU FREQUENCY", fabs(error), 0.0, neg_pw_lim, U_kHz );
				if (g_passFlag == false) {
					sprintf( buff, "Chan %2d CompHi Freq: %12.1f  HP53132A: %12.1f  error: %+9.6f  limit: %7.3f",
							(i + 1), result, HP_result, error, limit );
					if (tester->GetModeVarBool ("FactoryModeON"))
						TraceMessage (buff, MESSAGE_TYPE_FATAL);
				}
		}
		//****************	Risetime  *********************
		ddp->ForceIdle();
		patPath = tester->GetFilePath(TMU_VERIFY_PATTERN_NAME);
		ddp->PatternUnLoad(patPath);			//default = use LVM
	}
	return g_passFlag;
}

// Local Utilities

UNIX_STATIC void dd_init (void)
{
	// Set up the levels, WaitmSec s and formats
	delay_func_setup(); 				// set the clocks and WaitmSec s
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

UNIX_STATIC void delay_func_setup (void)
{

	// The period and edge WaitmSec s are programmed as shown below:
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
		ddp->C0Clock (TSET1, 5);			  // Set C0 = 5 mclk periods
		ddp->T0Clock (TSET1, 4);			  // Set T0 = 4 c0clk periods
		ddp->ClockSelect (ALLPINS, DDP_T0);   // Set allpins at T0 rate

	// Set up Drive period with TSET 1
		// Drive Enable Window: start = 0ns, width = 11mclk's; stop = 11mclk's
			ddp->Delays (ALLPINS, TSET1, DDP_HIZ, 0.0, 1.0*1e-6, false);	// WAS 11, made it 12 no diff to receive test 20 bit lsbf.
		// Drive Data Window:	start = 1mclk, width = 6mclk's; stop = 7mclk's
			ddp->Delays (ALLPINS, TSET1, DDP_DRIVE,   0, 100.0*1e-9, false);
		// Compare Window: start = 2mclk's, width = 1mclk's; stop = 3mclk's
			ddp->Delays (ALLPINS, TSET1, DDP_COMPARE, 70.0*1e-9, 90.0*1e-9, false);
} // WaitmSec _func_setup

UNIX_STATIC void level_func_setup (void)
{
	// Set drive and compare reference voltages
		ddp->SetRef (ALLPINS,  DDP_VIL, 0.0);	// driver low level
		ddp->SetRef (ALLPINS,  DDP_VIH, 2.4);	// driver high level
		ddp->SetRef (ALLPINS, DDP_VOL, 0.6);	// comparator low level
		ddp->SetRef (ALLPINS, DDP_VOH, 0.6);	// comparator high level

	// Set sink, source, and commutate reference levels
		ddp->SetRef (ALLPINS, DDP_IOL, 4e-3);	// 4mA sink current
		ddp->SetRef (ALLPINS, DDP_IOH, 4e-3);	// 4mA source current
		ddp->SetRef (ALLPINS, DDP_VC,  2.0);	// 2.0 commutate voltage

	// Set slew reference levels
		ddp->SetRef (ALLPINS, DDP_VS,4);		// was 4, fixed receive test 20 bit lsbf
} // level_func_setup


/****************************************************************************
			cal_find_edges_Cmp

	Slide compare of selected channel 10ns coarse steps until #fails < 500 (1000/2)
		for CompHi, fails > 500 for CompLo.
	Back up WaitmSec  15ns, then slide ahead 250ps, up to +20ns.  This brackets
		the coarse search by 5ns on each side of the 10ns window.

	Return CAL_ERROR_VAL for any value with an error.

		NOTE: Based on 5 MHz T0 = 200ns period.
****************************************************************************/

BOOL cal_find_edges_Cmp( int slot, int chan_0base, double *delay_start_rise, double *delay_start_fall, double *delay_end_rise, double *delay_end_fall )
{
 int			bursting;
 char			buf[80];
 unsigned short total[NUM_VERNIERS] = {0,0,0,0};
 unsigned short failed_channels[ACTUAL_TESTHEAD_SLOTS];
 int			num_fails;
 double 		edge_dly, start_delay, end_delay, level;
 double			start,time_diff;
 struct			timeb timebuffer;

	*delay_start_rise = *delay_start_fall = *delay_end_rise = *delay_end_fall = CAL_ERROR_VAL;	// initialize as failed value -0.001
	level = 1.08;												// compare at ~ Vih/2
	ddp->SetRef( "Allpins", DDP_VOL, level, true );				// comparator low level
	ddp->SetRef( "Allpins", DDP_VOH, level, true );				// comparator high level
	WaitmSec(5);												// Let it settle
	ddp->Format( "Allpins", DDP_CLKEC ); 						// turn on Driver & Comparator
	ddp->MaskChannels( "Allpins" );								// Mask All Pins
	sprintf (buf,"%d",chan_0base+1);
	ddp->UnMaskChannels( buf );									// And UNMask Chan. Under Test

	//************ Cmp Start Fall coarse delay, 1ns steps *******************
	for( edge_dly = 0.0; edge_dly < (50.0 * 1e-9); edge_dly += (1.0 * 1e-9) ) {
		ddp->ClearFails();					// Clear all failures
		ddp->ClearAFR( "Allpins" ); 		// Clear all fails
		num_fails = 0;
		ddp->Delays( "Allpins", "Tset1", DDP_COMPARE, edge_dly, edge_dly + (15.0 * 1e-9), false );
		ddp->BurstEnableAt( "CompLoAll" );
		bursting = ddp->BurstInProgress();
		ftime( &timebuffer );
		start = (double)timebuffer.time*1e3 +  (double)timebuffer.millitm;
		time_diff = start+PATTERN_TIME_OUT;
		while((start <= time_diff) && bursting) {
			bursting = ddp->BurstInProgress();
			ftime( &timebuffer );
			start = (double)timebuffer.time*1e3 +  (double)timebuffer.millitm;
		}
		if (start >= time_diff) {
			tester->SetFailed ();
			tester->DLog (AUTONUM, "DSQ Calibration","Comp.Edge Pattern Time Out");
			*delay_start_rise = -1,0;
			*delay_start_fall = -1.0;
			*delay_end_rise = -1.0;
			*delay_end_fall = -1.0;
			return FALSE;
		}
		ddp->ReadAFR( "Allpins", failed_channels );
		num_fails = ddp->HRAMNumberFailures();
		if (num_fails < (NUM_FAILS/2))					// starting to pass
			break;
	}
	if (edge_dly > (50.0 * 1e-9)) {						// Could Not Find Any Edges
		if ( GetModeVarBool (FACTORY_TEST_MODE)) {
			sprintf( buf, "cal_find_edges_Cmp() START COARSE never had fails < NUM_FAILS for chan %3d",
						 (chan_0base + 1) );
			TraceMessage (buf, MESSAGE_TYPE_DEBUG);
		}
		tester->SetFailed ();
		tester->DLog (AUTONUM, "DSQ Calibration","Comp Start Edge Time Out");
		return FALSE;
	}
	//************ Cmp Start Fall fine delay, 210ps steps *******************
    for( edge_dly -= (1.5 * 1e-9); edge_dly < (50.0 * 1e-9); edge_dly += (0.200 * 1e-9) ) {
        ddp->ClearFails();                  // Clear all failures
        ddp->ClearAFR( "Allpins" );         // Clear all fails

        ddp->Delays( "Allpins", "Tset1", DDP_COMPARE, edge_dly, edge_dly + (15.0 * 1e-9), false );
		ddp->BurstEnableAt( "CompLoAll" );
		ftime( &timebuffer );
		start = (double)timebuffer.time*1e3 +  (double)timebuffer.millitm;
		time_diff = start+PATTERN_TIME_OUT;
		bursting = ddp->BurstInProgress();
		while( (start <= time_diff) && bursting ) {
			bursting = ddp->BurstInProgress();
			ftime( &timebuffer );
			start = (double)timebuffer.time*1e3 +  (double)timebuffer.millitm;
		}
		if (start >= time_diff) {
			tester->SetFailed ();
			tester->DLog (AUTONUM, "DSQ Calibration","Comp.Edge Pattern Time Out");
			*delay_start_rise = -1,0;
			*delay_start_fall = -1.0;
			*delay_end_rise = -1.0;
			*delay_end_fall = -1.0;
			return FALSE;
		}
		ddp->ReadAFR( "Allpins", failed_channels );
        num_fails = ddp->HRAMNumberFailures();
		if (num_fails < NUM_FAILS/2)					// starting to pass
            break;
    }
    *delay_start_fall = edge_dly;
	//************ Cmp End Fall coarse delay, 1 ns steps *******************
	start_delay = 0.0;				// put leading compare edge well into pulse
	edge_dly = 60.0 * 1e-9; 		// put end edge well beyond end of pulse
	end_delay = 5.0 * 1e-9; 	   // well into pulse
	for( ; edge_dly > end_delay; edge_dly -= (1.0 * 1e-9) ) {
		ddp->ClearFails();					// Clear all failures
		ddp->ClearAFR( "Allpins" ); 		// Clear all fails
		num_fails = 0;
		ddp->Delays( "Allpins", "Tset1", DDP_COMPARE, start_delay, edge_dly, false );
		ddp->BurstEnableAt( "CompHiAll" );
		ftime( &timebuffer );
		start = (double)timebuffer.time*1e3 +  (double)timebuffer.millitm;
		time_diff = start+PATTERN_TIME_OUT;
		bursting = ddp->BurstInProgress();
		while((start <= time_diff) && bursting) {
			bursting = ddp->BurstInProgress();
			ftime( &timebuffer );
			start = (double)timebuffer.time*1e3 +  (double)timebuffer.millitm;
		}
		if (start >= time_diff) {
			tester->SetFailed ();
			tester->DLog (AUTONUM, "DSQ Calibration","Comp.Edge Pattern Time Out");
			*delay_start_rise = -1,0;
			*delay_start_fall = -1.0;
			*delay_end_rise = -1.0;
			*delay_end_fall = -1.0;
			return FALSE;
		}
		num_fails = ddp->HRAMNumberFailures();
		if (num_fails < (NUM_FAILS/2))				// starting to pass on initial high level
			break;
	}
	if (edge_dly < end_delay) {
		if ( GetModeVarBool (FACTORY_TEST_MODE)) {
			sprintf( buf, "cal_find_edges_Cmp() END COARSE never had fails = 0 for chan %3d", (chan_0base + 1) );
			TraceMessage ( buf, MESSAGE_TYPE_DEBUG );
		}
		tester->SetFailed ();
		tester->DLog (AUTONUM, "DSQ Calibration","Cmp End Fall Not There");
		return FALSE;
	}
	//************ Cmp End Fall fine delay, 210pS steps *******************
    for( edge_dly += (1.5 * 1e-9); edge_dly > end_delay; edge_dly -= (0.200 * 1e-9) )
    {
        ddp->ClearFails();                  // Clear all failures
        ddp->ClearAFR( "Allpins" );         // Clear all fails

        ddp->Delays( "Allpins", "Tset1", DDP_COMPARE, start_delay, edge_dly, false );
        ddp->BurstEnableAt( "CompHiAll" );
		ftime( &timebuffer );
		start = (double)timebuffer.time*1e3 +  (double)timebuffer.millitm;
		time_diff = start+PATTERN_TIME_OUT;
		bursting = ddp->BurstInProgress();
		while( (start <= time_diff) && bursting ) {
			bursting = ddp->BurstInProgress();
			ftime( &timebuffer );
			start = (double)timebuffer.time*1e3 +  (double)timebuffer.millitm;
		}
		if (start >= time_diff) {
			tester->SetFailed ();
			tester->DLog (AUTONUM, "DSQ Calibration","Comp.Edge Pattern Time Out");
			*delay_start_rise = -1,0;
			*delay_start_fall = -1.0;
			*delay_end_rise = -1.0;
			*delay_end_fall = -1.0;
			return FALSE;
		}
        num_fails = ddp->HRAMNumberFailures();
        if (num_fails < (NUM_FAILS / 2))
            break;
    }
    *delay_end_fall = edge_dly;          // return value for end edge
	ddp->Format( "Allpins", DDP_CLKE );
	//************ Cmp Start Rise coarse delay, 1nS steps *******************
	for( edge_dly = 0.0; edge_dly < (50.0 * 1e-9); edge_dly += (1.0 * 1e-9) ) {
		ddp->ClearFails();					// Clear all failures
		ddp->ClearAFR( "Allpins" ); 		// Clear all fails
		num_fails = 0;
		ddp->Delays( "Allpins", "Tset1", DDP_COMPARE, edge_dly, edge_dly + (15.0 * 1e-9), false );
		ddp->BurstEnableAt( "CompHiAll" );
		ftime( &timebuffer );
		start = (double)timebuffer.time*1e3 +  (double)timebuffer.millitm;
		time_diff = start+PATTERN_TIME_OUT;
		bursting = ddp->BurstInProgress();
		while( (start <= time_diff) && bursting ) {
			bursting = ddp->BurstInProgress();
			ftime( &timebuffer );
			start = (double)timebuffer.time*1e3 +  (double)timebuffer.millitm;
		}
		if (start >= time_diff) {
			tester->SetFailed ();
			tester->DLog (AUTONUM, "DSQ Calibration","Comp.Edge Pattern Time Out");
			*delay_start_rise = -1,0;
			*delay_start_fall = -1.0;
			*delay_end_rise = -1.0;
			*delay_end_fall = -1.0;
			return FALSE;
		}
		num_fails = ddp->HRAMNumberFailures();
		if (num_fails < NUM_FAILS/2)					// starting to pass
			break;
	}
	if (edge_dly > (50.0 * 1e-9)) {						// Could Not Find Any Edges
		if ( GetModeVarBool (FACTORY_TEST_MODE)) {
			sprintf( buf, "cal_find_edges_Cmp() STARTRISE COARSE never had fails < NUM_FAILS for chan %3d",
						 (chan_0base + 1) );
			TraceMessage (buf, MESSAGE_TYPE_DEBUG);
		}
		tester->SetFailed ();
		tester->DLog (AUTONUM, "DSQ Calibration","Cmp Start Rise Not There");
		return FALSE;
	}
	//************ Cmp Start Rise fine delay, 210pS steps *******************
    for( edge_dly -= (1.5 * 1e-9); edge_dly < (50.0 * 1e-9); edge_dly += (0.200 * 1e-9) )
    {
        ddp->ClearFails();                  // Clear all failures
        ddp->ClearAFR( "Allpins" );         // Clear all fails

        ddp->Delays( "Allpins", "Tset1", DDP_COMPARE, edge_dly, edge_dly + (15.0 * 1e-9), false );
		ddp->BurstEnableAt( "CompHiAll" );
		ftime( &timebuffer );
		start = (double)timebuffer.time*1e3 +  (double)timebuffer.millitm;
		time_diff = start+PATTERN_TIME_OUT;
		bursting = ddp->BurstInProgress();
		while( (start <= time_diff) && bursting ) {
			bursting = ddp->BurstInProgress();
			ftime( &timebuffer );
			start = (double)timebuffer.time*1e3 +  (double)timebuffer.millitm;
		}
		if (start >= time_diff) {
			tester->SetFailed ();
			tester->DLog (AUTONUM, "DSQ Calibration","Comp.Edge Pattern Time Out");
			*delay_start_rise = -1,0;
			*delay_start_fall = -1.0;
			*delay_end_rise = -1.0;
			*delay_end_fall = -1.0;
			return FALSE;
		}
		ddp->ReadAFR( "Allpins", failed_channels );
        num_fails = ddp->HRAMNumberFailures();
		if (num_fails < NUM_FAILS/2)					// starting to pass
            break;
    }
    *delay_start_rise = edge_dly;
	//************ Cmp End Rise coarse delay, 1 ns steps *******************
	start_delay = 0.0;				// put leading compare edge well into pulse
	edge_dly = 60.0 * 1e-9; 		// put end edge well beyond end of pulse
	end_delay = 5.0 * 1e-9; 	   // well into pulse
	for( ; edge_dly > end_delay; edge_dly -= (1.0 * 1e-9) ) {
		ddp->ClearFails();					// Clear all failures
		ddp->ClearAFR( "Allpins" ); 		// Clear all fails
		num_fails = 0;
		ddp->Delays( "Allpins", "Tset1", DDP_COMPARE, start_delay, edge_dly, false );
		ddp->BurstEnableAt( "CompLoAll" );
		ftime( &timebuffer );
		start = (double)timebuffer.time*1e3 +  (double)timebuffer.millitm;
		time_diff = start+PATTERN_TIME_OUT;
		bursting = ddp->BurstInProgress();
		while((start <= time_diff) && bursting) {
			bursting = ddp->BurstInProgress();
			ftime( &timebuffer );
			start = (double)timebuffer.time*1e3 +  (double)timebuffer.millitm;
		}
		if (start >= time_diff) {
			tester->SetFailed ();
			tester->DLog (AUTONUM, "DSQ Calibration","Comp.Edge Pattern Time Out");
			*delay_start_rise = -1,0;
			*delay_start_fall = -1.0;
			*delay_end_rise = -1.0;
			*delay_end_fall = -1.0;
			return FALSE;
		}
		num_fails = ddp->HRAMNumberFailures();
		if (num_fails < (NUM_FAILS/2))				// starting to pass on initial high level
			break;
	}
	if (edge_dly < end_delay)
	{
		if ( GetModeVarBool (FACTORY_TEST_MODE)) {
			sprintf( buf, "cal_find_edges_Cmp() END RISE COARSE never had fails = 0 for chan %3d", (chan_0base + 1) );
			TraceMessage ( buf, MESSAGE_TYPE_DEBUG );
		}
		tester->SetFailed ();
		tester->DLog (AUTONUM, "DSQ Calibration","Cmp End Rise Not There");
		return FALSE;
	}
	//************ Cmp End Rise fine delay, 210pS steps *******************
    for( edge_dly += (1.5 * 1e-9); edge_dly > end_delay; edge_dly -= (0.200 * 1e-9) )
    {
        ddp->ClearFails();                  // Clear all failures
        ddp->ClearAFR( "Allpins" );         // Clear all fails

        ddp->Delays( "Allpins", "Tset1", DDP_COMPARE, start_delay, edge_dly, false );
        ddp->BurstEnableAt( "CompLoAll" );
		ftime( &timebuffer );
		start = (double)timebuffer.time*1e3 +  (double)timebuffer.millitm;
		time_diff = start+PATTERN_TIME_OUT;
		bursting = ddp->BurstInProgress();
		while( (start <= time_diff) && bursting ) {
			bursting = ddp->BurstInProgress();
			ftime( &timebuffer );
			start = (double)timebuffer.time*1e3 +  (double)timebuffer.millitm;
		}
		if (start >= time_diff) {
			tester->SetFailed ();
			tester->DLog (AUTONUM, "DSQ Calibration","Comp.Edge Pattern Time Out");
			*delay_start_rise = -1,0;
			*delay_start_fall = -1.0;
			*delay_end_rise = -1.0;
			*delay_end_fall = -1.0;
			return FALSE;
		}
        num_fails = ddp->HRAMNumberFailures();
        if (num_fails < (NUM_FAILS / 2))
            break;
    }
    *delay_end_rise = edge_dly;          // return value for end edge
	return TRUE;
}	// cal_find_edges_Cmp

UNIX_STATIC BOOL Init_AC_Cal ( void )
{
 short	i;

	for (i = 0; i < MAX_CHAN; i++) {
		g_Delays[i].DrvStartRise = 0.0;
		g_Delays[i].DrvStartFall = 0.0;
		g_Delays[i].DrvEndRise = 0.0;
		g_Delays[i].DrvEndFall = 0.0;
		g_Delays[i].DrvEnable = 0.0;
		g_Delays[i].DrvDisable = 0.0;
		g_Delays[i].CmpStartRise = 0.0;
		g_Delays[i].CmpStartFall = 0.0;
		g_Delays[i].CmpEndRise = 0.0;
		g_Delays[i].CmpEndFall = 0.0;
		g_Delays[i].DrvStartRise2 = 0.0;
		g_Delays[i].DrvStartFall2 = 0.0;
		g_Delays[i].DrvEndRise2 = 0.0;
		g_Delays[i].DrvEndFall2 = 0.0;
		g_Delays[i].DrvEnable2 = 0.0;
		g_Delays[i].DrvDisable2 = 0.0;
		g_Delays[i].CmpStart2 = 0.0;
		g_Delays[i].CmpEnd2 = 0.0;
	}
	if (ddp->BurstInProgress())
		ddp->ForceIdle();
	return true;
}

/****************************************************************************
			cal_find_edges_Drv

	Apply short at super node.
	Turn on single channel's driver & comparator (CLKE format).
	Drive a positive pulse.

	Pulse Start edge will initially be Vih/2 (50 Ohm drives 50 Ohm).
	Pulse goes to ground after round trip to super node.
		Measure this falling edge as Start-Rise WaitmSec  / 2.

	Pulse End edge will initially be -(Vih/2), pulling current out of line.
	Pulse goes back up to ground after round trip.
		Measure this rising edge as End-Fall WaitmSec  / 2.

	Repeat above scheme with CLKEC format to obtain Start-Fall & End-Rise WaitmSec s / 2

	Return CAL_ERROR_VAL for any value with an error.

		NOTE: Based on 5 MHz T0 = 200ns period.

****************************************************************************/
UNIX_STATIC BOOL cal_find_edges_Drv( int slot, int chan_0base, double *start_rise, double *start_fall,
									double *end_rise, double *end_fall )
{
  char		buff[128];
  char		buf[80];
  short		intPin,intSlot;
  int		bursting;
  int		num_fails;
  double	delay, end_delay, level, result;
  double			start,time_diff;
  struct			timeb timebuffer;

	*start_rise = *start_fall = *end_rise = *end_fall = CAL_ERROR_VAL;
	sprintf (buff,"%d",chan_0base+1);
	ddp->PinRelayState( buff, DDP_DRIVE_SENSE ); 	   // drive & comparator
	ddp->SetRef (ALLPINS,  DDP_VIL, 0.0, true);	// Driver Vil @ ground to match short
	//************ Drv Start Rise fine delay, 210ps steps *******************
	ddp->Format( "Allpins", DDP_CLKE);
	ddp->MaskChannels( "Allpins" );
	ddp->UnMaskChannels( buff );
	level = 0.660; //gVih / 4.0							// compare at midway of Vih/2
	ddp->SetRef( "Allpins", DDP_VOL, level, true );		  // comparator low level
	ddp->SetRef( "Allpins", DDP_VOH, level, true );		  // comparator high level
	WaitmSec( 5 );
	delay = g_Delays[chan_0base].CmpStartFall + (20.0 * 1e-9); 	  //well past end of bounced back pulse
	end_delay = delay - (25.0 * 1e-9);
	//****************************************************************************************
	//***** NOTE: CAL LOAD BOARD MUST HAVE 0 OHM RESISTORS FOR R8 = SLOT2, R9=SLOT4, ETC. ****
	//***** 	   ALSO: BE SURE BNC SHORT TO GROUND INSTALLED ON EITHER BNC			  ****
	//***** 				SEE 912-0166-00 Sheet 12 of 13, Generic DPC Cal Load Board	  ****
	//****************************************************************************************
	ddp->ForceIdle();
	for( ; delay > end_delay; delay -= (0.200 * 1e-9) ) {
		ddp->ClearFails();					// Clear all failures
		ddp->ClearAFR( "Allpins" ); 		// Clear all fails
		ddp->Delays( "Allpins", "Tset1", DDP_COMPARE, delay, delay + (15.0 * 1e-9), false );
		num_fails = 0;
		WaitmSec(5);
		ddp->BurstEnableAt ( "CompLoAll" );
		ftime( &timebuffer );
		start = (double)timebuffer.time*1e3 +  (double)timebuffer.millitm;
		time_diff = start+PATTERN_TIME_OUT;
		bursting = ddp->BurstInProgress();
		while((start <= time_diff) && bursting) {
			bursting = ddp->BurstInProgress();
			ftime( &timebuffer );
			start = (double)timebuffer.time*1e3 +  (double)timebuffer.millitm;
		}
		if (start >= time_diff) {
			tester->SetFailed ();
			tester->DLog (AUTONUM, "DSQ Calibration","Drv.Edge Pattern Time Out");
			*start_rise = -1,0;
			*start_fall = -1.0;
			return FALSE;
		}
		num_fails = ddp->HRAMNumberFailures();
		if (num_fails > (NUM_FAILS / 2))
			break;
	}
	if (delay < end_delay) {
		sprintf( buf, "cal_find_edges_Drv() DrvStartRise never had fails > 0 for chan %3d", (chan_0base + 1) );
		if ( GetModeVarBool (FACTORY_TEST_MODE))
			TraceMessage (buf, MESSAGE_TYPE_DEBUG);
		tester->SetFailed ();
		tester->DLog (AUTONUM, "DSQ Calibration",buf);
		return FALSE;
	}
	else {
		delay += (0.250 * 1e-9);						// back up from above loop
		intSlot = DPCSlotNum[chan_0base / 16];
		intPin = (chan_0base % 16) + 1;
		sprintf(buff,"Slot %u, Pin %u",intSlot,intPin);
		g_passFlag &= tester->DLog (AUTONUM, "DrvStartRise", delay, 19e-9, 24e-9, U_ns,buff );
		if (g_passFlag)
			result = delay - g_Delays[chan_0base].CmpStartFall;
		else
			result = -1.0;
		*start_rise = result;
	}
	//************ Drv Start Fall fine delay, 210ps steps *******************
	ddp->Format( "Allpins", DDP_CLKEC);
	level = -0.540;								// negative-going pulse
	ddp->SetRef( "Allpins", DDP_VOL, level, true );		// comparator low level
	ddp->SetRef( "Allpins", DDP_VOH, level, true );		// comparator high level
	WaitmSec(5);
	delay = g_Delays[chan_0base].CmpStartFall + (20.0 * 1e-9);		//well past end of bounced back pulse
	end_delay = delay - (25.0 * 1e-9);
	for( ; delay > end_delay; delay -= (0.200 * 1e-9) ) {
		ddp->ClearFails();					// Clear all failures
		ddp->ClearAFR( "Allpins" ); 		// Clear all fails
		ddp->Delays( "Allpins", "Tset1", DDP_COMPARE, delay, delay + (15.0 * 1e-9), false );
		ddp->BurstEnableAt("CompHiAll");		// short to ground appears as HI
		start = (double)timebuffer.time*1e3 +  (double)timebuffer.millitm;
		time_diff = start+PATTERN_TIME_OUT;
		bursting = ddp->BurstInProgress();
		while((start <= time_diff) && bursting) {
			bursting = ddp->BurstInProgress();
			ftime( &timebuffer );
			start = (double)timebuffer.time*1e3 +  (double)timebuffer.millitm;
		}
		if (start >= time_diff) {
			tester->SetFailed ();
			tester->DLog (AUTONUM, "DSQ Calibration","Drv.Edge Pattern Time Out");
			*start_rise = -1,0;
			*start_fall = -1.0;
			return FALSE;
		}
		num_fails = ddp->HRAMNumberFailures();
		if (num_fails > (NUM_FAILS / 2))			// fail when negative pulse encountered
			break;
	}
	if (delay < end_delay) {
		sprintf( buf, "cal_find_edges_Drv() DrvStartFall never had fails > 0 for chan %3d", (chan_0base + 1) );
		if ( GetModeVarBool (FACTORY_TEST_MODE))
			TraceMessage (buf, MESSAGE_TYPE_DEBUG);
		tester->SetFailed ();
		tester->DLog (AUTONUM, "DSQ Calibration",buf);
		return FALSE;
	}
	else {
		delay += (0.250 * 1e-9);						// back up from above loop
		g_passFlag &= tester->DLog (AUTONUM, "DrvStartFall", delay, 19e-9, 24e-9, U_ns);
		if (g_passFlag)
			result = delay - g_Delays[chan_0base].CmpStartRise;
		else
			result = -1.0;
		*start_fall = result;
	}
	//************ Drv End Rise fine delay, 210ps steps *******************
	ddp->Format( "Allpins", DDP_CLKEC);
	level = 0.660;								// compare at midway of Vih/2
	ddp->SetRef( "Allpins", DDP_VOL, level, true );		// comparator low level
	ddp->SetRef( "Allpins", DDP_VOH, level, true );		// comparator high level
	WaitmSec( 5 );
	delay = g_Delays[chan_0base].CmpStartFall + (120.0 * 1e-9);		//well past end of bounced back pulse
	end_delay = delay - (35.0 * 1e-9);
	for( ; delay > end_delay; delay -= (0.200 * 1e-9) ) {
		ddp->ClearFails();					// Clear all failures
		ddp->ClearAFR( "Allpins" ); 		// Clear all fails
		ddp->Delays( "Allpins", "Tset1", DDP_COMPARE, delay, delay + (15.0 * 1e-9), false );
		ddp->BurstEnableAt ( "CompLoAll" );
		ftime( &timebuffer );
		start = (double)timebuffer.time*1e3 +  (double)timebuffer.millitm;
		time_diff = start+PATTERN_TIME_OUT;
		bursting = ddp->BurstInProgress();
		while((start <= time_diff) && bursting) {
			bursting = ddp->BurstInProgress();
			ftime( &timebuffer );
			start = (double)timebuffer.time*1e3 +  (double)timebuffer.millitm;
		}
		if (start >= time_diff) {
			tester->SetFailed ();
			tester->DLog (AUTONUM, "DSQ Calibration","Drv.Edge Pattern Time Out");
			*start_rise = -1,0;
			*start_fall = -1.0;
			return FALSE;
		}
		num_fails = ddp->HRAMNumberFailures();
		if (num_fails > (NUM_FAILS / 2))
			break;
	}
	if (delay < end_delay) {
		sprintf( buf, "cal_find_edges_Drv() DrvEndRise never had fails > 0 for chan %3d", (chan_0base + 1) );
		if ( GetModeVarBool (FACTORY_TEST_MODE))
			TraceMessage (buf, MESSAGE_TYPE_DEBUG);
		tester->SetFailed ();
		tester->DLog (AUTONUM, "DSQ Calibration",buf);
		return FALSE;
	}
	else {
		delay += (0.250 * 1e-9);						// back up from above loop
		g_passFlag &= tester->DLog (AUTONUM, "DrvEndRise", (delay - (100.0 * 1e-9)), 19e-9, 24e-9, U_ns);
		if (g_passFlag)
			result = delay - g_Delays[chan_0base].CmpStartFall - (100.0 * 1e-9);
		else
			result = -1.0;
		*end_rise = result;
	}
	//************ Drv End Fall fine delay, 210ps steps *******************
	ddp->Format( "Allpins", DDP_CLKE);
	level = -0.540;								// negative-going pulse
	ddp->SetRef( "Allpins", DDP_VOL, level, true );		// comparator low level
	ddp->SetRef( "Allpins", DDP_VOH, level, true );		// comparator high level
	WaitmSec( 5 );
	delay = g_Delays[chan_0base].CmpStartFall + (120.0 * 1e-9);		//well past end of bounced back pulse
	end_delay = delay - (35.0 * 1e-9);
	for( ; delay > end_delay; delay -= (0.200 * 1e-9) ) {
		ddp->ClearFails();					// Clear all failures
		ddp->ClearAFR( "Allpins" ); 		// Clear all fails
		ddp->Delays( "Allpins", "Tset1", DDP_COMPARE, delay, delay + (15.0 * 1e-9), false );
		ddp->BurstEnableAt( "CompHiAll" );
		ftime( &timebuffer );
		start = (double)timebuffer.time*1e3 +  (double)timebuffer.millitm;
		time_diff = start+PATTERN_TIME_OUT;
		bursting = ddp->BurstInProgress();
		while((start <= time_diff) && bursting) {
			bursting = ddp->BurstInProgress();
			ftime( &timebuffer );
			start = (double)timebuffer.time*1e3 +  (double)timebuffer.millitm;
		}
		if (start >= time_diff) {
			tester->SetFailed ();
			tester->DLog (AUTONUM, "DSQ Calibration","Drv.Edge Pattern Time Out");
			*start_rise = -1,0;
			*start_fall = -1.0;
			return FALSE;
		}
		num_fails = ddp->HRAMNumberFailures();
		if (num_fails > (NUM_FAILS / 2))			// fail when negative pulse encountered
			break;
	}
	if (delay < end_delay) {
		sprintf( buf, "cal_find_edges_Drv() DrvEndFall never had fails > 0 for chan %3d", (chan_0base + 1) );
		if ( GetModeVarBool (FACTORY_TEST_MODE))
			TraceMessage (buf, MESSAGE_TYPE_DEBUG);
		tester->SetFailed ();
		tester->DLog (AUTONUM, "DSQ Calibration",buf);
		return FALSE;
	}
	else {
		delay += (0.250 * 1e-9);						// back up from above loop
		g_passFlag &= tester->DLog (AUTONUM, "DrvEndFall", (delay - (100.0 * 1e-9)), 19e-9, 24e-9, U_ns);
		if (g_passFlag)
			result = delay - g_Delays[chan_0base].CmpStartRise - (100.0 * 1e-9);
		else
			result = -1.0;
		*end_fall = result;
	}
	return TRUE;
/*
  BOOL		bursting;
  char		buff[128];
  char		buf[80];
  unsigned short	pattern_status;
  int		num_fails;
  double	delay , end_delay , level, result,start,time_diff;

  struct timeb timebuffer;

	*start_rise = *start_fall = *end_rise = *end_fall = CAL_ERROR_VAL;
	sprintf (buff,"%d",chan_0base+1);
	ddp->PinRelayState( buff, DDP_DRIVE_SENSE ); 	   // drive & comparator
	ddp->SetRef (ALLPINS,  DDP_VIL, 0.0, false);	// Driver Vil @ ground to match short
	//************ Start Rise fine WaitmSec , 250ps steps *******************
	ddp->Format( "Allpins", DDP_CLKE);
	ddp->MaskChannels( "Allpins" );
	ddp->UnMaskChannels( buff );
	level = 0.6;									// compare at midway of Vih/4
	ddp->SetRef( "Allpins", DDP_VOL, level );		// comparator low level
	ddp->SetRef( "Allpins", DDP_VOH, level );		// comparator high level
	WaitmSec(10);
	delay = g_Delays[chan_0base].CmpStart + (20.0 * 1e-9); 	  //well past end of bounced back pulse
	end_delay  = delay - (25.0 * 1e-9);
	//****************************************************************************************
	//***** NOTE: CAL LOAD BOARD MUST HAVE 0 OHM RESISTORS FOR R8 = SLOT2, R9=SLOT4, ETC. ****
	//***** 	   ALSO: BE SURE BNC SHORT TO GROUND INSTALLED ON EITHER BNC			  ****
	//***** 				SEE 912-0166-00 Sheet 12 of 13, Generic DPC Cal Load Board	  ****
	//****************************************************************************************
	ddp->ForceIdle();
	for( ; delay > end_delay ; delay -= (0.2 * 1e-9) ) {
		ddp->ClearFails();					// Clear all failures
		ddp->ClearAFR( "Allpins" ); 		// Clear all fails
		ddp->Delays( "Allpins", "Tset1", DDP_COMPARE, delay, delay + (15.0 * 1e-9), false );
		ddp->BurstEnableAt ( "CompLoAll" );
		bursting = ddp->BurstInProgress(&pattern_status);
		ftime( &timebuffer );
		start = (double)timebuffer.time*1e3 +  (double)timebuffer.millitm;
		time_diff = start+PATTERN_TIME_OUT;
		while((start <= time_diff) && bursting) {
			bursting = ddp->BurstInProgress(&pattern_status);
			ftime( &timebuffer );
			start = (double)timebuffer.time*1e3 +  (double)timebuffer.millitm;
		}
		if (start >= time_diff) {
			tester->SetFailed ();
			tester->DLog (AUTONUM, "DSQ Calibration",pattern_status,U_HEX16,"Drv.Edge Pattern Time Out");
			*start_rise = -1,0;
			*start_fall = -1.0;
			return FALSE;
		}
		num_fails = ddp->HRAMNumberFailures();
		if (num_fails > (NUM_FAILS / 2))
			break;
	}
	if (delay  < end_delay ) {
		sprintf( buf, "DRV START RISE FAIL PIN %3d", (chan_0base + 1) );
		TraceMessage (buf, MESSAGE_TYPE_DEBUG);
		return FALSE;
	}
	else {
		delay += (0.250 * 1e-9);						// back up from above loop
		intSlot = chan_0base / 16;
		intSlot = DPCSlotNum[intSlot];
		intPin = (chan_0base % 16) + 1;
		sprintf(buff,"Slot %u Channel ",intSlot, intPin);
		g_passFlag &= tester->DLog (AUTONUM, "DrvStartRise", delay, 19e-9, 24e-9, U_ns,buff );
		result = delay - gDelays[chan_0base].CmpStartFall;
		*start_rise = result;
		if (tester->GetModeVarBool ("FactoryModeON")) {
			sprintf( buf, "DRV START RISE PASS Pin %3d", (chan_0base + 1) );
			TraceMessage (buf, MESSAGE_TYPE_DEBUG);
		}
	}
	//************ Start Fall fine delay , 200ps steps *******************
	ddp->Format( "Allpins", DDP_CLKEC);
	level = -0.6;								// negative-going pulse
	ddp->SetRef( "Allpins", DDP_VOL, level );		// comparator low level
	ddp->SetRef( "Allpins", DDP_VOH, level );		// comparator high level
	WaitmSec(10);
	delay = g_Delays[chan_0base].CmpStart + (20.0 * 1e-9);		//well past end of bounced back pulse
	end_delay  = delay - (25.0 * 1e-9);
	for( ; delay > end_delay ; delay -= (0.2 * 1e-9) ) {
		ddp->ClearFails();					// Clear all failures
		ddp->ClearAFR( "Allpins" ); 		// Clear all fails
		ddp->Delays( "Allpins", "Tset1", DDP_COMPARE, delay, delay + (15.0 * 1e-9), false );
		ddp->BurstEnableAt("CompHiAll");		// short to ground appears as HI
		bursting = ddp->BurstInProgress(&pattern_status);
		ftime( &timebuffer );
		start = (double)timebuffer.time*1e3 +  (double)timebuffer.millitm;
		time_diff = start+PATTERN_TIME_OUT;
		while((start <= time_diff) && bursting) {
			bursting = ddp->BurstInProgress(&pattern_status);
			ftime( &timebuffer );
			start = (double)timebuffer.time*1e3 +  (double)timebuffer.millitm;
		}
		if (start >= time_diff) {
			tester->SetFailed ();
			tester->DLog (AUTONUM, "DSQ Calibration",pattern_status,U_HEX16,"Drv.Edge Pattern Time Out");
			*start_rise = -1,0;
			*start_fall = -1.0;
			return false;
		}
		num_fails = ddp->HRAMNumberFailures();
		if (num_fails > (NUM_FAILS / 2))			// fail when negative pulse encountered
			break;
	}
	if (delay < end_delay ) {
		sprintf( buf, "DRV START FALL FAIL PIN %3d", (chan_0base + 1) );
		TraceMessage (buf, MESSAGE_TYPE_DEBUG);
		return false;
	}
	else {
		delay += (0.2 * 1e-9);						// back up from above loop
		result = delay - g_Delays[chan_0base].CmpStart;
		*start_fall = result;
		if (tester->GetModeVarBool ("FactoryModeON")) {
			sprintf( buf, "DRV START FALL PASS Pin %3d", (chan_0base + 1) );
			TraceMessage (buf, MESSAGE_TYPE_DEBUG);
		}
	}
	//************ End Rise fine delay, 200ps steps *******************
	ddp->Format( "Allpins", DDP_CLKEC);
	level = 0.6;								// compare at midway of Vih/2
	ddp->SetRef( "Allpins", DDP_VOL, level );		// comparator low level
	ddp->SetRef( "Allpins", DDP_VOH, level );		// comparator high level
	WaitmSec( 10 );
	delay = g_Delays[chan_0base].CmpStart + (120.0 * 1e-9);		//well past end of bounced back pulse
	end_delay  = delay - (35.0 * 1e-9);
	for( ; delay > end_delay ; delay -= (0.2 * 1e-9) ) {
		ddp->ClearFails();					// Clear all failures
		ddp->ClearAFR( "Allpins" ); 		// Clear all fails
		ddp->Delays( "Allpins", "Tset1", DDP_COMPARE, delay, delay + (15.0 * 1e-9), false );
		ddp->BurstEnableAt ( "CompLoAll" );
		bursting = ddp->BurstInProgress(&pattern_status);
		ftime( &timebuffer );
		start = (double)timebuffer.time*1e3 +  (double)timebuffer.millitm;
		time_diff = start+PATTERN_TIME_OUT;
		while((start <= time_diff) && bursting) {
			bursting = ddp->BurstInProgress(&pattern_status);
			ftime( &timebuffer );
			start = (double)timebuffer.time*1e3 +  (double)timebuffer.millitm;
		}
		if (start >= time_diff) {
			tester->SetFailed ();
			tester->DLog (AUTONUM, "DSQ Calibration",pattern_status,U_HEX16,"Drv.Edge Pattern Time Out");
			*start_rise = -1,0;
			*start_fall = -1.0;
			return false;
		}
		num_fails = ddp->HRAMNumberFailures();
		if (num_fails > (NUM_FAILS / 2))
			break;
	}
	if (delay < end_delay ) {
		sprintf( buf, "DRV END RISE RISE FAIL PIN %3d", (chan_0base + 1) );
		TraceMessage (buf, MESSAGE_TYPE_DEBUG);
		return false;
	}
	else {
		delay += (0.2 * 1e-9);						// back up from above loop
		result = delay - g_Delays[chan_0base].CmpStart - (100.0 * 1e-9);
		*end_rise = result;
		if (tester->GetModeVarBool ("FactoryModeON")) {
			sprintf( buf, "DRV END RISE PASS Pin %3d", (chan_0base + 1) );
			TraceMessage (buf, MESSAGE_TYPE_DEBUG);
		}
	}
	//************ End Fall fine delay, 200ps steps *******************
	ddp->Format( "Allpins", DDP_CLKE);
	level = -0.6;								// negative-going pulse
	ddp->SetRef( "Allpins", DDP_VOL, level );		// comparator low level
	ddp->SetRef( "Allpins", DDP_VOH, level );		// comparator high level
	WaitmSec( 10 );
	delay = g_Delays[chan_0base].CmpStart + (120.0 * 1e-9);		//well past end of bounced back pulse
	end_delay  = delay - (35.0 * 1e-9);
	for( ; delay > end_delay; delay -= (0.2 * 1e-9) ) {
		ddp->ClearFails();					// Clear all failures
		ddp->ClearAFR( "Allpins" ); 		// Clear all fails
		ddp->Delays( "Allpins", "Tset1", DDP_COMPARE, delay , delay + (15.0 * 1e-9), false );
		ddp->BurstEnableAt( "CompHiAll" );
		bursting = ddp->BurstInProgress(&pattern_status);
		ftime( &timebuffer );
		start = (double)timebuffer.time*1e3 +  (double)timebuffer.millitm;
		time_diff = start+PATTERN_TIME_OUT;
		while((start <= time_diff) && bursting) {
			bursting = ddp->BurstInProgress(&pattern_status);
			ftime( &timebuffer );
			start = (double)timebuffer.time*1e3 +  (double)timebuffer.millitm;
		}
		if (start >= time_diff) {
			tester->SetFailed ();
			tester->DLog (AUTONUM, "DSQ Calibration",pattern_status,U_HEX16,"Drv.Edge Pattern Time Out");
			*start_rise = -1,0;
			*start_fall = -1.0;
			return false;
		}
		num_fails = ddp->HRAMNumberFailures();
		if (num_fails > (NUM_FAILS / 2))			// fail when negative pulse encountered
			break;
	}
	if (delay < end_delay ) {
		sprintf( buf, "DRV END FALL FAIL PIN %3d", (chan_0base + 1) );
		TraceMessage (buf, MESSAGE_TYPE_DEBUG);
		return false;
	}
	else {
		delay += (0.2 * 1e-9);						// back up from above loop
		result = delay - g_Delays[chan_0base].CmpStart - (100.0 * 1e-9);
		*end_fall = result;
		if (tester->GetModeVarBool ("FactoryModeON")) {
			sprintf( buf, "DRV END FALL PASS Pin %3d", (chan_0base + 1) );
			TraceMessage (buf, MESSAGE_TYPE_DEBUG);
		}
	}
	return true;
*/
}	// cal_find_edges_Drv

// Make_Ac_Cal_Measurements_Positive' identifies the slowest drive edge(Most_Positive_Edge)
// and sets it's value in the g_Delays array to zero.
// All other edges are subtracted from the Most_Positive_Edge and loaded into the g_Delays arrays.
// delay's of edges which fail to be properly detected( > Max_Edge_Considered) are zeroed out in the g_Delays arrays.
UNIX_STATIC void Make_Ac_Cal_Measurements_Positive ( void )
{
 short  i;
 double Most_Positive_Edge; // Refers to the slowest valid drive edge in the system

	// Find the Most_Positive_Edge of all drive edges.
	Most_Positive_Edge = g_Delays[0].DrvStartRise;

    for (i = 0; i < (16 * dpc_count); i++) {
		if (g_Delays[i].DrvStartRise > Most_Positive_Edge)
			Most_Positive_Edge = g_Delays[i].DrvStartRise;
		if (g_Delays[i].DrvStartFall > Most_Positive_Edge)
			Most_Positive_Edge = g_Delays[i].DrvStartFall;
		if (g_Delays[i].DrvEndRise > Most_Positive_Edge)
			Most_Positive_Edge = g_Delays[i].DrvEndRise;
		if (g_Delays[i].DrvEndFall > Most_Positive_Edge)
			Most_Positive_Edge = g_Delays[i].DrvEndFall;
    }
	 // Shift and align all drive edges positive using the Most_Positive_Edge.
    for (i = 0; i < (16 * dpc_count); i++) {
		g_Delays[i].DrvStartRise = Most_Positive_Edge - g_Delays[i].DrvStartRise;
		g_Delays[i].DrvStartFall = Most_Positive_Edge - g_Delays[i].DrvStartFall;
		g_Delays[i].DrvEndRise = Most_Positive_Edge - g_Delays[i].DrvEndRise;
		g_Delays[i].DrvEndFall = Most_Positive_Edge - g_Delays[i].DrvEndFall;
    }
} // Make_Ac_Cal_Measurements_Positive

UNIX_STATIC BOOL readTMUavg( double *mean, double *spread, double *std_dev)
{
  unsigned short	error_code=0;
  int				j;
  double			temp_result[NUM_TMU_AVG], min, max, tempmean, tempstd;

	min = max = temp_result[0] = 0.0;
	// Pattern used is a single run providing ARM and single pulse
	for (j = 0; j < NUM_TMU_AVG;j++) {
		ddp->BurstEnableAt( "One_Of_4" );
		if (ddp->TMUMeasure( &temp_result[j], 10.0*1e-3, true ) != 0) {
			ddp->TMULastError ( &error_code );
			*mean = 0.0;
			*std_dev = 0.0;
			*spread = 0.0;
			return FALSE;
		}
		else {
			if (temp_result[j] > max)
				max = temp_result[j];
			if (temp_result[j] < min)
				min = temp_result[j];
			ddp->ForceIdle ();
			ddp->TMUArm ();
			WaitmSec (10);
		}
	}
	*spread = max - min;
	tempmean = 0.0;					// calculate mean
	for (j = 0; j < NUM_TMU_AVG; j++)
		tempmean += temp_result[j];
	tempmean = (tempmean / (double) NUM_TMU_AVG);
	*mean = tempmean;
	tempstd = 0.0;				// calculate standard deviation
	for (j = 0; j < NUM_TMU_AVG; j++)
		tempstd += ((temp_result[j] * temp_result[j]) / NUM_TMU_AVG);
	tempstd = sqrt(tempstd - (tempmean * tempmean));
	*std_dev = tempstd;
	return TRUE;		// success
}	// readTMUavg

UNIX_STATIC void HP53132A_PPW_setup( void )
{
  char	outBuf[80];

	 // abort the current measurement
	sprintf(outBuf, ":ABOR" );
	meterMan->Write( g_HP53131_address , outBuf );
	 // Positive Pulsewidth on Ch 1
	sprintf(outBuf, ":FUNC 'PWID 1';:INIT:CONT OFF" );
	meterMan->Write( g_HP53131_address , outBuf );

	sprintf(outBuf, ":TINT:ARM:STAR:SOUR IMM" );
	meterMan->Write( g_HP53131_address , outBuf );
	sprintf(outBuf, ":TINT:ARM:STOP:SOUR IMM" );
	meterMan->Write( g_HP53131_address , outBuf );
	sprintf(outBuf, ":DISP:TEXT:FEED 'CALC3'" );
	meterMan->Write( g_HP53131_address , outBuf );
	sprintf(outBuf, ":CALC3:AVER:TYPE MEAN" );
	meterMan->Write( g_HP53131_address , outBuf );
	sprintf(outBuf, ":CALC3:AVER:COUNT 10" );
	meterMan->Write( g_HP53131_address , outBuf );
	sprintf(outBuf, ":CALC3:AVER ON" );
	meterMan->Write( g_HP53131_address , outBuf );
	sprintf(outBuf, ":TRIG:COUNT:AUTO ON" );
	meterMan->Write( g_HP53131_address , outBuf );

}	// HP53132A_PPW_setup

UNIX_STATIC void HP53132A_readMean( double *result)
{
  char	outBuf[80], recBuf[40];

	sprintf(outBuf, ":INIT;*OPC" );		// start taking meas; Oper Complete?
	meterMan->Write( g_HP53131_address , outBuf );
	sprintf(outBuf, "*OPC?");
	do {
		meterMan->Write( g_HP53131_address , "*OPC?" );
		meterMan->Read( g_HP53131_address, recBuf , 20);
	}
	while (recBuf[0] != '1');

	sprintf(outBuf, ":CALC3:DATA?");
	meterMan->Write( g_HP53131_address , ":CALC3:DATA?" );
	meterMan->Read(g_HP53131_address, recBuf , 40);
	 // convert buffer to return value
	sscanf( recBuf, "%lf", result );
}	// HP53132A_readMean

UNIX_STATIC void HP53132A_NPW_setup( void )
{
  char	outBuf[80];

	 // abort the current measurement
	sprintf(outBuf, ":ABOR" );
	meterMan->Write(g_HP53131_address, outBuf);

	 // Negative Pulsewidth on Ch 1
	sprintf(outBuf, ":FUNC 'NWID 1';:INIT:CONT OFF" );
	meterMan->Write( g_HP53131_address , outBuf );

	sprintf(outBuf, ":TINT:ARM:STAR:SOUR IMM" );
	meterMan->Write( g_HP53131_address , outBuf );
	sprintf(outBuf, ":TINT:ARM:STOP:SOUR IMM" );
	meterMan->Write( g_HP53131_address , outBuf );

	sprintf(outBuf, ":DISP:TEXT:FEED 'CALC3'" );
	meterMan->Write( g_HP53131_address , outBuf );
	sprintf(outBuf, ":CALC3:AVER:TYPE MEAN" );
	meterMan->Write( g_HP53131_address, outBuf );
	sprintf(outBuf, ":CALC3:AVER:COUNT 10" );
	meterMan->Write( g_HP53131_address , outBuf );
	sprintf(outBuf, ":CALC3:AVER ON" );
	meterMan->Write( g_HP53131_address , outBuf );
	sprintf(outBuf, ":TRIG:COUNT:AUTO ON" );
	meterMan->Write( g_HP53131_address , outBuf );

}	// HP53132A_NPW_setup

// FindDevice (UINT box);

//for (i = 1 ; i < GPIB_DEVICES ; i++)

UNIX_STATIC BOOL HP53132A_init ( void )
{
  char	recBuf[42];
  char	*str_found;
  UINT	box;

  STISTATUS i_status;

	box = 3;
	recBuf[0] = 0x00;
	i_status = meterMan->FindDevice (box);
	meterMan->Write(box, "*IDN?");
	meterMan->Read(box, recBuf, 42);
	str_found = strstr (recBuf, "53132A");
	if (str_found != NULL) {
		g_HP53131_address = box;
		meterMan->Write(box, "*RST");
		meterMan->Write(box, "*CLS");
		meterMan->Write(box, "*SRE 0");
		meterMan->Write(box, "*ESE 0");
		meterMan->Write(box, ":STAT:PRES");
		return true;
	}
	return false;
}

UNIX_STATIC void HP53132A_Freq_setup( void )
{
  char	outBuf[80];

	sprintf(outBuf, ":CALC3:AVER OFF" );		//turn off averaging
	meterMan->Write( g_HP53131_address , outBuf );
	 // frequency on Ch 1
	sprintf(outBuf, ":FUNC 'FREQ 1';:INIT:CONT ON" );
	meterMan->Write( g_HP53131_address , outBuf );
	 // abort the current measurement
	sprintf(outBuf, ":ABOR;:INIT:CONT ON" );
	meterMan->Write( g_HP53131_address , outBuf );
	 // Gate time of 1.0 seconds
	sprintf(outBuf, ":FREQ:ARM:STAR:SOUR IMM" );
	meterMan->Write( g_HP53131_address , outBuf );
	sprintf(outBuf, ":FREQ:ARM:STOP:SOUR TIM" );
	meterMan->Write( g_HP53131_address , outBuf );
	sprintf(outBuf, ":FREQ:ARM:STOP:TIM 1.0" );
	meterMan->Write( g_HP53131_address , outBuf );
}	// HP53132A_Freq_setup

UNIX_STATIC void HP53132A_Read( double *result )
{
  char	recBuf[40];

	 // initiate measurement and read frequency
	meterMan->Write( g_HP53131_address, ":READ?");
	meterMan->Read(g_HP53131_address, recBuf, 40 );
	 // convert buffer to return value
	sscanf( recBuf, "%lf", result );
	/* set continuous display to see what's going on */
}	// HP53132A_Read

/*
	for (i = 0; i < (16 * dpc_count);) {
		slot_num = DPCSlotNum[i/16];
		dpcBoard = (StiDpcBoard&) *dpc->GetBoard(slot_num);
		for (j=0;j<16;j++) {
			sprintf (Pin_Name, "Slot %d Pin %d",slot_num,j+1);
			ref_Delays[i].CmpStart = dpcBoard.GetCalibration()->GetPinDelay (j, DDP_COMPARE_START);
			ref_Delays[i].CmpStart = dpcBoard.GetCalibration()->GetPinDelay (j, DDP_COMPARE_END);
			j++;
		}
	}
// DEBUG
			ddp->TMUMeasure( &result, 10.0*1e-3, true );
// DEBUG
#define STIDDP_TMU_NO_RESULTS	0x0000
#define STIDDP_TMU_NOT_ARMED	0x0001
#define STIDDP_TMU_NOT_STARTED	0x0002
#define STIDDP_TMU_NOT_STOPPED	0x0003
#define STIDDP_TMU_OVERFLOW		0x0004
#define STIDDP_TMU_UNDERFLOW	0x0005
*/
