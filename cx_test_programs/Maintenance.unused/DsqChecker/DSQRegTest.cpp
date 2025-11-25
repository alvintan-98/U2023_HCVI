/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "StdAfx.h"             // DSQ Checker #includes

// Local Utilities
// Return true on pass, false on fail
static BOOL DSQ_Reg_Data_Line_Test ( int slot , int &offset);
static BOOL SBI_FPGA_Reg_Test ( int slot , int &offset);
static BOOL SEQ_FPGA_Reg_Test ( int slot , int &offset);

BOOL DSQChkRegTest ( int slot )
{
  bool	testPassed = true;
  int   offset = 0;

	ddp->Reset ();	// Reset DSQ and all DPCs present
	//********** Data Line Test *****************
	if (!DSQ_Reg_Data_Line_Test (slot, offset)) {
		testPassed = false;
		if (tester->GetModeVarBool (STOP_ON_ERROR)) {
			return false;
		}
	}
	//********	Test BUS I/O registers ***********
	if (!SBI_FPGA_Reg_Test (slot, offset)) {
		testPassed = false;
		if (tester->GetModeVarBool (STOP_ON_ERROR)) {
			return false;
		}
	}
	//******** Test SEQ FPGA Registers ***********
	if (!SEQ_FPGA_Reg_Test (slot, offset)) {
		return false;
	}
	return testPassed;
}

BOOL DSQ_Reg_Data_Line_Test (int slot, int &offset)
{
  bool				testPassed = true;
  BOOL				status;
  unsigned short	read_val, write_val, initial_value;
  int               channel = 0;

	//	******************	Data Line Test	*****************
	//	Walk 1 across 16 Bit Field to verify no stuck bits in 
	//	the hardware due to shorted or opened traces. 
	//	DSQ_DUT_PATTERN and DSQ_SBI_SYN_MST_SEL registers are 
	//	used due to their read / write capability, 16-bit data 
	//	width, and the data written to these registers will not 
	//	inadvertently interfere the system operation during the 
	//	test..
	//	*****************************************************

	ddp->Reset ();	// Reset DSQ and all DPCs present
	//	Test databus to SBI FPGA:
	initial_value = GETDSQREG( dsq, slot, DSQ_SBI_SYN_MST_SEL );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_SBI_SYN_MST_SEL, write_val ); 	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_SBI_SYN_MST_SEL );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "SBI FPGA Data Line Test",read_val,write_val,write_val,U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	write_val = 0xAAAA;
	SETDSQREG( dsq, slot, DSQ_SBI_SYN_MST_SEL, write_val ); 	//	Checker Board Pattern Test
	read_val = GETDSQREG( dsq, slot, DSQ_SBI_SYN_MST_SEL );
    ++offset;
	status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "SBI FPGA Data Line Test",read_val,write_val,write_val,U_HEX16,NULL, slot, channel);
	if ( !status) {
		testPassed = false;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
	write_val = 0x5555;
	SETDSQREG( dsq, slot, DSQ_SBI_SYN_MST_SEL, write_val ); 	//	Checker Board Pattern Test
	read_val = GETDSQREG( dsq, slot, DSQ_SBI_SYN_MST_SEL );
    ++offset;
	status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "SBI FPGA Data Line Test",read_val,write_val,write_val,U_HEX16,NULL, slot, channel);
	if ( !status) {
		testPassed = false;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
	write_val = 0xFFFF;
	SETDSQREG( dsq, slot, DSQ_SBI_SYN_MST_SEL, write_val ); 	//	Checker Board Pattern Test
	read_val = GETDSQREG( dsq, slot, DSQ_SBI_SYN_MST_SEL );
    ++offset;
	status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "SBI FPGA Data Line Test",read_val,write_val,write_val,U_HEX16,NULL, slot, channel);
	if ( !status) {
		testPassed = false;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
	write_val = 0x0000;
	SETDSQREG( dsq, slot, DSQ_SBI_SYN_MST_SEL, write_val ); 	//	dsq Pattern Test 0
	read_val = GETDSQREG( dsq, slot, DSQ_SBI_SYN_MST_SEL );
    ++offset;
	status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "SBI FPGA Data Line Test",read_val,write_val,write_val,U_HEX16,NULL, slot, channel);
	if ( !status) {
		testPassed = false;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
	SETDSQREG( dsq, slot, DSQ_DUT_PATTERN,initial_value );	//	Restore original register content
	//	Test databus to SEQ FPGA:
	initial_value = GETDSQREG( dsq, slot, DSQ_DUT_PATTERN );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_DUT_PATTERN, write_val ); 	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_DUT_PATTERN );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "SEQ FPGA Data Line Test",read_val,write_val,write_val,U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	write_val = 0xAAAA;
	SETDSQREG( dsq, slot, DSQ_DUT_PATTERN, write_val ); 	//	Checker Board Pattern Test
	read_val = GETDSQREG( dsq, slot, DSQ_DUT_PATTERN );
    ++offset;
	status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "SEQ FPGA Data Line Test",read_val,write_val,write_val,U_HEX16,NULL, slot, channel);
	if ( !status) {
		testPassed = false;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
	write_val = 0x5555;
	SETDSQREG( dsq, slot, DSQ_DUT_PATTERN, write_val ); 	//	Checker Board Pattern Test
	read_val = GETDSQREG( dsq, slot, DSQ_DUT_PATTERN );
    ++offset;
	status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "SEQ FPGA Data Line Test",read_val,write_val,write_val,U_HEX16,NULL, slot, channel);
	if ( !status) {
		testPassed = false;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
	write_val = 0xFFFF;
	SETDSQREG( dsq, slot, DSQ_DUT_PATTERN, write_val ); 	//	Checker Board Pattern Test
	read_val = GETDSQREG( dsq, slot, DSQ_DUT_PATTERN );
    ++offset;
	status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "SEQ FPGA Data Line Test",read_val,write_val,write_val,U_HEX16,NULL, slot, channel);
	if ( !status) {
		testPassed = false;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
	write_val = 0x0000;
	SETDSQREG( dsq, slot, DSQ_DUT_PATTERN, write_val ); 	//	Pattern Test 0
	read_val = GETDSQREG( dsq, slot, DSQ_DUT_PATTERN );
    ++offset;
	status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "SEQ FPGA Data Line Test",read_val,write_val,write_val,U_HEX16,NULL, slot, channel);
	if ( !status) {
		testPassed = false;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
	SETDSQREG( dsq, slot, DSQ_DUT_PATTERN,initial_value );	//	Restore original register content
	return testPassed;
}

BOOL SBI_FPGA_Reg_Test (int slot, int &offset)
{
  bool				testPassed = true;
  unsigned short	initial_value, write_val, read_val, mask;
  int				channel = 0;
  int				status;

	ddp->Reset ();	// Reset DSQ and all DPCs present
	initial_value = GETDSQREG (dsq, slot, DSQ_SBI_BDID);	//	Save register content
    ++offset;
	status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "SBI BDID",initial_value,0x00C2,0x00C2,U_HEX16,NULL, slot, channel);
	if ( !testPassed) {
		return false;
	}
	mask = 0x0006;
	initial_value = GETDSQREG( dsq, slot, DSQ_SBI_PPROM );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_SBI_PPROM, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_SBI_PPROM );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_SBI_PPROM",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_SBI_PPROM, initial_value );	//	Restore register content
	mask = 0x0006;
	initial_value = GETDSQREG( dsq, slot, DSQ_SBI_IRQ_EN ); //	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_SBI_IRQ_EN, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_SBI_IRQ_EN );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_SBI_IRQ_EN",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_SBI_IRQ_EN, initial_value );	//	Restore register content
	//	--------------------------------------
	//	SKIPPED: reg_name = DSQ_SBI_CSR;0x0008
	//	Global Control Register, Write Only!
	//	--------------------------------------
	mask = 0x00FF;
	initial_value = GETDSQREG( dsq, slot, DSQ_SBI_SYN_DIR );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_SBI_SYN_DIR, write_val ); //	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_SBI_SYN_DIR );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_SBI_SYN_DIR",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_SBI_SYN_DIR, initial_value ); //	Restore register content
	mask = 0xFFFF;
	initial_value = GETDSQREG( dsq, slot, DSQ_SBI_SYN_CTRL );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_SBI_SYN_CTRL, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_SBI_SYN_CTRL );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_SBI_SYN_CTRL",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_SBI_SYN_CTRL, initial_value );	//	Restore register content
	mask = 0xFFFF;
	initial_value = GETDSQREG( dsq, slot, DSQ_SBI_SYN_MST_SEL );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_SBI_SYN_MST_SEL, write_val ); //	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_SBI_SYN_MST_SEL );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_SBI_SYN_MST_SEL",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_SBI_SYN_MST_SEL, initial_value ); //	Restore register content
	mask = 0x01FF;	
	initial_value = GETDSQREG( dsq, slot, DSQ_SBI_SYN_SLV_SEL );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_SBI_SYN_SLV_SEL, write_val ); //	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_SBI_SYN_SLV_SEL );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_SBI_SYN_SLV_SEL",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_SBI_SYN_SLV_SEL, initial_value ); //	Restore register content
	mask = 0x001F;	
	initial_value = GETDSQREG( dsq, slot, DSQ_SBI_WAIT );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_SBI_WAIT, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_SBI_WAIT );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_SBI_WAIT",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_SBI_WAIT, initial_value );	//	Restore register content
	mask = 0x003F;	
	initial_value = GETDSQREG( dsq, slot, DSQ_SBI_TMU_CTRL );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_SBI_TMU_CTRL, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_SBI_TMU_CTRL );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_SBI_TMU_CTRL",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_SBI_TMU_CTRL, initial_value );	//	Restore register content

	//	-------------------------------------------------------------------------
	//		 DSQ_MCLOCK_REFDIV      Already tested; see DSQMCLKRegTest.cpp - SPR130758
	//		 DSQ_MCLOCK_CLKDIV      Already tested; see DSQMCLKRegTest.cpp - SPR130758
	//		 DSQ_MCLOCK_FILTSEL     Already tested; see DSQMCLKRegTest.cpp - SPR130758
	//		 DSQ_MCLOCK_DDSWR;		0x01C4	SKIPPED (DDS WRITE STROBE)
	//		 DSQ_MCLOCK_DDSUPDT;		0x01C5	SKIPPED (WRITE ONLY REGISTER)
	//		 DSQ_MCLOCK_DDSRST; 	0x01C6	SKIPPED (DDS RESET STROBE)
	//	-------------------------------------------------------------------------
	return testPassed;
}

BOOL SEQ_FPGA_Reg_Test (int slot, int &offset)
{
  bool				testPassed = true;
  BOOL				status;
  unsigned short	initial_value, write_val, read_val, mask;
  int				channel = 0;

	ddp->Reset ();	// Reset DSQ and all DPCs present
	mask = 0x3FFF;	
	initial_value = GETDSQREG( dsq, slot, DSQ_SVM_CR ); //	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_SVM_CR, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_SVM_CR );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_SVM_CR",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_SVM_CR, initial_value );	//	Restore register content
	mask = 0xFFFF;
	initial_value = GETDSQREG( dsq, slot, DSQ_FRAM_DATA_0 );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_FRAM_DATA_0, write_val ); //	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_FRAM_DATA_0 );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_FRAM_DATA_0",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_FRAM_DATA_0, initial_value ); //	Restore register content
	mask = 0x0003;
	if (Dsq_SEQ_FPGA_Rev_Number >= 2)
		mask = 0x0007;
	initial_value = GETDSQREG( dsq, slot, DSQ_FRAM_DATA_1 );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_FRAM_DATA_1, write_val ); //	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_FRAM_DATA_1 );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_FRAM_DATA_1",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_FRAM_DATA_1, initial_value ); //	Restore register content
	mask = 0xFFFF;
	initial_value = GETDSQREG( dsq, slot, DSQ_LVM_ADDR_LO );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_LVM_ADDR_LO, write_val ); //	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_LVM_ADDR_LO );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_LVM_ADDR_LO",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_LVM_ADDR_LO, initial_value ); //	Restore register content
	mask = 0x00FF;
	initial_value = GETDSQREG( dsq, slot, DSQ_LVM_ADDR_HI );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_LVM_ADDR_HI, write_val ); //	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_LVM_ADDR_HI );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_LVM_ADDR_HI",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_LVM_ADDR_HI, initial_value ); //	Restore register content
	mask = 0x000E;
	initial_value = GETDSQREG( dsq, slot, DSQ_LVM_CONTROL );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_LVM_CONTROL, write_val ); //	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_LVM_CONTROL );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_LVM_CONTROL",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_LVM_CONTROL, initial_value ); //	Restore register content
	mask = 0x7FFF;
	initial_value = GETDSQREG( dsq, slot, DSQ_HRAM_ADDR );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_HRAM_ADDR, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_HRAM_ADDR );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_HRAM_ADDR",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_HRAM_ADDR, initial_value );	//	Restore register content
	mask = 0xFFFF;
	initial_value = GETDSQREG( dsq, slot, DSQ_HRAM_TRIG_LO );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_HRAM_TRIG_LO, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_HRAM_TRIG_LO );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_HRAM_TRIG_LO",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_HRAM_TRIG_LO, initial_value );	//	Restore register content
	mask = 0xFFFF;
	initial_value = GETDSQREG( dsq, slot, DSQ_HRAM_TRIG_HI );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_HRAM_TRIG_HI, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_HRAM_TRIG_HI );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_HRAM_TRIG_HI",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_HRAM_TRIG_HI, initial_value );	//	Restore register content
	mask = 0x3FFF;//xxxxxxxxxxxxxxxxxxxxxxxxx	READ ONLY	xxxxxxxxxxxxxxxxxxxxxxxxxx
	initial_value = GETDSQREG( dsq, slot, DSQ_JSRI_JMPI_ADDR ); //	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_JSRI_JMPI_ADDR, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_JSRI_JMPI_ADDR );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_JSRI_JMPI_ADDR",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_JSRI_JMPI_ADDR, initial_value );	//	Restore register content
	mask = 0xFFFF;
	initial_value = GETDSQREG( dsq, slot, DSQ_A0_DIVIDER ); //	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_A0_DIVIDER, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_A0_DIVIDER );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_A0_DIVIDER",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_A0_DIVIDER, initial_value );	//	Restore register content
	mask = 0xFFFF;
	initial_value = GETDSQREG( dsq, slot, DSQ_A1_DIVIDER ); //	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_A1_DIVIDER, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_A1_DIVIDER );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_A1_DIVIDER",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_A1_DIVIDER, initial_value );	//	Restore register content
	mask = 0xFFFF;
	initial_value = GETDSQREG( dsq, slot, DSQ_C0_DIVIDER ); //	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_C0_DIVIDER, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_C0_DIVIDER );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_C0_DIVIDER",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_C0_DIVIDER, initial_value );	//	Restore register content
	mask = 0x0FFF;
	initial_value = GETDSQREG( dsq, slot, DSQ_T0_DIVIDER ); //	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_T0_DIVIDER, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_T0_DIVIDER );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_T0_DIVIDER",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_T0_DIVIDER, initial_value );	//	Restore register content
	//	 DSQ_PC_STACK_DATA_0;		0x????
	read_val = GETDSQREG( dsq, slot, DSQ_PC_STACK_DATA_0 );
    ++offset;
	status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_PC_STACK_DATA_0",(read_val & mask),0x0000,0x0000,U_HEX16,NULL, slot, channel);
	if ( !status) {
		testPassed = false;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
	//	 DSQ_PC_STACK_DATA_1;		0x????
	read_val = GETDSQREG( dsq, slot, DSQ_PC_STACK_DATA_1 );
    ++offset;
	status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_PC_STACK_DATA_1",read_val,0x0000,0x0000,U_HEX16,NULL, slot, channel);
	if (read_val != 0x0000) {
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
	//	 DSQ_PC_STACK_DATA_2;		0x????
	read_val = GETDSQREG( dsq, slot, DSQ_PC_STACK_DATA_2 );
    ++offset;
	status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_PC_STACK_DATA_2",read_val,0x0000,0x0000,U_HEX16,NULL, slot, channel);
	if ( !status) {
		testPassed = false;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
	//	 DSQ_PC_STACK_DATA_3;		0x????
	read_val = GETDSQREG( dsq, slot, DSQ_PC_STACK_DATA_3 );
    ++offset;
	status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_PC_STACK_DATA_3",read_val,0x0000,0x0000,U_HEX16,NULL, slot, channel);
	if ( !status) {
		testPassed = false;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
	//	 DSQ_PC_STACK_DATA_4;		0x????
	read_val = GETDSQREG( dsq, slot, DSQ_PC_STACK_DATA_4 );
    ++offset;
	status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_PC_STACK_DATA_4",read_val,0x0000,0x0000,U_HEX16,NULL, slot, channel);
	if ( !status) {
		testPassed = false;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
	//	 DSQ_PC_STACK_DATA_5;		0x????
	read_val = GETDSQREG( dsq, slot, DSQ_PC_STACK_DATA_5 );
    ++offset;
	status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_PC_STACK_DATA_5",read_val,0x0000,0x0000,U_HEX16,NULL, slot, channel);
	if ( !status) {
		testPassed = false;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
	//	 DSQ_PC_STACK_DATA_6;		0x????
	read_val = GETDSQREG( dsq, slot, DSQ_PC_STACK_DATA_6 );
    ++offset;
	status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_PC_STACK_DATA_6",read_val,0x0000,0x0000,U_HEX16,NULL, slot, channel);
	if ( !status) {
		testPassed = false;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
	//	 DSQ_PC_STACK_DATA_7;		0x????
	read_val = GETDSQREG( dsq, slot, DSQ_PC_STACK_DATA_7 );
    ++offset;
	status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_PC_STACK_DATA_7",read_val,0x0000,0x0000,U_HEX16,NULL, slot, channel);
	if ( !status) {
		testPassed = false;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
	//	 DSQ_PC_STACK_DATA_8;		0x????
	read_val = GETDSQREG( dsq, slot, DSQ_PC_STACK_DATA_8 );
    ++offset;
	status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_PC_STACK_DATA_8",read_val,0x0000,0x0000,U_HEX16,NULL, slot, channel);
	if ( !status) {
		testPassed = false;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
	//	 DSQ_PC_STACK_DATA_9;		0x????
	read_val = GETDSQREG( dsq, slot, DSQ_PC_STACK_DATA_9 );
    ++offset;
	status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_PC_STACK_DATA_9",read_val,0x0000,0x0000,U_HEX16,NULL, slot, channel);
	if ( !status) {
		testPassed = false;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
	//	 DSQ_PC_STACK_DATA_10;		0x????
	read_val = GETDSQREG( dsq, slot, DSQ_PC_STACK_DATA_10 );
    ++offset;
	status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_PC_STACK_DATA_10",read_val,0x0000,0x0000,U_HEX16,NULL, slot, channel);
	if ( !status) {
		testPassed = false;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
	//	 DSQ_PC_STACK_DATA_11;		0x????
	read_val = GETDSQREG( dsq, slot, DSQ_PC_STACK_DATA_11 );
    ++offset;
	status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_PC_STACK_DATA_11",read_val,0x0000,0x0000,U_HEX16,NULL, slot, channel);
	if ( !status) {
		testPassed = false;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
	//	 DSQ_PC_STACK_DATA_12;		0x????
	read_val = GETDSQREG( dsq, slot, DSQ_PC_STACK_DATA_12 );
    ++offset;
	status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_PC_STACK_DATA_12",read_val,0x0000,0x0000,U_HEX16,NULL, slot, channel);
	if ( !status) {
		testPassed = false;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
	//	 DSQ_PC_STACK_DATA_13;		0x????
	read_val = GETDSQREG( dsq, slot, DSQ_PC_STACK_DATA_13 );
    ++offset;
	status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_PC_STACK_DATA_13",read_val,0x0000,0x0000,U_HEX16,NULL, slot, channel);
	if ( !status) {
		testPassed = false;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
	//	 DSQ_PC_STACK_DATA_14;		0x????
	read_val = GETDSQREG( dsq, slot, DSQ_PC_STACK_DATA_14 );
    ++offset;
	if (Dsq_SEQ_FPGA_Rev_Number >= 2)
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_PC_STACK_DATA_14",read_val,0x0000,0x0000,U_HEX16,NULL, slot, channel);
	else
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_PC_STACK_DATA_14",read_val,0x0001,0x0001,U_HEX16,NULL, slot, channel);
	if ( !status) {
		testPassed = false;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
	//	 DSQ_PC_STACK_DATA_15;		0x????
	read_val = GETDSQREG( dsq, slot, DSQ_PC_STACK_DATA_15 );
    ++offset;
	status = tester->DLog(abs(DSQCK_AUTONUM) * offset, "DSQ_PC_STACK_DATA_15",read_val,0x0000,0x0000,U_HEX16,NULL, slot, channel);
	if ( !status) {
		testPassed = false;
		if (tester->GetModeVarBool (STOP_ON_ERROR))
			return false;
	}
	return testPassed;
}


/*
	mask = 0x0000;		
	initial_value = GETDSQREG( dsq, slot, DSQ_SBI_IRQ );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_SBI_IRQ, write_val ); //	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_SBI_IRQ );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset,"DSQ_SBI_IRQ",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_SBI_IRQ, initial_value ); //	Restore register content
	mask = 0x0000;	
	initial_value = GETDSQREG( dsq, slot, DSQ_SBI_SYN_TRG_DET );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_SBI_SYN_TRG_DET, write_val ); //	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_SBI_SYN_TRG_DET );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset,"DSQ_SBI_SYN_TRG_DET",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_SBI_SYN_TRG_DET, initial_value ); //	Restore register content
	mask = 0x0000;	
	initial_value = GETDSQREG( dsq, slot, DSQ_SBI_LCR );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_SBI_LCR, write_val ); //	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_SBI_LCR );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset,"DSQ_SBI_LCR",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_SBI_LCR, initial_value ); //	Restore register content
	mask = 0x0000;	
	initial_value = GETDSQREG( dsq, slot, DSQ_MCLOCK_STAT );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_MCLOCK_STAT, write_val ); //	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_MCLOCK_STAT );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset,"DSQ_MCLOCK_STAT",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_MCLOCK_STAT, initial_value ); //	Restore register content
	mask = 0x0000;	//<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<
	initial_value = GETDSQREG( dsq, slot, DSQ_MRAM_DATA_0 );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_MRAM_DATA_0, write_val ); //	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_MRAM_DATA_0 );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset,"DSQ_MRAM_DATA_0",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_MRAM_DATA_0, initial_value ); //	Restore register content
	mask = 0x0000;	//<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<
	initial_value = GETDSQREG( dsq, slot, DSQ_MRAM_DATA_1 );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_MRAM_DATA_1, write_val ); //	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_MRAM_DATA_1 );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset,"DSQ_MRAM_DATA_1",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_MRAM_DATA_1, initial_value ); //	Restore register content
	mask = 0x0000;//<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<
	initial_value = GETDSQREG( dsq, slot, DSQ_LVM_DATA_0 ); //	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_LVM_DATA_0, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_LVM_DATA_0 );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset,"DSQ_LVM_DATA_0",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_LVM_DATA_0, initial_value );	//	Restore register content
	mask = 0x0000;//<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<
	initial_value = GETDSQREG( dsq, slot, DSQ_LVM_DATA_1 ); //	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_LVM_DATA_1, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_LVM_DATA_1 );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset,"DSQ_LVM_DATA_1",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_LVM_DATA_1, initial_value );	//	Restore register content
	mask = 0x0000;//<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<
	initial_value = GETDSQREG( dsq, slot, DSQ_LVM_STATUS ); //	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_LVM_STATUS, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_LVM_STATUS );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset,"DSQ_LVM_STATUS",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_LVM_STATUS, initial_value );	//	Restore register content
	mask = 0x0000;//<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<
	initial_value = GETDSQREG( dsq, slot, DSQ_HRAM_DATA_0 );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_HRAM_DATA_0, write_val ); //	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_HRAM_DATA_0 );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset,"DSQ_HRAM_DATA_0",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_HRAM_DATA_0, initial_value ); //	Restore register content
	mask = 0x0000;//<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<
	initial_value = GETDSQREG( dsq, slot, DSQ_HRAM_DATA_1 );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_HRAM_DATA_1, write_val ); //	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_HRAM_DATA_1 );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset,"DSQ_HRAM_DATA_1",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_HRAM_DATA_1, initial_value ); //	Restore register content
	mask = 0x0000;//<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<
	initial_value = GETDSQREG( dsq, slot, DSQ_HRAM_DATA_2 );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_HRAM_DATA_1, write_val ); //	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_HRAM_DATA_2 );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset,"DSQ_HRAM_DATA_2",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_HRAM_DATA_2, initial_value ); //	Restore register content
	mask = 0x0000;//<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<
	initial_value = GETDSQREG( dsq, slot, DSQ_HRAM_DATA_3 );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_HRAM_DATA_3, write_val ); //	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_HRAM_DATA_3 );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset,"DSQ_HRAM_DATA_3",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_HRAM_DATA_3, initial_value ); //	Restore register content
	mask = 0x0000;//<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<
	initial_value = GETDSQREG( dsq, slot, DSQ_HRAM_DATA_4 );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_HRAM_DATA_4, write_val ); //	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_HRAM_DATA_4 );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset,"DSQ_HRAM_DATA_4",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_HRAM_DATA_4, initial_value ); //	Restore register content
	mask = 0x0000;//<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<
	initial_value = GETDSQREG( dsq, slot, DSQ_HRAM_DATA_5 );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_HRAM_DATA_5, write_val ); //	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_HRAM_DATA_5 );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset,"DSQ_HRAM_DATA_5",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_HRAM_DATA_5, initial_value ); //	Restore register content
	mask = 0x0000;//<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<
	initial_value = GETDSQREG( dsq, slot, DSQ_HRAM_DATA_6 );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_HRAM_DATA_6, write_val ); //	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_HRAM_DATA_6 );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset,"DSQ_HRAM_DATA_6",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_HRAM_DATA_6, initial_value ); //	Restore register content
	mask = 0x0000;//<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<<
	initial_value = GETDSQREG( dsq, slot, DSQ_HRAM_DATA_7 );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_HRAM_DATA_7, write_val ); //	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_HRAM_DATA_7 );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset,"DSQ_HRAM_DATA_7",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_HRAM_DATA_7, initial_value ); //	Restore register content
	mask = 0x0000;
	initial_value = GETDSQREG( dsq, slot, DSQ_HRAM_COUNTER );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_HRAM_COUNTER, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_HRAM_COUNTER );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset,"DSQ_HRAM_COUNTER",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_HRAM_COUNTER, initial_value );	//	Restore register content
	mask = 0x0000;
	initial_value = GETDSQREG( dsq, slot, DSQ_CONTROL_1 );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_CONTROL_1, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_CONTROL_1 );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset,"DSQ_CONTROL_1",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_CONTROL_1, initial_value );	//	Restore register content
	mask = 0x0000;//xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
	initial_value = GETDSQREG( dsq, slot, DSQ_CONTROL_2 );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_CONTROL_2, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_CONTROL_2 );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset,"DSQ_CONTROL_2",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_CONTROL_2, initial_value );	//	Restore register content
	mask = 0x0000;//xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx
	initial_value = GETDSQREG( dsq, slot, DSQ_STATUS ); //	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_STATUS, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_STATUS );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset,"DSQ_STATUS",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_STATUS, initial_value );	//	Restore register content
	mask = 0x0000;//xxxxxxxxxxxxxxxxxxxxxxxxx	READ ONLY	xxxxxxxxxxxxxxxxxxxxxxxxxx
	initial_value = GETDSQREG( dsq, slot, DSQ_READ_CODE );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_READ_CODE, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_READ_CODE );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset,"DSQ_READ_CODE",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_READ_CODE, initial_value );	//	Restore register content
	mask = 0x0000;//xxxxxxxxxxxxxxxxxxxxxxxxx	READ ONLY	xxxxxxxxxxxxxxxxxxxxxxxxxx
	initial_value = GETDSQREG( dsq, slot, DSQ_STATE );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_STATE, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_STATE );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset,"DSQ_STATE",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_STATE, initial_value );	//	Restore register content
	mask = 0x0000;//xxxxxxxxxxxxxxxxxxxxxxxxx	READ ONLY	xxxxxxxxxxxxxxxxxxxxxxxxxx
	initial_value = GETDSQREG( dsq, slot, DSQ_CYCLE_COUNT_LO ); //	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_CYCLE_COUNT_LO, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_CYCLE_COUNT_LO );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset,"DSQ_CYCLE_COUNT_LO",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_CYCLE_COUNT_LO, initial_value );	//	Restore register content
	mask = 0x0000;//xxxxxxxxxxxxxxxxxxxxxxxxx	READ ONLY	xxxxxxxxxxxxxxxxxxxxxxxxxx
	initial_value = GETDSQREG( dsq, slot, DSQ_CYCLE_COUNT_HI ); //	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_CYCLE_COUNT_HI, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_CYCLE_COUNT_HI );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset,"DSQ_CYCLE_COUNT_HI",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_CYCLE_COUNT_HI, initial_value );	//	Restore register content
	mask = 0x0000;//xxxxxxxxxxxxxxxxxxxxxxxxx	READ ONLY	xxxxxxxxxxxxxxxxxxxxxxxxxx
	initial_value = GETDSQREG( dsq, slot, DSQ_FAIL_COUNT_LO );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_FAIL_COUNT_LO, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_FAIL_COUNT_LO );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset,"DSQ_FAIL_COUNT_LO",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_FAIL_COUNT_LO, initial_value );	//	Restore register content
	mask = 0x0000;//xxxxxxxxxxxxxxxxxxxxxxxxx	READ ONLY	xxxxxxxxxxxxxxxxxxxxxxxxxx
	initial_value = GETDSQREG( dsq, slot, DSQ_FAIL_COUNT_HI );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_FAIL_COUNT_HI, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_FAIL_COUNT_HI );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset,"DSQ_FAIL_COUNT_HI",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_FAIL_COUNT_HI, initial_value );	//	Restore register content
	mask = 0x0000;//xxxxxxxxxxxxxxxxxxxxxxxxx	READ ONLY	xxxxxxxxxxxxxxxxxxxxxxxxxx
	initial_value = GETDSQREG( dsq, slot, DSQ_CUR_ADDR );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_CUR_ADDR, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_CUR_ADDR );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset,"DSQ_CUR_ADDR",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_CUR_ADDR, initial_value );	//	Restore register content
	mask = 0x0000;//xxxxxxxxxxxxxxxxxxxxxxxxx	READ ONLY	xxxxxxxxxxxxxxxxxxxxxxxxxx
	initial_value = GETDSQREG( dsq, slot, DSQ_KA_TSET );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_KA_TSET, write_val ); //	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_KA_TSET );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset,"DSQ_KA_TSET",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_KA_TSET, initial_value ); //	Restore register content
	mask = 0x0000;//xxxxxxxxxxxxxxxxxxxxxxxxx	READ ONLY	xxxxxxxxxxxxxxxxxxxxxxxxxx
	initial_value = GETDSQREG( dsq, slot, DSQ_COND );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_COND, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_COND );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset,"DSQ_COND",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_COND, initial_value );	//	Restore register content
	mask = 0x0000;//xxxxxxxxxxxxxxxxxxxxxxxxx	READ ONLY	xxxxxxxxxxxxxxxxxxxxxxxxxx
	initial_value = GETDSQREG( dsq, slot, DSQ_DUT_PATTERN );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_DUT_PATTERN, write_val ); //	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_DUT_PATTERN );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset,"DSQ_DUT_PATTERN",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_DUT_PATTERN, initial_value ); //	Restore register content
	mask = 0x0000;//xxxxxxxxxxxxxxxxxxxxxxxxx	READ ONLY	xxxxxxxxxxxxxxxxxxxxxxxxxx
	initial_value = GETDSQREG( dsq, slot, DSQ_DUT_MASK );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_DUT_MASK, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_DUT_MASK );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset,"DSQ_DUT_MASK",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_DUT_MASK, initial_value );	//	Restore register content
	mask = 0x0000;//xxxxxxxxxxxxxxxxxxxxxxxxx	READ ONLY	xxxxxxxxxxxxxxxxxxxxxxxxxx
	initial_value = GETDSQREG( dsq, slot, DSQ_REVISION );	//	Save register content
    ++offset;
	for (write_val = 0x0001; write_val != 0x0000;) {
		SETDSQREG( dsq, slot, DSQ_REVISION, write_val );	//	Walking 1 through all lines.
		read_val = GETDSQREG( dsq, slot, DSQ_REVISION );
		status = tester->DLog(abs(DSQCK_AUTONUM) * offset,"DSQ_REVISION",(read_val & mask),(write_val & mask),(write_val & mask),U_HEX16,NULL, slot, channel);
		if ( !status) {
			testPassed = false;
			if (tester->GetModeVarBool (STOP_ON_ERROR))
				return false;
		}
		write_val <<= 1;
	}
	SETDSQREG( dsq, slot, DSQ_REVISION, initial_value );	//	Restore register content
*/
