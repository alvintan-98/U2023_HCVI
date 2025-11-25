/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "StdAfx.h"             // DSQ Checker #includes

bool DSQTMUTest ( int slot )
{
  bool				testPassed = true;
  char				buff[128];
  unsigned short	read_val,write_val,mask,initial_value,offset;
  unsigned short	TMU_error_code = 0,tmu_status;
  int				ddp_status, i, t, channel = 0, status;
  BOOL				calFlag = FALSE;
  double			rResult,min,max,f;
  double			delay_lines = 22*1e-9;		// Four delay lines and traces.to TMU
  double			expectFreq;
  StiFlashHeader	readTest;

	
	if (!tester->GetModeVarBool (SKIP_TMU_TEST)) {
//  ***************************************************
//	**************   TMU BOARD INFORMATION  ***********
//  ***************************************************
		if (dsq->ReadTmuEEPromHeader (slot, readTest) == STISTATUS_OK) {
			if (strcmp(readTest.GetPartNumber(),"00000000") == 0) {			// Blank EEPROM ?
                tester->DLogFailMessage(slot,0,DSQCK_AUTONUM,
					"TMU ID EEPROM is Blank", "Needs to be Programmed");
				if (tester->GetModeVarBool (STOP_ON_ERROR))
					return false;
			}
            sprintf (buff, "TMU Board Hardware Version %d", atoi (readTest.GetBoardVersion()));
            tester->DLogTestMessage(0, buff);
            sprintf (buff, "TMU Board Serial Number %d", atoi (readTest.GetSerialNumber()));
            tester->DLogTestMessage(0, buff);
            sprintf (buff, "TMU Board Hardware Revision %d", atoi (readTest.GetBoardRevision()));
            tester->DLogTestMessage(0, buff);
	}
//  ********************************************************
//	**************   TMU Data Lines Test    ****************
//  ********************************************************
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_TMU_FREQ_DIV_LO, write_val );
		read_val = GETDSQREG( dsq, slot, DSQ_TMU_FREQ_DIV_LO );
		sprintf( buff, "TMU Data Lines Test, WRITE / READ 0x%x / 0x%x",write_val,read_val );
        status = tester->DLog(DSQCK_AUTONUM, "TMU Data Lines Test", read_val, write_val, write_val, U_HEX16, buff, slot, channel);
        if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	write_val = 0xAAAA;
	SETDSQREG( dsq, slot, DSQ_TMU_FREQ_DIV_LO, write_val );
	read_val = GETDSQREG( dsq, slot, DSQ_TMU_FREQ_DIV_LO );
	sprintf( buff, "TMU Data Lines Test FAILED, WRITE / READ 0x%x / 0x%x",write_val,read_val );
    status = tester->DLog(DSQCK_AUTONUM, "TMU Data Lines Test", read_val, write_val, write_val, U_HEX16, buff, slot, channel);
    if ( !status) {
		testPassed = false;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
	write_val = 0x5555;
	SETDSQREG( dsq, slot, DSQ_TMU_FREQ_DIV_LO, write_val );
	read_val = GETDSQREG( dsq, slot, DSQ_TMU_FREQ_DIV_LO );
	sprintf( buff, "TMU Data Lines Test Failed, WRITE / READ 0x%x / 0x%x",write_val,read_val );
    status = tester->DLog(DSQCK_AUTONUM, "TMU Data Lines Test", read_val, write_val, write_val, U_HEX16, buff, slot, channel);
    if ( !status) {
		testPassed = false;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
	write_val = 0xFFFF;
	SETDSQREG( dsq, slot, DSQ_TMU_FREQ_DIV_LO, write_val );
	read_val = GETDSQREG( dsq, slot, DSQ_TMU_FREQ_DIV_LO );
	sprintf( buff, "TMU Data Lines Test Failed, WRITE / READ 0x%x / 0x%x",write_val,read_val );
    status = tester->DLog(DSQCK_AUTONUM, "TMU Data Lines Test", read_val, write_val, write_val, U_HEX16, buff, slot, channel);
    if ( !status) {
		testPassed = false;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
	write_val = 0x0000;
	SETDSQREG( dsq, slot, DSQ_TMU_FREQ_DIV_LO, write_val );
	read_val = GETDSQREG( dsq, slot, DSQ_TMU_FREQ_DIV_LO );
	sprintf( buff, "TMU Data Lines Test Failed, WRITE / READ 0x%x / 0x%x",write_val,read_val );
    status = tester->DLog(DSQCK_AUTONUM, "TMU Data Lines Test", read_val, write_val, write_val, U_HEX16, buff, slot, channel);
    if ( !status) {
		testPassed = false;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}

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
	sprintf( buff, "Access to ACAM FAILED, WRITE / READ 0x%x / 0x%x",write_val,read_val );
    status = tester->DLog(DSQCK_AUTONUM, "TMU Data Lines Test", read_val, 0x0018, 0x0018, U_HEX16, buff, slot, channel);
    if ( !status) {
		testPassed = false;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
//  ************************************************************************
//  *********************  CHECK REGISTERS IN FPGA  ************************
//  ************************************************************************

//	DSQ_TMU_BRD_CNTL;		0x0190 (SKIPPED)
//	DSQ_TMU_FREQ_CNTL:		0x0191
	mask = 0x000F;
	initial_value = GETDSQREG( dsq, slot, DSQ_TMU_FREQ_CNTL );	//	Save register content
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_TMU_FREQ_CNTL, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_TMU_FREQ_CNTL );
		sprintf( buff, "TMU Register Test FAILED, Wrote 0x%x  Read 0x%x",write_val,read_val );
        status = tester->DLog(DSQCK_AUTONUM, "TMU Data Lines Test", (read_val & mask), (write_val & mask), (write_val & mask), U_HEX16, buff, slot, channel);
        if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	offset = 0x0191;
	SETDSQREG( dsq, slot, DSQ_TMU_FREQ_CNTL, initial_value );	//	Restore register content
//	DSQ_TMU_FREQ_STAT;		0x0192 (SKIPPED)
//	DSQ_TMU_FREQ_DIV_HI:	0x0193
	mask = 0x00FF;
	initial_value = GETDSQREG( dsq, slot, DSQ_TMU_FREQ_DIV_HI );	//	Save register content
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_TMU_FREQ_DIV_HI, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_TMU_FREQ_DIV_HI );
		sprintf( buff, "TMU Register Test FAILED, Wrote 0x%x  Read 0x%x",write_val,read_val );
        status = tester->DLog(DSQCK_AUTONUM, "TMU Data Lines Test", (read_val & mask), (write_val & mask), (write_val & mask), U_HEX16, buff, slot, channel);
        if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	offset = 0x0193;
	SETDSQREG( dsq, slot, DSQ_TMU_FREQ_DIV_HI, initial_value );	//	Restore register content
//	DSQ_TMU_FREQ_DIV_LO:	0x0194
	mask = 0x00FF;
	initial_value = GETDSQREG( dsq, slot, DSQ_TMU_FREQ_DIV_LO );	//	Save register content
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_TMU_FREQ_DIV_LO, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_TMU_FREQ_DIV_LO );
		sprintf( buff, "TMU Register Test FAILED, Wrote 0x%x  Read 0x%x",write_val,read_val );
        status = tester->DLog(DSQCK_AUTONUM, "TMU Data Lines Test", (read_val & mask), (write_val & mask), (write_val & mask), U_HEX16, buff, slot, channel);
        if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	offset = 0x0194;
	SETDSQREG( dsq, slot, DSQ_TMU_FREQ_DIV_LO, initial_value );	//	Restore register content
//	DSQ_TMU_CNTL:	0x0195
	initial_value = GETDSQREG( dsq, slot, DSQ_TMU_CNTL );	//	Save register content
	SETDSQREG( dsq, slot, DSQ_TMU_CNTL, 0x0000 );			//	Walking 1
	read_val = GETDSQREG( dsq, slot, DSQ_TMU_CNTL );
	sprintf( buff, "TMU Register Test FAILED, Wrote 0x%x  Read 0x%x",write_val,read_val );
    status = tester->DLog(DSQCK_AUTONUM, "TMU Data Lines Test", read_val, 0x0000, 0x0000, U_HEX16, buff, slot, channel);
    if ( !status) {
		testPassed = false;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
	SETDSQREG( dsq, slot, DSQ_TMU_CNTL, 0x0001 );			//	Walking 1
	read_val = GETDSQREG( dsq, slot, DSQ_TMU_CNTL );
	sprintf( buff, "TMU Register Test FAILED, Wrote 0x%x  Read 0x%x",write_val,read_val );
    status = tester->DLog(DSQCK_AUTONUM, "TMU Data Lines Test", read_val, 0x0001, 0x0001, U_HEX16, buff, slot, channel);
    if ( !status) {
		testPassed = false;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
	offset = 0x0195;
	SETDSQREG( dsq, slot, DSQ_TMU_CNTL, initial_value );	//	Restore register content

//	DSQ_TMU_STAT;				0x0196 (SKIPPED)
//	DSQ_TMU_STOP1_RESULT_HI;	0x0197 (SKIPPED)
//	DSQ_TMU_STOP1_RESULT_LO;	0x0198 (SKIPPED)
//	DSQ_TMU_STOP2_RESULT_HI;	0x0199 (SKIPPED)
//	DSQ_TMU_STOP2_RESULT_LO;	0x019A (SKIPPED)

//	DSQ_TMU_MUX_SELECT:		0x019B
	mask = 0x002F;
	initial_value = GETDSQREG( dsq, slot, DSQ_TMU_MUX_SELECT );	//	Save register content
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_TMU_MUX_SELECT, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_TMU_MUX_SELECT );
		sprintf( buff, "TMU Register Test FAILED, Wrote 0x%x  Read 0x%x",write_val,read_val );
        status = tester->DLog(DSQCK_AUTONUM, "TMU Data Lines Test", (read_val & mask), (write_val & mask), (write_val & mask), U_HEX16, buff, slot, channel);
        if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	offset = 0x019B;
	SETDSQREG( dsq, slot, DSQ_TMU_MUX_SELECT, initial_value );	//	Restore register content
//	DSQ_TMU_HOLD_OFF_CNTL:		0x019C
	initial_value = GETDSQREG( dsq, slot, DSQ_TMU_HOLD_OFF_CNTL );	//	Save register content
	SETDSQREG( dsq, slot, DSQ_TMU_HOLD_OFF_CNTL, 0x0000 );			//	Walking 1
	read_val = GETDSQREG( dsq, slot, DSQ_TMU_HOLD_OFF_CNTL );
	sprintf( buff, "TMU Register Test FAILED, Wrote 0x%x  Read 0x%x",write_val,read_val );
    status = tester->DLog(DSQCK_AUTONUM, "TMU Data Lines Test", read_val, 0x0000, 0x0000, U_HEX16, buff, slot, channel);
    if ( !status) {
		testPassed = false;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
	SETDSQREG( dsq, slot, DSQ_TMU_HOLD_OFF_CNTL, 0x0001 );			//	Walking 1
	read_val = GETDSQREG( dsq, slot, DSQ_TMU_HOLD_OFF_CNTL );
	sprintf( buff, "TMU Register Test FAILED, Wrote 0x%x  Read 0x%x",write_val,read_val );
    status = tester->DLog(DSQCK_AUTONUM, "TMU Data Lines Test", read_val, 0x0001, 0x0001, U_HEX16, buff, slot, channel);
    if ( !status) {
		testPassed = false;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
	offset = 0x019C;
	SETDSQREG( dsq, slot, DSQ_TMU_HOLD_OFF_CNTL, initial_value );	//	Restore register content
//	DSQ_TMU_STOP1_HOLD_OFF_TIME_HI:	0x019D
	mask = 0x00FF;
	initial_value = GETDSQREG( dsq, slot, DSQ_TMU_STOP1_HOLD_OFF_TIME_HI );	//	Save register content
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_TMU_STOP1_HOLD_OFF_TIME_HI, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_TMU_STOP1_HOLD_OFF_TIME_HI );
		sprintf( buff, "TMU Register Test FAILED, Wrote 0x%x  Read 0x%x",write_val,read_val );
        status = tester->DLog(DSQCK_AUTONUM, "TMU Data Lines Test", (read_val & mask), (write_val & mask), (write_val & mask), U_HEX16, buff, slot, channel);
        if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	offset = 0x019D;
	SETDSQREG( dsq, slot, DSQ_TMU_STOP1_HOLD_OFF_TIME_HI, initial_value );	//	Restore register content
//	DSQ_TMU_STOP1_HOLD_OFF_TIME_LO:	0x019E
	mask = 0x00FF;
	initial_value = GETDSQREG( dsq, slot, DSQ_TMU_STOP1_HOLD_OFF_TIME_LO );	//	Save register content
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_TMU_STOP1_HOLD_OFF_TIME_LO, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_TMU_STOP1_HOLD_OFF_TIME_LO );
		sprintf( buff, "TMU Register Test FAILED, Wrote 0x%x  Read 0x%x",write_val,read_val );
        status = tester->DLog(DSQCK_AUTONUM, "TMU Data Lines Test", (read_val & mask), (write_val & mask), (write_val & mask), U_HEX16, buff, slot, channel);
        if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	offset = 0x019E;
	SETDSQREG( dsq, slot, DSQ_TMU_STOP1_HOLD_OFF_TIME_LO, initial_value );	//	Restore register content

//  ************************************************************************
//  *********************  SETUP CLOCKS AND PINCARDS  **********************
//  ************************************************************************
	ddp->Reset();
	ddp->MasterClock ( DDP_INTERNAL_CLOCK, 100*1e+6 );// Set clock at 100 MHz
	const char *patPath = tester->GetFilePath(TMU_PATTERN_FILE);
	ddp->PatternLoad(patPath);
	ddp->PatternCurrent(patPath);
	ddp->ClockSelect ("AllPins", DDP_T0);	// Set allpins at T0 rate
	// Set up Drive period with TSET 1
	// Drive Enable Window: start = 0ns, width = 9mclk's; stop = 9mclk's
	ddp->Delays ("AllPins", "Tset1", DDP_HIZ, (1/100*1e+6)*0, (1/100*1e+6)*11);
	// Drive Data Window:	start = 1mclk, width = 6mclk's; stop = 7mclk's
	ddp->Delays ("AllPins", "Tset1", DDP_DRIVE,   (1/100*1e+6)*1, (1/100*1e+6)*7);
	// Compare Window: start = 2mclk's, width = 1mclk's; stop = 3mclk's
	ddp->SetRef ("AllPins", DDP_VIL, 0.0);	// driver low level is 0V
	ddp->SetRef ("AllPins", DDP_VIH, 4.0);	// driver high level is 4.0V
	ddp->SetRef ("AllPins", DDP_VOL, 1.5);	// comparator low level is 1.5V
	ddp->SetRef ("AllPins", DDP_VOH, 1.5);	// comparator high level is 1.5V
	// Set sink, source, and commutate reference levels
	ddp->SetRef ("AllPins", DDP_IOL, 4e-3);  // 4mA sink current
	ddp->SetRef ("AllPins", DDP_IOH, 4e-3);  // 4mA source current
	ddp->SetRef ("AllPins", DDP_VC, 0.0);	// 2.0 commutate voltage
	
//  ************************************************************************
//  *************************  TIME MEASUREMENT  ***************************
//  ************************************************************************
	StiDsqBoard& dsqBoard = (StiDsqBoard&) *dsq->GetBoard(slot);
	if (dsqBoard.GetCalibrated() == CCV_PASSED)
		calFlag = TRUE;
	else
		calFlag = FALSE;
// TMU Delay Measurement using CPU Arm and FPGA
	ddp->TMUResetTMU ();
	ddp->C0Clock ("Tset1", 10000);	// Max div = 65535
	ddp->T0Clock ("Tset1", 2000);	// Max div = 4095
	ddp->TMUDelay (
		DDP_TMU_PROG_ARM,		// TMU trigger
		"2",					// selected channel to be the input
		DDP_TMU_RISING, 		// edge start event
		"3",
		DDP_TMU_RISING,			// edge stop event
		DDP_TMU_COMP_HIGH,		// comparator to start measure
		DDP_TMU_COMP_HIGH,		// comparator to stop measure
		0.0,					// hold off time value
		2.000, 					// expected time
		calFlag
	);
	ddp->BurstEnableAt( "longpulse" );
	WaitmSec (1);
	tester->DLogTestMessage(0, "  Measuring Long Delay ... Please wait");
	if (ddp->TMUMeasure (&rResult, 4.0, calFlag))
		ddp->TMULastError ( &TMU_error_code );
	if (calFlag == FALSE)
		rResult = rResult - delay_lines;					// CAL Value will be Substituted
	else
		rResult = rResult;
    tester->DLog(DSQCK_AUTONUM, "2-second Delay Measurement", rResult, 1.999999*1e-0, 2.000001*1e-0, U_s, "Using FPGA and CPU Arm", slot, channel);
	ddp->ForceIdle();

// TMU Pulse Measurement using Pattern Arm and ACAM
	ddp->TMUResetTMU ();
	ddp->C0Clock ("Tset1", 200);
	ddp->T0Clock ("Tset1", 1);
	ddp->BurstEnableAt( "single" );
	WaitmSec (1);
	ddp->TMUPulse (
		DDP_TMU_PROG_ARM,		// TMU trigger
		"3",					// selected channel to be the input
		DDP_TMU_RISING, 		// edge start event
		DDP_TMU_FALLING,		// edge stop event
		DDP_TMU_COMP_HIGH,		// comparator to start measure
		DDP_TMU_COMP_HIGH,		// comparator to stop measure
		0.0,					// hold off time value
		5.0e-6,	 				// expected time
		calFlag
	);
	i = 0;
	for (i = 0; i < 10; i++) {
		ddp->TMUArm( );							// Cocking...
		ddp->TMUMeasure (&rResult, 1.0, calFlag);	// Expect 1 us
		if (calFlag == FALSE)
			rResult = rResult - delay_lines;					// CAL Value will be Substituted
		else
			rResult = rResult;
        tester->DLog(DSQCK_AUTONUM, "Repetivive 2us Pulse Measurement ", rResult, 1.98*1e-6, 2.02*1e-6, U_us, "Using ACAM and Pattern Arm", slot, channel);
	}
	ddp->ForceIdle();
// TMU Pulse Measurement using Pattern Arm and ACAM with 10ms HoldOff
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
		1.0e-3,				// hold off time value
		2.0e-3,	 				// expected time
		false
	);
	ddp->TMUArm( );							// Cocking...
	ddp->BurstEnableAt( "single" );
	WaitmSec (1);
	ddp->TMUMeasure (&rResult, 1.0, false);	// Expect 1 us
	rResult = rResult - delay_lines;					// CAL Value will be Substituted
    tester->DLog(DSQCK_AUTONUM, "Pulse Measurement with Hold Off", rResult, 1.249*1e-3, 1.5011e-3, U_ms, "250 us pulse with 1 ms Hold Off", slot, channel);
	ddp->ForceIdle();

// TMU Risetime Measurement Using Channel Arm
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
	rResult = rResult - delay_lines;		// CAL Value will be Substituted
    tester->DLog(DSQCK_AUTONUM, "Risetime Time Measurement", rResult, 1.0*1e-9, 50.00*1e-9, U_ns,"Using ACAM and Channel Arm", slot, channel);
	ddp->ForceIdle();

//  ************************************************************************
//  *********************  FREQUENCY MEASUREMENT  **************************
//  ************************************************************************
	ddp->TMUResetTMU ();
	ddp->C0Clock( "Tset1", 5 ); 
	ddp->T0Clock( "Tset1", 1 ); 
	ddp->TMUFrequency (
		DDP_TMU_PROG_ARM,			// TMU arm source
		"2",						// selected channel
		DDP_TMU_RISING, 			// edge enabling event
		250.0*1e-3,					// Gate Time	
		DDP_TMU_COMP_HIGH,			// comparator
		10.0*1e6					// expected 10 MHz
	 );
	ddp->BurstEnableAt( "single" );
	WaitmSec ( 1 );
	ddp->TMUMeasure (&rResult, 1.0, false);	//Expect 10Mhz with MCLK=100MHz, C0div=5 and T0div=1
    tester->DLog(DSQCK_AUTONUM, "10 MHz Frequency Measurement", rResult, 9.99998*1e+6, 10.00002*1e+6, U_MHz, "Using ACAM and CPU Arm +/-2ppm", slot, channel);
	ddp->ForceIdle();

	ddp->TMUResetTMU ();
	ddp->C0Clock( "Tset1", 5000 ); 
	ddp->T0Clock( "Tset1", 1 ); 
	ddp->TMUFrequency (
		DDP_TMU_PROG_ARM,			// TMU arm source
		"2",						// selected channel
		DDP_TMU_RISING, 			// edge enabling event
		250.0*1e-3,					// Gate Time	
		DDP_TMU_COMP_HIGH,			// comparator
		10.0*1e3					// expected 10 KHz
	 );
	ddp->BurstEnableAt( "single" );
	WaitmSec ( 10 );
	ddp->TMUMeasure (&rResult, 10.0, false);	//Expect 10Mhz with MCLK=100MHz, C0div=5 and T0div=1
    tester->DLog(DSQCK_AUTONUM, "10 KHz Frequency Measurement",rResult,9.99998*1e+3,10.00002*1e+3,U_KHz, "Using FPGA and CPU Arm +/-2ppm", slot, channel);
	ddp->ForceIdle();
//  ************************************************************************
//  *********************  CHECK ERROR CONDITIONS  *************************
//  ************************************************************************
//	VERIFY THE FOLLOWING CONDITIONS AND ERROR CODES RETURNED:
//	Start and Stop Occurred, but No Arm.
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
	ddp_status = ddp->TMUMeasure (&rResult, 1.0, false);	// Expect Reading 0
	tmu_status = GETDSQREG( dsq, slot, DSQ_TMU_STAT);
	ddp->TMULastError (&tmu_status);

	tester->DLog(DSQCK_AUTONUM, "TMU Error Condition Test", ddp_status, 2, 2, U_INT, "Expect Timeout", slot, channel);
	tmu_status &= 0x0001;
    tester->DLog(DSQCK_AUTONUM, "TMU Error Condition Test", tmu_status, 0x0001, 0x0001, U_HEX16, "NO ARM, Started, Stopped", slot, channel);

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
	ddp_status = ddp->TMUMeasure (&rResult, 1.0, false);	// Expect 1 us
	tmu_status = GETDSQREG( dsq, slot, DSQ_TMU_STAT);
	ddp->TMULastError (&tmu_status);

	tester->DLog(DSQCK_AUTONUM, "TMU Error Condition Test", ddp_status, 2, 2, U_INT, "Expect Timeout", slot, channel);
	tmu_status &= 0x0002;
	tester->DLog(DSQCK_AUTONUM, "TMU Error Condition Test", tmu_status, 0x0002, 0x0002, U_HEX16, "Armed, NO START, Stopped", slot, channel);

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
	ddp_status = ddp->TMUMeasure (&rResult, 1.0, false);	// Expect 1 us
	tmu_status = GETDSQREG( dsq, slot, DSQ_TMU_STAT);
	ddp->TMULastError (&tmu_status);
	tester->DLog(DSQCK_AUTONUM, "TMU Error Condition Test", ddp_status, 2, 2, U_INT, "Expect Timeout", slot, channel);
	tmu_status &= 0x0003;
    tester->DLog(DSQCK_AUTONUM, "TMU Error Condition Test", tmu_status, 0x0003, 0x0003, U_HEX16, "Arm, Started, NO STOP", slot, channel);

	ddp->ForceIdle();	// Disable Drivers
	//	Under Range.
	ddp->TMUResetTMU ();
	ddp->C0Clock( "Tset1", 10 ); 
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
		200.0*1e-3, 			// expected time
		false
	);
	ddp->BurstEnableAt( "pulse" );
	WaitmSec (1);
	ddp_status = ddp->TMUMeasure (&rResult, 1.0, false);	// Expect 1 us
	ddp->TMULastError (&tmu_status);
    tester->DLog(DSQCK_AUTONUM, "TMU Error Condition Test", tmu_status, 0x0005, 0x0005, U_HEX16, "Under Range", slot, channel);
	ddp->ForceIdle();	// Disable Drivers


//	***********************************************************************************************
//	***********************************************************************************************
//	**	MUX TESTS, HERE FOR DEBUGGING ONLY.  WILL BE PARTITION AS A SEPARATE TEST WHEN COMPLETE	***
//	***********************************************************************************************
//	***********************************************************************************************

//	Disable all PinCard	Drivers.
	ddp->ForceIdle();	// Disable Drivers
	ddp->Format( "Allpins", DDP_RZ );
	ddp->ClearFails();
	ddp->ClearAFR("AllPins");
	ddp->ClearRelays();
	ddp->MasterClock ( DDP_INTERNAL_CLOCK, 100*1e+6 );// Re-Setting Master Clock to 100 MHz
	WaitmSec (1);

	//	Selected MCLK (75 and 100MHz)
	for (t = 75; t<=100; t += 25) {
	f = t * 1e6;
	min = f * (1 - 2.0*1e-6);
	max = f * (1 + 2.0*1e-6);
	ddp->MasterClock ( DDP_INTERNAL_CLOCK, f );
	WaitmSec (1);
	ddp->TMUResetTMU ();
	ddp->TMUFrequency (
		DDP_TMU_PROG_ARM,			// TMU arm source
		"2",						// selected channel
		DDP_TMU_RISING, 			// edge enabling event
		250.0*1e-3,					// Gate Time	
		DDP_TMU_COMP_HIGH,			// comparator
		t*1e6						// expected Frequency
	 );
	for (i = 0;i < ACTUAL_TESTHEAD_SLOTS;i++) {		// Disable all TMU Muxes in all PinCards.  Set DPC MUX Enable to OFF
		if (dpc->IsDpc(i))
			SETDPCREG(dpc,i,DPC_TMU_ENABLE, 0);
	}
	SETDSQREG( dsq, slot, DSQ_SBI_TMU_CTRL, 0x00 );	//	Set DSQ Test Mux to connect to TMU Bus
	WaitmSec (1);
	SETDSQREG( dsq, slot, DSQ_SBI_TMU_CTRL, 0x20 );	//	Set DSQ Test Mux to connect to TMU Bus
	ddp->TMUArm ();
	ddp->TMUMeasure (&rResult, 1.0, false);
    tester->DLog(DSQCK_AUTONUM, "MUX Test Master Clock Frequency", rResult, min, max, U_MHz, "Master Clock Frequency Tolerance  +/-2ppm", slot, channel);
	}
	//	L-Zero CLK Freq 62.5 MHz
	ddp->TMUResetTMU ();
	expectFreq = 62.5*1e6;
	ddp->TMUFrequency (
		DDP_TMU_PROG_ARM,			// TMU arm source
		"2",						// selected channel
		DDP_TMU_RISING, 			// edge enabling event
		250.0*1e-3,					// Gate Time	
		DDP_TMU_COMP_HIGH,			// comparator
		62.5*1e6					// expected Frequency
	 );
	for (i = 0;i < ACTUAL_TESTHEAD_SLOTS;i++) {		// Disable all TMU Muxes in all PinCards.  Set DPC MUX Enable to OFF
		if (dpc->IsDpc(i))
			SETDPCREG(dpc,i,DPC_TMU_ENABLE, 0);
	}
	SETDSQREG( dsq, slot, DSQ_SBI_TMU_CTRL, 0x08 );	//	Set DSQ Test Mux to connect to TMU Bus
	WaitmSec (1);
	SETDSQREG( dsq, slot, DSQ_SBI_TMU_CTRL, 0x28 );	//	Set DSQ Test Mux to connect to TMU Bus
	ddp->TMUArm ();
	ddp->TMUMeasure (&rResult, 2.0, false);
	min = expectFreq * (1-2*1e-6);	//	- 2 ppm of expected reading
	max = expectFreq * (1+2*1e-6);	//	+ 2 ppm of expected reading
    tester->DLog(DSQCK_AUTONUM, "MUX Test L-Zero Frequency",rResult,min, max,U_MHz, "Using FPGA and CPU Arm +/-2ppm", slot, channel);

	//	DDS Clock Input 125 MHz
	ddp->TMUResetTMU ();
	expectFreq = 125.0*1e6;
	ddp->TMUFrequency (
		DDP_TMU_PROG_ARM,			// TMU arm source
		"2",						// selected channel
		DDP_TMU_RISING, 			// edge enabling event
		250.0*1e-3,					// Gate Time	
		DDP_TMU_COMP_HIGH,			// comparator
		125.0*1e6					// expected Frequency
	 );
	for (i = 0;i < ACTUAL_TESTHEAD_SLOTS;i++) {		// Disable all TMU Muxes in all PinCards.  Set DPC MUX Enable to OFF
		if (dpc->IsDpc(i))
			SETDPCREG(dpc,i,DPC_TMU_ENABLE, 0);
	}
	SETDSQREG( dsq, slot, DSQ_SBI_TMU_CTRL, 0x0A );	//	Set DSQ Test Mux to connect to TMU Bus
	WaitmSec (1);
	SETDSQREG( dsq, slot, DSQ_SBI_TMU_CTRL, 0x2A );	//	Set DSQ Test Mux to connect to TMU Bus
	ddp->TMUArm ();
	min = expectFreq * (1-2*1e-6);	//	- 2 ppm of expected reading
	max = expectFreq * (1+2*1e-6);	//	+ 2 ppm of expected reading
	ddp->TMUMeasure (&rResult, 1.0, false);
    tester->DLog(DSQCK_AUTONUM, "MUX Test DDS Input Frequency",rResult,min,max,U_MHz, "Using FPGA and CPU Arm +/-2ppm", slot, channel);

	//	DDS Output 37.5 Mhz (@ MCLK = 100 MHz)
	ddp->TMUResetTMU ();
	expectFreq = 37.5*1e6;
	ddp->TMUFrequency (
		DDP_TMU_PROG_ARM,			// TMU arm source
		"2",						// selected channel
		DDP_TMU_RISING, 			// edge enabling event
		250.0*1e-3,					// Gate Time	
		DDP_TMU_COMP_HIGH,			// comparator
		37.5*1e6					// expected Frequency
	 );
	for (i = 0;i < ACTUAL_TESTHEAD_SLOTS;i++) {		// Disable all TMU Muxes in all PinCards.  Set DPC MUX Enable to OFF
		if (dpc->IsDpc(i))
			SETDPCREG(dpc,i,DPC_TMU_ENABLE, 0);
	}
	SETDSQREG( dsq, slot, DSQ_SBI_TMU_CTRL, 0x0C );	//	Set DSQ Test Mux to connect to TMU Bus
	WaitmSec (1);
	SETDSQREG( dsq, slot, DSQ_SBI_TMU_CTRL, 0x2C );	//	Set DSQ Test Mux to connect to TMU Bus
	ddp->TMUArm ();
	min = expectFreq * (1-2*1e-6);	//	- 2 ppm of expected reading
	max = expectFreq * (1+2*1e-6);	//	+ 2 ppm of expected reading
	ddp->TMUMeasure (&rResult, 1.0, false);
    tester->DLog(DSQCK_AUTONUM, "MUX Test DDS Input Frequency",rResult,min,max,U_MHz, "Using FPGA and CPU Arm +/-2ppm", slot, channel);

	//	C0 Freq 25 MHz
	ddp->TMUResetTMU ();
	expectFreq = 25.0*1e6;
	ddp->TMUFrequency (
		DDP_TMU_PROG_ARM,			// TMU arm source
		"2",						// selected channel
		DDP_TMU_RISING, 			// edge enabling event
		250.0*1e-3,					// Gate Time	
		DDP_TMU_COMP_HIGH,			// comparator
		25.0*1e6					// expected Frequency
	 );
	for (i = 0;i < ACTUAL_TESTHEAD_SLOTS;i++) {		// Disable all TMU Muxes in all PinCards.  Set DPC MUX Enable to OFF
		if (dpc->IsDpc(i))
			SETDPCREG(dpc,i,DPC_TMU_ENABLE, 0);
	}
	SETDSQREG( dsq, slot, DSQ_SBI_TMU_CTRL, 0x10 );	//	Set DSQ Test Mux to connect to TMU Bus
	WaitmSec (1);
	SETDSQREG( dsq, slot, DSQ_SBI_TMU_CTRL, 0x30 );	//	Set DSQ Test Mux to connect to TMU Bus
	ddp->TMUArm ();
	min = expectFreq * (1-2*1e-6);	//	- 2 ppm of expected reading
	max = expectFreq * (1+2*1e-6);	//	+ 2 ppm of expected reading
	ddp->TMUMeasure (&rResult, 1.0, false);
    tester->DLog(DSQCK_AUTONUM, "MUX Test C0 CLK Frequency",rResult,min,max,U_MHz, "Using FPGA and CPU Arm +/-2ppm", slot, channel);

	//	T0 Clock Freq 25 MHz
	ddp->TMUResetTMU ();
	expectFreq = 25.0*1e6;
	ddp->TMUFrequency (
		DDP_TMU_PROG_ARM,			// TMU arm source
		"2",						// selected channel
		DDP_TMU_RISING, 			// edge enabling event
		250.0*1e-3,					// Gate Time	
		DDP_TMU_COMP_HIGH,			// comparator
		25.0*1e6					// expected Frequency
	 );
	for (i = 0;i < ACTUAL_TESTHEAD_SLOTS;i++) {		// Disable all TMU Muxes in all PinCards.  Set DPC MUX Enable to OFF
		if (dpc->IsDpc(i))
			SETDPCREG(dpc,i,DPC_TMU_ENABLE, 0);
	}
	SETDSQREG( dsq, slot, DSQ_SBI_TMU_CTRL, 0x0E );	//	Set DSQ Test Mux to connect to TMU Bus
	WaitmSec (1);
	SETDSQREG( dsq, slot, DSQ_SBI_TMU_CTRL, 0x2E );	//	Set DSQ Test Mux to connect to TMU Bus
	ddp->TMUArm ();
	min = expectFreq * (1-2*1e-6);	//	- 2 ppm of expected reading
	max = expectFreq * (1+2*1e-6);	//	+ 2 ppm of expected reading
	ddp->TMUMeasure (&rResult, 1.0, false);
    tester->DLog(DSQCK_AUTONUM, "MUX Test T0 CLK Frequency",rResult,min,max,U_MHz, "Using FPGA and CPU Arm +/-2ppm", slot, channel);

	//	A0 Freq 16.6666 MHz
	ddp->A0Clock( 6 ); 
	expectFreq = 16.666666*1e6;
	ddp->TMUResetTMU ();
	ddp->TMUFrequency (
		DDP_TMU_PROG_ARM,			// TMU arm source
		"2",						// selected channel
		DDP_TMU_RISING, 			// edge enabling event
		250.0*1e-3,					// Gate Time	
		DDP_TMU_COMP_HIGH,			// comparator
		16.66*1e6					// expected Frequency
	 );
	for (i = 0;i < ACTUAL_TESTHEAD_SLOTS;i++) {		// Disable all TMU Muxes in all PinCards.  Set DPC MUX Enable to OFF
		if (dpc->IsDpc(i))
			SETDPCREG(dpc,i,DPC_TMU_ENABLE, 0);
	}
	SETDSQREG( dsq, slot, DSQ_SBI_TMU_CTRL, 0x14 );	//	Set DSQ Test Mux to connect to TMU Bus
	WaitmSec (1);
	SETDSQREG( dsq, slot, DSQ_SBI_TMU_CTRL, 0x34 );	//	Set DSQ Test Mux to connect to TMU Bus
	ddp->TMUArm ();
	min = expectFreq * (1-2*1e-6);	//	- 2 ppm of expected reading
	max = expectFreq * (1+2*1e-6);	//	+ 2 ppm of expected reading
	ddp->TMUMeasure (&rResult, 1.0, false);
    tester->DLog(DSQCK_AUTONUM, "MUX Test A0 CLK Frequency",rResult,min,max,U_MHz, "Using FPGA and CPU Arm +/-2ppm", slot, channel);

	//	A1 Freq  33.3333MHz
	ddp->TMUResetTMU ();
	expectFreq = 33.333333*1e6;
	ddp->A1Clock( 3 );			//	1.0
	ddp->TMUFrequency (
		DDP_TMU_PROG_ARM,			// TMU arm source
		"2",						// selected channel
		DDP_TMU_RISING, 			// edge enabling event
		250.0*1e-3,					// Gate Time	
		DDP_TMU_COMP_HIGH,			// comparator
		33.33*1e6					// expected Frequency
	 );
	for (i = 0;i < ACTUAL_TESTHEAD_SLOTS;i++) {		// Disable all TMU Muxes in all PinCards.  Set DPC MUX Enable to OFF
		if (dpc->IsDpc(i))
			SETDPCREG(dpc,i,DPC_TMU_ENABLE, 0);
	}
	SETDSQREG( dsq, slot, DSQ_SBI_TMU_CTRL, 0x12 );	//	Set DSQ Test Mux to connect to TMU Bus
	WaitmSec (1);
	SETDSQREG( dsq, slot, DSQ_SBI_TMU_CTRL, 0x32 );	//	Set DSQ Test Mux to connect to TMU Bus
	ddp->TMUArm ();
	min = expectFreq * (1-2*1e-6);	//	- 2 ppm of expected reading
	max = expectFreq * (1+2*1e-6);	//	+ 2 ppm of expected reading
	ddp->TMUMeasure (&rResult, 1.0, false);
    tester->DLog(DSQCK_AUTONUM, "MUX Test A1 CLK Frequency",rResult,min,max,U_MHz, "Using FPGA and CPU Arm +/-2ppm", slot, channel);

	//	CPU Freq 33.33 MHz
	ddp->TMUResetTMU ();
	expectFreq = 33.333*1e6;
	ddp->TMUFrequency (
		DDP_TMU_PROG_ARM,			// TMU arm source
		"2",						// selected channel
		DDP_TMU_RISING, 			// edge enabling event
		250.0*1e-3,					// Gate Time	
		DDP_TMU_COMP_HIGH,			// comparator
		33.33*1e6					// expected Frequency
	 );
	for (i = 0;i < ACTUAL_TESTHEAD_SLOTS;i++) {// Disable all TMU Muxes in all PinCards.  Set DPC MUX Enable to OFF
		if (dpc->IsDpc(i))
			SETDPCREG(dpc,i,DPC_TMU_ENABLE, 0);
	}
	SETDSQREG( dsq, slot, DSQ_SBI_TMU_CTRL, 0x16 );	//	Set DSQ Test Mux to connect to TMU Bus
	WaitmSec (1);
	SETDSQREG( dsq, slot, DSQ_SBI_TMU_CTRL, 0x36 );	//	Set DSQ Test Mux to connect to TMU Bus
	ddp->TMUArm ();
	min = expectFreq * (1-2*1e-6);	//	- 2 ppm of expected reading
	max = expectFreq * (1+2*1e-6);	//	+ 2 ppm of expected reading
	ddp->TMUMeasure (&rResult, 1.0, false);	//Expect 10Mhz with MCLK=100MHz, C0div=5 and T0div=1
    tester->DLog(DSQCK_AUTONUM, "MUX Test CPU CLK Frequency",rResult,min,max,U_MHz, "Using FPGA and CPU Arm +/-2ppm", slot, channel);

	//	DLL Freq 31.25 MHz
	ddp->TMUResetTMU ();
	expectFreq = 31.250*1e6;
	ddp->TMUFrequency (
		DDP_TMU_PROG_ARM,			// TMU arm source
		"2",						// selected channel
		DDP_TMU_RISING, 			// edge enabling event
		250.0*1e-3,					// Gate Time	
		DDP_TMU_COMP_HIGH,			// comparator
		31.25*1e6					// expected Frequency
	 );
	for (i = 0;i < ACTUAL_TESTHEAD_SLOTS;i++) {// Disable all TMU Muxes in all PinCards.  Set DPC MUX Enable to OFF
		if (dpc->IsDpc(i))
			SETDPCREG(dpc,i,DPC_TMU_ENABLE, 0);
	}
	SETDSQREG( dsq, slot, DSQ_SBI_TMU_CTRL, 0x1A );	//	Set DSQ Test Mux to connect to TMU Bus
	WaitmSec (1);
	SETDSQREG( dsq, slot, DSQ_SBI_TMU_CTRL, 0x3A );	//	Set DSQ Test Mux to connect to TMU Bus
	ddp->TMUArm ();
	min = expectFreq * (1-2*1e-6);	//	- 2 ppm of expected reading
	max = expectFreq * (1+2*1e-6);	//	+ 2 ppm of expected reading
	ddp->TMUMeasure (&rResult, 1.0, false);	//Expect 10Mhz with MCLK=100MHz, C0div=5 and T0div=1
    tester->DLog(DSQCK_AUTONUM, "MUX Test DLL CLK Frequency",rResult,min,max,U_MHz, "Using FPGA and CPU Arm +/-2ppm", slot, channel);

	/*	The following test is used to measure maximum frequency (input to the DUT) the TMU can measure.
	if (GetModeVarBool (FACTORY_TEST_MODE)) {
		tester->PromptBox("DO NOT FORGET TO CONNECT SIGNAL SOURCE",PB_OK);
		//	DUT MUX Input Freq
		ddp->ClearRelays();				// OPEN ALL DPC RELAYS
		ddp->PinRelay("16", DDP_DUT_CONNECT, DDP_RELAY_CLOSE);
		ddp->PinRelay("16", DDP_DRIVER_CONNECT, DDP_RELAY_CLOSE);
		ddp->SetRef ("16", DDP_VOH, 0.1);	// comparator high level is 1.5V
		ddp->SetRef ("16", DDP_VC, 0.0);	// 2.0 commutate voltage
		ddp->SetUserPinControl ("16", DDP_DRIVER_ON);	// 50 Ohm Load
		ddp->SetUserPinControl ("16", DDP_DATA_LOW);	// 50 Ohm Load
		ddp->TMUResetTMU ();
		double expectGate = 120e-3;
		for (expectFreq = 20e6;expectFreq < 640e6;expectFreq *= 2.0) {
			ddp->TMUResetTMU ();
			ddp->TMUFrequency (
				DDP_TMU_PROG_ARM,			// TMU arm source
				"16",						// selected channel
				DDP_TMU_RISING, 			// edge enabling event
				expectGate,					// Gate Time	
				DDP_TMU_COMP_HIGH,			// comparator
				expectFreq					// expected 10 MHz
			);

			//Expect 10Mhz with MCLK=100MHz, C0div=5 and T0div=1
			if (ddp->TMUMeasure (&rResult, 10.0, false) == 0)
			{
				min = expectFreq * (1-2*1e-6);	//	- 2 ppm of expected reading
				max = expectFreq * (1+2*1e-6);	//	+ 2 ppm of expected reading
				testPassed &= tester->DLog(DSQCK_AUTONUM, "Maximum Frequency Measurement",
					rResult, min, max, U_MHz, "Using Using External Signal", slot, channel );
			}
			else {
				ddp->TMULastError (&read_val);
				testPassed = false;
				sprintf (buff, "Error code %d", read_val);
				tester->DLogFailMessage(slot,channel,DSQCK_AUTONUM,
					"Frequency Measurement Using External Signal", buff);
			}
			expectGate /= 3.0;
		}
	}
*/
	// Clean up
	ddp->ForceIdle();	// Disable Drivers
	ddp->Format( "Allpins", DDP_RZ );
	ddp->ClearFails();
	ddp->ClearAFR("AllPins");
	ddp->ClearRelays();
	patPath = tester->GetFilePath(TMU_PATTERN_FILE);
	ddp->PatternUnLoad(patPath);
    g_passFlag &= testPassed;
	return testPassed;
  }
  return false;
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

