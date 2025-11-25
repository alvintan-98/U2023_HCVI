/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "StdAfx.h"             // DSQ Checker #includes

BOOL DSQChkTMUTest ( int slot )
{ 
  BOOL				testPassed = true;
  char				buff[128];
  USHORT			read_val,write_val,mask,initial_value;
  USHORT			TMU_error_code = 0,tmu_status;
  USHORT			tmuErrorReturn;
  short				Num_Errors_TMU = 0;
  int				i;
  double			rResult;
  double			delay_lines;
  double			FreqExpected = 0.0;
  double			Freq_Error = 0.0;
  const double		MEASURE_EDGE_OFFSETTIME = 100 * 1e-9;
  const double		MSTR_CLK = 100 * 1E6;
  const double		MSTR_CLK_PERIOD = (1 / (MSTR_CLK));
  int               channel = 0, offset = 0;

  StiFlashHeader	readTest;
  STISTATUS			localStatus = STISTATUS_OK;
  
	char tmuErrorCodesAsStrings [][128]= // See defines
	{
		"STIDDP_TMU_NO_RESULTS",
		"STIDDP_TMU_NOT_ARMED",
		"STIDDP_TMU_NOT_STARTED",
		"STIDDP_TMU_NOT_STOPPED",
		"STIDDP_TMU_OVERFLOW",
		"STIDDP_TMU_UNDERFLOW"
	};


	if (dsq->ReadTmuEEPromHeader (slot, readTest) == STISTATUS_OK) {
		if (strcmp(readTest.GetPartNumber(),"00000000") == 0) {			// Blank EEPROM ?
            tester->DLogFailMessage(slot,0,abs(DSQCK_AUTONUM) * offset,
				"TMU ID EEPROM is Blank", "Needs to be Programmed");
			if (tester->GetModeVarBool (STOP_ON_ERROR)) {
				return false;
			}
		}
        sprintf (buff, "TMU Board Hardware Version %s", readTest.GetBoardVersion());
        tester->DLogTestMessage(0, buff);
        sprintf (buff, "TMU Board Serial Number %s", readTest.GetSerialNumber());
        tester->DLogTestMessage(0, buff);
        sprintf (buff, "TMU Board Hardware Revision %s", readTest.GetBoardRevision());
        tester->DLogTestMessage(0, buff);
	}
	//  ********************************************************
	//	**************   TMU Data Lines Test    ****************
	//  ********************************************************

	initial_value = GETDSQREG( dsq, slot, DSQ_TMU_FREQ_DIV_LO );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_TMU_FREQ_DIV_LO, write_val );
		read_val = GETDSQREG( dsq, slot, DSQ_TMU_FREQ_DIV_LO );
		BOOL status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_TMU_FREQ_DIV_LO",read_val, write_val, write_val, U_HEX16, NULL, slot, channel);
		if (!status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	write_val = 0x0000;
    ++offset;
	do {
		SETDSQREG( dsq, slot, DSQ_TMU_FREQ_DIV_LO, write_val );
		read_val = GETDSQREG( dsq, slot, DSQ_TMU_FREQ_DIV_LO );
		BOOL status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_TMU_FREQ_DIV_LO",read_val, write_val, write_val, U_HEX16, NULL, slot, channel);
		if (!status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val += 0x5555;
	} while (write_val < 0xFFFF);
	SETDSQREG( dsq, slot, DSQ_TMU_FREQ_DIV_LO, initial_value );	//	Restore register content

	//  ************************************************************************
	//  *********************  CHECK ACAM ACCESS  ******************************
	//  ************************************************************************
	//	Note that registers in the ACAM are either read only or write only.
	//	To check the access to the ACAM there are 2 bits in the DSQ_TMUGP1_CNTL_0
	//	that can be read nack from the DSQ_TMUGP1_STAT_2.
	SETDSQREG( dsq, slot, DSQ_TMUGP1_INIT, 0x0003 );   //Reset ACAM, clear all internal regs
	write_val = 0x60;
	SETDSQREG( dsq, slot, DSQ_TMUGP1_CNTL_0, write_val );
	read_val = GETDSQREG( dsq, slot, DSQ_TMUGP1_STAT_2 );
    ++offset;
	BOOL status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "ACAM Access Test",read_val, 0x0018,0x0018,U_HEX16,NULL, slot, channel);
	if (!status) {
		testPassed = false;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
	//  ************************************************************************
	//  *********************  CHECK REGISTERS IN FPGA  ************************
	//  ************************************************************************
	mask = 0x000F;
	initial_value = GETDSQREG( dsq, slot, DSQ_TMU_FREQ_CNTL );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_TMU_FREQ_CNTL, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_TMU_FREQ_CNTL );
		BOOL status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_TMU_FREQ_CNTL",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status ) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_TMU_FREQ_CNTL, initial_value );	//	Restore register content
	mask = 0x00FF;
	initial_value = GETDSQREG( dsq, slot, DSQ_TMU_FREQ_DIV_HI );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_TMU_FREQ_DIV_HI, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_TMU_FREQ_DIV_HI );
		BOOL status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_TMU_FREQ_DIV_HI",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if (!status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_TMU_FREQ_DIV_HI, initial_value );	//	Restore register content
	mask = 0x00FF;
	initial_value = GETDSQREG( dsq, slot, DSQ_TMU_FREQ_DIV_LO );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_TMU_FREQ_DIV_LO, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_TMU_FREQ_DIV_LO );
		BOOL status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_TMU_FREQ_DIV_LO",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status ) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_TMU_FREQ_DIV_LO, initial_value );	//	Restore register content

	//////////////////////////////////////////////////////////////////
	initial_value = GETDSQREG( dsq, slot, DSQ_TMU_CNTL );	//	Save register content
    ++offset;
	for (write_val = 0x0000; write_val <= 0x0001;write_val += 0x0001) {
		SETDSQREG( dsq, slot, DSQ_TMU_CNTL, write_val );
		read_val = GETDSQREG( dsq, slot, DSQ_TMU_CNTL );
		BOOL status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_TMU_CNTL",read_val,write_val,write_val,U_HEX16,NULL, slot, channel);
		if (!status ) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR)) {
				return false;
			}
		}
	}
	SETDSQREG( dsq, slot, DSQ_TMU_CNTL, initial_value );	//	Restore register content
	mask = 0x002F;
	initial_value = GETDSQREG( dsq, slot, DSQ_TMU_MUX_SELECT );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_TMU_MUX_SELECT, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_TMU_MUX_SELECT );
		BOOL status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_TMU_MUX_SELECT",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status ) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR)) {
				return false;
			}
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_TMU_MUX_SELECT, initial_value );	//	Restore register content
	write_val = 0x0000;
	initial_value = GETDSQREG( dsq, slot, DSQ_TMU_HOLD_OFF_CNTL );	//	Save register content
	SETDSQREG( dsq, slot, DSQ_TMU_HOLD_OFF_CNTL, write_val );
	read_val = GETDSQREG( dsq, slot, DSQ_TMU_HOLD_OFF_CNTL );
    ++offset;
	status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_TMU_HOLD_OFF_CNTL",read_val,write_val,write_val,U_HEX16,NULL, slot, channel);
	if (!status) {
		testPassed = false;
		if (tester->GetModeVarBool (STOP_ON_ERROR)) {
			return false;
		}
	}
	write_val = 0x0001;
	SETDSQREG( dsq, slot, DSQ_TMU_HOLD_OFF_CNTL, write_val );
	read_val = GETDSQREG( dsq, slot, DSQ_TMU_HOLD_OFF_CNTL );
    ++offset;
	status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_TMU_HOLD_OFF_CNTL",read_val,write_val,write_val,U_HEX16,NULL, slot, channel);
	if (!status) {
		testPassed = false;
		if (tester->GetModeVarBool (STOP_ON_ERROR)) {
			return false;
		}
	}
	SETDSQREG( dsq, slot, DSQ_TMU_HOLD_OFF_CNTL, initial_value );	//	Restore register content
	mask = 0x00FF;
	initial_value = GETDSQREG( dsq, slot, DSQ_TMU_STOP1_HOLD_OFF_TIME_HI );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_TMU_STOP1_HOLD_OFF_TIME_HI, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_TMU_STOP1_HOLD_OFF_TIME_HI );
		BOOL status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_TMU_STOP1_HOLD_OFF_TIME_HI ",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if (!status ) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR)) {
				return false;
			}
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_TMU_STOP1_HOLD_OFF_TIME_HI, initial_value );	//	Restore register content
	mask = 0x00FF;
	initial_value = GETDSQREG( dsq, slot, DSQ_TMU_STOP1_HOLD_OFF_TIME_LO );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_TMU_STOP1_HOLD_OFF_TIME_LO, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_TMU_STOP1_HOLD_OFF_TIME_LO );
		BOOL status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_TMU_STOP1_HOLD_OFF_TIME_LO",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if (!status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_TMU_STOP1_HOLD_OFF_TIME_LO, initial_value );	//	Restore register content
//  ************************************************************************
//  *********************  SETUP CLOCKS AND PINCARDS  **********************
//  ************************************************************************
	ddp->Reset();
	localStatus = STISTATUS_OK;
	ddp->MasterClock ( DDP_INTERNAL_CLOCK, MSTR_CLK );// Set clock at 100 MHz
	const char *patPath = tester->GetFilePath(TMU_PATTERN_FILE);
	localStatus = ddp->PatternLoad(patPath);
	if (localStatus == STISTATUS_ERROR)
        tester->DLogTestMessage(1, "DSQ CHECKER, TMU Test Problem PatternLoad");
	localStatus = ddp->PatternCurrent(patPath);
	if (localStatus == STISTATUS_ERROR)
        tester->DLogTestMessage(1, "DSQ CHECKER, TMU Test Problem PatternCurrent");
	ddp->ClockSelect ("AllPins", DDP_T0);	// Set allpins at T0 rate
	// Set up Drive period with TSET 1
	// Drive Enable Window: start = 0ns, width = 9mclk's; stop = 9mclk's
	ddp->Delays ("AllPins", "Tset1", DDP_HIZ, MSTR_CLK_PERIOD*0, MSTR_CLK_PERIOD*11);
	// Drive Data Window:	start = 1mclk, width = 6mclk's; stop = 7mclk's
	ddp->Delays ("AllPins", "Tset1", DDP_DRIVE,   MSTR_CLK_PERIOD*1, MSTR_CLK_PERIOD*7);

	ddp->Delays ("Chan3", "Tset1", DDP_DRIVE,   MSTR_CLK_PERIOD*1, MSTR_CLK_PERIOD); // Arm must preceed measure edge, offset measured edge by some amount
	ddp->Delays ("Chan2", "Tset1", DDP_DRIVE,   MSTR_CLK_PERIOD*1 + MEASURE_EDGE_OFFSETTIME, MSTR_CLK_PERIOD*7 + MEASURE_EDGE_OFFSETTIME); 
	
	// Compare Window: start = 2mclk's, width = 1mclk's; stop = 3mclk's
	ddp->SetRef ("AllPins", DDP_VIL, 0.0);	// driver low level is 0V
	ddp->SetRef ("AllPins", DDP_VIH, 4.0);	// driver high level is 4.0V
	ddp->SetRef ("AllPins", DDP_VOL, 1.5);	// comparator low level is 1.5V
	ddp->SetRef ("AllPins", DDP_VOH, 3.0);	// comparator high level is 3.0V
	// Set sink, source, and commutate reference levels
	ddp->SetRef ("AllPins", DDP_IOL, 4e-3);  // 4mA sink current
	ddp->SetRef ("AllPins", DDP_IOH, 4e-3);  // 4mA source current
	ddp->SetRef ("AllPins", DDP_VC, 2.0);	// 2.0 commutate voltage
//  ************************************************************************
//  *************************  TIME MEASUREMENT  ***************************
//  ************************************************************************
    tester->DLogTestMessage(0, "TMU TIME MEASUREMENT Test, START");
	// TMU Delay Measurement using CPU Arm and FPGA
	ddp->TMUResetTMU ();
	ddp->C0Clock ("Tset1", 10000);	// Max div = 65535
	ddp->T0Clock ("Tset1", 2000);	// Max div = 4095
	WaitmSec (5);
	ddp->TMUDelay (
		DDP_TMU_PROG_ARM,		// TMU trigger
		"2",					// selected channel to be the input
		DDP_TMU_RISING, 		// edge start event
		"3",
		DDP_TMU_RISING,			// edge stop event
		DDP_TMU_COMP_HIGH,		// comparator to start measure
		DDP_TMU_COMP_HIGH,		// comparator to stop measure
		0.0,					// hold off time value
		2.000, 				// expected time
		false
	);
	ddp->BurstEnableAt( "longpulse" );
    tester->DLogTestMessage(0, "Measuring Long Delay....., Please wait...");
	WaitmSec (3000);
	if (ddp->TMUMeasure (&rResult, 3.0, false))
		ddp->TMULastError ( &TMU_error_code );
	rResult = rResult;					// CAL Value will be Substituted
    ++offset;
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "FPGA & CPU Arm",rResult, 1.999999*1e-0, 2.000001*1e-0, U_s, NULL, slot, channel);
	ddp->ForceIdle();
	// TMU Pulse Measurement using Pattern Arm and ACAM
	ddp->TMUResetTMU ();
	ddp->C0Clock ("Tset1", 200);
	ddp->T0Clock ("Tset1", 1);
	// Calibrate /////////////////////////////////////////////////////////////////////
	ddp->SetRef ("AllPins", DDP_VOL, 1.5);	// comparator low level is 1.5V
	ddp->SetRef ("AllPins", DDP_VOH, 1.5);	// comparator high level is 3.0V
	WaitmSec (5);
	ddp->TMURising (
		DDP_TMU_PROG_ARM,		// TMU trigger
		"3",					// selected channel to be the input
		1e-9,	 				// expected time
		false
	);
	ddp->BurstEnableAt( "single" );
	WaitmSec (2);
	i = 0;
	ddp->TMUMeasure (&rResult, 1.0, false);	// Expect 1 us
	delay_lines = rResult;					// CAL Value will be Substituted
	ddp->ForceIdle();
	
	ddp->SetRef ("AllPins", DDP_VOL, 1.5);	// comparator low level is 1.5V
	ddp->SetRef ("AllPins", DDP_VOH, 3.0);	// comparator high level is 3.0V
	WaitmSec (5);
	// Program Arm /////////////////////////////////////////////////////////////////////
	ddp->TMUPulse (
		DDP_TMU_PROG_ARM,		// CPU trigger
		"3",					// selected channel to be the input
		DDP_TMU_RISING, 		// edge start event
		DDP_TMU_FALLING,		// edge stop event
		DDP_TMU_COMP_HIGH,		// comparator to start measure
		DDP_TMU_COMP_HIGH,		// comparator to stop measure
		0.0,					// hold off time value
		3.0e-6,	 				// expected time
		false
	);
	Num_Errors_TMU = 0;
    ++offset;
	for (i = 0; i < 11; i++) {
		ddp->BurstEnableAt("pulse");
		WaitmSec (1);
		localStatus = ddp->TMUMeasure (&rResult, 1.0, false); 
		if (localStatus != STISTATUS_OK) {
			ddp->TMULastError (&tmuErrorReturn);
			Num_Errors_TMU++;
			if (Num_Errors_TMU > NUM_FAILS_TMU) {
				tester->DLogFailMessage(slot,0,abs(DSQCK_AUTONUM) * offset,
                	"2us Pulse Failed Program Arm", tmuErrorCodesAsStrings[tmuErrorReturn]);
				break;
			}
			else {
				i--;
				ddp->TMUArm( );							
				continue;
			}
		}
		else
		{	rResult = rResult - delay_lines;					// CAL Value will be Substituted
			testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "2us Pulse",rResult, 1.98*1e-6, 2.02*1e-6, U_us, "Using Program Arm", slot, channel);
			ddp->TMUArm( );
			Num_Errors_TMU = 0;		// Reset error counter - look only for "in a row" errors
		}
	}
	ddp->ForceIdle();
	// Pattern Arm /////////////////////////////////////////////////////////////////////
	ddp->TMUPulse (
		DDP_TMU_PATTERN_ARM,	// PATTERN trigger
		"3",					// selected channel to be the input
		DDP_TMU_RISING, 		// edge start event
		DDP_TMU_FALLING,		// edge stop event
		DDP_TMU_COMP_HIGH,		// comparator to start measure
		DDP_TMU_COMP_HIGH,		// comparator to stop measure
		0.0,					// hold off time value
		5.0e-6,	 				// expected time
		false
	);
	i = 0;
	Num_Errors_TMU = 0;
	ddp->BurstEnableAt( "pulse_loop" );
    ++offset;
	for (i = 0; i < 11; i++) {
		ddp->SetCPUFlag ( DDP_CPU_FLAG_C1 );
		localStatus = ddp->TMUMeasure (&rResult, 1.0e-3, false);	// Expect 1 us
		if (localStatus != STISTATUS_OK) {
			ddp->TMULastError (&tmuErrorReturn);
			Num_Errors_TMU++;
			if (Num_Errors_TMU > NUM_FAILS_TMU) {
				tester->DLogFailMessage(slot,0,abs(DSQCK_AUTONUM) * offset,
                	"2us Pulse Failed Program Arm", tmuErrorCodesAsStrings[tmuErrorReturn]);
				break;
			}
			else {
				i--;
				ddp->TMUArm( );
				continue;
			}
		}
		else {
			rResult = rResult - delay_lines;					// CAL Value will be Substituted
			testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "2us Pulse",rResult, 1.98*1e-6, 2.02*1e-6, U_us, "Using Pattern Arm", slot, channel);
			ddp->TMUArm( );							// Cocking...
			Num_Errors_TMU = 0;		// Reset error counter - look only for "in a row" errors
		}
	}
	ddp->ForceIdle();
	// TMU Pulse Measurement using Pattern Arm and ACAM with 10ms HoldOff ///////////////////////////
	ddp->TMUResetTMU ();
	ddp->C0Clock ("Tset1", 25000);
	ddp->T0Clock ("Tset1", 1);
	ddp->TMUPulse (
		DDP_TMU_PROG_ARM,		// TMU trigger
		"3",					// selected channel to be the input
		DDP_TMU_RISING, 		// edge start event
		DDP_TMU_FALLING,		// edge stop event
		DDP_TMU_COMP_HIGH,		// comparator to start measure
		DDP_TMU_COMP_HIGH,		// comparator to stop measure
		1.0e-3,					// hold off time value
		2.0e-3,	 				// expected time
		false
	);
	ddp->BurstEnableAt( "single" );
	WaitmSec (2);
	ddp->TMUMeasure (&rResult, 1.0, false);	// Expect 1 us
	rResult = rResult - delay_lines;					// CAL Value will be Substituted
    ++offset;
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "TMU Pulse Measurement w. Hold Off",rResult, 1.249*1e-3, 1.5011e-3, U_ms, "250 us pulse, 1 ms Hold Off", slot, channel);
	ddp->ForceIdle();
	// TMU Risetime Measurement Using Channel Arm
	// Calibrate
	ddp->SetRef ("AllPins", DDP_VOL, 1.5);	// comparator low level is 1.5V
	ddp->SetRef ("AllPins", DDP_VOH, 1.5);	// comparator high level is 3.0V
	WaitmSec (5);
	ddp->TMUArmChannel("3", DDP_TMU_RISING, DDP_TMU_COMP_HIGH );
	ddp->TMURising (
		DDP_TMU_CHANNEL_ARM,		// TMU trigger
		"2",						// selected channel to be the input
		1e-6,	 					// expected time
		false
	);  
	rResult = 0.0;
	ddp->BurstEnableAt( "rising" );
	ddp->TMUMeasure (&rResult, 1.0, false);	// Expect 10us
	delay_lines = rResult;		// CAL Value will be Substituted
	// Measure
	ddp->SetRef ("AllPins", DDP_VOL, 1.5);	// comparator low level is 1.5V
	ddp->SetRef ("AllPins", DDP_VOH, 3.0);	// comparator high level is 3.0V
	WaitmSec (5);
	ddp->TMURising (
		DDP_TMU_CHANNEL_ARM,		// TMU trigger
		"2",						// selected channel to be the input
		1e-6,	 					// expected time
		false
	);  
	rResult = 0.0;
	ddp->BurstEnableAt( "rising" );
	ddp->TMUMeasure (&rResult, 1.0, false);	// Expect 10us
	rResult = rResult - delay_lines;		// CAL Value will be Substituted
    ++offset;
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "TMU Rise Time Measurement",rResult, -10.0*1e-9, 10.00*1e-9, U_ns,"ACAM & Channel Arm", slot, channel);
	ddp->ForceIdle();

//  ************************************************************************
//  *********************  FREQUENCY MEASUREMENT  **************************
//  ************************************************************************
    tester->DLogTestMessage(0, "TMU FREQUENCY MEASUREMENT Test, START");
	ddp->TMUResetTMU ();
	ddp->C0Clock( "Tset1", 5 ); 
	ddp->T0Clock( "Tset1", 1 ); 
	FreqExpected = 10.0*1e6;
	ddp->TMUFrequency (
		DDP_TMU_PROG_ARM,			// TMU arm source
		"2",						// selected channel
		DDP_TMU_RISING, 			// edge enabling event
		5.0*1e-3,					// Gate Time	
		DDP_TMU_COMP_HIGH,			// comparator
		10.0*1e6					// expected 10 MHz
	);
	ddp->BurstEnableAt( "single" );
	WaitmSec ( 1 );
	ddp->TMUMeasure (&rResult, 1.0, false);	//Expect 10Mhz with MCLK=100MHz, C0div=5 and T0div=1
	Freq_Error = rResult - 10e6;
// SPR 93031: limits have to be widen from +/-10Hz to +/-25Hz
    ++offset;
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "TMU 10 MHz Frequency Measurement",Freq_Error,-25.0,25.0,U_Hz, "ACAM", slot, channel );
	ddp->ForceIdle();
	ddp->TMUResetTMU ();
	ddp->C0Clock( "Tset1", 5000 ); 
	ddp->T0Clock( "Tset1", 1 ); 
	FreqExpected = 10.0*1e3;
	ddp->TMUFrequency (
		DDP_TMU_PROG_ARM,			// TMU arm source
		"2",						// selected channel
		DDP_TMU_RISING, 			// edge enabling event
		300.0*1e-3,					// Gate Time	
		DDP_TMU_COMP_HIGH,			// comparator
		10.0*1e3					// expected 10 KHz
	);
	ddp->BurstEnableAt( "single" );
	WaitmSec ( 10 );
	ddp->TMUMeasure (&rResult, 10.0, false);	//Expect 10Mhz with MCLK=100MHz, C0div=5 and T0div=1
    ++offset;
	if (Dsq_FPGA_Rev_Number >= 4) {
		Freq_Error = rResult - 10e3;
		testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "TMU 10 KHz Frequency Measurement",Freq_Error,ERROR_1PPM_LO,ERROR_1PPM_HI,U_Hz, "FPGA", slot, channel );
	}
	ddp->ForceIdle();

//  ************************************************************************
//  *********************  CHECK ERROR CONDITIONS  *************************
//  ************************************************************************
//	VERIFY THE FOLLOWING CONDITIONS AND ERROR CODES RETURNED:
//	Start and Stop Occurred, but No Arm.
    tester->DLogTestMessage(0, "TMU ERROR CONDITION Test, START");
	ddp->TMUResetTMU ();
	ddp->C0Clock( "Tset1", 100 ); 
	ddp->T0Clock( "Tset1", 1 ); 
	ddp->TMUDelay (
		DDP_TMU_PATTERN_ARM,	// TMU trigger
		"3",					// selected channel to be the input
		DDP_TMU_RISING, 		// edge start event
		"4",
		DDP_TMU_RISING,			// edge stop event
		DDP_TMU_COMP_HIGH,		// comparator to start measure
		DDP_TMU_COMP_HIGH,		// comparator to stop measure
		0.0,					// hold off time value
		1.0*1e-6, 				// expected time
		false
	);
	ddp->BurstEnableAt( "narm_start_stop" );
	WaitmSec (1);
    ++offset;
	if (ddp->TMUMeasure (&rResult, 1.0, false) == 2) {
		ddp->TMULastError (&tmu_status);
		tmu_status &= 0x0001;
		testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "TMU Error Condition Test",tmu_status,0x0001,0x0001,U_HEX16, "NO ARM, Started, Stopped", slot, channel);
	}
	else {
		testPassed = false;
        tester->DLogFailMessage(0,0, abs(DSQCK_AUTONUM) * offset, "TMU ERROR CONDITION Test", "Unexpected TIME OUT");
	}

	ddp->ForceIdle();	// Disable Drivers
	//	Armed and Stoped , No Start .
	ddp->TMUResetTMU ();
	ddp->TMUDelay (
		DDP_TMU_PATTERN_ARM,		// TMU trigger
		"3",					// selected channel to be the input
		DDP_TMU_RISING, 		// edge start event
		"4",
		DDP_TMU_RISING,			// edge stop event
		DDP_TMU_COMP_HIGH,		// comparator to start measure
		DDP_TMU_COMP_HIGH,		// comparator to stop measure
		0.0,					// hold off time value
		1.0*1e-6, 				// expected time
		false
	);
	ddp->BurstEnableAt( "arm_nstart_stop" );
	WaitmSec (1);
    ++offset;
	if (ddp->TMUMeasure (&rResult, 1.0, false) != 2) {
		testPassed = false;
        tester->DLogFailMessage(0,0, abs(DSQCK_AUTONUM) * offset, "TMU ERROR CONDITION Test", "No TIME OUT");
	}
	else {
		ddp->TMULastError (&tmu_status);
		tmu_status &= 0x0002;
		testPassed &=tester->DLog(abs(DSQCK_AUTONUM) * offset, "TMU Error Condition Test",tmu_status,0x0002,0x0002,U_HEX16,"Armed, NO START, Stopped", slot, channel);
	}
	ddp->ForceIdle();	// Disable Drivers
	//	Armed and Started, No Stoped.
	ddp->TMUResetTMU ();
	ddp->TMUDelay (
		DDP_TMU_PATTERN_ARM,		// TMU trigger
		"3",					// selected channel to be the input
		DDP_TMU_RISING, 		// edge start event
		"4",
		DDP_TMU_RISING,			// edge stop event
		DDP_TMU_COMP_HIGH,		// comparator to start measure
		DDP_TMU_COMP_HIGH,		// comparator to stop measure
		0.0,					// hold off time value
		1.0*1e-6, 				// expected time
		false
	);
	ddp->BurstEnableAt( "arm_start_nstop" );
	WaitmSec (1);
    ++offset;
	if (ddp->TMUMeasure (&rResult, 1.0, false) != 2) {
		testPassed = false;
        tester->DLogFailMessage(0,0, abs(DSQCK_AUTONUM) * offset, "TMU ERROR CONDITION Test", "No TIME OUT");
	}
	else {
		ddp->TMULastError (&tmu_status);
		tmu_status &= 0x0003;
		testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "TMU Error Condition Test",tmu_status,0x0003,0x0003,U_HEX16,"Arm, Started, NO STOP", slot, channel);
	}
	ddp->ForceIdle();	// Disable Drivers
	//	Under Range.
	ddp->TMUResetTMU ();
	ddp->ForceIdle();	// Disable Drivers

// Clean up
	ddp->ForceIdle();	// Disable Drivers
	ddp->Format( "Allpins", DDP_RZ );
	ddp->ClearFails();
	ddp->ClearAFR("AllPins");
	ddp->ClearRelays();
	patPath = tester->GetFilePath(TMU_PATTERN_FILE);
	ddp->PatternUnLoad(patPath);
	return testPassed;
}

/*
TMU error codes:
#define STIDDP_TMU_NO_RESULTS	0x0000
#define STIDDP_TMU_NOT_ARMED	0x0001
#define STIDDP_TMU_NOT_STARTED	0x0002
#define STIDDP_TMU_NOT_STOPPED	0x0003
#define STIDDP_TMU_OVERFLOW		0x0004
#define STIDDP_TMU_UNDERFLOW	0x0005
*/

