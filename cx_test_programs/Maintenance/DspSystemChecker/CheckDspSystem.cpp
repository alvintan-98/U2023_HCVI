#include "stdafx.h"
#include "TestExecApi.h"
#include "DspSystemChecker.h"
#include "CheckDspSystem.h"
#include "DSP_CoaxRelayTest.h"
#include "DSP_FilterTest.h"
#include "DSP_FreqTest.h"

void ShowTraceMessage ( char *message, TRACE_MESSAGE_TYPE TypeID )
{
	if (((TypeID == MESSAGE_TYPE_INFO) || (TypeID == MESSAGE_TYPE_ERROR) || (TypeID == MESSAGE_TYPE_DEBUG)) && (tester->GetModeVarBool("VerboseMode"))) {
		TraceMessage (message,TypeID,"DIG Checker Test");
//		if (GetModeVar(LOG_FILE_MODE)) {
//			fprintf(Ckr_output,message);
//		    fprintf(Ckr_output,"\r\n");
//			fflush( Ckr_output );
//		}
	}
}


void CheckDspSystem() {

	char	instruct [512];
	char	buff[512],
			test_name_buff[512],
			slot_num_buff[512];
	
	int		digSlot;
	int		awgSlot;

	g_failFlag = false;
	g_dlogTestNum = 100;

	digSlot = tester->GetModeVarInt ("DigitizerSlot");
	awgSlot = tester->GetModeVarInt ("AwgSlot");

	// Identify the start of test
	sprintf (buff,"DSP System Checker Started for DIG/ AWG in SLOTS %d/%d", digSlot, awgSlot);
	ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	sprintf (slot_num_buff, "DIG/ AWG in SLOTS %d/%d", digSlot, awgSlot);
	tester->DLog(0, buff, slot_num_buff);

	
	// If Digitizer/AWG Exist in Mode Variable Defined Slots, Test Boards
	if (dig->IsDig(digSlot) && awg->IsAwg(awgSlot)) {
		sprintf(instruct,"Connect the outputs of the Dual AWG in Slot %d to\n"
		             "the inputs of the Dual Digitizer in Slot %d respectively.", awgSlot, digSlot);

		tester->PromptBox(instruct,PB_OK);


		g_failFlag = DSP_CoaxRelayTest(digSlot, awgSlot);
		g_failFlag &= DSP_FilterTest(digSlot, awgSlot);
		g_failFlag &= DSP_FreqTest(digSlot, awgSlot);
	}
	else  {   // Otherwise, Let User Know, Set Fail Flag
		sprintf(instruct, "ERROR: DIG/ AWG Slot Positions Do Not Match Mode Variable Settings\n  Either Move Boards To Match Settings or Change Mode Variables");
		tester->PromptBox(instruct, PB_OK);
		g_failFlag = true;
	}

	if (g_failFlag) {
		tester->SetFailed();
		sprintf (buff,"DSP System Checker Finished for DIG/ AWG in SLOTS %d/ %d but FAILED", digSlot, awgSlot);
		ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
	}
	else {
		sprintf (buff,"DSP System Checker Finished for DIG/ AWG in SLOTS %d/ %d and PASSED", digSlot, awgSlot);
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
	} // else g_test_failed

	// create dlog test name, comment, and dlog
	sprintf (test_name_buff, "DSP System Checker Test Finished for DIG/ AWG in SLOTS %d/ %d", digSlot, awgSlot);
	tester->DLog(0, test_name_buff, slot_num_buff);

}
