//==============================================================================
// Serial_DM.cpp (User function)
//
//	void Serial_DM_user_init(test_function& func)
//	void Serial_DM(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Serial_DM.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Serial_DM_user_init(test_function& func)
{
	Serial_DM_params *ours;
	ours = (Serial_DM_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Serial_DM(test_function& func)
{
	// The two lines below must be the first two in the function.
	Serial_DM_params *ours;
	ours = (Serial_DM_params *)func.params;

	msDouble sdm_state1(pin.DummyPin),sdm_state2(pin.DummyPin),sdm_state3(pin.DummyPin),sdm_state4(pin.DummyPin);
	char			proj_path[180]	= "";
	char			dir_name[20]	= {"Data_Files\\"};
	char			dir_pattern[20]= {"Patterns\\"};
	char			patt_path[180] = "";
	char			patt_name[20]  = "";
	char			tset_name[30]	= "Timing_acqm";
	char			patt_list[180] = "";

	char			time_file[20]	= "DDP_TT.txt";
	char			time_path[180]	= "";			    //
	char			test_name[25]	= "Serial_DM        ";

	UINT32			failure_count;
	double			p_time;
	bool			p_flag = true, use_vector = true;
	msBool			f_flag(pin.DummyPin);
	unsigned int	test_num = 0;
	msUInt			pin_f_count(pin_group.Compare_Pins);
	msDouble		T_Time(pin.DummyPin);// test time
	int				pass_loop;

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
	load_patt = true;
	set_timing_tool(ours->timing_file, "Time_KJ", ours->pattern_name, tset_name, load_patt);
	load_patt = false;
	p_time = 200*1e-6; //pattern run time 

	PATTERN_EXECUTION_STATE_e exec;
	FAIL_MODE_RESPONSE_e fail_mode; 
	HISTORY_MODE_e hist_mode;

	//setup HRAM 
	hist_mode = HISTORY_LOG_ALL_CYCLES;
	HRAM_setup(ours->pattern_name, ours->label_name, 0, hist_mode, use_vector); // 0=offset vector

	//setup fail mem
	fail_mode = CONTINUE_ON_FAIL; // HALT_ON_FAIL;
	setup_fail_mem(fail_mode);

	//Serial DUT Match can work multisite, but if one site fails, pattern will continue to run. 
	//check if it's supported for multisite
	//UF.Site.DisableSite(1);	  // want this active
	//status = hw.ddp->disable(); //masks the fails on active mapped pins, i.e., sites 2 & 3 here
	//UF.Site.EnableSite(1); 
	//UF.Site.DisableSite(2); 
	//UF.Site.DisableSite(3);

	//-------------------------------------------------
	//------------------ Serial DUT Match check -------
	//-------------------------------------------------
	const char* sdm_data;

		START_SERIALIZATION;
			UF.Site.EnableAllSites();//re-establish for each site loop
			hw.ddp->enable();		 //disables masking of the failures on all mapped pins
			UF.Site.DisableSite(SiteI);
			hw.ddp->disable(); //will apply to active ddp sites - mask fails, hiz, load state off
							   //enables masking of the failures on all mapped pins.
			UF.Site.EnableSite(SiteI);
			if (SiteI == 1){
				UF.Site.DisableSite(2);
				UF.Site.DisableSite(3);
			}else if (SiteI == 2){
				UF.Site.DisableSite(1);
				UF.Site.DisableSite(3);
			}else if (SiteI == 3){
				UF.Site.DisableSite(1);
				UF.Site.DisableSite(2);
			}
			hw.ddp->enable(); //will apply to active ddp sites 
			/////// SDM #1 //////
			sdm_data = "11111111";
			hw.ddp->set_serial_match(sdm_data);

			hw.ddp->start_pattern(patt_path,ours->label_name); 
			hw.ddp->wait_pattern_event(cleanup, exec, p_time);
			if (exec == 4) //1 = PATTERN_EXECUTION_STATE_RUNNING
				status = hw.ddp->halt_pattern();
			if (exec == 1) //1 = PATTERN_EXECUTION_STATE_IDLE
				sdm_state1.set_site_pin_sample_value(SiteI,pin.DummyPin,0,0);//pass
			else
				sdm_state1.set_site_pin_sample_value(SiteI,pin.DummyPin,0,1);//fail

			/////// SDM #2 //////
			HRAM_setup(ours->pattern_name, "serial_dm2", 0, hist_mode, use_vector); // 0=offset vector
			sdm_data = "11001100";
			hw.ddp->set_serial_match(sdm_data);

			status = hw.ddp->start_pattern(patt_path,"serial_dm2"); 
			status = hw.ddp->wait_pattern_event(cleanup, exec, p_time);
			if (exec == 4) //1 = PATTERN_EXECUTION_STATE_RUNNING
				status = hw.ddp->halt_pattern();
			if (exec == 1) //1 = PATTERN_EXECUTION_STATE_IDLE
				sdm_state2.set_site_pin_sample_value(SiteI,pin.DummyPin,0,0);//pass
			else
				sdm_state2.set_site_pin_sample_value(SiteI,pin.DummyPin,0,1);//fail

			//------------------ get fail data  ------------
			status = hw.ddp->did_pattern_pass(p_flag);
			status = hw.ddp->did_pattern_fail(f_flag);

			if (exec == 1) //1 = PATTERN_EXECUTION_STATE_IDLE
				sdm_state3.set_site_pin_sample_value(SiteI,pin.DummyPin,0,0);//pass
			else
				sdm_state3.set_site_pin_sample_value(SiteI,pin.DummyPin,0,1);//fail

			/////// SDM #3 //////
			HRAM_setup(ours->pattern_name, "serial_dm3", 0, hist_mode, use_vector); // 0=offset vector
			sdm_data = "11111110";
			hw.ddp->set_serial_match(sdm_data);

			hw.ddp->start_pattern(patt_path,"serial_dm3"); 
			hw.ddp->wait_pattern_event(cleanup, exec, p_time);
			if (exec == 4) //1 = PATTERN_EXECUTION_STATE_RUNNING
				status = hw.ddp->halt_pattern();
			if (exec == 1) //1 = PATTERN_EXECUTION_STATE_IDLE
				sdm_state3.set_site_pin_sample_value(SiteI,pin.DummyPin,0,0);//pass
			else
				sdm_state3.set_site_pin_sample_value(SiteI,pin.DummyPin,0,1);//fail

			//-------------------------------------------------
			//------------------ DUT Match check --------------
			//-------------------------------------------------
			HRAM_setup(ours->pattern_name, "serial_dm4", 0, hist_mode, use_vector); // 0=offset vector
			hw.ddp->start_pattern(patt_path,"serial_dm4"); 
			hw.ddp->wait_pattern_event(cleanup, exec, p_time);
			if (exec == 4) //1 = PATTERN_EXECUTION_STATE_RUNNING
				status = hw.ddp->halt_pattern();
			if (exec == 1) //1 = PATTERN_EXECUTION_STATE_IDLE
				sdm_state4.set_site_pin_sample_value(SiteI,pin.DummyPin,0,0);//pass
			else
				sdm_state4.set_site_pin_sample_value(SiteI,pin.DummyPin,0,1);//fail

			HRAM_setup(ours->pattern_name, "serial_dm5", 0, hist_mode, use_vector); // 0=offset vector
			hw.ddp->start_pattern(patt_path,"serial_dm5"); 
			hw.ddp->wait_pattern_event(cleanup, exec, p_time);
			if (exec == 4) //1 = PATTERN_EXECUTION_STATE_RUNNING
				status = hw.ddp->halt_pattern();
			if (exec == 1) //1 = PATTERN_EXECUTION_STATE_IDLE
				sdm_state4.set_site_pin_sample_value(SiteI,pin.DummyPin,0,0);//pass
			else
				sdm_state4.set_site_pin_sample_value(SiteI,pin.DummyPin,0,1);//fail
		END_SERIALIZATION;

	UF.Site.EnableAllSites();
	hw.ddp->enable();		 //re-establish for each site
	test_num = test_num + 1;//1
	smartDatalog(sdm_state1, POWER_UNIT, test_num, pin.DummyPin, DATALOG_AVG);  // test 1
	smartDatalog(sdm_state2, POWER_UNIT, ++test_num, pin.DummyPin, DATALOG_AVG);// test 2
	smartDatalog(sdm_state3, POWER_UNIT, ++test_num, pin.DummyPin, DATALOG_AVG);// test 3
	smartDatalog(sdm_state4, POWER_UNIT, ++test_num, pin.DummyPin, DATALOG_AVG);// test 4

	//-------------------------------------------------
	// Open Pattern Deubugger Pattern Tab 
	// Watch Serial DUT Match Pattern change

	//-------------------------------------------------

	///////////////////////
	//   set_defaults    //						//Serial DUT Match should be xxxxxxxx
	///////////////////////

	status = hw.ddp->set_defaults();
	set_levels_tool(ours->levels_file);
	set_timing_tool(ours->timing_file, "Reset_KA", ours->pattern_name, tset_name, load_patt);

	START_SERIALIZATION;
			UF.Site.EnableAllSites();//re-establish for each site loop
			hw.ddp->enable();		 //re-establish for each site loop
			UF.Site.DisableSite(SiteI);
			hw.ddp->disable(); //will apply to active ddp sites - mask fails, hiz, load state off
			UF.Site.EnableSite(SiteI);
			if (SiteI == 1){
				UF.Site.DisableSite(2);
				UF.Site.DisableSite(3);
			}else if (SiteI == 2){
				UF.Site.DisableSite(1);
				UF.Site.DisableSite(3);
			}else if (SiteI == 3){
				UF.Site.DisableSite(1);
				UF.Site.DisableSite(2);
			}
			hw.ddp->enable(); //will apply to active ddp sites 

			status = hw.ddp->start_pattern(patt_path,"serial_dm");		//patt should be idle
			status = hw.ddp->wait_pattern_event(cleanup, exec, p_time); 

			if (exec == 4) //1 = PATTERN_EXECUTION_STATE_RUNNING
				status = hw.ddp->halt_pattern();
			if (exec == 1) //1 = PATTERN_EXECUTION_STATE_IDLE
				sdm_state1.set_site_pin_sample_value(SiteI,pin.DummyPin,0,0);//pass
			else
				sdm_state1.set_site_pin_sample_value(SiteI,pin.DummyPin,0,1);//fail

			///////////////////////
			//  initialize DSQ   //						//Serial DUT Match should be xxxxxxxx in PDT
			///////////////////////
			sdm_data = "11101110";//Watch Serial DUT Match Pattern in PDT
			status = hw.ddp->set_serial_match(sdm_data);

			status = hw.DSQ->initialize(alias.DDP_DSQ); //Serial DUT Match Pattern = xxxxxxxx in PDT
			set_levels_tool(ours->levels_file);
			set_timing_tool(ours->timing_file, "Reset_KA", ours->pattern_name, tset_name, load_patt);

			status = hw.ddp->start_pattern(patt_path,"serial_dm"); 
			status = hw.ddp->wait_pattern_event(cleanup, exec, p_time);//patt should be idle

			//NOTE: every site will pass. hw.DSQ->initialize sets sdm=xxxxxxxx
			if (exec == 4) //1 = PATTERN_EXECUTION_STATE_RUNNING
				status = hw.ddp->halt_pattern();
			if (exec == 1) //1 = PATTERN_EXECUTION_STATE_IDLE
				sdm_state2.set_site_pin_sample_value(SiteI,pin.DummyPin,0,0);//pass
			else
				sdm_state2.set_site_pin_sample_value(SiteI,pin.DummyPin,0,1);//fail

			sdm_data = "xxxxxxxx";//Watch Serial DUT Match Pattern in PDT
			status = hw.ddp->set_serial_match(sdm_data);
	END_SERIALIZATION;
			//}
	//}
	UF.Site.EnableAllSites();
	hw.ddp->enable();		 //re-establish for each site
	//test_num = test_num + 1;//5
	smartDatalog(sdm_state1,   POWER_UNIT, ++test_num, pin.DummyPin, DATALOG_AVG);
	//test_num = test_num + 1;//6
	smartDatalog(sdm_state2,   POWER_UNIT, ++test_num, pin.DummyPin, DATALOG_AVG);

	//-------------------------------------------------
	//------------------ Jumps Indirect Register 1 ----
	//-------------------------------------------------
	UF.Site.EnableAllSites();
	status = hw.ddp->enable();

	hist_mode = HISTORY_LOG_ALL_CYCLES;
	HRAM_setup(ours->pattern_name, "jump_idr", 0, hist_mode, use_vector); // 0=offset vector

	status = hw.ddp->set_pattern_jump_indirect_target(patt_path, "go_here");
	status = hw.ddp->start_pattern(patt_path, "jump_idr"); 
	status = hw.ddp->wait_pattern_event(cleanup, exec, p_time);

	//------------------ get fail data  ------------
	status = hw.ddp->did_pattern_pass(p_flag);
	status = hw.ddp->get_pattern_fail_count(failure_count);	
	status = hw.ddp->did_pattern_fail(f_flag);
	status = hw.ddp->get_pin_fail_count(pin_f_count);

	START_SERIALIZATION;
		f_flag.get_site_pin_sample_value(SiteI,pin.DummyPin,0,&pass_loop);	
		if (pass_loop==0)
			sdm_state1.set_site_pin_sample_value(SiteI,pin.DummyPin,0,0);//pass
		else
			sdm_state1.set_site_pin_sample_value(SiteI,pin.DummyPin,0,1);//fail
	END_SERIALIZATION;
	pass_loop = 0;

	//test_num = 4; //test_num + 1;//7
	smartDatalog(sdm_state1,   POWER_UNIT, ++test_num, pin.DummyPin, DATALOG_AVG);

	//-------------------------------------------------
	//------------------ Jumps Indirect Register 2 ----
	//-------------------------------------------------
	status = hw.ddp->set_pattern_jump_indirect_target(patt_path, "or_go_here");
	status = hw.ddp->start_pattern(patt_path, "jump_idr"); 
	status = hw.ddp->wait_pattern_event(cleanup, exec, p_time);

	//------------------ get fail data  ------------
	status = hw.ddp->did_pattern_pass(p_flag);
	status = hw.ddp->get_pattern_fail_count(failure_count);
	status = hw.ddp->did_pattern_fail(f_flag);
	status = hw.ddp->get_pin_fail_count(pin_f_count);

	START_SERIALIZATION;
		f_flag.get_site_pin_sample_value(SiteI,pin.DummyPin,0,&pass_loop);	
		if (pass_loop==0)
			sdm_state1.set_site_pin_sample_value(SiteI,pin.DummyPin,0,0);//pass
		else
			sdm_state1.set_site_pin_sample_value(SiteI,pin.DummyPin,0,1);//fail
	END_SERIALIZATION;
	pass_loop = 0;

	//test_num = test_num + 1;//8
	smartDatalog(sdm_state1,   POWER_UNIT, ++test_num, pin.DummyPin, DATALOG_AVG);

	//-------------------------------------------------
	//------------------ Pattern Break Traps ----------
	//-------------------------------------------------
	int offset = 0; 
	cleanup = false;
	//offset = 1  //breaks 2 vectors later than it should
	//offset = 0  //breaks 1 vectors later than it should
	//offset = -1 //breaks where it should

	//Pattern Break Trap is a DSQ (single site) function
	UF.Site.DisableSite(1); // want this active
	status = hw.ddp->disable(); //masks the fails on active mapped pins, i.e., sites 2 & 3 here
	UF.Site.EnableSite(1); 
	UF.Site.DisableSite(2); 
	UF.Site.DisableSite(3);

	status = hw.ddp->set_pattern_pause(patt_path, "break_free", offset); //break trap label, offset
	status = hw.ddp->enable_pattern_pause_locations();
	status = hw.ddp->set_pattern_jump_indirect_target(patt_path, "go_here");

	//start_pattern 1st time and break point is 1 vector late
	status = hw.ddp->start_pattern(patt_path, "jump_idr"); //pattern pauses +1 vectors from offset
	status = hw.ddp->wait_pattern_event(cleanup, exec, p_time); //"go_here" +1 vector 

	cleanup = false;
	status = hw.ddp->single_step_pattern();//at 1 vector after "break_free"
	status = hw.ddp->single_step_pattern();
	status = hw.ddp->single_step_pattern();//at rtn
	status = hw.ddp->single_step_pattern();

	//start_pattern 2nd time & break point is good
	status = hw.ddp->enable_pattern_pause_locations();
	status = hw.ddp->start_pattern(patt_path, "jump_idr"); 
	status = hw.ddp->wait_pattern_event(cleanup, exec, p_time); //at "break_free" - works 

	status = hw.ddp->get_pattern_execution_state(exec);
	status = hw.ddp->single_step_pattern();//at "break_free" like its supposed to
	status = hw.ddp->single_step_pattern();
	status = hw.ddp->single_step_pattern();
	status = hw.ddp->single_step_pattern();//at rtn
	status = hw.ddp->single_step_pattern(); 

	if (exec == 3) // PATTERN_EXECUTION_STATE_PAUSE
		sdm_state1 = 0; //pass
	else
		sdm_state1 = 1; //fail

	//test_num = test_num + 1; //test 9 .... Break Trap 1
	smartDatalog(sdm_state1, POWER_UNIT, ++test_num, pin.DummyPin, DATALOG_AVG);
if (!eval_cx_aslx) {
	//----------------------------------------------------------------
	//check start_pattern with both start label and stop (break) label
	//----------------------------------------------------------------
	status = hw.ddp->enable_pattern_pause_locations();
	status = hw.ddp->set_pattern_pause(patt_path, "break_free", offset); //break label, offset
	status = hw.ddp->set_pattern_jump_indirect_target(patt_path, "go_here");

	status = hw.ddp->start_pattern(patt_path, "jump_idr", "break_free", offset); //pattern pauses +2 vectors from offset
	status = hw.ddp->wait_pattern_event(cleanup, exec, p_time); //1

	status = hw.ddp->get_pattern_execution_state(exec);

	if (exec == 3){	// PATTERN_EXECUTION_STATE_PAUSE
		status = hw.ddp->continue_pattern();	//get out of break points
		sdm_state1 = 0; //pass
	}
	else{ //fix when spr 131618 fixed
		status = hw.ddp->continue_pattern(); //remove line when spr 131618 fixed
		sdm_state1 = 1; //fail
	}

	//test_num = test_num + 1; //test 10  ..... Break Trap 2
	smartDatalog(sdm_state1,   POWER_UNIT, ++test_num, pin.DummyPin, DATALOG_AVG);

	//-------------------------
	//check clear_pattern_pause -- Will not clear pause w/start_pattern(patt_path, "jump_idr", "break_free", offset)
	//-------------------------
	offset = 0;
	status = hw.ddp->set_pattern_pause(patt_path, "break_free", offset); //break label, offset
	status = hw.ddp->clear_pattern_pause(patt_path, "break_free", offset);
	status = hw.ddp->start_pattern(patt_path, "jump_idr"); 
	status = hw.ddp->wait_pattern_event(cleanup, exec, p_time); //1

	if (exec == 3){	// PATTERN_EXECUTION_STATE_PAUSE
		status = hw.ddp->continue_pattern();	//get out of break points
		sdm_state1 = 1; // fail ... PATTERN_EXECUTION_STATE_PAUSE
	}
	else{ 
		sdm_state1 = 0; // pass ... PATTERN_EXECUTION_STATE_IDLE
	}
	//------------------ get fail data  ------------
	status = hw.ddp->did_pattern_pass(p_flag);
	status = hw.ddp->get_pattern_fail_count(failure_count);

	//test_num = test_num + 1; //test 11   ....... Break Trap 3
	smartDatalog(sdm_state1,   POWER_UNIT, ++test_num, pin.DummyPin, DATALOG_AVG);

	//-------------------------------------
	//check disable_pattern_pause_locations --- NOT CLEARING PAUSE ---- 
	//-------------------------------------
	offset = 0;
	status = hw.ddp->enable_pattern_pause_locations();
	status = hw.ddp->set_pattern_pause(patt_path, "break_free", offset); //break label, offset
	status = hw.ddp->start_pattern(patt_path, "jump_idr"); 
	status = hw.ddp->wait_pattern_event(cleanup, exec, p_time); //1

	if (exec == 3){
		status = hw.ddp->continue_pattern();//get out of break points
	}
	else{
		status = hw.ddp->continue_pattern();//remove line when spr 131618 fixed
	}
	status = hw.ddp->disable_pattern_pause_locations(); 
	status = hw.ddp->start_pattern(patt_path, "jump_idr"); 
	status = hw.ddp->wait_pattern_event(cleanup, exec, p_time); //1

	if (exec == 3){//if pattern paused .. unexpected
		status = hw.ddp->continue_pattern();	//get out of break points
		sdm_state1 = 1; //fail
	}
	else{
		sdm_state1 = 0; //pass
	}

	//test_num = test_num + 1; //test 12   ..... Break Trap 4
	smartDatalog(sdm_state1,   POWER_UNIT, ++test_num, pin.DummyPin, DATALOG_AVG);
}
	//wrap it up
	UF.Site.EnableAllSites();
	status = hw.ddp->enable();

	status = hw.ddp->disable_pattern_pause_locations();
	status = hw.ddp->clear_pattern_pause(patt_path, "break_free", 0);

	status = hw.ddp->halt_pattern();
	status = hw.ddp->unload_pattern(patt_path);//<5ms to unload

	status = hw.ddp->disconnect();
	status = hw.ddp->disconnect_all(pin_group.All_Digital_Pins); //verified with visualISE
	//=========================================================
	//stop timer and calc time difference, d1
	//=========================================================
	tm2 = UF.Timer.GetTimeMarker(0);
	d1  = UF.Timer.TimeMarkerDelta(tm1, tm2);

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

	T_Time.set_value(d1); //test 10 .... elapse time from when tm was started above
	smartDatalog(T_Time, POWER_MILLI, ++test_num, pin.DummyPin);
	UF.Site.EnableAllSites();
	//=========================================================}

}
