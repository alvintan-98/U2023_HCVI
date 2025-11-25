// | ------------------------------------------------------------------------ |
// |	StepTech Inc.
// |
// |	StepTech CONFIDENTIAL INFORMATION
// |
// |	Any unauthorized use, reproduction, or transfer of this
// |	Source Code is strictly prohibited.
// |
// |	(C) 2002 StepTech Inc.
// |
// | Checker Name : DPCChecker for Dynamic Digital Pin Card (956-0193-00)
// |
// | Software Module Name  :	DPCDutconnecttest.cpp
// |	Called by:				CheckDPC.cpp
// |
// | Software Modules Used :	DPC_svm_lvm_pattern_test.ds
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (956-0194-00)
// |							Dynamic Digital Pin Card  (956-0193-00)
// |
// | Authors:		David L. Boudreau
// |
// | Description:	This module tests the DUT connect relay using the CALAC load board 
// |
// | ------------------------------------------------------------------------ |
// | Revision History
// | 02-Jan-2001	DL.B created template  
// | ------------------------------------------------------------------------ |

#include "MSVSDefs.h"
#include "StdAfx.h"

#include "TestExecApi.h"
#include "DPCChecker.h"
#include "DpcExtern.h"

#ifndef WIN32
	#include "TraceMessage.h"
	#include "DLog.h"
#endif

// Local Utilities


enum BACKPLANE_TYPE {ISPOKEBACKPLANE, ISKATANABACKPLANE};
void Fimvpmu (DDP_PMU_I_RANGE irange, double ForcemAmps, double * voltageMeasured);
Void FvmIpmu (DDP_PMU_I_RANGE irange, double ForceVoltage, double * Imeasured);	

int DPCDutconnecttest(int slot, int dlogNumber)
{
  BOOL			test_failed = false,
				int_test_failed = false;
  char			test_name_buff[128],
				slot_num_buff[128],
				buff[128];

	sprintf (buff,"DPC Dut Connect Test ...");
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);

	if (tester->GetModeVarBool (SKIP_DUT_CONNECT_TEST)) {
		sprintf (buff,"...DPC Dut Connect Test in SLOT %d SKIPPED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
		return TEST_SKIPPED;
	} // tester->GetModeVarBool

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "DPC Dut Connect Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

	// Load the format_pattern_test micro-code
		sprintf(buff, GetFilePath(SVM_LVM_PATTERN_NAME));
		ddp->PatternLoad (buff);
		ddp->PatternCurrent(buff);

	// Init the dynamic digital system
		dd_init();

	StiFlashHeader	dutHeader;
	StiFlashHeader	eeprom;
	StiDpcBoard	dpcBoard;

	double	ohms_dut,	
			measured_volts;
		
	const double force_current_value = 35 *1e-3;
	const double PokeeMaxDutPathOhms = 2.5; // ohms
	const double KatanaMaxDutPathOhms = 2.5; // ohms

	BACKPLANE_TYPE	bt;	

	char backplanePartnum[128], backplaneversion[128];
	char dutBoardPartnum[128], dutBoardVersion[128];
	char strgCHAN[128], strgDUT[128];
	
	int loop_num_fails=0;
	int userAnswerBox, i, j;
	const int MAX_PINS = 16;
	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	
	// Katana Backplane or Poke?
	sba->ReadEEPromHeader  (0,dutHeader,INV_EEPROM_BASE);
	sprintf (backplanePartnum, "%s", dutHeader.GetPartNumber());
	sprintf (backplaneversion, "%s", dutHeader.GetBoardVersion ());
	if (!strcmp(backplanePartnum, "956-0192"))
	{	bt = ISPOKEBACKPLANE;
		sprintf (buff, "Backplane determined to be %s-%s DPC/DSQ POKE test card 956-0224-XX will be used to perform test",
				backplanePartnum,backplaneversion);
		TraceMessage(buff, MESSAGE_TYPE_INFO);
	}
	else 
	if (!strcmp(backplanePartnum, "956-0164"))
	{	bt = ISKATANABACKPLANE;
		sprintf (buff, "Backplane determined to be %s-%s AC-CAL load board 974-0219-XX will be used to perform test",
				backplanePartnum,backplaneversion);
		TraceMessage(buff, MESSAGE_TYPE_INFO);
		do
		{	sba->ReadEEPromHeader  (0,dutHeader,INV_EEPROM_DUT_MAIN);
			sprintf (dutBoardPartnum, "%s", dutHeader.GetPartNumber());
			sprintf (dutBoardVersion, "%s", dutHeader.GetBoardVersion ());
			/// Factory Mode and if Katanna
			if (strcmp(dutBoardPartnum, "974-0219"))
			{	sprintf (buff, "%s-%s Is not the Valid load board for this test. Expecting Load board 974-0219-XX AC-CAL load board.\n"
							   "YES - Put Correct Load board on then continue? NO - abort this test."
								,dutBoardPartnum,dutBoardVersion);
				userAnswerBox = tester->PromptBox(buff,PB_YESNO);
				if (userAnswerBox == PBR_NO)
				{	sprintf (buff, "DPC Checker Continuity to DUT site ABORTED.");
					TraceMessage(buff, MESSAGE_TYPE_ERROR);
					// Exit around the entire test
				}
				else
					if (userAnswerBox == PBR_YES)
					{	sprintf (buff, "DPC Checker Continuity to DUT site ABORTED.");
						TraceMessage(buff, MESSAGE_TYPE_ERROR);
					}
			}
		} while (strcmp(dutBoardPartnum, "974-0219"));
	}
	else
		{	sprintf (buff, "%s-%s is not a valid backplane part number. Run Inventory Program. THIS TEST ABORTED!",backplanePartnum,backplaneversion);
			TraceMessage(buff, MESSAGE_TYPE_ERROR);
			// Exit around the entire test 
		}
	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// Determine DUT relay to DUT gnd Resistence for each channel on pincard X
	sba->WriteDutBusRegister(1,0x02);	// Close Super Node GND Relay 
	ddp->ClearRelays();
	ddp->PinRelay(ALLPINS, DDP_PMU_CONNECT, DDP_RELAY_CLOSE);
	for (j=0; j<=1; j++)
	{	loop_num_fails=0;
		for (i=0; i<MAX_PINS; i++)
		{	ddp->OnePinRelay (ALLPINS, i+1, DDP_DUT_CONNECT, DDP_RELAY_CLOSE);
			ddp->OnePinRelay (ALLPINS, i+1, DDP_BUS_CONNECT, DDP_RELAY_CLOSE);
			/*
			for (double forceI = 1e-3; 	forceI <=40E-3; forceI += 1e-3)
			{	Fimvpmu (DDP_I_RANGE_40MA, forceI, &measured_volts);
				ohms_dut = fabs(measured_volts/forceI);		
				sprintf (buff, "Force I %f  Measured V %f Ohms %f",
						forceI, measured_volts, ohms_dut);
				TraceMessage (buff, MESSAGE_TYPE_INFO);	
			}
			*/

			Fimvpmu (DDP_I_RANGE_40MA, force_current_value, &measured_volts);
			ohms_dut = fabs(measured_volts/force_current_value);

			sprintf (buff, "Chan %d: %eA sourced over to GND Path Measured %e Volts Path is >= %e Ohms. ",
						i, force_current_value, measured_volts, ohms_dut);
			TraceMessage (buff, MESSAGE_TYPE_INFO);	
			sprintf(strgDUT, "DUT continuity");
			sprintf(strgCHAN, "Chan:%d", 15-i);
			if (bt == ISKATANABACKPLANE)
			{	if (!DLog (AUTONUM, strgDUT, ohms_dut, 0, KatanaMaxDutPathOhms, U_Ohms, strgCHAN)) loop_num_fails++;
			}
			else // it's a poke
				{	if (!DLog (AUTONUM, strgDUT, ohms_dut, 0, PokeeMaxDutPathOhms, U_Ohms, strgCHAN)) loop_num_fails++;
				}
			ddp->OnePinRelay (ALLPINS, i+1, DDP_DUT_CONNECT, DDP_RELAY_OPEN);
			ddp->OnePinRelay (ALLPINS, i+1, DDP_BUS_CONNECT, DDP_RELAY_OPEN);
		}
		if (loop_num_fails >= 1 && j == 1) 
		{	sprintf (buff,	" **** Re-test Failed **** ");
			TraceMessage(buff, MESSAGE_TYPE_ERROR);
			break;
		}
		else
			if (loop_num_fails ==0 && j==1)
			{	sprintf (buff,	" **** Re-test Passed **** ");
				TraceMessage(buff, MESSAGE_TYPE_INFO);
				break;
			}
		if (loop_num_fails >= 15) // if all 16 failed then possibly the operator forgot to close the switch so we give them a chance to correct it
		{	if  (bt == ISKATANABACKPLANE)
			{	sprintf (buff,	"All channels have failed continuity tests. Please inspect the load board switch and make sure that \n"
								"the switch labeled SLOT_%d and DGS_%d is in the ON position.\n"
								"YES - switch was in OFF position, do a re-test. NO - abort this test with failing indication.",
								slot,slot);	/////////////// !!!!!!!!!!! slot needs to be the SLOT passed in during the checker !!!!!!!!!! ////////////////	
				userAnswerBox = tester->PromptBox(buff,PB_YESNO);
				if (userAnswerBox == PBR_YES )
				{ 	sprintf (buff,	" **** Retesting Pin card DUT relay to DUT board continuity ***");
					TraceMessage(buff, MESSAGE_TYPE_WARNING);
					continue; // We only give the user 1 time to correct the switch at the DUT board
				}	
				else 
					if (userAnswerBox == PBR_NO)
					{	sprintf (buff, "DPC Checker Continuity to DUT site ABORTED.");
						TraceMessage(buff, MESSAGE_TYPE_ERROR);
						break;
					}
			}
			else
				break; //It's a POKE and if all channels failed something more than a switch (poke paddle does not have a dipswitch) is wrong
		}
		else
			break;  // 15 or less failures were recorded so we are done
	} // for j 

	////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
	// clean up
	ddp->PinRelayState(ALLPINS, DDP_IDLE);
	ddp->PinRelay(ALLPINS, DDP_PMU_CONNECT, DDP_RELAY_OPEN);
	sba->WriteDutBusRegister(1,0x00);	// Open the GND relay on the DUT Load BOARD
	sprintf(buff, GetFilePath(SVM_LVM_PATTERN_NAME));
	ddp->PatternUnLoad(buff);

	ddp->ForceIdle();
	ddp->ClearFails();
	ddp->ClearAFR(ALLPINS);
	ddp->ClearRelays();
	
	sprintf(buff, GetFilePath(SVM_LVM_PATTERN_NAME));
	ddp->PatternUnLoad (buff);

	if (test_failed) {
		tester->SetFailed();
		sprintf (buff,"...DPC Dut Connect Test in SLOT %d FAILED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
	} // if test_failed
	else {
		sprintf (buff,"...DPC Dut Connect Test in SLOT %d PASSED", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	} // else test_failed

	// create dlog test name, comment, and dlog
		sprintf (test_name_buff, "DPC Dut Connect Test");
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(dlogNumber, test_name_buff, slot_num_buff);

	return !test_failed;
} // DPCDutconnecttest


////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void Fimvpmu (DDP_PMU_I_RANGE irange, double ForcemAmps, double * voltageMeasured)
{	
	double result[16];
	double sumedReadings=0;
	int i;
	ddp->PMUSetMeasureV(ALLPINS, irange, ForcemAmps, FALSE); 
	WaitmSec(50);
	for (i=0; i<30; i++)
	{	ddp->PMUMeasure (ALLPINS, result, FALSE); 
		sumedReadings+= result[0];
		WaitmSec(10);
	}	
	sumedReadings /=30;
	ddp->PMUSetMeasureV(ALLPINS, DDP_I_RANGE_10UA, 0.0, FALSE); 
	*voltageMeasured = sumedReadings;
}

Void FvmIpmu (DDP_PMU_I_RANGE irange, double ForceVoltage, double * Imeasured)
{
	double result[16];
	double sumedReadings=0;
	int i;
	ddp->PMUSetMeasureV(ALLPINS, irange, ForcemAmps, FALSE); 
	
	WaitmSec(50);
	for (i=0; i<30; i++)
	{	ddp->PMUMeasure (ALLPINS, result, FALSE); 
		sumedReadings+= result[0];
		WaitmSec(10);
	}	
	sumedReadings /=30;
	ddp->PMUSetMeasureV(ALLPINS, DDP_I_RANGE_10UA, 0.0, FALSE); 
	*voltageMeasured = sumedReadings;
}









