//==============================================================================
// Failure_Modes.cpp (User function)
//
//	void Failure_Modes_user_init(test_function& func)
//	void Failure_Modes(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Failure_Modes.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Failure_Modes_user_init(test_function& func)
{
	Failure_Modes_params *ours;
	ours = (Failure_Modes_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Failure_Modes(test_function& func)
{
	// The two lines below must be the first two in the function.
	Failure_Modes_params *ours;
	ours = (Failure_Modes_params *)func.params;

	msDouble		datalog_val(pin.DummyPin),datalog_val_1(pin.DummyPin);
	msDouble		datalog_val_2(pin_group.Compare_Pins);
	msDouble		datalog_clear(pin.DummyPin), datalog_mask(pin.DummyPin),datalog_unmask(pin.DummyPin);
	char			proj_path[180]	= "";
	char			dir_name[20]	= {"Data_Files\\"};
	char			dir_pattern[20]= {"Patterns\\"};
	char			patt_path[180] = "";
	char			patt_name[20]  = "";
	char			tset_name[30]	= "Timing_acqm";
	char			patt_list[180] = "";

	char			time_file[20]	= "DDP_TT.txt";
	char			time_path[180]	= "";               //
	char			test_name[25]	= "Failure_Modes    ";

	UINT32			failure_count, cycles, stop_vect;
	double			p_time;
	bool			p_flag, use_vector = true;
	msBool			f_flag(pin.DummyPin);
	unsigned int	test_num = 0;
	msUInt			pin_f_count(pin_group.Compare_Pins);

	msUInt			first_fail(pin.DummyPin);
	msChar			dlog_data(pin_group.Compare_Pins);
	msUInt			first_cyc_fail(pin.DummyPin),first_loop_count(pin.DummyPin), hram_index(pin.DummyPin);
	msUInt			seq_flags(pin_group.Compare_Pins);
	msDouble		T_Time(pin.DummyPin);// test time

	UF.FlowManagement.GetProjectDirectoryLocation(proj_path, 100);
	strcat(proj_path, dir_name); //strcat: concatenate strings
	strcat(patt_path, proj_path);
	strcat(patt_path, dir_pattern);
	strcat(patt_path, ours->pattern_name);

	//===========
	//start timer
	//===========
	tm1 = UF.Timer.GetTimeMarker(0);
	UF.Timer.Delay(2e-3);

	//setup levels, timing, load pattern
	set_levels_tool(ours->levels_file);

	tm_start = UF.Timer.GetTimeMarker(0); // time 0	datalog_val_2 = 0;
	if (timing_with_api){
	}else{
		load_patt = true;
		set_timing_tool(ours->timing_file, "Time_KJ", ours->pattern_name, tset_name, load_patt);
	}

	tm_stop = UF.Timer.GetTimeMarker(0);
	timval  = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);// measured time

	test_num = test_num+1;
	T_Time.set_value(timval); //elapse time from when tm was started above
	smartDatalog(T_Time, POWER_MILLI, test_num, pin.DummyPin);

	p_time = 50*1e-6; //pattern run time for 32k vectors

	PATTERN_EXECUTION_STATE_e exec;
	FAIL_MODE_RESPONSE_e fail_mode; 
	HISTORY_MODE_e hist_mode;

	//------------------ setup HRAM ------------
	hist_mode = HISTORY_LOG_ALL_CYCLES;
	HRAM_setup(ours->pattern_name, ours->label_name, 0, hist_mode, use_vector); // 0=offset vector

	//-------------------------------------------------
	//------------------ Fail Memory check ---------
	//-------------------------------------------------
	status = hw.ddp->unmask_fails(pin_group.Compare_Pins);
	status = hw.ddp->clear_fails(pin_group.Compare_Pins);

	fail_mode = HALT_ON_FAIL; ; // CONTINUE_ON_FAIL; // //KEEP_ALIVE_ON_FAIL
	status = hw.ddp->set_fail_mode(fail_mode);

	status = hw.ddp->start_pattern(patt_path,ours->label_name); //intentionally cause failures
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time); 
	status = hw.ddp->get_pattern_execution_state(exec);

	//------------------ get fail data ------------
	status = hw.ddp->did_pattern_pass(p_flag);
	status = hw.ddp->get_pattern_fail_count(failure_count);
	status = hw.ddp->did_pattern_fail(f_flag);
	status = hw.ddp->get_pin_fail_count(pin_f_count);
	status = hw.ddp->get_pattern_stop_vector_number(stop_vect);
	status = hw.ddp->get_pattern_cycle_count(cycles); 

	//check detail failures
	status = hw.ddp->read_pattern_result(f_flag,first_fail,dlog_data,first_cyc_fail,first_loop_count,seq_flags,hram_index);
									//	  1			 2		   3		  4				 5				6			7

	// SITE LOOP - DLOG multisite (single element) "msUInt pin_f_count(pin_group.Compare_Pins)"
	unsigned int int_datalog_val;
	datalog_val_2 = 0;
	for (int pin_num=0; pin_num < 8; pin_num++) {
		test_num = test_num + 1;
		START_SERIALIZATION;
			pin_f_count.get_site_pin_sample_value(SiteI,(pin_num+8),0,&int_datalog_val);
			datalog_val_2.set_site_value(SiteI,int_datalog_val);
			smartDatalog(datalog_val_2,	POWER_UNIT, test_num,(pin_num+8),DATALOG_AVG);
		END_SERIALIZATION;
	}
	//-------------------------------------------------
	//------------------ check out clear_fails --------
	//-------------------------------------------------
	bool flag_val = false;
	status = hw.ddp->clear_fails(pin_group.Compare_Pins);
	status = hw.ddp->did_pattern_fail(f_flag);				//DPC AFR ... changes f_flag = 0 (all sites)
	status = hw.ddp->get_pin_fail_count(pin_f_count);

	//check detail failures
	status = hw.ddp->read_pattern_result(f_flag,first_fail,dlog_data,first_cyc_fail,first_loop_count,seq_flags,hram_index);

	smartDatalog(f_flag,   POWER_UNIT, ++test_num, pin.DummyPin, DATALOG_AVG);
	//-------------------------------------------------
	//------------------ check out reset_fails --------
	//-------------------------------------------------
	status = hw.ddp->start_pattern(patt_path,ours->label_name); //intentionally cause failures
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time);
	status = hw.ddp->get_pattern_execution_state(exec);

	status = hw.ddp->did_pattern_pass(p_flag);
	status = hw.ddp->did_pattern_fail(f_flag);

	status = hw.ddp->reset_fails();
	status = hw.ddp->did_pattern_pass(p_flag);				//DSQ AFL ... stays the same .. false
	status = hw.ddp->did_pattern_fail(f_flag);				//DPC AFR ... changes f_flag = 0 (all sites)

	smartDatalog(f_flag,   POWER_UNIT, ++test_num, pin.DummyPin, DATALOG_AVG);
	//-------------------------------------------------
	//------------------ check out mask_fails ---------
	//-------------------------------------------------
	status = hw.ddp->mask_fails(pin_group.Compare_Pins);

	status = hw.ddp->start_pattern(patt_path,ours->label_name);
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time);
	status = hw.ddp->get_pattern_execution_state(exec);

	status = hw.ddp->did_pattern_pass(p_flag);
	status = hw.ddp->did_pattern_fail(f_flag);
	status = hw.ddp->get_pin_fail_count(pin_f_count);

	status = hw.ddp->get_pattern_stop_vector_number(stop_vect);
	status = hw.ddp->get_pattern_cycle_count(cycles);

	smartDatalog(f_flag, POWER_UNIT, ++test_num, pin.DummyPin, DATALOG_AVG);
	//-------------------------------------------------
	//------------------ check out unmask_fails ---------
	//-------------------------------------------------
	status = hw.ddp->unmask_fails(pin_group.Compare_Pins);

	status = hw.ddp->start_pattern(patt_path,ours->label_name); //fail intentionally
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time);
	status = hw.ddp->get_pattern_execution_state(exec);

	status = hw.ddp->did_pattern_pass(p_flag);
	status = hw.ddp->did_pattern_fail(f_flag);

	status = hw.ddp->get_pattern_stop_vector_number(stop_vect);
	status = hw.ddp->get_pattern_cycle_count(cycles); 

	smartDatalog(f_flag, POWER_UNIT, ++test_num, pin.DummyPin, DATALOG_AVG);
	//-------------------------------------------------
	//---------- check out mask_fails on a vector -----
	//-------------------------------------------------
	status = hw.ddp->reset_fails();
	status = hw.ddp->mask_fails(patt_path, ours->label_name, 2, 2); //offset=2 then mask next 2 vector 

	status = hw.ddp->start_pattern(patt_path,ours->label_name); //fail intentionally, mask them
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time);
	status = hw.ddp->get_pattern_execution_state(exec);

	status = hw.ddp->did_pattern_pass(p_flag);					
	status = hw.ddp->did_pattern_fail(f_flag);

	status = hw.ddp->get_pattern_stop_vector_number(stop_vect);
	status = hw.ddp->get_pattern_cycle_count(cycles);

	smartDatalog(f_flag,   POWER_UNIT, ++test_num, pin.DummyPin, DATALOG_AVG);
	//-------------------------------------------------
	//---------- check out unmask_fails on a vector -----
	//-------------------------------------------------
	status = hw.ddp->reset_fails();
	status = hw.ddp->unmask_fails(patt_path, ours->label_name, 2, 2);

	status = hw.ddp->start_pattern(patt_path,ours->label_name); //fail intentionally
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time);
	status = hw.ddp->get_pattern_execution_state(exec);

	status = hw.ddp->did_pattern_pass(p_flag);					
	status = hw.ddp->did_pattern_fail(f_flag);

	status = hw.ddp->get_pattern_stop_vector_number(stop_vect);
	status = hw.ddp->get_pattern_cycle_count(cycles);

	smartDatalog(f_flag,   POWER_UNIT, ++test_num, pin.DummyPin, DATALOG_AVG);	
	//----------------------------------------------------------------------
	UF.Timer.Delay(0.001);
	hw.ddp->set_pin_control(pin_group.Drive_Pins,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_HIGH);
	hw.ddp->set_pin_control(pin_group.Drive_Pins,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_LOW);

	// wrap it up
	UF.Site.EnableAllSites();

	status = hw.ddp->halt_pattern();

	status = hw.ddp->disconnect();
	status = hw.ddp->disconnect_all(pin_group.All_Digital_Pins); //verified with visualISE
	status = hw.ddp->unload_pattern(patt_path);

	//=========================================================
	//stop timer and calc time difference, d1
	//=========================================================
	tm2 = UF.Timer.GetTimeMarker(0);
	d1 = UF.Timer.TimeMarkerDelta(tm1, tm2);

	strcat(time_path, proj_path); //strcat: concatenate strings
	strcat(time_path, time_file);
	strcat(test_name,"\t%f \n"); //t=tab n=nothing %f=decimal

	if (write_time_file){
		close_tt_file = false; //WARNING set true if last test being run
		write_this_file(time_path, test_name, d1);
	}else{
		printf(test_name,d1);//print to testdbg2
	}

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
	//=========================================================
}
