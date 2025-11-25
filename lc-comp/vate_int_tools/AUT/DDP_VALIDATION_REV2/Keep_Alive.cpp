//==============================================================================
// Keep_Alive.cpp (User function)
//
//	void Keep_Alive_user_init(test_function& func)
//	void Keep_Alive(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Keep_Alive.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Keep_Alive_user_init(test_function& func)
{
	Keep_Alive_params *ours;
	ours = (Keep_Alive_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Keep_Alive(test_function& func)
{
	// The two lines below must be the first two in the function.
	Keep_Alive_params *ours;
	ours = (Keep_Alive_params *)func.params;

	msDouble		ka_state(pin.DummyPin), dm_state(pin.DummyPin);
	char			proj_path[180]	= "";
	char			dir_name[20]	= {"Data_Files\\"};
	char			dir_pattern[20]= {"Patterns\\"};
	char			patt_path[180] = "";
	char			patt_name[20]  = "";
	char			tset_name[30]	= "Timing_acqm";
	char			patt_list[180] = "";

	char			time_file[20]	= "DDP_TT.txt";
	char			time_path[180]	= "";			    //
	char			test_name[25]	= "Keep_Alive       ";

	double			p_time;
	bool			p_flag, use_vector = true, test_reset_ka = true;
	msBool			f_flag(pin.DummyPin);
	unsigned int	test_num = 0;
	msUInt			pin_f_count(pin_group.Compare_Pins);
	msDouble		T_Time(pin.DummyPin);// test time
	msDouble		interval_immed(pin.DD_CH9);
	msInt			dtmu_status	(pin.DD_CH9);
	double			max_time, stop_holdoff;		
	UF.FlowManagement.GetProjectDirectoryLocation(proj_path, 100);
	strcat(proj_path, dir_name); //strcat: concatenate strings
	strcat(patt_path, proj_path);
	strcat(patt_path, dir_pattern);
	strcat(patt_path, ours->pattern_name);

	//===========
	//start timer
	//===========
	tm1 = UF.Timer.GetTimeMarker(0);

	//Keep Alive checks DSQ so it's single site
	UF.Site.DisableSite(1); // 
	status = hw.ddp->disable(); //masks the fails on active mapped pins, i.e., sites 2 & 3 here
	UF.Site.EnableSite(1); 
	UF.Site.DisableSite(2); 
	UF.Site.DisableSite(3);

	//setup levels, timing, load pattern
	set_levels_tool(ours->levels_file);//10ms

	tm_start = UF.Timer.GetTimeMarker(0); //stop timer
	load_patt = true;
	set_timing_tool(ours->timing_file, "Reset_KA", ours->pattern_name, tset_name, load_patt);//6ms
	load_patt = false;
	tm_stop = UF.Timer.GetTimeMarker(0); //stop timer
	timval  = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);// measured time

	test_num = test_num+1;//1
	T_Time.set_value(timval); //elapse time from when tm was started above
	smartDatalog(T_Time, POWER_MILLI, test_num, pin.DummyPin);

	p_time = 50*1e-6; //pattern run time 

	PATTERN_EXECUTION_STATE_e exec;
	FAIL_MODE_RESPONSE_e fail_mode; 
	HISTORY_MODE_e hist_mode;

	DTMU_ARM_HANDLE			hDTMU_Arm;
	DTMU_TRIGGER_HANDLE		hDTMU_Start;
	DTMU_TRIGGER_HANDLE		hDTMU_Stop;

	SLOPE_e					dtmu_slope_p;
	SLOPE_e					dtmu_slope_n;
	COMPARATOR_ID_e			cID; //enums available: VOH (high comparator), VOL (low comparator)


	//setup HRAM 
	hist_mode = HISTORY_LOG_ALL_CYCLES;
	HRAM_setup(ours->pattern_name, ours->label_name, 0, hist_mode, use_vector); // 0=offset vector

	//setup fail mem
	fail_mode = CONTINUE_ON_FAIL; // HALT_ON_FAIL;
	setup_fail_mem(fail_mode);

	//------------------ setup Keep Alive ------------
	bool x_series_exp = false;
	const char* ka_pin_format;
	msChar ms_ka_format(pin.DummyPin);

	hw.ddp->set_pin_control(pin_group.All_Digital_Pins,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_LOW);

	status = hw.ddp->reset_keep_alive();//will test this at the end
	
	if (x_series_exp) {
		status = hw.ddp->disable_keep_alive(pin_group.Drive_Pins);
		status = hw.ddp->start_pattern(patt_path,ours->label_name); 
		status = hw.ddp->wait_pattern_event(cleanup, exec, p_time); //says it's in KA, but scope says it's not. Same on X-Series
	}

	HRAM_setup(ours->pattern_name, "just_run", 0, hist_mode, use_vector); // 0=offset vector

	status = hw.ddp->start_pattern(patt_path,"just_run"); //pattern intentionally fails
	status = hw.ddp->wait_pattern_event(cleanup, exec, p_time);
	hw.ddp->get_pattern_execution_state(exec);

	//set ka timing
	status = hw.ddp->set_keep_alive_timeset(patt_path, "Timing_Acqm");//KA runs on 1MHz (1us) cycle
	//set ka pin data
	ka_pin_format = "11111111";  //ka data for Drive_Pins
	status = hw.ddp->set_keep_alive_pindata(pin_group.Drive_Pins, ka_pin_format); // drive '1'

	status = hw.ddp->enable_keep_alive(pin_group.Drive_Pins);

	status = hw.ddp->start_keep_alive();
	status = hw.ddp->wait_pattern_event(cleanup, exec, p_time);
	status = hw.ddp->stop_keep_alive();

	//-------------------------------------------------
	//-------------- Keep Alive pattern check ---------
	//-------------------------------------------------
	HRAM_setup(ours->pattern_name, ours->label_name, 0, hist_mode, use_vector); // 0=offset vector
	status = hw.ddp->start_pattern(patt_path,ours->label_name); 
	status = hw.ddp->wait_pattern_event(cleanup, exec, p_time);

	//------------------ get fail data  ------------
	status = hw.ddp->did_pattern_pass(p_flag);
	status = hw.ddp->did_pattern_fail(f_flag);

	//1. start ka with "start_pattern.." ----------------------------------------
	if (exec == 2) //2 = PATTERN_EXECUTION_STATE_KEEP_ALIVE
		ka_state = 0; //pass
	else
		ka_state = 1; //fail

	test_num = test_num + 1; //2.
	smartDatalog(ka_state,   POWER_UNIT, test_num, pin.DummyPin, DATALOG_AVG);

	//2. stop ka with "stop_keep_alive" -----------------------------------------
	status = hw.ddp->stop_keep_alive();
	status = hw.ddp->wait_pattern_event(cleanup, exec, p_time);

	if (exec == 1) //1 = PATTERN_EXECUTION_STATE_IDLE
		ka_state = 0; //pass
	else
		ka_state = 1; //fail

	test_num = test_num + 1; //3.
	smartDatalog(ka_state,   POWER_UNIT, test_num, pin.DummyPin, DATALOG_AVG);

	//3. start ka with "start_keep_alive" ----------------------------------------
	status = hw.ddp->start_keep_alive();
	status = hw.ddp->wait_pattern_event(cleanup, exec, p_time);

	if (exec == 2) //2 = PATTERN_EXECUTION_STATE_KEEP_ALIVE
		ka_state = 0; //pass
	else
		ka_state = 1; //fail

	test_num = test_num + 1;//4.
	smartDatalog(ka_state,   POWER_UNIT, test_num, pin.DummyPin, DATALOG_AVG);

	//4. stop ka and disable ka then run pattern
	status = hw.ddp->stop_keep_alive();
	status = hw.ddp->disable_keep_alive(pin_group.Drive_Pins);

	hw.ddp->enable_keep_alive(pin_group.Drive_Pins);//DSQ is in KA due to ka vector, this enables ka data

	if (exec == 2) //2=KEEP_ALIVE  1=PATTERN_EXECUTION_STATE_IDLE
		ka_state = 0; //pass ... in KA
	else
		ka_state = 1; //pattern has "ka" this state is wrong 

	test_num = test_num + 1; //5.
	smartDatalog(ka_state,   POWER_UNIT, test_num, pin.DummyPin, DATALOG_AVG);

	//------------------------------------------------------------
	//------- 5. check reset_keep_alive for the following --------
	//------------------------------------------------------------

	//NOTE: Use DDP Pattern Debugger's Keep Alive tab shows all other KA functions in proper state
	//	KA Global enable/disable  = Disabled		- in Keep Alive Tab bottom left "Seq = Idle"
	//	KA timeset				  = 1st define tset	- Timing tab Pattern Debugger + use scope
	//	Running Status			  = not running		- hw.ddp-> wait_pattern_event(cleanup, exec, p_time);
	//	KA per Pin enable/disable = Disabled		- in Keep Alive Tab "KA Controlled" column
	//	KA Pin Data				  = previous		- in Keep Alive Tab
	//		Are there API's to read total status of KA?

	set_timing_tool(ours->timing_file, "Reset_KA", ours->pattern_name, tset_name, load_patt);
	HRAM_setup(ours->pattern_name, "Reset_KA", 0, hist_mode, use_vector); 

	status = hw.ddp->set_keep_alive_timeset(patt_path, "Cadence_chg");//KA runs on 4us cycle
	//KA period set by ‘set_keep_alive_timeset’ ("Cadence_chg"), instead of what's in pattern (Timing_acqm)

	status = hw.ddp->enable_keep_alive(pin_group.Drive_Pins);
	status = hw.ddp->start_pattern(patt_path, "reset_ka");// use tset (2) Cadence_chg instead of tset (1) Timing_acqm
	status = hw.ddp->wait_pattern_event(cleanup, exec, p_time);

	//open DDP Pattern Debugger --> KA Tab and check:
	//1. KA Control is Enabled
	//2. KA Pin Data is Drive High
	//3. Seq = KA

	test_reset_ka = true;
	if (test_reset_ka){
		status = hw.ddp->reset_keep_alive(); //check PDT KA tab for Seq = Idle + KA_Controlled = Disable
	}else{
		hw.ddp->set_pin_control(pin_group.Drive_Pins,  PIN_STATE_CONTROL_PROGRAM, DRIVE_STATE_LOW,  LOAD_STATE_OFF);		//status = hw.DSQ->initialize(alias.DDP_DSQ); //REMOVE and test LATER!!!!!!!!!!!
		hw.ddp->set_pin_control(pin_group.Drive_Pins,  PIN_STATE_CONTROL_PATTERN, DRIVE_STATE_LOW,  LOAD_STATE_OFF);		//status = hw.DSQ->initialize(alias.DDP_DSQ); //REMOVE and test LATER!!!!!!!!!!!

		status = hw.DSQ->initialize(alias.DDP_DSQ);

		set_levels_tool(ours->levels_file);
		set_timing_tool(ours->timing_file, "Reset_KA", ours->pattern_name, tset_name, load_patt);
	}
	//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	status = hw.ddp->wait_pattern_event(cleanup, exec, p_time);
	hw.ddp->set_pin_control(pin_group.Drive_Pins,  PIN_STATE_CONTROL_PATTERN, DRIVE_STATE_LOW,  LOAD_STATE_OFF);
	hw.ddp->set_pin_control(pin_group.Compare_Pins,PIN_STATE_CONTROL_PATTERN, DRIVE_STATE_HI_Z, LOAD_STATE_ON);
	
	ka_pin_format = "11111111";  //MUST BE PGMED AGAIN!!!
	status = hw.ddp->set_keep_alive_pindata(pin_group.Drive_Pins, ka_pin_format); // drive '1'
	status = hw.ddp->enable_keep_alive(pin_group.Drive_Pins);
	
	//ka supposed to use (1) Timing_acqm (500ns) instead of tset (2) Cadence_chg (2us)
	status = hw.ddp->start_pattern(patt_path, "ka_one"); //ka_check use tset (1) Timing_acqm (500ns pulse)
	status = hw.ddp->stop_keep_alive();
	hw.ddp->set_pin_control(pin.DD_CH1,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_LOW);
	hw.ddp->set_compare_levels(pin.DD_CH9,3,1);

	//----------------------------------------------------
	//------- use dtmu to check ka tset changed ----------
	//----------------------------------------------------
	BOOL use_manual_dtmu = true;
	dtmu_slope_p	= SLOPE_POSITIVE; //SLOPE_POSITIVE;
	dtmu_slope_n	= SLOPE_NEGATIVE; //SLOPE_NEGATIVE;
	max_time		= 600e-9;

	if (use_manual_dtmu){
	//1. measure interval arm immediate aka pos pulse immediate (X pgm)==================
		hw.ddp->reset_dtmu();
		hw.ddp->set_pin_control(pin.DD_CH1,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_LOW);
		hw.ddp->set_compare_levels(pin.DD_CH9,3,1);

		hw.ddp->dtmu_arm_immediate(hDTMU_Arm);//hDTMU_Arm is returned
		cID = VOH;
		hw.ddp->dtmu_start(pin.DD_CH9, cID, dtmu_slope_p, hDTMU_Start); //use HI COMP (VOH) to start
		hw.ddp->dtmu_stop (pin.DD_CH9, cID, dtmu_slope_n, hDTMU_Stop);  //use HI COMP (VOH) to stop
		hw.ddp->dtmu_setup_interval_measurement(hDTMU_Arm, hDTMU_Start, hDTMU_Stop, max_time);

		hw.ddp->start_pattern(patt_path,"ka_one"); //ours->label_name); 
		hw.ddp->wait_pattern_event(cleanup, exec, p_time);

		hw.ddp->dtmu_read(p_time,interval_immed,dtmu_status);
	
		hw.ddp->stop_keep_alive();
	}
	//measure interval arm immediate aka pos pulse immediate ==================
	hw.ddp->dtmu_arm_immediate(hDTMU_Arm);
	stop_holdoff = 0e-3; //use HI COMP (VOH) to start  + HI COMP (VOH) to stop
			
	//------------------------------
	//   Pattern Starts 1 Vector off
	//------------------------------
	//hw.ddp->dtmu_measure_pos_pulse(pin.DD_CH9,stop_holdoff,max_time,hDTMU_Arm,patt_path,"ka_one","ka_one_end",0,1e-3,interval_immed,dtmu_status);
	hw.ddp->dtmu_measure_pos_pulse(pin.DD_CH9,stop_holdoff,max_time,hDTMU_Arm,patt_path,"ka_one","ka_one_end",-1, 10e-3,interval_immed,dtmu_status);
	status = hw.ddp->stop_keep_alive();
	
	//ka supposed to use (1) Timing_acqm (500ns) instead of tset (2) Cadence_chg (2000ns)
	test_num = test_num + 1; //6.
	smartDatalog(interval_immed, POWER_MICRO, test_num, pin.DD_CH9, DATALOG_AVG);

	//------------------------------------------
	//ka pgm'ed to tset (2) Cadence_chg (2000ns)
	//------------------------------------------
	HRAM_setup(ours->pattern_name, "ka_one", 0, hist_mode, use_vector); // 0=offset vector

	status = hw.ddp->set_keep_alive_timeset(patt_path, "Cadence_chg");//ka runs on 2us pulse
	status = hw.ddp->run_pattern(patt_path, "ka_one", exec, p_time);
	hw.ddp->dtmu_arm_immediate(hDTMU_Arm);
	hw.ddp->dtmu_measure_pos_pulse(pin.DD_CH9,stop_holdoff,max_time,hDTMU_Arm,patt_path,"ka_one","ka_one_end",0,10e-3,interval_immed,dtmu_status);
	hw.ddp->get_pattern_execution_state(exec);

	test_num = test_num + 1; //7.
	smartDatalog(interval_immed, POWER_MICRO, test_num, pin.DD_CH9, DATALOG_AVG);

	status = hw.ddp->stop_keep_alive();
	status = hw.ddp->wait_pattern_event(cleanup, exec, p_time);

	status = hw.ddp->run_pattern(patt_path, "reset_ka", exec, p_time);// KA=Cadence_chg=2us or Timing_Acqm(500ns)
	status = hw.ddp->stop_keep_alive();//check on scope

	if (exec == 2) //2=KEEP_ALIVE 1=PATTERN_EXECUTION_STATE_IDLE  
		ka_state = 0; //pass
	else
		ka_state = 1; //fail 

	test_num = test_num + 1; //8.
	smartDatalog(ka_state,   POWER_UNIT, test_num, pin.DummyPin, DATALOG_AVG);

	//----------------------
	//check KA previous data 
	//----------------------
	interval_immed = 0;
	status =hw.ddp->stop_keep_alive();
	ka_pin_format = "11111111"; 
	status = hw.ddp->set_keep_alive_pindata(pin_group.Drive_Pins, ka_pin_format); // drive '1'
	status = hw.ddp->enable_keep_alive(pin_group.Drive_Pins);

	HRAM_setup(ours->pattern_name, "ka_one", 0, hist_mode, use_vector); // 0=offset vector
	status = hw.ddp->run_pattern(patt_path, "ka_one", exec, p_time);// KA=Cadence_chg=2us or Timing_Acqm=500ns
	status =hw.ddp->stop_keep_alive();

	ka_pin_format = "--------";  //MUST BE PGMED AGAIN!!!
	status = hw.ddp->set_keep_alive_pindata(pin_group.Drive_Pins, ka_pin_format); // drive '1'
	status = hw.ddp->enable_keep_alive(pin_group.Drive_Pins);
	max_time = 4e-6;	

	status = hw.ddp->run_pattern(patt_path, "ka_one", exec, p_time);// KA=Cadence_chg=2us or Timing_Acqm=500ns
	hw.ddp->dtmu_arm_immediate(hDTMU_Arm);
	hw.ddp->dtmu_measure_pos_pulse(pin.DD_CH9,stop_holdoff,max_time,hDTMU_Arm,patt_path,"ka_one","ka_one_end",0,1e-3,interval_immed,dtmu_status);

	test_num = test_num + 1; //9.
	smartDatalog(interval_immed, POWER_MICRO, test_num, pin.DD_CH9, DATALOG_AVG);

	//----------------------
	// check reset_sequencer
	//----------------------
	status = hw.ddp->reset_sequencer();
	status = hw.ddp->get_pattern_execution_state(exec);
	if (exec == 1) //2=KEEP_ALIVE 1=PATTERN_EXECUTION_STATE_IDLE  
		ka_state = 0; //pass
	else
		ka_state = 1; //fail 

	test_num = test_num + 1; //9.
	smartDatalog(ka_state,   POWER_UNIT, test_num, pin.DummyPin, DATALOG_AVG);

	//wrap it up
	UF.Site.EnableAllSites();

	hw.ddp->stop_keep_alive();
	hw.ddp->disable_keep_alive(pin_group.Drive_Pins);
	status = hw.ddp->get_pattern_execution_state(exec);

	status = hw.ddp->halt_pattern();

	status = hw.ddp->disconnect_all(pin_group.All_Digital_Pins); //verified with visualISE
	status = hw.ddp->disable_loadboard_clocks();
	status = hw.ddp->unload_pattern(patt_path);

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

	T_Time.set_value(d1); //elapse time from when tm was started above
	smartDatalog(T_Time, POWER_MILLI, ++test_num, pin.DummyPin);
	UF.Site.EnableAllSites();
}
