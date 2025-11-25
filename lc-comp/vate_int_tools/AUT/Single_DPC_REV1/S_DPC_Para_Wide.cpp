//==============================================================================
// S_DPC_Para_Wide.cpp (User function)
//
//	void S_DPC_Para_Wide_user_init(test_function& func)
//	void S_DPC_Para_Wide(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "S_DPC_Para_Wide.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void S_DPC_Para_Wide_user_init(test_function& func)
{
	S_DPC_Para_Wide_params *ours;
	ours = (S_DPC_Para_Wide_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void S_DPC_Para_Wide(test_function& func)
{
	// The two lines below must be the first two in the function.
	S_DPC_Para_Wide_params *ours;
	ours = (S_DPC_Para_Wide_params *)func.params;
	//--------------------------------------------------------------------------------------------
	//this function tests a single DPC assigned to multiple site
	//--------------------------------------------------------------------------------------------
	msDouble datalog_val_2(pin_group.Compare_Pins);
	char proj_path[180]	= "";
	char dir_name[20]	= {"Data_Files\\"};
	char dir_pattern[20]= {"Patterns\\"};
	char patt_path[180] = "";
	char patt_name[20]  = "";
	char tset_name[30]	= "T1";
	char patt_list[180] = "";

	UINT32			failure_count, cycles, stop_vect;
	bool			p_flag, use_vector = true;
	msBool			f_flag(pin.DummyPin);
	unsigned int	test_num = 0;
	msUInt			pin_f_count(pin_group.Compare_Pins);
	msDouble		results(pin.DummyPin);
	double			p_time;

	UF.FlowManagement.GetProjectDirectoryLocation(proj_path, 100);
	strcat(proj_path, dir_name); //strcat: concatenate strings
	strcat(patt_path, proj_path);
	strcat(patt_path, dir_pattern);
	strcat(patt_path, ours->pattern_name);

	PATTERN_EXECUTION_STATE_e exec;
	FAIL_MODE_RESPONSE_e fail_mode; 
	HISTORY_MODE_e hist_mode;

	//setup levels, timing, load pattern
	set_levels_tool(ours->levels_file);
	set_timing_tool(ours->timing_file, "One_DPC_Timing", ours->pattern_name, tset_name, load_patt=true);
	hw.ddp->set_pin_control(pin_group.All_Digital_Pins,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_LOW);//preset pins
	p_time = 2*26/1e6; //see pattern run time

	//------------------ setup fail mem ------------
	fail_mode = CONTINUE_ON_FAIL; // HALT_ON_FAIL;
	hw.ddp->unmask_fails(pin_group.Compare_Pins);
	hw.ddp->clear_fails(pin_group.Compare_Pins);
	hw.ddp->set_fail_mode(fail_mode);
	//------------------ setup HRAM ------------
	hist_mode = HISTORY_LOG_ALL_CYCLES;
	HRAM_setup(ours->pattern_name, "parallel_wide", 0, hist_mode, use_vector);

	//------------------ run 1stpattern -----------
	hw.ddp->run_pattern(patt_path,"parallel_wide",exec,p_time);
	UF.Timer.Delay(0.0);

	//--------- get fail various data  ------------
	status = hw.ddp->did_pattern_pass(p_flag);
	status = hw.ddp->get_pattern_fail_count(failure_count);
	status = hw.ddp->did_pattern_fail(f_flag);
	status = hw.ddp->get_pin_fail_count(pin_f_count);
	status = hw.ddp->get_pattern_stop_vector_number(stop_vect);
	status = hw.ddp->get_pattern_cycle_count(cycles);

	smartDatalog(f_flag, POWER_UNIT, ++test_num, pin.DummyPin, DATALOG_AVG);

	// wrap it up ------------
	UF.Site.EnableAllSites();
	status = hw.ddp->halt_pattern();
	hw.ddp->unload_pattern(patt_path);
	hw.ddp->disconnect();
	hw.ddp->disconnect_all(pin_group.All_Digital_Pins);
}
