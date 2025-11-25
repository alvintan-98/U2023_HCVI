//==============================================================================
// DSQ_Init.cpp (User function)
//
//	void DSQ_Init_user_init(test_function& func)
//	void DSQ_Init(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "DSQ_Init.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void DSQ_Init_user_init(test_function& func)
{
	DSQ_Init_params *ours;
	ours = (DSQ_Init_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void DSQ_Init(test_function& func)
{
	// The two lines below must be the first two in the function.
	DSQ_Init_params *ours;
	ours = (DSQ_Init_params *)func.params;

	char			proj_path[180]	= "";
	char			dir_name[20]	= {"Data_Files\\"};
	char			dir_pattern[20]	= {"Patterns\\"};
	char			patt_path[180]	= "";
	char			patt_name[20]	= "";
	char			tset_name[30]	= "Timing_acqm";
	char			patt_list[180]	= "";

	UINT32			failure_count, cycle_count;
	double			p_time;
	bool			AFL=false; //Accumulate Fail Latch (1 bit per DSQ set by any failing pin)
	bool			use_vector = true;
	bool			p_flag = true;
	unsigned int	test_num = 0;
 
	msDouble		datalog_val(pin.DummyPin);
	msDouble		initialize_status(pin.DummyPin);
	msBool			AFR(pin.DummyPin); //Accumulate Fail Register (1 bit register per chan set by a failure)
	msUInt			pin_f_count(pin_group.Compare_Pins);
	msDouble		T_Time(pin.DummyPin);// test time

	//start timer
	tm1 = UF.Timer.GetTimeMarker(0);

	PATTERN_EXECUTION_STATE_e	exec;
	FAIL_MODE_RESPONSE_e		fail_mode; 
	HISTORY_MODE_e				hist_mode;

	UF.FlowManagement.GetProjectDirectoryLocation(proj_path, 100);
	strcat(proj_path, dir_name); //strcat: concatenate strings
	strcat(patt_path, proj_path);
	strcat(patt_path, dir_pattern);
	strcat(patt_path, ours->pattern_name);

	//setup levels, timing, load pattern
	set_levels_tool(ours->levels_file);
	load_patt= true;
	set_timing_tool(ours->timing_file, "Initialize_time", ours->pattern_name, ours->tset_name, load_patt);
	load_patt=false;
	p_time = 16*8*1e-6*4; //pattern run time 

	//------------------ setup fail mem --------
	fail_mode = CONTINUE_ON_FAIL; // HALT_ON_FAIL;
	status = hw.ddp->clear_fails(pin_group.Compare_Pins);
	status = hw.ddp->set_fail_mode(fail_mode);

	//------------------ setup HRAM ------------
	hist_mode = HISTORY_LOG_ALL_CYCLES;
	HRAM_setup(ours->pattern_name, "just_run", 0, hist_mode, use_vector); // 0=offset vector

	//hist_mode = HISTORY_LOG_ALL_VECTORS;
	status = hw.ddp->start_pattern(patt_path, "just_run"); //intentionally fail the pattern
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time);

	status = hw.ddp->did_pattern_pass(AFL);					//check for global failure in the DSQ
	status = hw.ddp->did_pattern_fail(AFR);					//Pin Fail Flag in DPC
	status = hw.ddp->get_pattern_fail_count(failure_count); //max fail count on any pin in DSQ
	status = hw.ddp->get_pin_fail_count(pin_f_count);		//Per Pin Fail Count in DPC
	status = hw.ddp->get_pattern_cycle_count(cycle_count);	//cycle count in DSQ

	//try DSQ Initialize
	status = hw.DSQ->initialize(alias.DDP_DSQ);

	status = hw.ddp->did_pattern_pass(AFL);					//Global Fail Flag 
	status = hw.ddp->did_pattern_fail(AFR);					//Pin Fail Flag in DPC
	status = hw.ddp->get_pattern_fail_count(failure_count); //Passes in VATE7_1 (6-13-11)
	status = hw.ddp->get_pattern_cycle_count(cycle_count);	//Passes in VATE7_1 (6-13-11)
	status = hw.ddp->did_pattern_fail(AFR);
	//site loop!!!!!

	test_num = test_num + 1;
	smartDatalog(AFR,   POWER_UNIT, test_num, pin.DummyPin, DATALOG_AVG);

	initialize_status = 0;
	if (use_vate7_1){
		if(failure_count == 0) 
			initialize_status = 0;//pass
		else
			initialize_status = 1;//fail

		if(cycle_count == 0) 
			initialize_status = 0;//pass
		else
			initialize_status = 1;//fail
	}
	test_num = test_num + 1;
	smartDatalog(initialize_status,   POWER_UNIT, test_num, pin.DummyPin, DATALOG_AVG);

	test_num = test_num+1;
	smartDatalog(initialize_status,   POWER_UNIT, test_num, pin.DummyPin, DATALOG_AVG);

	set_timing_tool(ours->timing_file, "Initialize_time", ours->pattern_name, ours->tset_name, true);//load patt

	//=========================================================
	//stop timer and calc time difference, d1
	//=========================================================
	tm2 = UF.Timer.GetTimeMarker(0);
	d1  = UF.Timer.TimeMarkerDelta(tm1, tm2);

	//log time ... Want only 1 site active to log test time
	START_SERIALIZATION;
		UF.Timer.Delay(0);
		UF.Site.DisableAllSites();
		UF.Site.EnableSite(SiteI);
		break; //only want 1 site active for dlog of test time
	END_SERIALIZATION;

	T_Time.set_value(d1); //elapse time from when tm was started above
	smartDatalog(T_Time, POWER_MILLI, ++test_num, pin.DummyPin);
	UF.Site.EnableAllSites();
}
