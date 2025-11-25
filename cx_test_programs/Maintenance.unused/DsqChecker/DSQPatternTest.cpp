/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

#include "StdAfx.h"             // DSQ Checker #includes

 typedef struct {
	unsigned short	control_1,
					control_2,
					status_reg,
					cr_reg,
					current_addr,
					readcode,
					lvm_control,
					lvm_status,
					ka_tset,
					hram_address,
					hram_addr_ctr,
					global_reg,
					pc_stack[16],
					loop_stack[16];
	unsigned short	cycle_count,
					hram_trigaddr,
					lvm_addr;
 } regData;

 typedef struct {
	char			af;
	char			c1;
	char			c2;
	char			dm;
	char			dg;
	char			wg;
	char			pf;
	char			sm;
	char			ser_dm;
	char			match;
	char			mask;

	unsigned long	rep_cnt;
	unsigned long	cycle_cnt;
	unsigned long	lvm_addr;

	unsigned short	seq_mux;
	unsigned short	mram_addr;
	unsigned short	tset;
	unsigned short	ssb;
	unsigned short	state;
	unsigned short	loop;
 } hramTestData;

// Local Utilities
void read_regs( int slot, regData *allregs );
void hram_extract( int slot, unsigned short addr, hramTestData *hdat );
unsigned short step_read( int slot );
void Board_SetUp ( void );

BOOL DSQChkPatternTest ( int slot )
{
 BOOL				testPassed = true;
 unsigned short		addr_val,read_word, lvm_addr, mram_addr, tset, cycle;
 unsigned short		tsets[6] = {0,0,0,0,0,0};
 int				rc, channel = 0, offset = 0;
 BOOL               burst_time;         // set but not used?
 double				m_clock_f = 0.0;

 hramTestData		hdat;
 regData			allregs;

	ddp->Reset ();										// Reset DSQ and all DPCs present
	ddp->MasterClock( DDP_INTERNAL_CLOCK, MCLOCK_FREQ );// Set Master clock Rate
	m_clock_f = (double) MCLOCK_FREQ;
	SETDSQREG( dsq, slot, DSQ_CONTROL_1, 0x0000 );
	// Initial condition:  fill all MRAM locations with HALT
	SETDSQREG( dsq, slot, DSQ_SVM_CR, 0x000 );
	SETDSQREG( dsq, slot, DSQ_MRAM_DATA_0, 0x0000 );	// (operand isn't necessary)
	SETDSQREG( dsq, slot, DSQ_MRAM_DATA_1, 0xFFFF );
	for (addr_val = 0x0000; addr_val <= 0x1FFF; addr_val++) 	//*** all MRAM locations
		SETDSQREG(dsq, slot, DSQ_SBI_LCR, (DSQ_SBI_CR_SVM_WRITE_ALL | DSQ_SBI_CR_SVM_INCR));
	const char *patPath = tester->GetFilePath(SEQ_PATTERN_NAME);
	ddp->PatternLoad(patPath);                      // default = using LVM
	if (! tester->GetModeVarBool (SKIP_MEMORY_TEST)) {	// all of LVM was tested
		patPath = tester->GetFilePath(BIG_PATTERN_NAME);
		ddp->PatternLoad(patPath);                  // default = using LVM
		ddp->PatternCurrent(patPath);
		ddp->Delays( "AllPins", "tset1", DDP_DRIVE, 0.0e-9, 10.0e-9 );
		ddp->C0Clock( "tset1", 3 );						// 33 MHz
		ddp->T0Clock( "tset1", 1 );						// 33 MHz = 33.33ns period max
		ddp->ClockSelect( "AllPins", DDP_T0 );
		burst_time = safe_burst ( slot, "START", 2 );	// timeout, #hram loc
		ddp->PatternUnLoad(patPath);                // ma
	}
	Board_SetUp ();
	//***************************************
	//************ BasicTest ****************
	//***************************************
    ++offset;
	SETDSQREG( dsq, slot, DSQ_CONTROL_2, DSQ_CONTROL_2_TESTMODE );	// Set HRAM to TEST Mode
	SETDSQREG( dsq, slot, DSQ_CONTROL_1, DSQ_CONTROL_1_HRAM_TRIG_CYCLE );
	burst_time = safe_burst( slot, "BasicTest", 2 );  // timeout, #hram loc
	read_regs( slot, &allregs );
	read_word = allregs.current_addr;
	hram_extract( slot, 0, &hdat );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Basic Test / First TSET",hdat.tset,0x0007, 0x0007, U_HEX16, NULL, slot, channel);
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Basic Test / First Cycle Count",hdat.cycle_cnt, 0x0000, 0x0000, U_HEX16,NULL, slot, channel);
	hram_extract( slot, 1, &hdat );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Basic Test / Second TSET",hdat.tset,0x0005, 0x0005, U_HEX16,"2nd TSET. Expected 5", slot, channel);
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Basic Test / Second Cycle Count",hdat.cycle_cnt,0x0001,0x0001,U_HEX16,"2nd Cycle Count.  Expected 1", slot, channel);
	//***************************************
	//************ JumpTests ****************
	//***************************************
    ++offset;
	burst_time = safe_burst( slot, "JumpTest", 2 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / Jump Test",allregs.cycle_count,0x0004,0x0004, U_HEX16, "Cycle Count, Expected 4", slot, channel);
	hram_extract( slot, 0, &hdat );
	mram_addr = hdat.mram_addr;
	hram_extract( slot, 3, &hdat );
	read_word = allregs.current_addr - read_word;
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / Jump Test",read_word,0x0012,0x0012,U_HEX16,"MRAM address, Expect 0x0013", slot, channel);
	//***************************************
	// *************  JMPI Test  ************
	//***************************************
    ++offset;
	ddp->SetJumpIndirectReg("JumpIHalt");
	burst_time = safe_burst( slot, "JumpITest", 2 );
	hram_extract( slot, 0, &hdat );
	tsets[0] = hdat.tset;
	hram_extract( slot, 1, &hdat );
	tsets[1] = hdat.tset;
	hram_extract( slot, 2, &hdat );
	tsets[2] = hdat.tset;
	hram_extract( slot, 3, &hdat );
	tsets[3] = hdat.tset;
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / JMPI Test",tsets[0],0x0001, 0x0001,U_HEX16,NULL, slot, channel);
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / JMPI Test",tsets[1],0x0002, 0x0002,U_HEX16,NULL, slot, channel);
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / JMPI Test",tsets[2],0x0000, 0x0000,U_HEX16,NULL, slot, channel);
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / JMPI Test",tsets[3],0x0008, 0x0008,U_HEX16,NULL, slot, channel);
	//***************************************
	//************   LvmTest   **************
	//***************************************
    ++offset;
	burst_time = safe_burst( slot, "LvmTest", 2 );
	hram_extract( slot, 0, &hdat );
	mram_addr = (USHORT)hdat.mram_addr;
	tset = 0;
	cycle = 0;
	for (addr_val = 1; addr_val < 10; addr_val++) { 	 // initial MRam part
		mram_addr++;
		tset++;
		hram_extract( slot, addr_val, &hdat );
		testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / LVM Test",hdat.mram_addr,mram_addr,mram_addr,U_HEX16,NULL, slot, channel);
		testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / LVM Test",hdat.tset,tset,tset,U_HEX16,NULL, slot, channel);
	}
	hram_extract( slot, 10, &hdat );				  // 1st LVM vector
	lvm_addr = (USHORT)hdat.lvm_addr;
	lvm_addr++;
	mram_addr++;
	tset++;
	tset++;
    ++offset;
	for (addr_val = 11; addr_val < 16; addr_val++) {	// 5 more LVM vectors
		hram_extract( slot, addr_val, &hdat );		  // note MRam addr stays constant
		testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "LVM Address Test",hdat.lvm_addr,lvm_addr,lvm_addr,U_HEX16,NULL, slot, channel);
		testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "LVM Address Test",hdat.tset,tset,tset,U_HEX16,NULL, slot, channel);
		testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "LVM Address Test",hdat.mram_addr,mram_addr,mram_addr,U_HEX16,NULL, slot, channel);
		cycle++;
		tset++;
		lvm_addr++;
	}
	hram_extract( slot, 16, &hdat );	  // back to MRam for halt
	mram_addr++;
	cycle++;
    ++offset;
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / LVM Test",hdat.mram_addr,mram_addr,mram_addr,U_HEX16,NULL, slot, channel);
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / LVM Test",hdat.tset,9,9,U_HEX16,NULL, slot, channel);

	//***************************************
	//************ RCodeTest ****************
	//***************************************
    ++offset;
	burst_time = safe_burst( slot, "RCodeTest", 2 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / ReadCode Test",allregs.readcode,1234, 1234, U_INT, NULL, slot, channel);

	//***************************************
	//************ Rep Tests ****************					
	//***************************************
    ++offset;
	// Set HRAM to Normal Mode
	read_word = GETDSQREG( dsq, slot, DSQ_CONTROL_2);
	read_word &= 0xEFFF;
	ddp->HRAMSetup( DDP_HRAM_FIRST, DDP_HRAM_STORE_CYCLES, DDP_HRAM_STORE_ALL );
	SETDSQREG( dsq, slot, DSQ_CONTROL_2, read_word );
	burst_time = safe_burst( slot, "Rep1Test", 2 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / Repeat 1 Test",allregs.cycle_count,2,2,U_INT,NULL, slot, channel);
	burst_time = safe_burst( slot, "Rep2Test", 2 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / Repeat 2 Test",allregs.cycle_count,3, 3,U_INT,NULL, slot, channel);
	burst_time = safe_burst( slot, "Rep4Test", 4 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / Repeat 4 Test",allregs.cycle_count,5,5,U_INT,NULL, slot, channel);
	burst_time = safe_burst( slot, "Rep8Test", 8 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / Repeat 8 Test",allregs.cycle_count,9,9,U_INT,NULL, slot, channel);
	burst_time = safe_burst( slot, "Rep16Test",2 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / Repeat 16 Test",allregs.cycle_count,17, 17,U_INT,NULL, slot, channel);
	burst_time = safe_burst( slot, "Rep32Test", 2 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / Repeat 32 Test",allregs.cycle_count,33,33,U_INT,NULL, slot, channel);
	burst_time = safe_burst( slot, "Rep64Test",2 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / Repeat 64 Test",allregs.cycle_count,65,65,U_INT,NULL, slot, channel);
	burst_time = safe_burst( slot, "Rep128Test",2 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / Repeat 128 Test",allregs.cycle_count,129,129,U_INT,NULL, slot, channel);
	burst_time = safe_burst( slot, "Rep256Test",2 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / Repeat 256 Test",allregs.cycle_count,257,257,U_INT,NULL, slot, channel);
	burst_time = safe_burst( slot, "Rep512Test",2 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / Repeat 512 Test",allregs.cycle_count,513,513,U_INT,NULL, slot, channel);
	burst_time = safe_burst( slot, "Rep1024Test",2 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / Repeat 1024 Test",allregs.cycle_count,1025,1025,U_INT,NULL, slot, channel);
	burst_time = safe_burst( slot, "Rep2048Test",2 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / Repeat 2048 Test",allregs.cycle_count,2049,2049,U_INT,NULL, slot, channel);
	burst_time = safe_burst( slot, "Rep4096Test",2 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / Repeat 4096 Test",allregs.cycle_count,4097,4097,U_INT,NULL, slot, channel);
	burst_time = safe_burst( slot, "Rep8192Test",2 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / Repeat 8192 Test",allregs.cycle_count,8193,8193,U_INT,NULL, slot, channel);
	burst_time = safe_burst( slot, "Rep16384Test",2 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / Repeat 16384 Test",allregs.cycle_count,16385,16385,U_INT,NULL, slot, channel);
	burst_time = safe_burst( slot, "Rep32768Test",2 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / Repeat 32768 Test",allregs.cycle_count,32769,32769,U_INT,NULL, slot, channel);
	burst_time = safe_burst( slot, "Rep65535Test",2 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / Repeat 65535 Test",allregs.cycle_count,0,0,U_INT,NULL, slot, channel);
	// Restore HRAM to TEST Mode
	read_word = GETDSQREG( dsq, slot, DSQ_CONTROL_2);
	read_word |= 0x1000;
	SETDSQREG( dsq, slot, DSQ_CONTROL_2, read_word );
	//***************************************
	//*************  Jsr Tests  *************
	//***************************************
	burst_time = safe_burst( slot, "JsrTest", 2 );
    ++offset;
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / JSR Test",allregs.cycle_count,5,5,U_INT,NULL, slot, channel);
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / JSR Test",allregs.readcode,100,100,U_INT,NULL, slot, channel);

	//***************************************
	//*************   Nest Test  ************
	//***************************************
    ++offset;
	burst_time = safe_burst( slot, "NestTest", 2 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / Nest Test",allregs.cycle_count,7,7,U_INT,NULL, slot, channel);
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / Nest Test",allregs.readcode,100,100,U_INT,NULL, slot, channel);

	//***************************************
	//*************  JSRI tests *************
	//***************************************
    ++offset;
	ddp->SetJumpIndirectReg("JsrIHalt");
	burst_time = safe_burst( slot, "JsrITest", 2 );
	hram_extract( slot, 0, &hdat );
	tsets[0] = hdat.tset;
	hram_extract( slot, 1, &hdat );
	tsets[1] = hdat.tset;
	hram_extract( slot, 2, &hdat );
	tsets[2] = hdat.tset;
	hram_extract( slot, 3, &hdat );
	tsets[3] = hdat.tset;
	hram_extract( slot, 4, &hdat );
	tsets[4] = hdat.tset;
	hram_extract( slot, 5, &hdat );
	tsets[5] = hdat.tset;
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / JSRI Test",tsets[0],0x0001, 0x0001,U_HEX16,NULL, slot, channel);
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / JSRI Test",tsets[1],0x0002, 0x0002,U_HEX16,NULL, slot, channel);
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / JSRI Test",tsets[2],0x0003, 0x0003,U_HEX16,NULL, slot, channel);
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / JSRI Test",tsets[3],0x0000, 0x0000,U_HEX16,NULL, slot, channel);
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / JSRI Test",tsets[4],0x0008, 0x0008,U_HEX16,NULL, slot, channel);
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / JSRI Test",tsets[5],0x0004, 0x0004,U_HEX16,NULL, slot, channel);

	//***************************************
	//*********** loop (lcnt) tests *********
	//***************************************
    ++offset;
	burst_time = safe_burst( slot, "Loop1Test", 2 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / Loop 1 Test",allregs.cycle_count,3,3,U_INT,NULL, slot, channel);
	burst_time = safe_burst( slot, "Loop2Test", 2 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / Loop 2 Test",allregs.cycle_count,4,4,U_INT,NULL, slot, channel);
	burst_time = safe_burst( slot, "Loop4Test", 2 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / Loop 4 Test",allregs.cycle_count,6,6,U_INT,NULL, slot, channel);
	burst_time = safe_burst( slot, "Loop8Test", 2 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / Loop 8 Test",allregs.cycle_count,10,10,U_INT,NULL, slot, channel);
	burst_time = safe_burst( slot, "Loop16Test",2 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / Loop 16 Test",allregs.cycle_count,18,18,U_INT,NULL, slot, channel);
	burst_time = safe_burst( slot, "Loop32Test", 2 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / Loop 32 Test",allregs.cycle_count,34,34,U_INT,NULL, slot, channel);
	burst_time = safe_burst( slot, "Loop64Test",2 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / Loop 64 Test",allregs.cycle_count,66,66,U_INT,NULL, slot, channel);
	burst_time = safe_burst( slot, "Loop128Test",2 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / Loop 128 Test",allregs.cycle_count,130,130,U_INT,NULL, slot, channel);
	burst_time = safe_burst( slot, "Loop256Test",2 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / Loop 256 Test",allregs.cycle_count,258,258,U_INT,NULL, slot, channel);
	burst_time = safe_burst( slot, "Loop512Test",2 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / Loop 512 Test",allregs.cycle_count,514,514,U_INT,NULL, slot, channel);
	burst_time = safe_burst( slot, "Loop1024Test",2 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / Loop 1024 Test",allregs.cycle_count,1026,1026,U_INT,NULL, slot, channel);
	burst_time = safe_burst( slot, "Loop2048Test",2 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / Loop 2048 Test",allregs.cycle_count,2050,2050,U_INT,NULL, slot, channel);
	burst_time = safe_burst( slot, "Loop4096Test",2 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / Loop 4096 Test",allregs.cycle_count,4098,4098,U_INT,NULL, slot, channel);
	burst_time = safe_burst( slot, "Loop8192Test",2 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / Loop 8192 Test",allregs.cycle_count,8194,8194,U_INT,NULL, slot, channel);
	burst_time = safe_burst( slot, "Loop16384Test",2 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / Loop 16384 Test",allregs.cycle_count,16386,16386,U_INT,NULL, slot, channel);
	burst_time = safe_burst( slot, "Loop32768Test",2 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / Loop 32768 Test",allregs.cycle_count,32770,32770,U_INT,NULL, slot, channel);
	burst_time = safe_burst( slot, "Loop65535Test",2 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / Loop 65535 Test",allregs.cycle_count,1,1,U_INT,NULL, slot, channel);

	//***************************************
	//*************   LVM rep   *************
	//***************************************
    ++offset;
	burst_time = safe_burst( slot, "LVMRep", 2 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / LVM Repeat Test",allregs.cycle_count,96,96, U_INT,NULL, slot, channel);

	//***************************************
	//*******  Break & SingleStep Test  *****
	//***************************************
    ++offset;
	rc = ddp->SetBreakAt( "BreakTest", DDP_BREAK, 1 );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Set Break Test",rc, 0, 0, U_BOOL, NULL, slot, channel);
	rc = ddp->BreakEnable();
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Set BreakEnableAt Test",rc,0,0,U_BOOL, NULL, slot, channel);
	burst_time = safe_burst( slot, "BreakTest", 2, false );
	read_word = step_read(slot);			// single step, read READCODE register 2x
	rc = ddp->PatternContinue();
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Continue After Break Test",rc,0,0,U_BOOL, "TRUE = Set, FALSE = Not Set", slot, channel);
	WaitmSec ( 10 );

	//***************************************
	//*************   MaxNest   *************
	//***************************************
    ++offset;
	burst_time = safe_burst( slot, "MaxNest0", 2, false );		  //no hram; pattern still bursting
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / MaxNest Test",allregs.readcode,1616,1616,U_INT,NULL, slot, channel);
	ddp->SetCPUFlag( DDP_CPU_FLAG_C1 ); 			//allow pattern to finish
	WaitmSec( 10 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / MaxNest Test",allregs.readcode,1234,1234,U_INT,NULL, slot, channel);

	//***************************************
	//*************   LoopNest1  ************
	//***************************************
    ++offset;
	burst_time = safe_burst( slot, "LoopNest1", 2 );
	hram_extract( slot, 0, &hdat );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / LoopNest 1 Test",allregs.cycle_count,163,163,U_INT,NULL, slot, channel);
	//***************************************
	//*************   LoopNest2  ************
	//***************************************
    ++offset;
	burst_time = safe_burst( slot, "LoopNest2", 2 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / LoopNest 2 Test",allregs.cycle_count,16878,16878,U_INT,NULL, slot, channel);
	//***************************************
	//**************   CJMP   ***************
	//***************************************
    ++offset;
	rc = ddp->BurstEnableAt( "C1C2Clear" );
	WaitmSec ( 1 );//*** see that pattern clears C1, and C2 doesn't set C1
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / CJMP Test",allregs.readcode,111,111,U_INT,NULL, slot, channel);
	ddp->SetCPUFlag( DDP_CPU_FLAG_C1 );
	WaitmSec ( 1 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / CJMP Test",allregs.readcode,222,222,U_INT,NULL, slot, channel);
	ddp->SetCPUFlag( DDP_CPU_FLAG_C1 );
	WaitmSec ( 1 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / CJMP Test",allregs.readcode,333,333,U_INT,NULL, slot, channel);
	ddp->SetCPUFlag( DDP_CPU_FLAG_C1 );
	WaitmSec ( 1 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / CJMP Test",allregs.readcode,444,444,U_INT,"CPU Sets C1 Flag", slot, channel);
	ddp->SetCPUFlag( DDP_CPU_FLAG_C2 );
	WaitmSec( 1 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / CJMP Test",allregs.readcode,555,555,U_INT,NULL, slot, channel);
	ddp->SetCPUFlag( DDP_CPU_FLAG_C1 );
	WaitmSec ( 1 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / CJMP Test",allregs.readcode,666,666,U_INT,NULL, slot, channel);
	ddp->SetCPUFlag( DDP_CPU_FLAG_C2 );
	WaitmSec ( 1 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / CJMP Test",allregs.readcode,777,777,U_INT,NULL, slot, channel);
	ddp->SetCPUFlag( DDP_CPU_FLAG_C2 );
	WaitmSec ( 1 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / CJMP Test",allregs.readcode,888,888,U_INT,NULL, slot, channel);
	//***************************************
	//**************    Cjmp    *************	////////////////////////////////////
	//***************************************
    ++offset;
	burst_time = safe_burst( slot, "Cjmp1Test", 2, false );
	WaitmSec ( 1 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / CJMP 1 Test",allregs.readcode,456,456,U_INT,NULL, slot, channel);
	ddp->SetCPUFlag( DDP_CPU_FLAG_C1 );
	WaitmSec ( 1 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / CJMP 1 Test",allregs.readcode,654,654,U_INT,NULL, slot, channel);
	burst_time = safe_burst( slot, "Cjmp2Test", 2, false );
	WaitmSec ( 1 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / CJMP 2 Test",allregs.readcode,789,789,U_INT,NULL, slot, channel);
	ddp->SetCPUFlag( DDP_CPU_FLAG_C2 );
	WaitmSec ( 1 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / CJMP 2 Test",allregs.readcode,987,987,U_INT,NULL, slot, channel);
	//***************************************
	//**************   CJSR    **************
	//***************************************
    ++offset;
	burst_time = safe_burst( slot, "CjsrTest", 2, false );
	WaitmSec ( 1 );	// First, without jumps to subroutines
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / CJSR Test",allregs.readcode,1001,1001,U_INT,NULL, slot, channel);
	ddp->SetCPUFlag( DDP_CPU_FLAG_C2 );	// should not have jumped to Sub1
	WaitmSec ( 1 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / CJSR Test",allregs.readcode,1001,1001,U_INT,NULL, slot, channel);
	ddp->SetCPUFlag( DDP_CPU_FLAG_C2 ); // should be waiting for C1
	WaitmSec ( 1 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / CJSR Test",allregs.readcode,1002,1002,U_INT,NULL, slot, channel);
	ddp->SetCPUFlag( DDP_CPU_FLAG_C1 ); // should not have jumped to Sub2
	WaitmSec ( 1 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / CJSR Test",allregs.readcode,1002,1002,U_INT,NULL, slot, channel);
	//*** now with jumps to subroutines
	burst_time = safe_burst( slot, "CjsrTest", 2, false );
	ddp->SetCPUFlag( DDP_CPU_FLAG_C1 ); // allow jump to Sub1
	ddp->SetCPUFlag( DDP_CPU_FLAG_C2 ); // continue with jump to Sub1
	WaitmSec ( 1 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / CJSR Test",allregs.readcode,100,100,U_INT,NULL, slot, channel);
	ddp->SetCPUFlag( DDP_CPU_FLAG_C2 ); // continue to cwait C1
	WaitmSec ( 1 );
	ddp->SetCPUFlag( DDP_CPU_FLAG_C2 ); // allow jump to Sub2
	ddp->SetCPUFlag( DDP_CPU_FLAG_C1 ); // continue with jump to Sub2
	WaitmSec ( 1 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / CJSR Test",allregs.readcode,200,200,U_INT,NULL, slot, channel);

	//***************************************
	//**************   CRTN   ***************
	//***************************************
    ++offset;
	rc = ddp->BurstEnableAt( "Crtn1Test", false );
	WaitmSec ( 1 );						//*** first, crtn C1
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / CRTN 1 Test",allregs.readcode,1111,1111,U_INT,NULL, slot, channel);
	ddp->SetCPUFlag( DDP_CPU_FLAG_C1 );	// setup for early return
	ddp->SetCPUFlag( DDP_CPU_FLAG_C2 );	// continue with jsr SubCrtn1
	WaitmSec ( 1 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / CRTN 1 Test",allregs.readcode,1111,1111,U_INT,NULL, slot, channel);
	ddp->ForceIdle();
	rc = ddp->BurstEnableAt( "Crtn2Test" );
	WaitmSec ( 1 );						//*** next, crtn C2
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / CRTN 2 Test",allregs.readcode,1111,1111,U_INT,NULL, slot, channel);
	ddp->SetCPUFlag( DDP_CPU_FLAG_C2 );	// setup for early return
	ddp->SetCPUFlag( DDP_CPU_FLAG_C1 );	// continue with jsr SubCrtn2
	WaitmSec ( 1 );
	read_regs( slot, &allregs );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / CRTN 2 Test",allregs.readcode,1111,1111,U_INT,NULL, slot, channel);
	ddp->ForceIdle();

	//***************************************
	//********   Sequencer Flags    *********
	//***************************************
    ++offset;
	ddp->ClearSeqFlag( DDP_SEQ_FLAG_ALL );
	burst_time = safe_burst( slot, "S1Test", 2 );
	rc = ddp->ReadSeqFlag( DDP_SEQ_FLAG_S1 );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Set Sequencer Flags  S1 Test",rc,TRUE,TRUE,U_BOOL,NULL, slot, channel);
	rc = ddp->ReadSeqFlag( DDP_SEQ_FLAG_S2 );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Set Sequencer Flags  S2 Test",rc,FALSE,FALSE,U_BOOL,NULL, slot, channel);
	ddp->ClearSeqFlag( DDP_SEQ_FLAG_ALL );
	burst_time = safe_burst( slot, "S2Test", 2 );
	rc = ddp->ReadSeqFlag( DDP_SEQ_FLAG_S1 );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Set Sequencer Flags  S1 Test",rc,FALSE,FALSE,U_BOOL,NULL, slot, channel);
	rc = ddp->ReadSeqFlag( DDP_SEQ_FLAG_S2 );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Set Sequencer Flags  S2 Test",rc,TRUE,TRUE,U_BOOL,NULL, slot, channel);
	ddp->ClearSeqFlag( DDP_SEQ_FLAG_ALL );
	burst_time = safe_burst( slot, "S12Test", 2 );
	rc = ddp->ReadSeqFlag( DDP_SEQ_FLAG_S1 );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Set Sequencer Flags  S1 Test",rc,TRUE,TRUE,U_BOOL,NULL, slot, channel);
	rc = ddp->ReadSeqFlag( DDP_SEQ_FLAG_S2 );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Set Sequencer Flags  S1 Test",rc,TRUE,TRUE,U_BOOL,NULL, slot, channel);

	//***************************************
	//**********   HRAM  storage modes ******
	//***************************************
	// DDP_HRAM_LAST  DDHRAMStoreVectors DDHRAMStoreFail
    ++offset;
	hram_zero( slot, 0, 10 );
	rc = ddp->HRAMSetup( DDP_HRAM_FIRST, DDP_HRAM_STORE_CYCLES, DDP_HRAM_STORE_ALL );
	rc = ddp->HRAMTriggerCycle( 0 );
	burst_time = safe_burst( slot, "HramModeT", 2 );
	hram_extract( slot, 3, &hdat );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / HRAM Storage Modes",hdat.tset,2,2,U_INT,NULL, slot, channel);
	hram_extract( slot, 4, &hdat );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / HRAM Storage Modes",hdat.tset,3,3,U_INT,NULL, slot, channel);
	hram_extract( slot, 5, &hdat );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / HRAM Storage Modes",hdat.tset,2,2,U_INT,NULL, slot, channel);
	hram_zero( slot, 0, 10 );
	ddp->HRAMSetup( DDP_HRAM_LAST, DDP_HRAM_STORE_CYCLES, DDP_HRAM_STORE_ALL );
	ddp->HRAMTriggerCycle( 0 );
	burst_time = safe_burst( slot, "HramModeT", 2 );
	hram_extract( slot, 3, &hdat );
	testPassed &= tester->DLog(abs(DSQCK_AUTONUM) * offset, "Pattern Test / HRAM Storage Modes",hdat.tset,15,15,U_INT,NULL, slot, channel);

	patPath = tester->GetFilePath(SEQ_PATTERN_NAME);
	ddp->PatternUnLoad(patPath);		//free up for next run
	return testPassed;
}

BOOL safe_burst( int slot, const char *label, double maxtime, bool terminate )
{
  unsigned short	lastread;
  int				rc;
  double			elapsed_time = 0.0;
  time_t			start, finish;

	//lastread = GETDSQREG( dsq, slot, DSQ_STATUS );
	ddp->BurstInProgress(&lastread);
	if ((lastread & 0x0001) == 0x0001)			// if RUN mode
		ddp->ForceIdle();
	rc = ddp->BurstEnableAt( label );
	time( &start );
	while( 1 )
	{
		time( &finish );
		if (!ddp->BurstInProgress())
			break; // Pattern finished, perhaps during the time() check.
		elapsed_time=difftime( finish, start );
		if (elapsed_time > maxtime)			 // abort infinite loop
		{
			if (terminate) {
				tester->DLog(0, "DSQ PATTERN TEST", elapsed_time, 0.0, maxtime, U_s, "SafeBurst Timed OUT", slot, 0);
				ddp->ForceIdle();
				return false; // timeout, pattern killed
			}
			return false;     // timeout, pattern still running
		}
	}
	return true;			 // ok; burst finished
} // safe_burst

void read_regs( int slot, regData *allregs )
{
  unsigned short	i, templo, temphi;

	allregs->global_reg 	= GETDSQREG( dsq, slot, DSQ_SVM_CR );
	allregs->control_1		= GETDSQREG( dsq, slot, DSQ_CONTROL_1 );
	allregs->control_2		= GETDSQREG( dsq, slot, DSQ_CONTROL_2 );
	allregs->status_reg 	= GETDSQREG( dsq, slot, DSQ_STATUS );
	templo					= GETDSQREG( dsq, slot, DSQ_READ_CODE );	// Take care of Double-Read
	allregs->readcode		= GETDSQREG( dsq, slot, DSQ_READ_CODE );
	allregs->cr_reg 		= GETDSQREG( dsq, slot, DSQ_SVM_CR );
	allregs->current_addr	= GETDSQREG( dsq, slot, DSQ_CUR_ADDR );
	allregs->lvm_control	= GETDSQREG( dsq, slot, DSQ_LVM_CONTROL );
	allregs->lvm_status 	= GETDSQREG( dsq, slot, DSQ_LVM_STATUS );
	templo			= GETDSQREG( dsq, slot, DSQ_LVM_ADDR_LO );
	temphi			= GETDSQREG( dsq, slot, DSQ_LVM_ADDR_HI );
	temphi &= 0x00FF;
	allregs->lvm_addr = (USHORT)((unsigned long)temphi << 16) | templo;
	allregs->ka_tset		= GETDSQREG( dsq, slot, DSQ_KA_TSET );
	allregs->hram_address	= GETDSQREG( dsq, slot, DSQ_HRAM_ADDR );
	allregs->hram_addr_ctr	= GETDSQREG( dsq, slot, DSQ_HRAM_COUNTER );
	templo			= GETDSQREG( dsq, slot, DSQ_HRAM_TRIG_LO );
	temphi			= GETDSQREG( dsq, slot, DSQ_HRAM_TRIG_HI );
	allregs->hram_trigaddr = (USHORT) ((unsigned long)temphi << 16) | templo;
	templo			= GETDSQREG( dsq, slot, DSQ_CYCLE_COUNT_LO );
	temphi			= GETDSQREG( dsq, slot, DSQ_CYCLE_COUNT_HI );
	allregs->cycle_count = (USHORT) ((unsigned long)temphi << 16) | templo;
	for (i = 0; i < 16; i++) {
		allregs->pc_stack[i] = GETDSQREG( dsq, slot, (i + DSQ_PC_STACK_DATA_0) );
		allregs->loop_stack[i] = GETDSQREG( dsq, slot, (i + DSQ_LOOP_COUNTER_0) );
	}
	return;
}	// read_regs

void hram_extract( int slot, unsigned short addr, hramTestData *hdat )
{
  unsigned short	hram_dat[8];

	hram_read ( slot, addr, hram_dat );
	hdat->af = (hram_dat[7] >>	8) & 0x0001;
	hdat->c1 = (hram_dat[7] >>	9) & 0x0001;
	hdat->c2 = (hram_dat[7] >> 10) & 0x0001;
	hdat->dm = (hram_dat[7] >> 11) & 0x0001;
	hdat->dg = (hram_dat[7] >> 12) & 0x0001;
	hdat->wg = (hram_dat[7] >> 13) & 0x0001;
	hdat->pf = (hram_dat[7] >> 14) & 0x0001;
	hdat->sm = (hram_dat[7] >> 15) & 0x0001;
	hdat->lvm_addr	= hram_dat[7] & 0x00FF; 		// bits 23..16
	hdat->lvm_addr	<<= 16;
	hdat->lvm_addr	+= hram_dat[6];
	hdat->cycle_cnt = hram_dat[4] + (hram_dat[5] << 16);
	hdat->loop		= hram_dat[1];
	hdat->ser_dm	= (hram_dat[0] >> 15);
	hdat->mram_addr = (hram_dat[0] & 0x7FFF);

	hdat->seq_mux	= (hram_dat[3] >> 10) & 0x0007;
	hdat->match = (hram_dat[3] >>  9) & 0x0001;
	hdat->mask	= (hram_dat[3] >>  8) & 0x0001;
	hdat->tset	= (hram_dat[3] >>  4) & 0x000F;
	hdat->ssb	= hram_dat[3] & 0x000F;
	hdat->state = hram_dat[2];
}	// hram_extract

unsigned short step_read( int slot )
{
  unsigned short	rc, read_word;

	rc = ddp->SingleStep();
	read_word = GETDSQREG( dsq, slot, DSQ_READ_CODE );
	read_word = GETDSQREG( dsq, slot, DSQ_READ_CODE );
	return( read_word );
}	//step_read

void Board_SetUp ( void )
{
  const char			*gTSetNames[16] = { "Clock0", "Clock1", "Clock2", "Clock3",
						"Clock4", "Clock5", "Clock6", "Clock7",
						"Clock8", "Clock9", "Clock10", "Clock11",
						"Clock12", "Clock13", "Clock14", "Clock15" };
  short		i;
  double	t0_freq;

			//********** Setup PinCard and Clocks ********
			const char *seq_patPath = tester->GetFilePath(SEQ_PATTERN_NAME);
			ddp->PatternCurrent(seq_patPath);
			ddp->Delays( "DataPins", gTSetNames[0], DDP_DRIVE, 0.0e-9, 10.0e-9 );
			ddp->KeepAliveEnable( "DataPins" );
			for (i = 0; i < 16; i++) {
				ddp->C0Clock( gTSetNames[i], 3 );
				ddp->T0Clock( gTSetNames[i], (i + 2) );	// MClk / 6,9,12,15,...51
				t0_freq = (MCLOCK_FREQ / 3.0) / (i + 2);
			}
			ddp->ClockSelect( "DataPins", DDP_T0 );
			ddp->KeepAliveTset( "Clock0" );
}
