/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "StdAfx.h"             // DSQ Checker #includes

// Globals

UINT		g_HP53131_address;

// Local Utilities

void write_AD9850_DDS( int slot, unsigned long tuning_word );
BOOL freq_fail( double reading, double expected, double scale_error );
// GPIB
BOOL HP53132A_init ( void );
void HP53132A_Freq_setup( void );
void HP53132A_Read( double *result );

BOOL DSQChkMCLKCounterTest ( int slot )
{
  BOOL			testPassed = true;
  BOOL			meter_mode = FALSE;
  double		rResult;
  double		upper_limit,lower_limit, f_expected;
  int           channel = 0;

//	if (tester->IsSequenceEnabled("DSQChkMCLKRegTest"))
//		return true;
//	if (tester->IsSequenceEnabled("DSQChkTMUTest"))
//		return true;
	if ( !tester->GetModeVarBool (FACTORY_TEST_MODE))
		return true;
	
	tester->DLogTestTitle("dsq_ck: MCLKCounter");
	
	if (tester->GetModeVarBool (FACTORY_TEST_MODE)) {
		if (HP53132A_init ()) {
			// Mode is Factory, meter absent, use TMU
			meter_mode = TRUE;
		}
		if (meter_mode)
			HP53132A_Freq_setup();
	}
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
	ddp->SetRef ("AllPins", DDP_VOH, 3.0);	// comparator high level is 3.0V
	// Set sink, source, and commutate reference levels
	ddp->SetRef ("AllPins", DDP_IOL, 4e-3);  // 4mA sink current
	ddp->SetRef ("AllPins", DDP_IOH, 4e-3);  // 4mA source current
	ddp->SetRef ("AllPins", DDP_VC, 2.0);	// 2.0 commutate voltage

	//////////////////////////////////////////////////////////
	////////////////	Minimum MCLK Frequency	//////////////
	//////////////////////////////////////////////////////////
	ddp->MasterClock ( DDP_INTERNAL_CLOCK, 75*1e+6 );// Set MCLK to 75 MHz, Internal Source.
	WaitmSec ( 1 );
	ddp->TMUResetTMU ();
	ddp->C0Clock( "Tset1", 5 ); 
	ddp->T0Clock( "Tset1", 1 );
	if (meter_mode) {
		HP53132A_Read( &rResult );
		f_expected = 75*1e+6;
		lower_limit = (f_expected - (f_expected * 2.0*1e-6));	// 2.0 ppm
		upper_limit = (f_expected + (f_expected * 2.0*1e-6));	// 2.0 ppm
        testPassed &= tester->DLog(DSQCK_AUTONUM, "MIN Freq Test 1", rResult, lower_limit, upper_limit, U_MHz, "Expect 75 MHz +/-2ppm Using Meter", slot, channel);
	}
	else {
		ddp->TMUFrequency (
			DDP_TMU_PROG_ARM,			// TMU arm source
			"2",						// selected channel
			DDP_TMU_RISING, 			// edge enabling event
			1.0*1e-3,					// Gate Time	
			DDP_TMU_COMP_HIGH,			// comparator
			7.5*1e6						// expected freq
		);
		ddp->BurstEnableAt( "single" );
		WaitmSec ( 1 );
		ddp->TMUMeasure (&rResult, 1.0, false);	//Expect 10Mhz with MCLK=100MHz, C0div=5 and T0div=1
		rResult = 10 * rResult;
		f_expected = 75*1e+6;
		lower_limit = (f_expected - (f_expected * 10.0*1e-6));	// 10.0 ppm
		upper_limit = (f_expected + (f_expected * 10.0*1e-6));	// 10.0 ppm
        testPassed &= tester->DLog(DSQCK_AUTONUM, "MIN Freq Test 2", rResult, lower_limit, upper_limit, U_MHz, "Expect 75 MHz +/-10ppm Using TMU", slot, channel);
		ddp->ForceIdle();
	}
	//////////////////////////////////////////////////////////
	////////////////	Maximum MCLK Frequency	//////////////
	//////////////////////////////////////////////////////////
	ddp->MasterClock ( DDP_INTERNAL_CLOCK, 100*1e+6 );// Set MCLK at 100 MHz
	WaitmSec ( 1 );
	if (meter_mode) {
		ddp->BurstEnableAt( "single" );
		WaitmSec ( 1 );
		HP53132A_Read( &rResult );
		f_expected = 100*1e+6;
		lower_limit = (f_expected - (f_expected * 2.0*1e-6));	// 2.0 ppm
		upper_limit = (f_expected + (f_expected * 2.0*1e-6));	// 2.0 ppm
        testPassed &= tester->DLog(DSQCK_AUTONUM, "MAX Freq Test 1", rResult, lower_limit, upper_limit, U_MHz, "Expect 100 MHz +/-2ppm Using Meter", slot, channel);
	}
	else {
		ddp->BurstEnableAt( "single" );
		WaitmSec ( 1 );
		ddp->TMUArm( );
		ddp->TMUMeasure (&rResult, 1.0, false);	//Expect 10Mhz with MCLK=100MHz, C0div=5 and T0div=1
		rResult = 10 * rResult;
		f_expected = 100*1e+6;
		lower_limit = (f_expected - (f_expected * 10.0*1e-6));	// 10.0 ppm
		upper_limit = (f_expected + (f_expected * 10.0*1e-6));	// 10.0 ppm
        testPassed &= tester->DLog(DSQCK_AUTONUM, "MAX Freq Test 2", rResult, lower_limit, upper_limit, U_MHz, "Expect 100 MHz +/-10ppm Using TMU", slot, channel);
		ddp->ForceIdle();
	}
	//////////////////////////////////////////////////////////
	////////////////////	DDS Bit Test	//////////////////
	//////////////////////////////////////////////////////////
	ddp->MasterClock ( DDP_INTERNAL_CLOCK, 96.119712*1e+6 );// Writing 0x0200FF00 to DDS.
	WaitmSec ( 1 );
	if (meter_mode) {
		ddp->BurstEnableAt( "single" );
		WaitmSec ( 1 );
		HP53132A_Read( &rResult );
		f_expected = 96.119712*1e+6;
		lower_limit = (f_expected - (f_expected * 2.0*1e-6));	// 2.0 ppm
		upper_limit = (f_expected + (f_expected * 2.0*1e-6));	// 2.0 ppm
        testPassed &= tester->DLog(DSQCK_AUTONUM, "DDS Tuning Word 0x0200FF00 Test", rResult, lower_limit, upper_limit, U_MHz, "Expect 96.119712 MHz +/-2ppm Using Meter", slot, channel);
	}
	else {
		ddp->BurstEnableAt( "single" );
		WaitmSec ( 1 );
		ddp->TMUArm( );
		ddp->TMUMeasure (&rResult, 1.0, false);	//Expect 10Mhz with MCLK=100MHz, C0div=5 and T0div=1
		rResult = 10 * rResult;
		f_expected = 96.119712*1e+6;
		lower_limit = (f_expected - (f_expected * 10.0*1e-6));	// 10.0 ppm
		upper_limit = (f_expected + (f_expected * 10.0*1e-6));	// 10.0 ppm
        testPassed &= tester->DLog(DSQCK_AUTONUM, "DDS Tuning Word 0x0200FF00 Test", rResult, lower_limit, upper_limit, U_MHz, "Expect 96.119712 MHz +/-10ppm Using TMU", slot, channel);
		ddp->ForceIdle();
	}
	ddp->MasterClock ( DDP_INTERNAL_CLOCK, 95.989101*1e+6 );// Writing 0x01FF00FF to DDS.
	WaitmSec ( 1 );
	if (meter_mode) {
		ddp->BurstEnableAt( "single" );
		WaitmSec ( 1 );
		HP53132A_Read( &rResult );
		f_expected = 95.989101*1e+6;
		lower_limit = (f_expected - (f_expected * 2.0*1e-6));	// 2.0 ppm
		upper_limit = (f_expected + (f_expected * 2.0*1e-6));	// 2.0 ppm
        testPassed &= tester->DLog(DSQCK_AUTONUM, "DDS Tuning Word 0x01FF00FF Test", rResult, lower_limit, upper_limit, U_MHz, "Expect 95.989101 MHz +/-2ppm Using Meter", slot, channel);
	}
	else {
		ddp->BurstEnableAt( "single" );
		WaitmSec ( 1 );
		ddp->TMUArm( );
		ddp->TMUMeasure (&rResult, 1.0, false);	//Expect 10Mhz with MCLK=100MHz, C0div=5 and T0div=1
		rResult = 10 * rResult;
		f_expected = 95.989101*1e+6;
		lower_limit = (f_expected - (f_expected * 10.0*1e-6));	// 10.0 ppm
		upper_limit = (f_expected + (f_expected * 10.0*1e-6));	// 10.0 ppm
        testPassed &= tester->DLog(DSQCK_AUTONUM, "DDS Tuning Word 0x01FF00FF Test", rResult, lower_limit, upper_limit, U_MHz, "Expect 95.989101 MHz +/-10ppm Using TMU", slot, channel);
		ddp->ForceIdle();
	}
	patPath = tester->GetFilePath(TMU_PATTERN_FILE);
	ddp->PatternUnLoad(patPath);
	return testPassed;
}

void write_AD9850_DDS( int slot, unsigned long tuning_word )
{
  int               i;
  unsigned short    write_word;

    SETDSQREG( dsq, slot, DSQ_MCLOCK_DDSUPDT, 0 );      // FQ_UP, resets address
    SETDSQREG( dsq, slot, DSQ_MCLOCK_DDSWR, 0 );        // phase, not used
    for (i = 24; i >= 0; i -= 8) {						// 24,16,8,0 for bits 31..24, 23..16, 15..8, 7..0
        write_word = (USHORT) ((tuning_word >> i) & 0x000000FF);	// Parse the value into 4 8-bit words
        SETDSQREG( dsq, slot, DSQ_MCLOCK_DDSWR, write_word );
    }
    SETDSQREG( dsq, slot, DSQ_MCLOCK_DDSUPDT, 0 );      // loads in 5 data registers
}   // write_AD9850_DDS

BOOL freq_fail( double reading, double expected, double scale_error )
{
  double    error_val;

	error_val = expected * scale_error;
	if ( (reading > (expected + error_val)) || (reading < (expected - error_val)) )
		return true;
    else
		return false;
}   // freq_fail

BOOL HP53132A_init ( void )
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
		if (!meterMan->RearTerminalsConnected34401A(box))
			return false;

		meterMan->Write(box, "*RST");
		meterMan->Write(box, "*CLS");
		meterMan->Write(box, "*SRE 0");
		meterMan->Write(box, "*ESE 0");
		meterMan->Write(box, ":STAT:PRES");
		return true;
	}
	return false;
}

void HP53132A_Freq_setup( void )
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

void HP53132A_Read( double *result )
{
  char	recBuf[40];

	 // initiate measurement and read frequency
	meterMan->Write( g_HP53131_address, ":READ?");
	meterMan->Read(g_HP53131_address, recBuf, 40 );
	 // convert buffer to return value
	sscanf( recBuf, "%lf", result );
	/* set continuous display to see what's going on */
}	// HP53132A_Read

