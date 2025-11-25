
/*************************************************************************\
* (c) Copyright 2015-2015, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

//////////////////////////////////////////////////////////////////////////
//
// Module: fxtmu_check_wrappers.cpp
//
// Purpose: Class definitions for FXTMU checker wrappers
//
//////////////////////////////////////////////////////////////////////////

#include "fxtmu_check_wrappers.h"
#include "tmuck_init.hxx"
#include "include/etic/EVe_TestPins.hxx"
#include "include/etic/EVe_VoltagePs.hxx"
#include "include/etic/EVe_WriteFloat.hxx"
#include "include/gpib.hxx"
#include "include/etic/EVe_VXControl.hxx"
#include "include/hp34401a.hxx"
#include "include/etic/EVe_WriteInt.hxx"
#include "include/etic/EVe_VoltageAdc.hxx"
#include "include/etic/EVe_VoltageCalibrator.hxx"
#include "include/etic/EVe_VoltagePmu.hxx"
#include "include/hp3458a.hxx"
#include "include/etic/BaseEtic.hxx"
#include "include/etic/EVe_TestPinType.hxx"
#include "Fxtmu_period.hxx"
#include "Tmbdfx_Eeprom.hxx"
#include "Tmbdfx_IDTest.hxx"
#include "Tmbdfx_Temp.hxx"
#include "Tmbdfx_DataBus.hxx"
#include "Tmbdfx_Register.hxx"
#include "TmbdTmuClkCheck.hxx"
#include "tmuckImpedanceTest.hxx"
#include "TmbdScopeTriggerMux.hxx"
#include "TmbdScopeStartMux.hxx"
#include "TmbdScopeStopMux.hxx"
#include "TmbdScopeSyncBus.hxx"
#include "TmbdScopePecStartMux.hxx"
#include "TmbdScopePecStopMux.hxx"
#include "TmbdScopePecTriggerMux.hxx"
#include "Fxtmu_idtest.hxx"
#include "Fxtmu_pw_sshot.hxx"
#include "Fxtmu_delay_sshot.hxx"
#include "Fxtmu_multi_tmu.hxx"
#include "Fxtmu_freq.hxx"
#include "Fxtmu_duty.hxx"
#include "support_lib/include/xs/XS_Utilities.h"    // XS_VerifyPinGroup
#include "TmbdPulseWidth.hxx"
#include "TmbdBurstRead.hxx"
#include "TmbdStreamingData.hxx"
#include "TmbdOpenCircuitTest.hxx"
#include "TmbdProtectionClamp.hxx"
#include "TmbdRiseFallTime.hxx"
#include "TmpAutoRetrig.hxx"
#include "TmpHysteresis.hxx"
#include "TmpEventSkip.hxx"
#include "Tmbdfx_SyncBus.hxx"
#include "TmbdGlobalClk.hxx"
#include "TmbdScopeControl.hxx"
#include "TmbdConnectivity.hxx"
#include "TmbdTrigConnectivity.hxx"
#include "TmbdFrequency.hxx"
#include "TmbdPeriod.hxx"
#include "TmbdDutyCycle.hxx"
#include "tmuckDutIO.hxx"

// Put Unison header files after legacy Envision header files.  The Envision
// headers do not respect namespaces.
#include "Unison.h"
#include "dev/DcvApiDiagSupport.h"
#include <stdarg.h>
#include "dev/PinGroupFilter.h"
#include "PinSort.h"
#include "genericDlog.h"
#include "EVm_TMU.h"
#include "diagLoaders.hxx"  //for clearPatternTimingfileNames

using namespace LTXC;
using namespace DCVAPI;

//------------------------------------------------------------------------
// Support functions/variables
//------------------------------------------------------------------------
namespace {

}


LTXC::DCVAPI::DiagStatus FxtmuCheckSetup::Execute(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.

	std::unique_ptr<tmuck_init> inst(new tmuck_init);
//	tr_system_reset(DCV_SS);  // loads the SETUP register
	clearPatternTimingfileNames();

	inst->EnableLoadboardInit = true;

static int std_cal=0;

if (std_cal) {
	// this seems to make all pins pass
	evK_diskload_std_cal(EVk_LEVELS_KEY, 0);
	evK_diskload_std_cal(EVk_TIMING_KEY, 0, "diag_STD");
}
else {
	// This causes FX2 upper pins to fail intermittently
	evK_load_default_cal(EVk_LEVELS_KEY, 0);
	evK_load_default_cal(EVk_TIMING_KEY, 0);
}
	EVm_SetTMUNominalCalFactors();

	tm_rslt result = inst->Execute();

	utl_IPinMLIter piter;
	unsigned int slot;
	for (piter = iPins.Begin() ; !piter.End() ; piter++)
	{
		slot = (*piter).GetBoardSlot();
		if(result == PASS)
			DCV::GenericDlog::DLogPassMessage(slot, 0, 0, "", "");
		else
			DCV::GenericDlog::DLogFailMessage(slot, 0, 0, "", "");
	}

	// The dispatcher and DCVBase class will handle reset, abort, etc.
	// The diag only needs to return pass or fail status.
	if (result == PASS)
		return DCVAPI::DIAGSTATUS_PASS;
	else
		return DCVAPI::DIAGSTATUS_FAIL;
}

LTXC::DCVAPI::DiagStatus Fxtmu_period_chk::Execute(const utl_IPinML& iPins)
{
	// Get task / char parameters
	int baseTestId=0;
	const char *tmpPatFile=0, *tmpTmgFile=0, *tmpDigPins=0;
	char patternFile[1024], timingFile[1024], digitalPins[16384];
	DiagSupportAPI::GetTaskParameter("base_test_id", baseTestId, 0);
	DiagSupportAPI::GetTaskParameter("PatternFile", tmpPatFile, "");
	// Workaround for bug in GetTaskParameter.  Copy contents of buffer before
	// calling GetTaskParameter again.
	strncpy(patternFile, tmpPatFile, sizeof(patternFile));
	DiagSupportAPI::GetTaskParameter("TimingFile",  tmpTmgFile, "");
	strncpy(timingFile, tmpTmgFile, sizeof(timingFile));
	DiagSupportAPI::GetCharParameter("DigitalPins",  tmpDigPins);
	strncpy(digitalPins, tmpDigPins, sizeof(digitalPins));

  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<Fxtmu_period> inst(new Fxtmu_period);

	// This test is part of the Fxtmu digital check sub-group.  The test pins
	// for this test are the associated digital pins, not the TMU pins.  Compose
	// the PinML by aggregating the four basic FX digital groups defined in the
	// diag auto-adapterboard.
#if 0
	PinML fx1PinML("ALL_FX1");
	PinML fx2PinML("ALL_FX2");
	PinML fxhsPinML("ALL_FXHS");
	PinML fxhvPinML("ALL_FXHV");
	PinML testPinML = fx1PinML + fx2PinML + fxhsPinML + fxhvPinML;
#endif
	PinML testPinML(digitalPins);
	utl_IPinML iPinsDigital = UTL_GetInternalPinML(testPinML);

	inst->Fxtmu_period_test = true;
	inst->TestPins = (evc_Pgid)SortUnisonPinsByEnvisionOrder(iPinsDigital);
	// TODO:  XS_VerifyPinGroup is required for virtually every FXTMU and FX
	// digital diag.  Find a common place where it can be called once.
	XS_VerifyPinGroup(inst->TestPins);
	inst->base_test_id = baseTestId;
	inst->PatternFile = patternFile;
	inst->TimingFile = timingFile;
	inst->PreExecMicroFlow = 0;
	inst->PostExecMicroFlow = 0;

	tm_rslt result = inst->Execute();
	
	PinGroupFilter filterByTMU(iPins, 0);
	utl_IPinML singlePinPerTMU(filterByTMU.PinMLGroup());
	PinGroupFilter filterByBoard(iPinsDigital, 0);
	utl_IPinML singlePinPerBoard(filterByBoard.PinMLGroup());
	utl_IPinMLIter piter, tmuiter;
	tm_rslt slotresult, tmuresult;
	tmuresult = PASS;
	unsigned int slot, tmu_slot;
	for (piter = singlePinPerBoard.Begin() ; !piter.End() ; piter++)
	{
		slot = (*piter).GetBoardSlot();
		slotresult = DCV::GenericDlog::getSlotResult(slot);
		if(slotresult == FAIL)
			tmuresult = FAIL;
	}
	for (tmuiter = singlePinPerTMU.Begin() ; !tmuiter.End() ; tmuiter++)
	{
		tmu_slot = (*tmuiter).GetBoardSlot();
		if(tmuresult == PASS)
			DCV::GenericDlog::DLogPassMessage(tmu_slot, 0, 0, "", "");
		else
			DCV::GenericDlog::DLogFailMessage(tmu_slot, 0, 0, "", "");
	}
	// The dispatcher and DCVBase class will handle reset, abort, etc.
	// The diag only needs to return pass or fail status.
	if (result == PASS)
		return DCVAPI::DIAGSTATUS_PASS;
	else
		return DCVAPI::DIAGSTATUS_FAIL;
}

void Fxtmu_period_chk::TaskCleanup(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<Fxtmu_period> inst(new Fxtmu_period);


	inst->Reset();

	return;
}

LTXC::DCVAPI::DiagStatus Tmbdfx_Eeprom_Chk::Execute(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<Tmbdfx_Eeprom> inst(new Tmbdfx_Eeprom);

	// The passed in pin list may contain multiple pins per TMU (e.g. Start, Stop, Trigger).
	// Since the EEPROM test is actually board oriented rather than pin oriented,
	// we need to filter it down to a single pin per board to achieve equivalent results as the enVision based testing.
	PinGroupFilter filterByBoard(iPins, 0);
	utl_IPinML singlePinPerBoard(filterByBoard.PinMLGroup());

	// Set test method member data.
 	inst->Tmbdfx_EEPROM_Test = true;
	inst->Test_pins = singlePinPerBoard.GetPgid();
	DiagSupportAPI::GetCharParameter("Enable_debug", inst->Enable_debug);

	tm_rslt result = inst->Execute();

	// The dispatcher and DCVBase class will handle reset, abort, etc.
	// The diag only needs to return pass or fail status.
	if (result == PASS)
		return DCVAPI::DIAGSTATUS_PASS;
	else
		return DCVAPI::DIAGSTATUS_FAIL;
}

void Tmbdfx_Eeprom_Chk::TaskCleanup(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<Tmbdfx_Eeprom> inst(new Tmbdfx_Eeprom);


	inst->Reset();

	return;
}

LTXC::DCVAPI::DiagStatus TmbdfxBoardIdChk::Execute(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<Tmbdfx_IDTest> inst(new Tmbdfx_IDTest);

	// The passed in pin list may contain multiple pins per TMU (e.g. Start, Stop, Trigger).
	// Since the EEPROM test is actually board oriented rather than pin oriented,
	// we need to filter it down to a single pin per board to achieve equivalent results as the enVision based testing.
	PinGroupFilter filterByBoard(iPins, 0);
	utl_IPinML singlePinPerBoard(filterByBoard.PinMLGroup());

	// Set test method member data.

	inst->Test_pins = singlePinPerBoard.GetPgid();
	DiagSupportAPI::GetCharParameter("Enable_debug", inst->Enable_debug);
	DiagSupportAPI::GetCharParameter("Tmbdfx_Id_Test", inst->Tmbdfx_Id_Test);
	DiagSupportAPI::GetCharParameter("Ovi_Cal_Test", inst->Ovi_Cal_Test);
	tm_rslt result = inst->Execute();

	// The dispatcher and DCVBase class will handle reset, abort, etc.
	// The diag only needs to return pass or fail status.
	if (result == PASS)
		return DCVAPI::DIAGSTATUS_PASS;
	else
		return DCVAPI::DIAGSTATUS_FAIL;
}

void TmbdfxBoardIdChk::TaskCleanup(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<Tmbdfx_IDTest> inst(new Tmbdfx_IDTest);

	inst->Reset();

	return;
}

LTXC::DCVAPI::DiagStatus TmbdfxTemperatureChk::Execute(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<Tmbdfx_Temp> inst(new Tmbdfx_Temp);

	// The passed in pin list may contain multiple pins per TMU (e.g. Start, Stop, Trigger).
	// Since the Temperature test is actually board oriented rather than pin oriented,
	// we need to filter it down to a single pin per board to achieve equivalent results as the enVision based testing.
	PinGroupFilter filterByBoard(iPins, 0);
	utl_IPinML singlePinPerBoard(filterByBoard.PinMLGroup());

	// Set test method member data.

	inst->Tmbdfx_Temp_Test = TRUE;
	inst->Test_pins = singlePinPerBoard.GetPgid();
	DiagSupportAPI::GetCharParameter("Enable_debug", inst->Enable_debug);
	tm_rslt result = inst->Execute();

	// The dispatcher and DCVBase class will handle reset, abort, etc.
	// The diag only needs to return pass or fail status.
	if (result == PASS)
		return DCVAPI::DIAGSTATUS_PASS;
	else
		return DCVAPI::DIAGSTATUS_FAIL;
}

void TmbdfxTemperatureChk::TaskCleanup(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<Tmbdfx_Temp> inst(new Tmbdfx_Temp);

	inst->Reset();

	return;
}

LTXC::DCVAPI::DiagStatus TmbdfxDataBusChk::Execute(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<Tmbdfx_DataBus> inst(new Tmbdfx_DataBus);

	// The passed in pin list may contain multiple pins per TMU (e.g. Start, Stop, Trigger).
	// Since the DataBus test is actually board oriented rather than pin oriented,
	// we need to filter it down to a single pin per board to achieve equivalent results as the enVision based testing.
	PinGroupFilter filterByBoard(iPins, 0);
	utl_IPinML singlePinPerBoard(filterByBoard.PinMLGroup());

	// Set test method member data.

	inst->Test_pins = singlePinPerBoard.GetPgid();
	DiagSupportAPI::GetCharParameter("Enable_debug", inst->Enable_debug);
	DiagSupportAPI::GetCharParameter("Tmbdfx_DataBus_Test", inst->Tmbdfx_DataBus_Test);
	DiagSupportAPI::GetCharParameter("Facfx_DataBus_Test", inst->Facfx_DataBus_Test);
	DiagSupportAPI::GetCharParameter("RefClkfx_DataBus_Test", inst->RefClkfx_DataBus_Test);
	DiagSupportAPI::GetCharParameter("Tmufx_DataBus_Test", inst->Tmufx_DataBus_Test);
	tm_rslt result = inst->Execute();

	// The dispatcher and DCVBase class will handle reset, abort, etc.
	// The diag only needs to return pass or fail status.
	if (result == PASS)
		return DCVAPI::DIAGSTATUS_PASS;
	else
		return DCVAPI::DIAGSTATUS_FAIL;
}

void TmbdfxDataBusChk::TaskCleanup(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<Tmbdfx_DataBus> inst(new Tmbdfx_DataBus);

	inst->Reset();

	return;
}

LTXC::DCVAPI::DiagStatus TmbdfxRegisterChk::Execute(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<Tmbdfx_Register> inst(new Tmbdfx_Register);

	// The passed in pin list may contain multiple pins per TMU (e.g. Start, Stop, Trigger).
	// Since the Register test is actually board oriented rather than pin oriented,
	// we need to filter it down to a single pin per board to achieve equivalent results as the enVision based testing.
	PinGroupFilter filterByBoard(iPins, 0);
	utl_IPinML singlePinPerBoard(filterByBoard.PinMLGroup());

	// Set test method member data.
	inst->Tmbdfx_Register_Test = true;
	inst->Test_pins = singlePinPerBoard.GetPgid();
	DiagSupportAPI::GetCharParameter("Enable_debug", inst->Enable_debug);

	tm_rslt result = inst->Execute();

	// The dispatcher and DCVBase class will handle reset, abort, etc.
	// The diag only needs to return pass or fail status.
	if (result == PASS)
		return DCVAPI::DIAGSTATUS_PASS;
	else
		return DCVAPI::DIAGSTATUS_FAIL;
}

void TmbdfxRegisterChk::TaskCleanup(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<Tmbdfx_Register> inst(new Tmbdfx_Register);

	inst->Reset();

	return;
}

LTXC::DCVAPI::DiagStatus TmbdfxRefClkFreqChk::Execute(const utl_IPinML& iPins)
{
	// Get task / char parameters
	const char *tmpDigPins=0;
	char digitalPins[16384];
	DiagSupportAPI::GetCharParameter("DigitalPins",  tmpDigPins);
	strncpy(digitalPins, tmpDigPins, sizeof(digitalPins));

  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<TmbdTmuClkCheck> inst(new TmbdTmuClkCheck);

	// This test is part of the Fxtmu digital check sub-group.  The test pins
	// for this test are the associated digital pins also.
	PinML testPinML(digitalPins);
	utl_IPinML iPinsDigital = UTL_GetInternalPinML(testPinML);

	// Set test method member data.
	inst->TmbdTmuClkCheck_Test = true;

	inst->Digital_test_pins = (evc_Pgid)SortUnisonPinsByEnvisionOrder(iPinsDigital);
	inst->TMU_test_pins     = iPins.GetPgid();
	// TODO:  XS_VerifyPinGroup is required for virtually every FXTMU and FX
	// digital diag.  Find a common place where it can be called once.
	XS_VerifyPinGroup(inst->Digital_test_pins);

	DiagSupportAPI::GetCharParameter("Enable_debug", inst->Enable_debug);

	tm_rslt result = inst->Execute();

	// The dispatcher and DCVBase class will handle reset, abort, etc.
	// The diag only needs to return pass or fail status.
	if (result == PASS)
		return DCVAPI::DIAGSTATUS_PASS;
	else
		return DCVAPI::DIAGSTATUS_FAIL;
}

void TmbdfxRefClkFreqChk::TaskCleanup(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<TmbdTmuClkCheck> inst(new TmbdTmuClkCheck);

	inst->Reset();

	return;
}

LTXC::DCVAPI::DiagStatus TmuImpedanceTestChk::Execute(const utl_IPinML& iPins)
{
	// Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<tmuckImpedanceTest> inst(new tmuckImpedanceTest);

	// Set test method member data.
	DiagSupportAPI::GetCharParameter("Tmbdfx_DirectPathImpedance_Test",   inst->Tmbdfx_DirectPathImpedance_Test  );
	DiagSupportAPI::GetCharParameter("Tmbdfx_IndirectPathImpedance_Test", inst->Tmbdfx_IndirectPathImpedance_Test);
	DiagSupportAPI::GetCharParameter("Tmbdfx_Buffered25VImpedance_Test",  inst->Tmbdfx_Buffered25VImpedance_Test );
	DiagSupportAPI::GetCharParameter("Tmbdfx_Buffered100VImpedance_Test", inst->Tmbdfx_Buffered100VImpedance_Test);
	DiagSupportAPI::GetCharParameter("Enable_CalpotTests",                inst->Enable_CalpotTests               );
	DiagSupportAPI::GetCharParameter("Enable_debug",                      inst->Enable_debug                     );

	inst->Test_pins = iPins.GetPgid();
	tm_rslt result = inst->Execute();

	// The dispatcher and DCVBase class will handle reset, abort, etc.
	// The diag only needs to return pass or fail status.
	if (result == PASS)
		return DCVAPI::DIAGSTATUS_PASS;
	else
		return DCVAPI::DIAGSTATUS_FAIL;

}

void TmuImpedanceTestChk::TaskCleanup(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<tmuckImpedanceTest> inst(new tmuckImpedanceTest);

	inst->Reset();

	return;
}

LTXC::DCVAPI::DiagStatus TmbdfxScopeStartMuxChk::Execute(const utl_IPinML& iPins)
{
	// Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<TmbdScopeStartMux> inst(new TmbdScopeStartMux);

	// Set test method member data.
	DiagSupportAPI::GetCharParameter("Enable_debug", inst->Enable_debug);
	inst->Tmbd_ScopeStartMux_Test = TRUE;

	inst->Test_pins = iPins.GetPgid();
	tm_rslt result = inst->Execute();

	// The dispatcher and DCVBase class will handle reset, abort, etc.
	// The diag only needs to return pass or fail status.
	if (result == PASS)
		return DCVAPI::DIAGSTATUS_PASS;
	else
		return DCVAPI::DIAGSTATUS_FAIL;

}

void TmbdfxScopeStartMuxChk::TaskCleanup(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<TmbdScopeStartMux> inst(new TmbdScopeStartMux);

	inst->Reset();

	return;
}

LTXC::DCVAPI::DiagStatus TmbdfxScopeStopMuxChk::Execute(const utl_IPinML& iPins)
{
	// Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<TmbdScopeStopMux> inst(new TmbdScopeStopMux);

	// Set test method member data.
	DiagSupportAPI::GetCharParameter("Enable_debug", inst->Enable_debug);
	inst->Tmbd_ScopeStopMux_Test = TRUE;

	inst->Test_pins = iPins.GetPgid();
	tm_rslt result = inst->Execute();

	// The dispatcher and DCVBase class will handle reset, abort, etc.
	// The diag only needs to return pass or fail status.
	if (result == PASS)
		return DCVAPI::DIAGSTATUS_PASS;
	else
		return DCVAPI::DIAGSTATUS_FAIL;

}

void TmbdfxScopeStopMuxChk::TaskCleanup(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<TmbdScopeStopMux> inst(new TmbdScopeStopMux);

	inst->Reset();

	return;
}

LTXC::DCVAPI::DiagStatus TmbdfxScopeSyncBusChk::Execute(const utl_IPinML& iPins)
{
	// Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<TmbdScopeSyncBus> inst(new TmbdScopeSyncBus);

	// Set test method member data.
	DiagSupportAPI::GetCharParameter("Enable_debug", inst->Enable_debug                                      );
	DiagSupportAPI::GetCharParameter("Subtest_33MHz_Internal_FPGA_Clk", inst->Subtest_33MHz_Internal_FPGA_Clk);
	DiagSupportAPI::GetCharParameter("Subtest_Sync_Bus_Clk", inst->Subtest_Sync_Bus_Clk                      );
	DiagSupportAPI::GetCharParameter("Subtest_Trigger_Bus_Clk", inst->Subtest_Trigger_Bus_Clk                );
	DiagSupportAPI::GetCharParameter("Subtest_33MHz_Sync_Trigger", inst->Subtest_33MHz_Sync_Trigger          );
	inst->Tmbd_ScopeSyncBus_Test = TRUE;

	inst->Test_pins = iPins.GetPgid();
	tm_rslt result = inst->Execute();

	// The dispatcher and DCVBase class will handle reset, abort, etc.
	// The diag only needs to return pass or fail status.
	if (result == PASS)
		return DCVAPI::DIAGSTATUS_PASS;
	else
		return DCVAPI::DIAGSTATUS_FAIL;

}

void TmbdfxScopeSyncBusChk::TaskCleanup(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<TmbdScopeSyncBus> inst(new TmbdScopeSyncBus);

	inst->Reset();

	return;
}

LTXC::DCVAPI::DiagStatus TmbdfxScopeTriggerMuxChk::Execute(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<TmbdScopeTriggerMux> inst(new TmbdScopeTriggerMux);

	// The passed in pin list may contain multiple pins per TMU (e.g. Start, Stop, Trigger).
	// Since the Temperature test is actually board oriented rather than pin oriented,
	// we need to filter it down to a single pin per board to achieve equivalent results as the enVision based testing.
	PinGroupFilter filterByBoard(iPins, 0);
	utl_IPinML singlePinPerBoard(filterByBoard.PinMLGroup());

	// Set test method member data.

	inst->Test_pins = singlePinPerBoard.GetPgid();
	DiagSupportAPI::GetCharParameter("Enable_debug", inst->Enable_debug);
	tm_rslt result = inst->Execute();

	// The dispatcher and DCVBase class will handle reset, abort, etc.
	// The diag only needs to return pass or fail status.
	if (result == PASS)
		return DCVAPI::DIAGSTATUS_PASS;
	else
		return DCVAPI::DIAGSTATUS_FAIL;
}

void TmbdfxScopeTriggerMuxChk::TaskCleanup(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<TmbdScopeTriggerMux> inst(new TmbdScopeTriggerMux);

	inst->Reset();

	return;
}

LTXC::DCVAPI::DiagStatus TmbdfxScopePecStartMuxChk::Execute(const utl_IPinML& iPins)
{
	// Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<TmbdScopePecStartMux> inst(new TmbdScopePecStartMux);

	// Set test method member data.
	DiagSupportAPI::GetCharParameter("Enable_debug", inst->Enable_debug);
	inst->Tmbd_PecStartMux_Test = TRUE;

	inst->Test_pins = iPins.GetPgid();
	tm_rslt result = inst->Execute();

	// The dispatcher and DCVBase class will handle reset, abort, etc.
	// The diag only needs to return pass or fail status.
	if (result == PASS)
		return DCVAPI::DIAGSTATUS_PASS;
	else
		return DCVAPI::DIAGSTATUS_FAIL;

}

void TmbdfxScopePecStartMuxChk::TaskCleanup(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<TmbdScopePecStartMux> inst(new TmbdScopePecStartMux);

	inst->Reset();

	return;
}

LTXC::DCVAPI::DiagStatus TmbdfxScopePecStopMuxChk::Execute(const utl_IPinML& iPins)
{
	// Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<TmbdScopePecStopMux> inst(new TmbdScopePecStopMux);

	// Set test method member data.
	DiagSupportAPI::GetCharParameter("Enable_debug", inst->Enable_debug);
	inst->Tmbd_PecStopMux_Test = TRUE;

	inst->Test_pins = iPins.GetPgid();
	tm_rslt result = inst->Execute();

	// The dispatcher and DCVBase class will handle reset, abort, etc.
	// The diag only needs to return pass or fail status.
	if (result == PASS)
		return DCVAPI::DIAGSTATUS_PASS;
	else
		return DCVAPI::DIAGSTATUS_FAIL;

}

void TmbdfxScopePecStopMuxChk::TaskCleanup(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<TmbdScopePecStopMux> inst(new TmbdScopePecStopMux);

	inst->Reset();

	return;
}

LTXC::DCVAPI::DiagStatus TmbdfxScopePecTriggerMuxChk::Execute(const utl_IPinML& iPins)
{
	// Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<TmbdScopePecTriggerMux> inst(new TmbdScopePecTriggerMux);

	// Set test method member data.
	DiagSupportAPI::GetCharParameter("Enable_debug", inst->Enable_debug);
	inst->Tmbd_PecTriggerMux_Test = TRUE;

	inst->Test_pins = iPins.GetPgid();
	tm_rslt result = inst->Execute();

	// The dispatcher and DCVBase class will handle reset, abort, etc.
	// The diag only needs to return pass or fail status.
	if (result == PASS)
		return DCVAPI::DIAGSTATUS_PASS;
	else
		return DCVAPI::DIAGSTATUS_FAIL;

}

void TmbdfxScopePecTriggerMuxChk::TaskCleanup(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<TmbdScopePecTriggerMux> inst(new TmbdScopePecTriggerMux);

	inst->Reset();

	return;
}

LTXC::DCVAPI::DiagStatus FxtmuIDchk::Execute(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<Fxtmu_idtest> inst(new Fxtmu_idtest);
	int baseTestId=0;

	PinGroupFilter tmuapins(iPins, 3, 0);
	utl_IPinML singlePinPerBoard(tmuapins.PinMLGroup());
	DiagSupportAPI::GetTaskParameter("base_test_id", baseTestId, 0);
	// Set test method member data.

	inst->Fxtmu_idtest_test = true;

	inst->TestPins = iPins.GetPgid();
	inst->base_test_id = baseTestId;
	inst->PreExecMicroFlow = 0;
	inst->PostExecMicroFlow = 0;
	inst->TmuAPins = singlePinPerBoard.GetPgid();
	tm_rslt result = inst->Execute();

	// The dispatcher and DCVBase class will handle reset, abort, etc.
	// The diag only needs to return pass or fail status.
	if (result == PASS)
		return DCVAPI::DIAGSTATUS_PASS;
	else
		return DCVAPI::DIAGSTATUS_FAIL;
}

void FxtmuIDchk::TaskCleanup(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<Fxtmu_idtest> inst(new Fxtmu_idtest);

	inst->Reset();

	return;
}

LTXC::DCVAPI::DiagStatus FxtmuPulseWidthChk::Execute(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<Fxtmu_pw_sshot> inst(new Fxtmu_pw_sshot);
	int baseTestId=0;
	const char *tmpPatFile=0, *tmpTmgFile=0, *tmpDigPins=0;
	char patternFile[1024], timingFile[1024], digitalPins[16384];
	DiagSupportAPI::GetCharParameter("DigitalPins",  tmpDigPins);
	strncpy(digitalPins, tmpDigPins, sizeof(digitalPins));
	DiagSupportAPI::GetTaskParameter("base_test_id", baseTestId, 0);
	DiagSupportAPI::GetTaskParameter("PatternFile", tmpPatFile, "");

	strncpy(patternFile, tmpPatFile, sizeof(patternFile));
	DiagSupportAPI::GetTaskParameter("TimingFile",  tmpTmgFile, "");
	strncpy(timingFile, tmpTmgFile, sizeof(timingFile));

	PinML testPinML(digitalPins);
	utl_IPinML iPinsDigital = UTL_GetInternalPinML(testPinML);

	// Set test method member data.

	inst->Fxtmu_pw_sshot_test = true;
	inst->TestPins = (evc_Pgid)SortUnisonPinsByEnvisionOrder(iPinsDigital);
	XS_VerifyPinGroup(inst->TestPins);
	inst->PatternFile = patternFile;
	inst->TimingFile = timingFile;
	inst->base_test_id = baseTestId;
	inst->PreExecMicroFlow = 0;
	inst->PostExecMicroFlow = 0;
	tm_rslt result = inst->Execute();
	
	PinGroupFilter filterByTMU(iPins, 0);
	utl_IPinML singlePinPerTMU(filterByTMU.PinMLGroup());
	PinGroupFilter filterByBoard(iPinsDigital, 0);
	utl_IPinML singlePinPerBoard(filterByBoard.PinMLGroup());
	utl_IPinMLIter piter, tmuiter;
	tm_rslt slotresult, tmuresult;
	tmuresult = PASS;
	unsigned int slot, tmu_slot;
	for (piter = singlePinPerBoard.Begin() ; !piter.End() ; piter++)
	{
		slot = (*piter).GetBoardSlot();
		slotresult = DCV::GenericDlog::getSlotResult(slot);
		if(slotresult == FAIL)
			tmuresult = FAIL;
	}
	for (tmuiter = singlePinPerTMU.Begin() ; !tmuiter.End() ; tmuiter++)
	{
		tmu_slot = (*tmuiter).GetBoardSlot();
		if(tmuresult == PASS)
			DCV::GenericDlog::DLogPassMessage(tmu_slot, 0, 0, "", "");
		else
			DCV::GenericDlog::DLogFailMessage(tmu_slot, 0, 0, "", "");
	}
	// The dispatcher and DCVBase class will handle reset, abort, etc.
	// The diag only needs to return pass or fail status.
	if (result == PASS)
		return DCVAPI::DIAGSTATUS_PASS;
	else
		return DCVAPI::DIAGSTATUS_FAIL;
}

void FxtmuPulseWidthChk::TaskCleanup(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<Fxtmu_pw_sshot> inst(new Fxtmu_pw_sshot);

	inst->Reset();

	return;
}

LTXC::DCVAPI::DiagStatus FxtmuDelaySshotChk::Execute(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<Fxtmu_delay_sshot> inst(new Fxtmu_delay_sshot);
	int baseTestId=0;
	const char *tmpPatFile=0, *tmpTmgFile=0, *tmpDigPins=0;
	char patternFile[1024], timingFile[1024], digitalPins[16384];
	DiagSupportAPI::GetCharParameter("DigitalPins",  tmpDigPins);
	strncpy(digitalPins, tmpDigPins, sizeof(digitalPins));
	DiagSupportAPI::GetTaskParameter("base_test_id", baseTestId, 0);
	DiagSupportAPI::GetTaskParameter("PatternFile", tmpPatFile, "");

	strncpy(patternFile, tmpPatFile, sizeof(patternFile));
	DiagSupportAPI::GetTaskParameter("TimingFile",  tmpTmgFile, "");
	strncpy(timingFile, tmpTmgFile, sizeof(timingFile));

	PinML testPinML(digitalPins);
	utl_IPinML iPinsDigital = UTL_GetInternalPinML(testPinML);

	// Set test method member data.

	inst->Fxtmu_delay_sshot_test = true;
	inst->TestPins = (evc_Pgid)SortUnisonPinsByEnvisionOrder(iPinsDigital);
	XS_VerifyPinGroup(inst->TestPins);
	inst->PatternFile = patternFile;
	inst->TimingFile = timingFile;
	inst->base_test_id = baseTestId;
	inst->PreExecMicroFlow = 0;
	inst->PostExecMicroFlow = 0;
	tm_rslt result = inst->Execute();
	
	PinGroupFilter filterByTMU(iPins, 0);
	utl_IPinML singlePinPerTMU(filterByTMU.PinMLGroup());
	PinGroupFilter filterByBoard(iPinsDigital, 0);
	utl_IPinML singlePinPerBoard(filterByBoard.PinMLGroup());
	utl_IPinMLIter piter, tmuiter;
	tm_rslt slotresult, tmuresult;
	tmuresult = PASS;
	unsigned int slot, tmu_slot;
	for (piter = singlePinPerBoard.Begin() ; !piter.End() ; piter++)
	{
		slot = (*piter).GetBoardSlot();
		slotresult = DCV::GenericDlog::getSlotResult(slot);
		if(slotresult == FAIL)
			tmuresult = FAIL;
	}
	for (tmuiter = singlePinPerTMU.Begin() ; !tmuiter.End() ; tmuiter++)
	{
		tmu_slot = (*tmuiter).GetBoardSlot();
		if(tmuresult == PASS)
			DCV::GenericDlog::DLogPassMessage(tmu_slot, 0, 0, "", "");
		else
			DCV::GenericDlog::DLogFailMessage(tmu_slot, 0, 0, "", "");
	}
	// The dispatcher and DCVBase class will handle reset, abort, etc.
	// The diag only needs to return pass or fail status.
	if (result == PASS)
		return DCVAPI::DIAGSTATUS_PASS;
	else
		return DCVAPI::DIAGSTATUS_FAIL;
}

void FxtmuDelaySshotChk::TaskCleanup(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<Fxtmu_delay_sshot> inst(new Fxtmu_delay_sshot);

	inst->Reset();

	return;
}

LTXC::DCVAPI::DiagStatus FxtmuMultiTMUChk::Execute(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<Fxtmu_multi_tmu> inst(new Fxtmu_multi_tmu);
	int baseTestId=0;
	const char *tmpPatFile=0, *tmpTmgFile=0, *tmpDigPins=0;
	char patternFile[1024], timingFile[1024], digitalPins[16384];
	DiagSupportAPI::GetCharParameter("DigitalPins",  tmpDigPins);
	strncpy(digitalPins, tmpDigPins, sizeof(digitalPins));
	DiagSupportAPI::GetTaskParameter("base_test_id", baseTestId, 0);
	DiagSupportAPI::GetTaskParameter("PatternFile", tmpPatFile, "");

	strncpy(patternFile, tmpPatFile, sizeof(patternFile));
	DiagSupportAPI::GetTaskParameter("TimingFile",  tmpTmgFile, "");
	strncpy(timingFile, tmpTmgFile, sizeof(timingFile));

	PinML testPinML(digitalPins);
	utl_IPinML iPinsDigital = UTL_GetInternalPinML(testPinML);
	// Set test method member data.

	inst->Fxtmu_multi_tmu_test = true;
	inst->TestPins = (evc_Pgid)SortUnisonPinsByEnvisionOrder(iPinsDigital);
	XS_VerifyPinGroup(inst->TestPins);
	inst->PatternFile = patternFile;
	inst->TimingFile = timingFile;
	inst->base_test_id = baseTestId;
	inst->PreExecMicroFlow = 0;
	inst->PostExecMicroFlow = 0;
	tm_rslt result = inst->Execute();
	
	PinGroupFilter filterByTMU(iPins, 0);
	utl_IPinML singlePinPerTMU(filterByTMU.PinMLGroup());
	PinGroupFilter filterByBoard(iPinsDigital, 0);
	utl_IPinML singlePinPerBoard(filterByBoard.PinMLGroup());
	utl_IPinMLIter piter, tmuiter;
	tm_rslt slotresult, tmuresult;
	tmuresult = PASS;
	unsigned int slot, tmu_slot;
	for (piter = singlePinPerBoard.Begin() ; !piter.End() ; piter++)
	{
		slot = (*piter).GetBoardSlot();
		slotresult = DCV::GenericDlog::getSlotResult(slot);
		if(slotresult == FAIL)
			tmuresult = FAIL;
	}
	for (tmuiter = singlePinPerTMU.Begin() ; !tmuiter.End() ; tmuiter++)
	{
		tmu_slot = (*tmuiter).GetBoardSlot();
		if(tmuresult == PASS)
			DCV::GenericDlog::DLogPassMessage(tmu_slot, 0, 0, "", "");
		else
			DCV::GenericDlog::DLogFailMessage(tmu_slot, 0, 0, "", "");
	}
	// The dispatcher and DCVBase class will handle reset, abort, etc.
	// The diag only needs to return pass or fail status.
	if (result == PASS)
		return DCVAPI::DIAGSTATUS_PASS;
	else
		return DCVAPI::DIAGSTATUS_FAIL;
}

void FxtmuMultiTMUChk::TaskCleanup(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<Fxtmu_multi_tmu> inst(new Fxtmu_multi_tmu);

	inst->Reset();

	return;
}

LTXC::DCVAPI::DiagStatus FxtmuFrequencyChk::Execute(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<Fxtmu_freq> inst(new Fxtmu_freq);
	int baseTestId=0;
	const char *tmpPatFile=0, *tmpTmgFile=0, *tmpDigPins=0;
	char patternFile[1024], timingFile[1024], digitalPins[16384];
	DiagSupportAPI::GetCharParameter("DigitalPins",  tmpDigPins);
	strncpy(digitalPins, tmpDigPins, sizeof(digitalPins));
	DiagSupportAPI::GetTaskParameter("base_test_id", baseTestId, 0);
	DiagSupportAPI::GetTaskParameter("PatternFile", tmpPatFile, "");

	strncpy(patternFile, tmpPatFile, sizeof(patternFile));
	DiagSupportAPI::GetTaskParameter("TimingFile",  tmpTmgFile, "");
	strncpy(timingFile, tmpTmgFile, sizeof(timingFile));

	PinML testPinML(digitalPins);
	utl_IPinML iPinsDigital = UTL_GetInternalPinML(testPinML);

	// Set test method member data.

	inst->Fxtmu_freq_test = true;
	inst->TestPins = (evc_Pgid)SortUnisonPinsByEnvisionOrder(iPinsDigital);
	XS_VerifyPinGroup(inst->TestPins);
	inst->PatternFile = patternFile;
	inst->TimingFile = timingFile;
	inst->base_test_id = baseTestId;
	inst->PreExecMicroFlow = 0;
	inst->PostExecMicroFlow = 0;
	tm_rslt result = inst->Execute();
	
	PinGroupFilter filterByTMU(iPins, 0);
	utl_IPinML singlePinPerTMU(filterByTMU.PinMLGroup());
	PinGroupFilter filterByBoard(iPinsDigital, 0);
	utl_IPinML singlePinPerBoard(filterByBoard.PinMLGroup());
	utl_IPinMLIter piter, tmuiter;
	tm_rslt slotresult, tmuresult;
	tmuresult = PASS;
	unsigned int slot, tmu_slot;
	for (piter = singlePinPerBoard.Begin() ; !piter.End() ; piter++)
	{
		slot = (*piter).GetBoardSlot();
		slotresult = DCV::GenericDlog::getSlotResult(slot);
		if(slotresult == FAIL)
			tmuresult = FAIL;
	}
	for (tmuiter = singlePinPerTMU.Begin() ; !tmuiter.End() ; tmuiter++)
	{
		tmu_slot = (*tmuiter).GetBoardSlot();
		if(tmuresult == PASS)
			DCV::GenericDlog::DLogPassMessage(tmu_slot, 0, 0, "", "");
		else
			DCV::GenericDlog::DLogFailMessage(tmu_slot, 0, 0, "", "");
	}
	// The dispatcher and DCVBase class will handle reset, abort, etc.
	// The diag only needs to return pass or fail status.
	if (result == PASS)
		return DCVAPI::DIAGSTATUS_PASS;
	else
		return DCVAPI::DIAGSTATUS_FAIL;
}

void FxtmuFrequencyChk::TaskCleanup(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<Fxtmu_freq> inst(new Fxtmu_freq);

	inst->Reset();

	return;
}

LTXC::DCVAPI::DiagStatus FxtmuDutyCycleChk::Execute(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<Fxtmu_duty> inst(new Fxtmu_duty);
	int baseTestId=0;
	const char *tmpPatFile=0, *tmpTmgFile=0, *tmpDigPins=0;
	char patternFile[1024], timingFile[1024], digitalPins[16384];
	DiagSupportAPI::GetCharParameter("DigitalPins",  tmpDigPins);
	strncpy(digitalPins, tmpDigPins, sizeof(digitalPins));
	DiagSupportAPI::GetTaskParameter("base_test_id", baseTestId, 0);
	DiagSupportAPI::GetTaskParameter("PatternFile", tmpPatFile, "");

	strncpy(patternFile, tmpPatFile, sizeof(patternFile));
	DiagSupportAPI::GetTaskParameter("TimingFile",  tmpTmgFile, "");
	strncpy(timingFile, tmpTmgFile, sizeof(timingFile));

	PinML testPinML(digitalPins);
	utl_IPinML iPinsDigital = UTL_GetInternalPinML(testPinML);

	// Set test method member data.

	inst->Fxtmu_duty_test = true;
	inst->TestPins = (evc_Pgid)SortUnisonPinsByEnvisionOrder(iPinsDigital);
	XS_VerifyPinGroup(inst->TestPins);
	inst->PatternFile = patternFile;
	inst->TimingFile = timingFile;
	inst->base_test_id = baseTestId;
	inst->PreExecMicroFlow = 0;
	inst->PostExecMicroFlow = 0;
	tm_rslt result = inst->Execute();
	
	PinGroupFilter filterByTMU(iPins, 0);
	utl_IPinML singlePinPerTMU(filterByTMU.PinMLGroup());
	PinGroupFilter filterByBoard(iPinsDigital, 0);
	utl_IPinML singlePinPerBoard(filterByBoard.PinMLGroup());
	utl_IPinMLIter piter, tmuiter;
	tm_rslt slotresult, tmuresult;
	tmuresult = PASS;
	unsigned int slot, tmu_slot;
	for (piter = singlePinPerBoard.Begin() ; !piter.End() ; piter++)
	{
		slot = (*piter).GetBoardSlot();
		slotresult = DCV::GenericDlog::getSlotResult(slot);
		if(slotresult == FAIL)
			tmuresult = FAIL;
	}
	for (tmuiter = singlePinPerTMU.Begin() ; !tmuiter.End() ; tmuiter++)
	{
		tmu_slot = (*tmuiter).GetBoardSlot();
		if(tmuresult == PASS)
			DCV::GenericDlog::DLogPassMessage(tmu_slot, 0, 0, "", "");
		else
			DCV::GenericDlog::DLogFailMessage(tmu_slot, 0, 0, "", "");
	}
	// The dispatcher and DCVBase class will handle reset, abort, etc.
	// The diag only needs to return pass or fail status.
	if (result == PASS)
		return DCVAPI::DIAGSTATUS_PASS;
	else
		return DCVAPI::DIAGSTATUS_FAIL;
}

void FxtmuDutyCycleChk::TaskCleanup(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<Fxtmu_duty> inst(new Fxtmu_duty);

	inst->Reset();

	return;
}

LTXC::DCVAPI::DiagStatus TmbdRiseFallTimeChk::Execute(const utl_IPinML& iPins)
{
	// Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<TmbdRiseFallTime> inst(new TmbdRiseFallTime);

	// Set test method member data.
	DiagSupportAPI::GetCharParameter("Tmbdfx_DirectPathRiseTime_Test",     inst->Tmbdfx_DirectPathRiseTime_Test  );
	DiagSupportAPI::GetCharParameter("Tmbdfx_DirectPathFallTime_Test",     inst->Tmbdfx_DirectPathFallTime_Test  );
	DiagSupportAPI::GetCharParameter("Tmbdfx_IndirectPathRiseTime_Test",   inst->Tmbdfx_IndirectPathRiseTime_Test);
	DiagSupportAPI::GetCharParameter("Tmbdfx_IndirectPathFallTime_Test",   inst->Tmbdfx_IndirectPathFallTime_Test);
	DiagSupportAPI::GetCharParameter("Enable_debug",                       inst->Enable_debug                );

	inst->Test_pins = iPins.GetPgid();
	tm_rslt result = inst->Execute();

	// The dispatcher and DCVBase class will handle reset, abort, etc.
	// The diag only needs to return pass or fail status.
	if (result == PASS)
		return DCVAPI::DIAGSTATUS_PASS;
	else
		return DCVAPI::DIAGSTATUS_FAIL;

}

void TmbdRiseFallTimeChk::TaskCleanup(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<TmbdRiseFallTime> inst(new TmbdRiseFallTime);

	inst->Reset();

	return;
}

LTXC::DCVAPI::DiagStatus TmbdConnectivityChk::Execute(const utl_IPinML& iPins)
{
	std::unique_ptr<TmbdConnectivity> inst(new TmbdConnectivity);

	// Set test method member data.
	DiagSupportAPI::GetCharParameter("Enable_debug",                           inst->Enable_debug);
	DiagSupportAPI::GetCharParameter("Tmbdfx_DirectPathConnectivity_Test",     inst->Tmbdfx_DirectPathConnectivity_Test);
	DiagSupportAPI::GetCharParameter("Tmbdfx_IndirectPathConnectivity_Test",   inst->Tmbdfx_IndirectPathConnectivity_Test);
	DiagSupportAPI::GetCharParameter("Tmbdfx_Buffered25VConnectivity_Test",    inst->Tmbdfx_Buffered25VConnectivity_Test);
	DiagSupportAPI::GetCharParameter("Tmbdfx_Buffered100VConnectivity_Test",   inst->Tmbdfx_Buffered100VConnectivity_Test);
	DiagSupportAPI::GetCharParameter("Tmbdfx_Buffered25VLowConnectivity_Test", inst->Tmbdfx_Buffered25VLowConnectivity_Test);

	PinGroupFilter tmutrigpins(iPins, 3, 2);
	utl_IPinML trigPins(tmutrigpins.PinMLGroup());

	PinGroupFilter tmuabpins(iPins, trigPins);
	utl_IPinML abPins(tmuabpins.PinMLGroup());

	inst->Test_pins = abPins.GetPgid();
	tm_rslt result = inst->Execute();

	if (result == PASS)
		return DCVAPI::DIAGSTATUS_PASS;
	else
		return DCVAPI::DIAGSTATUS_FAIL;
}

void TmbdConnectivityChk::TaskCleanup(const utl_IPinML& iPins)
{
	std::unique_ptr<TmbdConnectivity> inst(new TmbdConnectivity);

	inst->Reset();

	return;
}

LTXC::DCVAPI::DiagStatus TmbdTrigConnectivityChk::Execute(const utl_IPinML& iPins)
{
	std::unique_ptr<TmbdTrigConnectivity> inst(new TmbdTrigConnectivity);

	// Set test method member data.
	DiagSupportAPI::GetCharParameter("Enable_debug",                               inst->Enable_debug);
	DiagSupportAPI::GetCharParameter("Tmbdfx_TrigDirectPathConnectivity_Test",     inst->Tmbdfx_TrigDirectPathConnectivity_Test);
	DiagSupportAPI::GetCharParameter("Tmbdfx_TrigIndirectPathConnectivity_Test",   inst->Tmbdfx_TrigIndirectPathConnectivity_Test);
	DiagSupportAPI::GetCharParameter("Tmbdfx_TrigBuffered25VConnectivity_Test",    inst->Tmbdfx_TrigBuffered25VConnectivity_Test);
	DiagSupportAPI::GetCharParameter("Tmbdfx_TrigBuffered100VConnectivity_Test",   inst->Tmbdfx_TrigBuffered100VConnectivity_Test);

	PinGroupFilter tmutrigpins(iPins, 3, 2);
	utl_IPinML trigPins(tmutrigpins.PinMLGroup());

	inst->Test_pins = trigPins.GetPgid();
	tm_rslt result = inst->Execute();

	if (result == PASS)
		return DCVAPI::DIAGSTATUS_PASS;
	else
		return DCVAPI::DIAGSTATUS_FAIL;
}

void TmbdTrigConnectivityChk::TaskCleanup(const utl_IPinML& iPins)
{
	std::unique_ptr<TmbdTrigConnectivity> inst(new TmbdTrigConnectivity);

	inst->Reset();

	return;
}

LTXC::DCVAPI::DiagStatus TmbdFrequencyChk::Execute(const utl_IPinML& iPins)
{
	std::unique_ptr<TmbdFrequency> inst(new TmbdFrequency);

	// Set test method member data.
	DiagSupportAPI::GetCharParameter("Enable_debug",                        inst->Enable_debug);
	DiagSupportAPI::GetCharParameter("Tmbdfx_DirectPathFrequency_Test",     inst->Tmbdfx_DirectPathFrequency_Test);
	DiagSupportAPI::GetCharParameter("Tmbdfx_IndirectPathFrequency_Test",   inst->Tmbdfx_IndirectPathFrequency_Test);

	PinGroupFilter tmutrigpins(iPins, 3, 2);
	utl_IPinML trigPins(tmutrigpins.PinMLGroup());

	PinGroupFilter tmuabpins(iPins, trigPins);
	utl_IPinML abPins(tmuabpins.PinMLGroup());

	inst->Test_pins = abPins.GetPgid();
	tm_rslt result = inst->Execute();

	if (result == PASS)
		return DCVAPI::DIAGSTATUS_PASS;
	else
		return DCVAPI::DIAGSTATUS_FAIL;
}

void TmbdFrequencyChk::TaskCleanup(const utl_IPinML& iPins)
{
	std::unique_ptr<TmbdFrequency> inst(new TmbdFrequency);

	inst->Reset();

	return;
}

LTXC::DCVAPI::DiagStatus TmbdPeriodChk::Execute(const utl_IPinML& iPins)
{
	std::unique_ptr<TmbdPeriod> inst(new TmbdPeriod);

	// Set test method member data.
	DiagSupportAPI::GetCharParameter("Enable_debug",                     inst->Enable_debug);
	DiagSupportAPI::GetCharParameter("Tmbdfx_DirectPathPeriod_Test",     inst->Tmbdfx_DirectPathPeriod_Test);
	DiagSupportAPI::GetCharParameter("Tmbdfx_IndirectPathPeriod_Test",   inst->Tmbdfx_IndirectPathPeriod_Test);

	PinGroupFilter tmutrigpins(iPins, 3, 2);
	utl_IPinML trigPins(tmutrigpins.PinMLGroup());

	PinGroupFilter tmuabpins(iPins, trigPins);
	utl_IPinML abPins(tmuabpins.PinMLGroup());

	inst->Test_pins = abPins.GetPgid();
	tm_rslt result = inst->Execute();

	if (result == PASS)
		return DCVAPI::DIAGSTATUS_PASS;
	else
		return DCVAPI::DIAGSTATUS_FAIL;
}

void TmbdPeriodChk::TaskCleanup(const utl_IPinML& iPins)
{
	std::unique_ptr<TmbdPeriod> inst(new TmbdPeriod);

	inst->Reset();

	return;
}

LTXC::DCVAPI::DiagStatus TmbdDutyCycleChk::Execute(const utl_IPinML& iPins)
{
	std::unique_ptr<TmbdDutyCycle> inst(new TmbdDutyCycle);

	// Set test method member data.
	DiagSupportAPI::GetCharParameter("Enable_debug",                        inst->Enable_debug);
	DiagSupportAPI::GetCharParameter("Tmbdfx_DirectPathDutyCycle_Test",     inst->Tmbdfx_DirectPathDutyCycle_Test);
	DiagSupportAPI::GetCharParameter("Tmbdfx_IndirectPathDutyCycle_Test",   inst->Tmbdfx_IndirectPathDutyCycle_Test);

	DiagSupportAPI::GetTaskParameter("Sample_count",   inst->Sample_count, 0);

	PinGroupFilter tmutrigpins(iPins, 3, 2);
	utl_IPinML trigPins(tmutrigpins.PinMLGroup());

	PinGroupFilter tmuabpins(iPins, trigPins);
	utl_IPinML abPins(tmuabpins.PinMLGroup());

	inst->Test_pins = abPins.GetPgid();
	tm_rslt result = inst->Execute();

	if (result == PASS)
		return DCVAPI::DIAGSTATUS_PASS;
	else
		return DCVAPI::DIAGSTATUS_FAIL;
}

void TmbdDutyCycleChk::TaskCleanup(const utl_IPinML& iPins)
{
	std::unique_ptr<TmbdDutyCycle> inst(new TmbdDutyCycle);

	inst->Reset();

	return;
}

LTXC::DCVAPI::DiagStatus TmbdBurstReadChk::Execute(const utl_IPinML& iPins)
{
	std::unique_ptr<TmbdBurstRead> inst(new TmbdBurstRead);

	// Set test method member data.
	DiagSupportAPI::GetCharParameter("Enable_debug",            inst->Enable_debug);
	DiagSupportAPI::GetCharParameter("Enable_RegularRead_Test", inst->Enable_RegularRead_Test);
	DiagSupportAPI::GetCharParameter("Enable_BurstRead_Test",   inst->Enable_BurstRead_Test);
	DiagSupportAPI::GetCharParameter("Enable_Unique_Data_test", inst->Enable_Unique_Data_test);
	DiagSupportAPI::GetCharParameter("Enable_Toggle_Pattern",   inst->Enable_Toggle_Pattern);

	DiagSupportAPI::GetTaskParameter("Memory_Depth",   inst->Memory_Depth, 0);
	DiagSupportAPI::GetTaskParameter("Loop_Cnt",       inst->Loop_Cnt, 0);
	DiagSupportAPI::GetTaskParameter("Pattern_Select", inst->Pattern_Select, 0);
	DiagSupportAPI::GetTaskParameter("FPGA_rev",       inst->FPGA_rev, 0);

	PinGroupFilter filterByBoard(iPins, 0); // separate A pins
	utl_IPinML singlePinPerBoard(filterByBoard.PinMLGroup());
	inst->Test_pins = singlePinPerBoard.GetPgid();
	tm_rslt result = inst->Execute();

	if (result == PASS)
		return DCVAPI::DIAGSTATUS_PASS;
	else
		return DCVAPI::DIAGSTATUS_FAIL;

}

void TmbdBurstReadChk::TaskCleanup(const utl_IPinML& iPins)
{
	std::unique_ptr<TmbdBurstRead> inst(new TmbdBurstRead);

	inst->Reset();

	return;
}

LTXC::DCVAPI::DiagStatus TmbdStreamingDataChk::Execute(const utl_IPinML& iPins)
{
	std::unique_ptr<TmbdStreamingData> inst(new TmbdStreamingData);

	// Set test method member data.
	DiagSupportAPI::GetCharParameter("Enable_debug",                          inst->Enable_debug);
	DiagSupportAPI::GetCharParameter("Tmbdfx_DirectPathStreamingData_Test",   inst->Tmbdfx_DirectPathStreamingData_Test);
	DiagSupportAPI::GetCharParameter("Tmbdfx_IndirectPathStreamingData_Test", inst->Tmbdfx_IndirectPathStreamingData_Test);

	DiagSupportAPI::GetTaskParameter("Event_Count",      inst->Event_Count,      0);
	DiagSupportAPI::GetTaskParameter("Dlog_all_samples", inst->Dlog_all_samples, false);

	inst->Test_pins = iPins.GetPgid();
	tm_rslt result = inst->Execute();

	if (result == PASS)
		return DCVAPI::DIAGSTATUS_PASS;
	else
		return DCVAPI::DIAGSTATUS_FAIL;

}

void TmbdStreamingDataChk::TaskCleanup(const utl_IPinML& iPins)
{
	std::unique_ptr<TmbdStreamingData> inst(new TmbdStreamingData);

	inst->Reset();

	return;
}

LTXC::DCVAPI::DiagStatus TmuPulseWidthTestChk::Execute(const utl_IPinML& iPins)
{
	// Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<TmbdPulseWidth> inst(new TmbdPulseWidth);

	// Set test method member data.
	DiagSupportAPI::GetCharParameter("Tmbdfx_DirectPathPulseWidth_Test",   inst->Tmbdfx_DirectPathPulseWidth_Test  );
	DiagSupportAPI::GetCharParameter("Tmbdfx_IndirectPathPulseWidth_Test", inst->Tmbdfx_IndirectPathPulseWidth_Test);
	DiagSupportAPI::GetCharParameter("Enable_debug",                       inst->Enable_debug                      );

	inst->Test_pins = iPins.GetPgid();
	tm_rslt result = inst->Execute();

	// The dispatcher and DCVBase class will handle reset, abort, etc.
	// The diag only needs to return pass or fail status.
	if (result == PASS)
		return DCVAPI::DIAGSTATUS_PASS;
	else
		return DCVAPI::DIAGSTATUS_FAIL;

}

void TmuPulseWidthTestChk::TaskCleanup(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<TmbdPulseWidth> inst(new TmbdPulseWidth);

	inst->Reset();

	return;
}

LTXC::DCVAPI::DiagStatus TmpHysteresisChk::Execute(const utl_IPinML& iPins)
{
	// Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<TmpHysteresis> inst(new TmpHysteresis);

	// Set test method member data.
	PinGroupFilter tmuapins(iPins, 3, 0);
	utl_IPinML apins(tmuapins.PinMLGroup());
	PinGroupFilter triggerpins(iPins, 3, 2);
	utl_IPinML trigpins(triggerpins.PinMLGroup());
	DiagSupportAPI::GetCharParameter("Enable_debug", inst->Enable_debug);
	inst->Tmp_Hysteresis_Test = true;
	inst->Test_pins = iPins.GetPgid();
	inst->AllPins = iPins.GetPgid();
	inst->TmuAPins = apins.GetPgid();
	inst->TriggerPins = trigpins.GetPgid();
	tm_rslt result = inst->Execute();

	// The dispatcher and DCVBase class will handle reset, abort, etc.
	// The diag only needs to return pass or fail status.
	if (result == PASS)
		return DCVAPI::DIAGSTATUS_PASS;
	else
		return DCVAPI::DIAGSTATUS_FAIL;

}

void TmpHysteresisChk::TaskCleanup(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<TmpHysteresis> inst(new TmpHysteresis);

	inst->Reset();

	return;
}

LTXC::DCVAPI::DiagStatus FxtmuCheckCleanup::Execute(const utl_IPinML& iPins)
{
	utl_IPinMLIter piter;
	unsigned int slot;
	for (piter = iPins.Begin() ; !piter.End() ; piter++)
	{
		slot = (*piter).GetBoardSlot();
		DCV::GenericDlog::DLogPassMessage(slot, 0, 0, "", "");
	}
	return DCVAPI::DIAGSTATUS_PASS;
}

LTXC::DCVAPI::DiagStatus TmbdOpenCircuitTestChk::Execute(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<TmbdOpenCircuitTest> inst(new TmbdOpenCircuitTest);

	// Set test method member data.

	inst->Test_pins = iPins.GetPgid();
	DiagSupportAPI::GetCharParameter("Enable_debug", inst->Enable_debug);
	DiagSupportAPI::GetCharParameter("Tmbdfx_DirectPathOpenCircuit_Test", inst->Tmbdfx_DirectPathOpenCircuit_Test);
	DiagSupportAPI::GetCharParameter("Tmbdfx_IndirectPathOpenCircuit_Test", inst->Tmbdfx_IndirectPathOpenCircuit_Test);
	DiagSupportAPI::GetCharParameter("Tmbdfx_Buffered25VOpenCircuit_Test", inst->Tmbdfx_Buffered25VOpenCircuit_Test);
	DiagSupportAPI::GetCharParameter("Tmbdfx_Buffered100VOpenCircuit_Test", inst->Tmbdfx_Buffered100VOpenCircuit_Test);
	DiagSupportAPI::GetCharParameter("Tmbdfx_Buffered25VOpenCircuitWiper_Test", inst->Tmbdfx_Buffered25VOpenCircuitWiper_Test);
	DiagSupportAPI::GetCharParameter("Tmbdfx_Buffered100VOpenCircuitWiper_Test", inst->Tmbdfx_Buffered100VOpenCircuitWiper_Test);
	tm_rslt result = inst->Execute();

	// The dispatcher and DCVBase class will handle reset, abort, etc.
	// The diag only needs to return pass or fail status.
	if (result == PASS)
		return DCVAPI::DIAGSTATUS_PASS;
	else
		return DCVAPI::DIAGSTATUS_FAIL;
}

void TmbdOpenCircuitTestChk::TaskCleanup(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<TmbdOpenCircuitTest> inst(new TmbdOpenCircuitTest);

	inst->Reset();

	return;
}

LTXC::DCVAPI::DiagStatus TmbdProtectionClampChk::Execute(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<TmbdProtectionClamp> inst(new TmbdProtectionClamp);

	// Set test method member data.

	inst->Test_pins = iPins.GetPgid();
	DiagSupportAPI::GetCharParameter("Enable_debug", inst->Enable_debug);
	DiagSupportAPI::GetCharParameter("Tmbdfx_DirectPathProtection_Test", inst->Tmbdfx_DirectPathProtection_Test);
	DiagSupportAPI::GetCharParameter("Tmbdfx_IndirectPathProtection_Test", inst->Tmbdfx_IndirectPathProtection_Test);
	tm_rslt result = inst->Execute();

	// The dispatcher and DCVBase class will handle reset, abort, etc.
	// The diag only needs to return pass or fail status.
	if (result == PASS)
		return DCVAPI::DIAGSTATUS_PASS;
	else
		return DCVAPI::DIAGSTATUS_FAIL;
}

void TmbdProtectionClampChk::TaskCleanup(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<TmbdProtectionClamp> inst(new TmbdProtectionClamp);

	inst->Reset();

	return;
}

LTXC::DCVAPI::DiagStatus TmpAutoRetrigChk::Execute(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<TmpAutoRetrig> inst(new TmpAutoRetrig);

	// Set test method member data.
	PinGroupFilter filterByBoard1(iPins, 3, 2); // separate Trig pins
	utl_IPinML TrigerPinsPerBoard(filterByBoard1.PinMLGroup());
	PinGroupFilter filterByBoard2(iPins, TrigerPinsPerBoard); // remove Trig pins
	utl_IPinML SignalPinsPerBoard(filterByBoard2.PinMLGroup());

	inst->Tmp_AutoRetrigger_Test = true;
	inst->Test_pins = SignalPinsPerBoard.GetPgid();
	DiagSupportAPI::GetCharParameter("Enable_debug", inst->Enable_debug);
	tm_rslt result = inst->Execute();

	// The dispatcher and DCVBase class will handle reset, abort, etc.
	// The diag only needs to return pass or fail status.
	if (result == PASS)
		return DCVAPI::DIAGSTATUS_PASS;
	else
		return DCVAPI::DIAGSTATUS_FAIL;
}

void TmpAutoRetrigChk::TaskCleanup(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<TmpAutoRetrig> inst(new TmpAutoRetrig);

	inst->Reset();

	return;
}

LTXC::DCVAPI::DiagStatus TmpEventSkipChk::Execute(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<TmpEventSkip> inst(new TmpEventSkip);

	// Set test method member data.
	PinGroupFilter filterByBoard1(iPins, 3, 2); // separate Trig pins
	utl_IPinML TrigerPinsPerBoard(filterByBoard1.PinMLGroup());
	PinGroupFilter filterByBoard2(iPins, TrigerPinsPerBoard); // remove Trig pins
	utl_IPinML SignalPinsPerBoard(filterByBoard2.PinMLGroup());

	inst->Tmp_EventSkip_Test = true;
	inst->Test_pins = SignalPinsPerBoard.GetPgid();
	DiagSupportAPI::GetCharParameter("Enable_debug", inst->Enable_debug);
	tm_rslt result = inst->Execute();

	// The dispatcher and DCVBase class will handle reset, abort, etc.
	// The diag only needs to return pass or fail status.
	if (result == PASS)
		return DCVAPI::DIAGSTATUS_PASS;
	else
		return DCVAPI::DIAGSTATUS_FAIL;
}

void TmpEventSkipChk::TaskCleanup(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<TmpEventSkip> inst(new TmpEventSkip);

	inst->Reset();

	return;
}

LTXC::DCVAPI::DiagStatus Tmbdfx_SyncBusChk::Execute(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<Tmbdfx_SyncBus> inst(new Tmbdfx_SyncBus);

	// Set test method member data.
	inst->Tmbdfx_SyncBus_Test = true;
	inst->Test_pins = iPins.GetPgid();
	DiagSupportAPI::GetCharParameter("Enable_debug", inst->Enable_debug);
	tm_rslt result = inst->Execute();

	// The dispatcher and DCVBase class will handle reset, abort, etc.
	// The diag only needs to return pass or fail status.
	if (result == PASS)
		return DCVAPI::DIAGSTATUS_PASS;
	else
		return DCVAPI::DIAGSTATUS_FAIL;
}

void Tmbdfx_SyncBusChk::TaskCleanup(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<Tmbdfx_SyncBus> inst(new Tmbdfx_SyncBus);

	inst->Reset();

	return;
}

LTXC::DCVAPI::DiagStatus TmbdGlobalClkChk::Execute(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<TmbdGlobalClk> inst(new TmbdGlobalClk);

	// Set test method member data.
	inst->Tmbd_GlobalClk_Test = true;
	inst->Test_pins = iPins.GetPgid();
	DiagSupportAPI::GetCharParameter("Enable_debug", inst->Enable_debug);
	tm_rslt result = inst->Execute();

	// The dispatcher and DCVBase class will handle reset, abort, etc.
	// The diag only needs to return pass or fail status.
	if (result == PASS)
		return DCVAPI::DIAGSTATUS_PASS;
	else
		return DCVAPI::DIAGSTATUS_FAIL;
}

void TmbdGlobalClkChk::TaskCleanup(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<TmbdGlobalClk> inst(new TmbdGlobalClk);

	inst->Reset();

	return;
}

LTXC::DCVAPI::DiagStatus TmbdScopeControlChk::Execute(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<TmbdScopeControl> inst(new TmbdScopeControl);

	// Set test method member data.
	inst->Tmbd_ScopeControl_Test = true;
	inst->Test_pins = iPins.GetPgid();
	DiagSupportAPI::GetCharParameter("Enable_debug", inst->Enable_debug);
	tm_rslt result = inst->Execute();

	// The dispatcher and DCVBase class will handle reset, abort, etc.
	// The diag only needs to return pass or fail status.
	if (result == PASS)
		return DCVAPI::DIAGSTATUS_PASS;
	else
		return DCVAPI::DIAGSTATUS_FAIL;
}

void TmbdScopeControlChk::TaskCleanup(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<TmbdScopeControl> inst(new TmbdScopeControl);

	inst->Reset();

	return;
}

LTXC::DCVAPI::DiagStatus FxtmbdDutIOChk::Execute(const utl_IPinML& iPins)
{
	// Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<tmuckDutIO> inst(new tmuckDutIO);

	PinML TestPins("");
	utl_IPinMLIter pinIter;
	unsigned int slots_list[4];
	unsigned int slot, num_slot(0);
	bool new_slot;

	memset(slots_list, 0, sizeof(slots_list));
	for (pinIter = iPins.Begin(); !pinIter.End(); pinIter++)
	{
		slot = (*pinIter).GetBoardSlot();
		new_slot = true;
		for (int i = num_slot - 1; i >= 0; i--)
			if (slot == slots_list[i])
			{
				new_slot = false;
				break;
			}
		if (new_slot && slot != 0 && num_slot < 4)
		{
			slots_list[num_slot++] = slot;
			EV_Pgid pgid((*pinIter).GetPgid());
			const PinML pinml = UTL_GetPinMLFromPgid(pgid);
			TestPins += pinml;
		}
	}

	// Set test method member data.
	DiagSupportAPI::GetCharParameter("Enable_Chicklet_ID_Test",          inst->Enable_Chicklet_ID_Test);
	DiagSupportAPI::GetCharParameter("Enable_Chicklet_CalCircuit_Test",  inst->Enable_Chicklet_CalCircuit_Test);
	DiagSupportAPI::GetCharParameter("Enable_DutIO_Interconnect_Test",   inst->Enable_DutIO_Interconnect_Test);
	DiagSupportAPI::GetCharParameter("Enable_CBIT_Test",                 inst->Enable_CBIT_Test);
	DiagSupportAPI::GetCharParameter("Enable_ScopeSync_Test",   		 inst->Enable_ScopeSync_Test);
	utl_IPinML first_pins(UTL_GetInternalPinML(TestPins));
	inst->Test_pins = first_pins.GetPgid();
	tm_rslt result = inst->Execute();

	// The dispatcher and DCVBase class will handle reset, abort, etc.
	// The diag only needs to return pass or fail status.
	if (result == PASS)
		return DCVAPI::DIAGSTATUS_PASS;
	else
		return DCVAPI::DIAGSTATUS_FAIL;

}

void FxtmbdDutIOChk::TaskCleanup(const utl_IPinML& iPins)
{
  // Create test method instance, using "leak-proof" memory allocator.
	std::unique_ptr<tmuckDutIO> inst(new tmuckDutIO);
	inst->Reset();
	return;
}
