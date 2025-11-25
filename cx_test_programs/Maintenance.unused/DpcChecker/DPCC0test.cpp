// | ------------------------------------------------------------------------ |
// |	StepTech Inc.
// |
// |	StepTech CONFIDENTIAL INFORMATION
// |
// |	Any unauthorized use, reproduction, or transfer of this
// |	Source Code is strictly prohibited.
// |
// |	(C) 2001 StepTech Inc.
// |
// | Checker Name : DPCChecker for Dynamic Digital Pin Card (956-0193-00)
// |
// | Software Module Name  :	DPCC0test.cpp
// |	Called by:				CheckDPC.cpp
// |
// | Software Modules Used :	DPC_C0_pattern_test.ds
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (956-0194-00)
// |							Dynamic Digital Pin Card  (956-0193-00)
// |
// | Authors:		Brett Werner and David L. Boudreau
// |
// | Description:	This module verifies that each channel can be clocked by the pattern rate
// |				clock (T0) and the clock rate clock (C0).  
// |				The test closes the Dut connect relays on two channels one set to drive and 
// |				the other set to compare.  The signals are routed to the pmu bus, but the 
// |				pmu is not connected. The line is terminated at the receiver by turning on 
// |				the driver and setting it's output to zero volts.  For each clock type 
// |				(T0 and C0) and 2 channel pair, a pattern is executed that repeats forever.
// |				The test "looks" for one high window and one low window within a T0 vector.  
// |				This is accomplished by changing the tset in the program and bursting two vectors, 
// |				one that compares for a 1 and one compares for a 0.  Then the test "looks" for C0 
// |				in a similar manner, except the compare in the middle of the vector expects a high.
// |
// | ------------------------------------------------------------------------ |
// | Revision History
// | 02-Aug-2001    DL.B  Released
// | 02-Jul-2002	DL.B  Restructured for TestScape Sequencing
// | ------------------------------------------------------------------------ |

#include "StdAfx.h"         // DPCChecker #includes

// Local Utilities
	void burstHere (char * labelName, int channel);
	void connectChannels (int channel_drive, int channel_comp);
	BOOL testDriveForClocks (DDP_CLOCK_SET t0c0, int cmpChan, int slot);
	void InitializeFormats(int channel_drive, int channel_comp); 

CCV_STATE DPCC0test (int slot, int dlogNumber)
{
    tester->DLogTestTitle("dpc_ck: Clock Rate");

 BOOL           testPassed = TRUE;

	// Load the C0 pattern test micro-code
		const char *patPath = tester->GetFilePath(C0_PATTERN_NAME);
		ddp->PatternLoad (patPath, DDP_PATTERN_LOAD_SVM );
		ddp->PatternCurrent(patPath);

	// Initialize the DDsystem
		dd_init();

	// If we use two comparator channels and the test did not fail, this means that we have covered at least all of the drivers on the card.
	// If we do have any failure, the loop keeps going till sixteen 

		int lastChan = 2;
		for (int cchan = 1; cchan <= lastChan; cchan++)
		{
			testPassed &= testDriveForClocks (DDP_T0, cchan, slot);
			testPassed &= testDriveForClocks (DDP_C0, cchan, slot);
			if ( !testPassed) {
				lastChan = 16; // Keep going until 16
			}
		} // for cchan

	// Clean up
		ddp->ForceIdle();
		ddp->ClearFails();
		ddp->ClearAFR(ALLPINS);
		ddp->ClearRelays(); 
		patPath = tester->GetFilePath(C0_PATTERN_NAME);
		ddp->PatternUnLoad (patPath);

	testPassed &= tester->DLog(DPCCK_AUTONUM, "DPC C0 Test", testPassed, TRUE, TRUE, U_BOOL, "Slot Result", slot, 0);

	return testPassed ? CCV_PASSED : CCV_FAILED;
} // DPCC0test

void InitializeFormats(int channel_drive, int channel_comp)
{
 char	drvchannel[20];
 char	compchannel[20];
 char	ichannel[20];
 double drive_H_voltage = 7; 
 double drive_L_voltage = 0;
 double cmp_L = 1; 

	sprintf(drvchannel,"%i",channel_drive);
	sprintf(compchannel,"%i",channel_comp);
	ddp->ClearUserPinControl  (ALLPINS);
		for (int i=1; i <=16; i++)
		{	sprintf(ichannel,"%i", i);
			if (i == channel_drive) 
				{	ddp->Format(ichannel, DDP_CLK);
					ddp->SetRef( ichannel, DDP_VIH, drive_H_voltage, false);
					ddp->SetRef( ichannel, DDP_VIL, drive_L_voltage, false);
				} // if i
			else 
				if (i == channel_comp) 
					{	ddp->SetUserPinControl( ichannel, DDP_DATA_LOW);
						ddp->SetUserPinControl( ichannel, DDP_LOAD_OFF);
						ddp->SetUserPinControl( ichannel, DDP_DRIVER_ON);
						ddp->SetRef( ichannel, DDP_VIL, 0, false);		// 0V drive enable driver, 50 ohm termination on receiver			
						ddp->SetRef( ichannel, DDP_VOH, drive_H_voltage * .25, false); // setting receiver to expect high 1/4 drive voltage
						ddp->SetRef( ichannel, DDP_VOL, drive_L_voltage + cmp_L, false); // lifting up the "low" expect voltage from 0 volts
					} // if i
		} // for i 
		tester->WaitmSec(2); // Wait for ref's to settle
} // InitializeFormats

void burstHere (char * labelName, int channel)
{
	char bchannel[20];

	sprintf( bchannel, "%s%i", labelName, channel);
	ddp->BurstEnableAt (bchannel);
} // burstHere

void connectChannels (int channel_drive, int channel_comp)
{
	char sdrv[20];
	char scomp[20];

	sprintf(sdrv,"%i",channel_drive);
	sprintf(scomp,"%i",channel_comp);
	ddp->PinRelay(sdrv,  DDP_DRIVER_CONNECT,DDP_RELAY_CLOSE);
	ddp->PinRelay(sdrv,  DDP_BUS_CONNECT,	DDP_RELAY_CLOSE);
	ddp->PinRelay(scomp, DDP_DRIVER_CONNECT,DDP_RELAY_CLOSE);
	ddp->PinRelay(scomp, DDP_BUS_CONNECT,	DDP_RELAY_CLOSE);
} // connectChannels

BOOL testDriveForClocks (DDP_CLOCK_SET t0c0, int cmp, int slot)
{
	int drv, Block;
	const unsigned int TEST_DURATION = 50;
	const int FIRST = 0, SECOND =1; 
	const unsigned int RELAY_BOUNCE = 4;// mSec
	const double PERIOD_MCLK = (1/MCLK_FREQ);
	int drvStart, drvEnd, compStart, compEnd, hizStart, hizEnd;
	char T0_EXP_A[] = "T0_EXP_A";	 // To form the burst label
	char T0_EXP_B[] = "T0_EXP_B";
	char C0_EXP_A[] = "C0_EXP_A";
	char C0_EXP_B[] = "C0_EXP_B";
	char testName[128];
	char buff[128];
	char burstLabelBlock[30];
	char sdrv[3], scmp[3];
	const char * commentString;
	BOOL testPassed     = TRUE;

 unsigned short failed_channels[1]; 
 int			num_fails;
 BOOL			accumulated_fail_latch;


	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////	
	if (t0c0 == DDP_T0)
		sprintf (testName,"C0 Test, Testing T0 on all channels except %d", cmp);
	else
		sprintf (testName,"C0 Test, Testing C0 on all channels except %d", cmp);
		
	tester->DLogTestMessage(0, testName);

	for (drv=1; drv<=16; drv++)
		{
            if (drv == cmp) // meaningless state
            {
                sprintf (buff, "Both drive and compare channnels are same");
                // dummy dlog call to make testid consistent
                tester->DLog(abs(DPCCK_AUTONUM) * ((cmp - 1) * 2 + 1), buff, 
                        0, 0, 0, U_INT, "Meaningless state", slot, drv);
                continue;
            }
			sprintf(sdrv,"%i", drv);
			sprintf(scmp,"%i", cmp);
			for (Block = FIRST; Block <= SECOND; Block++)
				{	switch (t0c0)  
					{	case DDP_T0:

							switch (Block)
							{	case FIRST: // TSET1::Testing T0 testing for a pulse high at the beginning of T0
								drvStart = 0;	drvEnd= 5;
								hizStart = 0;	hizEnd = 5;
								compStart = 3;	compEnd =4;
								ddp->C0Clock(TSET1, 10);		   
								ddp->T0Clock(TSET1, 2);
								ddp->Delays(ALLPINS, TSET1, DDP_DRIVE, PERIOD_MCLK * drvStart, PERIOD_MCLK * drvEnd,false);
								ddp->Delays(ALLPINS, TSET1, DDP_COMPARE, PERIOD_MCLK * compStart, PERIOD_MCLK * compEnd,false);
								ddp->Delays(ALLPINS, TSET1, DDP_HIZ, PERIOD_MCLK * hizStart, PERIOD_MCLK * hizEnd,false);
								strcpy( burstLabelBlock, T0_EXP_A);
								commentString =	"T0: %s Block Drive:% 2i Compare:% 2i: ->Expect 1 @% 2i to% 2i";
								break;

								case SECOND: // TSET2::Testing T0 for an absence (comp lo) of a pulse ending of T0
								drvStart = 0;	drvEnd= 5;
								hizStart = 0;	hizEnd = 5;
								compStart = 12; compEnd = 13;

								ddp->C0Clock(TSET2, 10);		   
								ddp->T0Clock(TSET2, 2);
								ddp->Delays(ALLPINS, TSET2, DDP_DRIVE, PERIOD_MCLK * drvStart, PERIOD_MCLK * drvEnd,false);
								ddp->Delays(ALLPINS, TSET2, DDP_COMPARE, PERIOD_MCLK * compStart, PERIOD_MCLK * compEnd,false);
								ddp->Delays(ALLPINS, TSET2, DDP_HIZ, PERIOD_MCLK * hizStart, PERIOD_MCLK * hizEnd,false);
								strcpy( burstLabelBlock, T0_EXP_B);
								commentString =	"T0: %s Block Drive:% 2i Compare:% 2i: ->Expect 0 @% 2i to% 2i";
								break;

							} // switch block
						break;
						case DDP_C0:	
							switch (Block)
							{	case FIRST: // TSET3::Testing C0 testing for a pulse high at the beginng of T0	
								drvStart = 0;	drvEnd= 5;
								hizStart = 0;	hizEnd = 5;
								compStart = 3;	compEnd = 4;
								ddp->C0Clock(TSET3, 10);		   
								ddp->T0Clock(TSET3, 2);
								ddp->Delays(ALLPINS, TSET3, DDP_DRIVE, PERIOD_MCLK * drvStart, PERIOD_MCLK * drvEnd,false);
								ddp->Delays(ALLPINS, TSET3, DDP_COMPARE, PERIOD_MCLK * compStart, PERIOD_MCLK * compEnd,false);
								ddp->Delays(ALLPINS, TSET3, DDP_HIZ, PERIOD_MCLK * hizStart, PERIOD_MCLK * hizEnd,false);
								strcpy( burstLabelBlock, C0_EXP_A);
								commentString =	"C0: %s Block Drive:% 2i Compare:% 2i: ->Expect 1 @% 2i to% 2i";
								break;

								case SECOND: // TSET4::Testing C0 testing for a pulse high at the end of T0
								drvStart = 0;	drvEnd= 5;
								hizStart = 0;	hizEnd = 5;
								compStart = 13; compEnd = 14; 
								
								ddp->C0Clock(TSET4, 10);		   
								ddp->T0Clock(TSET4, 2);
								ddp->Delays(ALLPINS, TSET4, DDP_DRIVE, PERIOD_MCLK * drvStart, PERIOD_MCLK * drvEnd,false);
								ddp->Delays(ALLPINS, TSET4, DDP_COMPARE, PERIOD_MCLK * compStart, PERIOD_MCLK * compEnd,false);
								ddp->Delays(ALLPINS, TSET4, DDP_HIZ, PERIOD_MCLK * hizStart, PERIOD_MCLK * hizEnd,false);
								strcpy( burstLabelBlock, C0_EXP_B);
								commentString =	"C0: %s Block Drive:% 2i Compare:% 2i: ->Expect 1 @% 2i to% 2i";
								break;
							} // switch block
						break;
					default:
						break;
					} // switch T0C0

			////////// Test /////////////////////
			InitializeFormats(drv, cmp); 
			connectChannels (drv, cmp);
			WaitmSec(RELAY_BOUNCE);
			if (t0c0 == DDP_T0)  // All other Drive pins should be opposite clock type
				ddp-> ClockSelect (ALLPINS , DDP_C0);
			else
				ddp-> ClockSelect (ALLPINS , DDP_T0);

			ddp-> ClockSelect (scmp , DDP_T0); // It turns out that the compare edges are thrown from the C0 edge if selected try changing this

			// if (cmp > 1 && cmp < 16)
			// ddp-> ClockSelect (scmp , DDP_C0); // simulates a channel bugs

			ddp-> ClockSelect (sdrv , t0c0);

			ddp-> ClearFails (); ddp-> ClearAFR ( ALLPINS );		
			burstHere (burstLabelBlock, cmp);

			WaitmSec (TEST_DURATION);	
			ddp-> ForceIdle(); 
			ddp->ClearRelays();

			accumulated_fail_latch = ddp->ReadAFL();
			ddp->ReadAFR (AFRPINS, failed_channels);
			num_fails = ddp->HRAMNumberFailures();

            sprintf (buff, commentString, (Block ? "SECOND" : " FIRST"), drv, cmp, compStart, compEnd);
            testPassed &= tester->DLog(abs(DPCCK_AUTONUM) * ((cmp - 1) * 2 + 1), buff, 
                               accumulated_fail_latch, FALSE, FALSE, U_INT, "Accumulated Fail Latch (AFL)", slot, drv);
            testPassed &= tester->DLog(abs(DPCCK_AUTONUM) * ((cmp - 1) * 2 + 2), buff, 
                               num_fails, 0, 0, U_INT, "Number of Failures", slot, drv);

		} // For Block
	}//  For Drv

	return testPassed;

} // testDriveForClocks

