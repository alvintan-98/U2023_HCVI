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
// | Software Module Name  :	CheckDPC.cpp
// |	Called by:				System Software
// |
// | Software Modules Used :	
// |							DPCUser.cpp
// |							DPCIDtest.cpp
// |							DPCIdeepromtest.cpp
// |							DPCRegistertest.cpp
// |							DPCThermtest.cpp
// |							DPCMemorytest.cpp
// |							DPCPMUtest.cpp
// |							DPCPinDrivetest.cpp
// |							DPCPinComptest.cpp
// |							DPCPinLoadtest.cpp
// |							DPCDLLVolttest.cpp
// |							DPCTMUtest.cpp
// |							DPCSynctest.cpp
// |							DPCSvmlvmtest.cpp
// |							DPCFormattest.cpp  
// |							DPCBurstcomptest.cpp
// |							DPCTsettest.cpp
// |							DPCC0test.cpp
// |							DPCSendtest.cpp
// |							DPCReceivetest.cpp
// |							DPCEdgeplacetest.cpp
// |							DPCMultiplextest.cpp
// |							DPCARECtest.cpp
// |							DPCMatchtest.cpp
// |							DPCAtspeedtest.cpp
// |							DPCDrivershapetest.cpp
// |							DPCDutconnecttest.cpp
// |							DPCVernierlinearitytest.cpp
// |							DPCHramChannelFailCounterTest.cpp
// |
// |							CheckDPC.h
// |							DPCChecker.h
// |							DpcExtern.h
// |
// | Hardware Modules Used:		Dynamic Digital Sequencer (956-0194-00),
// |							Dynamic Digital Pin Card  (956-0193-00)
// |
// | Author:		David L. Boudreau
// |
// | Description:	This is the controlling program for the 
// |				Dynamic Digital Pin Card Checker.  
// |
// | ------------------------------------------------------------------------ |
// | Revision History
// | 02-Aug-2001    DL.B	Released
// | 02-Jan-2001	DL.B	Added driver shape test
// | 20-Apr-2002	BC.W	Added HRAM Fail counter Test and register test
// | ------------------------------------------------------------------------ |

#include "MSVSDefs.h"
#include "StdAfx.h"

#include "TestExecApi.h"
#include "DPCChecker.h"
#include "DpcExtern.h"
#include "CheckDPC.h"

bool		g_test_failed = false;
int			gMaxErrors;
double		MCLK_FREQ;




BOOL CheckDPC(int slot)
{
 char		buff[128],
			test_name_buff[128],
			slot_num_buff[32];
 int		driver_status = 0,
			test_status = 1,
			i,
			data_log_number,
			tmu_num_samples;
 CCV_STATE calState = CCV_NOT_RUN;

 const char *	serial_number;
 const char *	part_number;
 const char *	version_number;
 const char *	board_revision;
 StiFlashHeader eeprom;

 static const CHKFUNCTION dpc_check_array[] =		 // Function Name, dlogNumber, Function Pointer
 {
 {"Board_id_test",		 100, DPCIDtest},
 {"Id_eeprom_test",		 200, DPCIdeepromtest},
 {"Register_test",		 300, DPCRegistertest},
 {"Therm_test", 		 400, DPCThermtest},
 {"Memory_test",		 500, DPCMemorytest},
 {"PMU_Test",			 600, DPCPMUtest},
 {"Pin_Drive_test", 	 700, DPCPinDrivetest},
 {"Pin_Comp_test",		 800, DPCPinComptest},
 {"Pin_Load_test",		 900, DPCPinLoadtest},
 {"DLL_Voltage_test",	1000, DPCDLLVolttest},
 {"TMU_Test",			1100, DPCTMUtest},
 {"Sync_Test",			1200, DPCSynctest},
 {"Svm_lvm_test",		1300, DPCSvmlvmtest},
 {"Format_test",		1400, DPCFormattest},  
 {"Burst_comp_test",	1500, DPCBurstcomptest},
 {"Tset_test",			1600, DPCTsettest},
 {"C0_test",			1700, DPCC0test},
 {"Send_test",			1800, DPCSendtest},
 {"Receive_test",		1900, DPCReceivetest},
 {"Edge_place_test",	2000, DPCEdgeplacetest},
 {"Multiplex_test", 	2100, DPCMultiplextest},
 {"AREC_test",			2200, DPCARECtest},
 {"Match_test",			2300, DPCMatchtest},
 {"Atspeed_test",		2400, DPCAtspeedtest},
// {"Driver_shape_test",	2500, DPCDrivershapetest},
 {"Dut_connect_test",	2900, DPCDutconnecttest},
// {"Vernier_linearity",	3000, DPCVernierlinearitytest},
 {"DPCHramChannelFailCounterTest" , 2500, DPCHramChannelFailCounterTest},
	/*
	Tests we need to add
	1) Vernier Linearity
	2) Dut connect relay test

	Checker value additions
	1) Replace cal data use with Ken's API calls
	*/
 0
 }; // End of function array

// DPC Checker Starts HERE

	ddp->Reset();
// need to reinit this global variable for each board
	g_test_failed = false;		
	if (tester->GetModeVarBool (FACTORY_TEST_MODE))
		tester->DLogMode(DLOG_MODE_IMMEDIATE);

	// Identify the start of test
		sprintf (buff,"DPC Checker Test Started for DPC in SLOT %d", slot);
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
		sprintf (slot_num_buff, "DPC in SLOT %d", slot);
		tester->DLog(0, buff, slot_num_buff);

	gMaxErrors = tester->GetModeVarInt (MAX_ERRORS);

	// Identify board part serial number, part number. version, and revision
		if (ddp->ReadEEPromHeader(slot,eeprom) == STISTATUS_ERROR) {
			tester->SetFailed();
			serial_number	= "xxxxxxxx";
			part_number		= "xxx-xxxx";
			version_number	= "xx";
			board_revision	= "xx";
			sprintf (test_name_buff, "DPC Serial #: %s Part #: %s-%s Rev. #: %s ",serial_number, part_number, version_number, board_revision);
			ShowTraceMessage (test_name_buff, MESSAGE_TYPE_ERROR);
		} // if ddp->ReadEEPromHeader
		else {
			serial_number	= eeprom.GetSerialNumber();
			part_number		= eeprom.GetPartNumber();
			version_number	= eeprom.GetBoardVersion();
			board_revision	= eeprom.GetBoardRevision();
			sprintf (test_name_buff, "DPC Serial #: %s Part #: %s-%s Rev. #: %s ",serial_number, part_number, version_number, board_revision);
			ShowTraceMessage (test_name_buff, MESSAGE_TYPE_INFO);
		} // else ddp->ReadEEPromHeader
		tester->DLog(AUTONUM, test_name_buff, slot_num_buff);

	// Identify DPC Checker Revision
		sprintf (buff,"DPC Checker Revision: %s", DPCCHECKERREVISION);
		ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
		tester->DLog(AUTONUM, buff, slot_num_buff);

	// Add mode variables to dlog how test was executed.
		if (tester->GetModeVarBool (FACTORY_TEST_MODE))
			tester->DLog(AUTONUM, "DPC Checker Mode","Factory_Test_Mode = ON");
		else
			tester->DLog(AUTONUM, "DPC Checker Mode","Factory_Test_Mode = OFF");

		MCLK_FREQ = tester->GetModeVarFloat (MASTER_CLOCK_FREQ);
		if ((MCLK_FREQ < MCLCK_FREQ_MIN) || (MCLK_FREQ > MCLCK_FREQ_MAX))
			MCLK_FREQ = DSQ_MCLOCK_FREQ_MAX;
		sprintf (buff, "Master_Clock_Freq = %.2fHz", MCLK_FREQ);
		tester->DLog(AUTONUM, "DPC Checker Mode",buff);

		if (tester->GetModeVarBool (VERBOSE_MODE))
			tester->DLog(AUTONUM, "DPC Checker Mode","Verbose_Mode = TRUE");
		else
			tester->DLog(AUTONUM, "DPC Checker Mode","Verbose_Mode = FALSE");

		sprintf (buff, "Max Number of Errors = %d", gMaxErrors);
		tester->DLog(AUTONUM, "DPC Checker Mode",buff);

		tmu_num_samples = tester->GetModeVarInt (TMU_NUM_SAMPLES);
		sprintf (buff, "TMU_Num_Samples = %d", tmu_num_samples);
		tester->DLog(AUTONUM, "DPC Checker Mode",buff);

		if (tester->GetModeVarBool (STOP_ON_ERROR))
			tester->DLog(AUTONUM, "DPC Checker Mode","Stop_On_Error = TRUE");
		else
			tester->DLog(AUTONUM, "DPC Checker Mode","Stop_On_Error = FALSE");

		if (tester->GetModeVarBool (SKIP_ALL_TESTS))
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_ALL_Tests = TRUE");
		else
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_ALL_Tests = FALSE");

		if (tester->GetModeVarBool (SKIP_BOARD_ID_TEST))
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Board_ID_Test = TRUE");
		else
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Board_ID_Test = FALSE");

		if (tester->GetModeVarBool (SKIP_EEPROM_TEST))
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_EEProm_Test = TRUE");
		else
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_EEProm_Test = FALSE");

		if (tester->GetModeVarBool (SKIP_REG_TEST))
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Reg_Test = TRUE");
		else
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Reg_Test = FALSE");

		if (tester->GetModeVarBool (SKIP_THERMAL_TEST))
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Thermal_Test = TRUE");
		else
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Thermal_Test = FALSE");

		if (tester->GetModeVarBool (SKIP_MEMORY_TEST))
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Memory_Test = TRUE");
		else
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Memory_Test = FALSE");

		if (tester->GetModeVarBool (SKIP_EXTENSIVE_LVM_MEMORY_TEST))
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Extensive_LVM_Memory_Test = TRUE");
		else
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Extensive_LVM_Memory_Test = FALSE");

		if (tester->GetModeVarBool (SKIP_PMU_TEST))
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Pmu_Test = TRUE");
		else
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Pmu_Test = FALSE");

		if (tester->GetModeVarBool (SKIP_PIN_DRIVE_TEST))
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Pin_Drive_Test = TRUE");
		else
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Pin_Drive_Test = FALSE");

		if (tester->GetModeVarBool (SKIP_PIN_COMP_TEST))
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Pin_Comp_Test = TRUE");
		else
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Pin_Comp_Test = FALSE");

		if (tester->GetModeVarBool (SKIP_PIN_LOAD_TEST))
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Pin_Load_Test = TRUE");
		else
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Pin_Load_Test = FALSE");

		if (tester->GetModeVarBool (SKIP_DLL_VOLT_TEST))
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_DLL_Volt_Test = TRUE");
		else
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_DLL_Volt_Test = FALSE");

		if (tester->GetModeVarBool (SKIP_TMU_BUS_TEST))
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Tmu_Bus_Test = TRUE");
		else
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Tmu_Bus_Test = FALSE");

		if (tester->GetModeVarBool (SKIP_SYNC_BUS_TEST))
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Sync_Bus_Test = TRUE");
		else
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Sync_Bus_Test = FALSE");

		if (tester->GetModeVarBool (SKIP_SVM_LVM_TEST))
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Svm_Lvm_Test = TRUE");
		else
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Svm_Lvm_Test = FALSE");

		if (tester->GetModeVarBool (SKIP_FORMAT_TEST))
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Format_Test = TRUE");
		else
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Format_Test = FALSE");

		if (tester->GetModeVarBool (SKIP_BURST_COMP_TEST))
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Burst_Comp_Test = TRUE");
		else
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Burst_Comp_Test = FALSE");

		if (tester->GetModeVarBool (SKIP_TSET_TEST))
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Tset_Test = TRUE");
		else
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Tset_Test = FALSE");

		if (tester->GetModeVarBool (SKIP_C0_TEST))
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_C0_Test = TRUE");
		else
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_C0_Test = FALSE");

		if (tester->GetModeVarBool (SKIP_SEND_MEMORY_TEST))
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Send_Memory_Test = TRUE");
		else
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Send_Memory_Test = FALSE");

		if (tester->GetModeVarBool (SKIP_RECEIVE_MEMORY_TEST))
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Receive_Memory_Test = TRUE");
		else
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Receive_Memory_Test = FALSE");

		if (tester->GetModeVarBool (SKIP_EDGE_PLACE_TEST))
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Edge_Place_Test = TRUE");
		else
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Edge_Place_Test = FALSE");

		if (tester->GetModeVarBool (SKIP_MULTIPLEX_TEST))
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Multiplex_Test = TRUE");
		else
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Multiplex_Test = FALSE");

		if (tester->GetModeVarBool (SKIP_AREC_TEST))
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Arec_Test = TRUE");
		else
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Arec_Test = FALSE");

		if (tester->GetModeVarBool (SKIP_MATCH_TEST))
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Match_Test = TRUE");
		else
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Match_Test = FALSE");

		if (tester->GetModeVarBool (SKIP_ATSPEED_TEST))
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Atspeed_Test = TRUE");
		else
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Atspeed_Test = FALSE");

		if (tester->GetModeVarBool (SKIP_DRIVER_SHAPE_TEST))
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Driver_Shape_Test = TRUE");
		else
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Driver_Shape_Test = FALSE");

		if (tester->GetModeVarBool (SKIP_DUT_CONNECT_TEST))
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Dut_Connect_Test = TRUE");
		else
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Dut_Connect_Test = FALSE");

		if (tester->GetModeVarBool (SKIP_VERNIER_LINEARITY_TEST))
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Vernier_Linearity_Test = TRUE");
		else
			tester->DLog(AUTONUM, "DPC Checker Mode","Skip_Vernier_Linearity_Test = FALSE");

	if (dpc == NULL) {
		ShowTraceMessage ("DPC Checker Test ABORTED, NO DPC FOUND", MESSAGE_TYPE_FATAL);
		// create dlog test name, comment, and dlog
			sprintf (test_name_buff, "DPC Checker Test ABORTED, NO DPC FOUND in SLOT %d", slot);
			sprintf (slot_num_buff, "DPC in SLOT %d", slot);
			tester->DLog(AUTONUM, test_name_buff, slot_num_buff);
		return FALSE;
	} // if dpc

	// assign pin card cage slots to pin card unit numbers and then map pins
		driver_status = ddp->MapPinCard(1, slot);
		if (driver_status) {
			ShowTraceMessage ("DPC MapPinCard FAILED", MESSAGE_TYPE_FATAL);
			// create dlog test name, comment, and dlog
				sprintf (test_name_buff, "DPC Checker MapPinCard FAILED in SLOT %d", slot);
				sprintf (slot_num_buff, "DPC in SLOT %d", slot);
				tester->DLog(0, test_name_buff, slot_num_buff);
			return FALSE;
		} // if driver_status

		// map pins
			for (i = 0; i < 16;i++){
				driver_status = ddp->MapDUTPin (i+1, slot, i+1);
				if(driver_status) {
					ShowTraceMessage ("DPC MapDUTPin FAILED", MESSAGE_TYPE_FATAL);
					// create dlog test name, comment, and dlog
						sprintf (test_name_buff, "DPC Checker MapDUTPin FAILED in SLOT %d", slot);
						sprintf (slot_num_buff, "DPC in SLOT %d", slot);
						tester->DLog(0, test_name_buff, slot_num_buff);
					return FALSE;
				} // if driver_status
			} // for i

	// disable calibration factors for Pin Card
		StiDpcBoard& dpcBoard = (StiDpcBoard&) *dpc->GetBoard(slot);
		if (&dpcBoard) {
			calState = dpcBoard.GetCalibrated();
			dpcBoard.SetCalibrated(CCV_NOT_RUN);
		} // if &dpcBoard

	// "Control Loop"
		ddp->MasterClock (DDP_INTERNAL_CLOCK, MCLK_FREQ);
		i = 0;
		while ( true ) {
			if (dpc_check_array[i].f_name == 0x00000000)
				break;
			if (tester->GetModeVarBool (SKIP_ALL_TESTS)) {
				sprintf (buff,"DPC Checker Test SKIPPED for DPC in SLOT %d", slot);
				ShowTraceMessage (buff, MESSAGE_TYPE_WARNING);
				// create dlog test name, comment, and dlog
					sprintf (test_name_buff, "DPC Checker Test SKIPPED for DPC in SLOT %d", slot);
					sprintf (slot_num_buff, "DPC in SLOT %d", slot);
					tester->DLog(AUTONUM, test_name_buff, slot_num_buff);
				return TEST_ABORTED;
			} // if GetModeVarBool
			else {
				data_log_number = dpc_check_array[i].dlogNumber;
				test_status = (*dpc_check_array[i].func)(slot,data_log_number);
			} // else
			if (test_status == 0) {
				g_test_failed = true;
				if (tester->GetModeVarBool(STOP_ON_ERROR))
					return !g_test_failed;
			} // if test_status
			i++;
		} // while true

		if (g_test_failed == true) {
			tester->SetFailed();
			sprintf (buff ,"FAILED In SLOT %d",slot);
			tester->DLog (AUTONUM, "DPC Checker",buff);
			sprintf (buff,"DPC Checker Test Finished for DPC in SLOT %d but FAILED", slot);
			ShowTraceMessage (buff, MESSAGE_TYPE_ERROR);
		} // if g_test_failed
		else {
			sprintf (buff ,"PASSED In SLOT %d",slot);
			tester->DLog (AUTONUM, "DPC Checker",buff);
			sprintf (buff,"DPC Checker Test Finished for DPC in SLOT %d and PASSED", slot);
			ShowTraceMessage (buff, MESSAGE_TYPE_INFO);
		} // else g_test_failed

	// reset calibration status for Pin Card
		if (&dpcBoard)
			dpcBoard.SetCalibrated(calState);

	// Reset both the sequencer and pin card (power-up state)
		ddp->Reset();
	return !g_test_failed;
} // CheckDPC
