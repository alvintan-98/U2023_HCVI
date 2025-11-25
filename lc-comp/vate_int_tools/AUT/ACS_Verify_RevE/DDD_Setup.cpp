//==============================================================================
// DDD_Setup.cpp (User function)
//
//	void DDD_Setup_user_init(test_function& func)
//	void DDD_Setup(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "DDD_Setup.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void DDD_Setup_user_init(test_function& func)
{
	DDD_Setup_params *ours;
	ours = (DDD_Setup_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void DDD_Setup(test_function& func)
{
	// The two lines below must be the first two in the function.
	DDD_Setup_params *ours;
	ours = (DDD_Setup_params *)func.params;

	//---declare variables used
	msBool dut_PassFail(pin.DummyPin);
	msUInt dut_FirstFailedAddr(pin.DummyPin);
	msChar dut_FuncDlogInfo(pin_group.DDD_ALL);

	BOOL dpin_status;
	unsigned long next_availableAddress, Start_Ext_Clk_Pat;

	dut_PassFail = 0;

//---generic dpin setup
	hw.dpin->connect(); //connect all DDD channels

	hw.dpin->set_period(pin_group.DDD_ALL, ours->period); //cycle period

	hw.dpin->set_timing(pin_group.DDD_ALL, (ours->period * 0.1), (ours->period * 0.9)); //TG1 & TG2 timing
	//hw.dpin->set_timing(pin_group.DDD_ALL, (ours->period * 0.5), ((ours->period * 0.5) + 10.0e-9)); //compare timing

	// Setup Digital Levels for ACS Pins
	hw.dpin->set_drive_levels(pin_group.DDD_ALL, ours->DDD_ACS_vih, ours->DDD_ACS_vil); //levels
	hw.dpin->set_vref(pin_group.DDD_ALL, ours->DDD_ACS_vref); //compare level

	// Setup Digital Levels for ProDig Pins
	hw.dpin->set_drive_levels(pin_group.DDD_PRODIG_ALL, ours->DDD_ProDig_vih, ours->DDD_ProDig_vil); //levels
	hw.dpin->set_vref(pin_group.DDD_PRODIG_ALL, ours->DDD_ProDig_vref); //compare level

	hw.DDD->set_pattern_pipeline_delay(alias.DDD_Alias, ours->pipeline); //latency
//---load pattern
//	hw.dpin->load_pattern("Data\\dutFunctionalPattern.txt","dutFunc", 0, next_availableAddress);
	hw.dpin->load_pattern("Data_Files\\ACS_XVI_ExtClkPattern.txt","ExtClk", 0, next_availableAddress);
	Start_Ext_Clk_Pat = next_availableAddress;
	//hw.dpin->load_pattern("Data_Files\\ACS_XVI_ExtClkPattern_Extended.txt","ExtClk_Ext", Start_Ext_Clk_Pat, next_availableAddress);

	UF.Timer.Delay(50e-6); //wait for pattern to load

//---set dut
//	dpin_status = hw.dpin->run_pattern("ExtClk", DPIN_RUN_PATTERN_WAIT_PATTERN_END);
	dpin_status = hw.dpin->run_pattern("ExtClk", DPIN_RUN_PATTERN_LOOP_PATTERN);
	UF.Timer.Delay(50e-6); //wait for pattern to load

//---check for pass/fail
//	dpin_status = hw.dpin->read_pattern_result("ExtClk", dut_PassFail, dut_FirstFailedAddr, dut_FuncDlogInfo);
	hw.dpin->stop_pattern();

	//hw.dpin->load_pattern("Data_Files\\ACS_XVI_ExtClkPattern_Extended.txt","ExtClk_Ext", Start_Ext_Clk_Pat, next_availableAddress);
	//hw.dpin->load_pattern("Data_Files\\ACS_XVI_ExtClkPattern_Extended.txt","ExtClk_Ext", 0, next_availableAddress);
	UF.Timer.Delay(50e-6); //wait for pattern to load

	//dpin_status = hw.dpin->run_pattern("ExtClk_Ext", DPIN_RUN_PATTERN_LOOP_PATTERN);
	//dpin_status = hw.dpin->run_pattern("ExtClk_Ext",Start_Ext_Clk_Pat, next_availableAddress-1, DPIN_RUN_PATTERN_LOOP_PATTERN);
	//dpin_status = hw.dpin->run_pattern("ExtClk_Ext", "Start_Ext", "End_Ext", DPIN_RUN_PATTERN_LOOP_PATTERN);


	//UF.Timer.Delay(50e-6); //wait for pattern to load

//---check for pass/fail
//	dpin_status = hw.dpin->read_pattern_result("ExtClk", dut_PassFail, dut_FirstFailedAddr, dut_FuncDlogInfo);
	//hw.dpin->stop_pattern();
}
