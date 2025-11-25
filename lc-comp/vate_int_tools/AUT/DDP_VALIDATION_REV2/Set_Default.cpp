//==============================================================================
// Set_Default.cpp (User function)
//
//	void Set_Default_user_init(test_function& func)
//	void Set_Default(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Set_Default.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Set_Default_user_init(test_function& func)
{
	Set_Default_params *ours;
	ours = (Set_Default_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Set_Default(test_function& func)
{
	// The two lines below must be the first two in the function.
	Set_Default_params *ours;
	ours = (Set_Default_params *)func.params;

	char proj_path[180]	= "";
	char dir_name[20]	= {"Data_Files\\"};
	char dir_pattern[20]= {"Patterns\\"};
	char patt_path[180] = "";
	char patt_name[20]  = "";
	char tset_name[30]	= "Timing_acqm";
	char patt_list[180] = "";

	UINT32			failure_count, cycles;
	double			p_time;
	bool			use_vector = true;
	unsigned int	test_num = 0;
	msBool			f_flag(pin.DummyPin);
	msBool			fail_mask(pin_group.Compare_Pins);
	bool			AFL=false; //Accumulate Fail Latch (1 bit per DSQ set by any failing pin)
	msBool			AFR(pin.DummyPin); //Accumulate Fail Register (1 bit register per chan set by a failure)
	msUInt			pin_f_count(pin_group.Compare_Pins);

	msDouble		relay_status(pin.DummyPin);
	msDouble		patt_state(pin.DummyPin), ka_state(pin.DummyPin);
	double			mclk_val, reset_mclk, diff_mclk;
	UINT32			c0_val, t0_val, a0_val, a1_val,
					reset_c0, reset_t0, reset_a0, reset_a1,
					diff_c0, diff_t0, diff_a0, diff_a1;
	msDouble		reset_timing_status(pin.DummyPin);
	msDouble		seq_flags(pin.DummyPin);
	double			max_time, stop_holdoff;
	bool			cpu_c1=false, cpu_c2 = false;
	bool			seq1 = true, seq2 = true;
	bool			pattern_ctrl = true;

	hw.ddp->unmask_fails(pin_group.Compare_Pins);

	UF.FlowManagement.GetProjectDirectoryLocation(proj_path, 100);
	strcat(proj_path, dir_name); //strcat: concatenate strings
	strcat(patt_path, proj_path);
	strcat(patt_path, dir_pattern);
	strcat(patt_path, ours->pattern_name);

	//setup levels, timing, load pattern
	set_levels_tool(ours->levels_file);
	set_timing_tool(ours->timing_file, "Set_default", ours->pattern_name, tset_name, load_patt);
	p_time = 50*1e-6; //pattern run time for 32k vectors

	PATTERN_EXECUTION_STATE_e	exec;
	FAIL_MODE_RESPONSE_e		fail_mode; 
	HISTORY_MODE_e				hist_mode;
	DDP_MCLK_SOURCE_e			clk_source;

	DTMU_ARM_HANDLE				hDTMU_Arm;
	DTMU_TRIGGER_HANDLE			hDTMU_Start;
	DTMU_TRIGGER_HANDLE			hDTMU_Stop;
	SLOPE_e					dtmu_slope_p;
	SLOPE_e					dtmu_slope_n;
	COMPARATOR_ID_e				cID; //enums available: VOH (high comparator), VOL (low comparator)

	//------------------ setup fail mem ------------
	fail_mode = CONTINUE_ON_FAIL; // HALT_ON_FAIL;
	status = hw.ddp->clear_fails(pin_group.Compare_Pins);
	status = hw.ddp->set_fail_mode(fail_mode);

	//------------------ setup HRAM ------------
	hist_mode = HISTORY_LOG_ALL_CYCLES;
	HRAM_setup(ours->pattern_name, ours->label_name, 0, hist_mode, use_vector); // 0=offset vector

	status = hw.ddp->start_pattern(patt_path,ours->label_name); //intentionally cause failures
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time); 

	pattern_ctrl = true;
	if (pattern_ctrl){
		hw.ddp->set_pin_control(pin_group.Drive_Pins,  PIN_STATE_CONTROL_PATTERN, DRIVE_STATE_LOW,  LOAD_STATE_OFF);
		hw.ddp->set_pin_control(pin_group.Compare_Pins,PIN_STATE_CONTROL_PATTERN, DRIVE_STATE_HI_Z, LOAD_STATE_ON);
	}else{	//program control .. pins are static and not controlled by pattern
		hw.ddp->set_pin_control(pin_group.Drive_Pins,  PIN_STATE_CONTROL_PROGRAM, DRIVE_STATE_LOW,  LOAD_STATE_OFF);
		hw.ddp->set_pin_control(pin_group.Compare_Pins,PIN_STATE_CONTROL_PROGRAM, DRIVE_STATE_HI_Z, LOAD_STATE_ON);
	}

	HRAM_setup(ours->pattern_name, "fail_check", 0, hist_mode, use_vector); // 0=offset vector
	status = hw.ddp->start_pattern(patt_path, "fail_check");   //loop pattern to see real t0, c0 at TH
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time); //a0, a1 out of sync w/c0, t0

	status = hw.ddp->get_pin_fail_mask(fail_mask); //are mask pin failures enabled (0=false)

	status = hw.ddp->did_pattern_pass(AFL); //1st check for global failure with the DSQ - stays same
	status = hw.ddp->did_pattern_fail(AFR); //2nd check for pin fail flag with the DDP  - stays same
	status = hw.ddp->get_pattern_fail_count(failure_count); //max failure count on any pin - stays same
	status = hw.ddp->get_pattern_cycle_count(cycles);		//stays same
	status = hw.ddp->get_pin_fail_count(pin_f_count);		//initialize should set to 0
	status = hw.ddp->get_history_count(cycles);				//stays same

	status = hw.DSQ->get_mclk_frequency(alias.DDP_DSQ, mclk_val,clk_source);//passes back clk_source
	status = hw.DSQ->get_c0_divider(alias.DDP_DSQ, tset_name, c0_val);
	status = hw.DSQ->get_t0_divider(alias.DDP_DSQ, tset_name, t0_val);
	status = hw.DSQ->get_a0_divider(alias.DDP_DSQ, a0_val);
	status = hw.DSQ->get_a1_divider(alias.DDP_DSQ, a1_val);

	execute_this = true;
	if (execute_this){
		//preset pins for pattern control
//		hw.ddp->disable();
		//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
		status = hw.ddp->set_defaults();//SET BP HERE
		//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
		//open DDP Pattern Debugger --> Levels Tab and check:
		//1. Controlled by Program
		//2. Driver State is Hi-Z (Off)
		//3. Loads is Off
		//4. Mask Pin Failures are disabled (fail_mask = 1)
		//5. Levels are all reset to 0 and currents are 10ua
		//6. Check all timing and format in Timing tab

		//-------------------------------
		// check clocks are synchronized 
		// Oscilloscope on TH t0,c0,a0,a1
		//-------------------------------

	}else{
		//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
		status = hw.ddp->reset_clocks(); //Clocks in the Pattern Debugger is missing a refresh button
		//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	}
	//Master clock source=internal,Master clock frequency=100MHz,A0 divider=A1 divider=4,
	//C0 divider=4, T0 divider=1,clock sync=synchronized,loadboard clocks=disabled

	status = hw.ddp->did_pattern_pass(AFL); //1st check for global failure with the DSQ - stays same
	status = hw.ddp->did_pattern_fail(AFR); //2nd check for pin fail flag with the DDP  - stays same
	status = hw.ddp->get_pattern_fail_count(failure_count); //stays same
	status = hw.ddp->get_pattern_cycle_count(cycles);		//stays same
	status = hw.ddp->get_history_count(cycles);				//stays same
	status = hw.ddp->get_pin_fail_count(pin_f_count);		//initialize should set to 0

	status = hw.ddp->get_pin_fail_mask(fail_mask); //are mask pin failures enabled (0=false)

	int			int_datalog_val;
	msDouble	datalog_val_2(pin_group.Compare_Pins);

	for (int pin_num=0; pin_num < 8; pin_num++) {
		test_num = test_num + 1;
		START_SERIALIZATION;
			fail_mask.get_site_pin_sample_value(SiteI,(pin_num+8),0,&int_datalog_val);
			datalog_val_2.set_site_value(SiteI,int_datalog_val);
//			smartDatalog(datalog_val_2,	POWER_UNIT, test_num,(pin_num+8),DATALOG_AVG);
		END_SERIALIZATION;
	}

	for (int pin_num=0; pin_num < 8; pin_num++) {
		test_num = test_num + 1;
		START_SERIALIZATION;
			fail_mask.get_site_pin_sample_value(SiteI,(pin_num+8),0,&int_datalog_val);
			datalog_val_2.set_site_value(SiteI,int_datalog_val);
//			smartDatalog(datalog_val_2,	POWER_UNIT, test_num,(pin_num+8),DATALOG_AVG);
		END_SERIALIZATION;
	}

	//1. results from "set_defaults" to check clocks are reset
	test_num = 0;
	test_num = test_num+1;
	smartDatalog(fail_mask, POWER_UNIT, test_num, pin.DD_CH9, DATALOG_AVG);

	status = hw.DSQ->get_mclk_frequency(alias.DDP_DSQ, reset_mclk,clk_source);//confirmed with DDP Pattern Debugger too
	status = hw.DSQ->get_c0_divider(alias.DDP_DSQ, tset_name, reset_c0);	  //confirmed with DDP Pattern Debugger too
	status = hw.DSQ->get_t0_divider(alias.DDP_DSQ, tset_name, reset_t0);	  //confirmed with DDP Pattern Debugger too 
	status = hw.DSQ->get_a0_divider(alias.DDP_DSQ, reset_a0);				  //confirmed with DDP Pattern Debugger too
	status = hw.DSQ->get_a1_divider(alias.DDP_DSQ, reset_a1);				  //confirmed with DDP Pattern Debugger too

	diff_mclk	= reset_mclk - mclk_val;
	diff_c0		= c0_val - reset_c0;
	diff_t0		= t0_val - reset_t0;
	diff_a0		= a0_val - reset_a0;
	diff_a1		= a1_val - reset_a1;

	//IS MULTISITE LOOP NECESSARY on single site DSQ data?????
	//multisite loop!!!!!!! 
	reset_timing_status = 0;
	START_SERIALIZATION;
		if((clk_source != INTERNAL) || (diff_mclk != 5e6) || (diff_c0 != 91)){ //|| = OR Statement. if either > 0 statement true	
			reset_timing_status.set_site_value(SiteI,1);//fail
		}else if ((diff_t0 != 39) || (diff_a0 != 16) || (diff_a1 != 36)){	   //|| = OR Statement. if either > 0 statement true	
			reset_timing_status.set_site_value(SiteI,1);//fail
		}else{
			reset_timing_status.set_site_value(SiteI,0);//fail
		}
	END_SERIALIZATION;
	//2. results from "set_defaults" to check clocks are reset
	test_num = test_num+1;
	smartDatalog(reset_timing_status, POWER_UNIT, test_num, pin.DummyPin, DATALOG_AVG);

	status = hw.ddp->get_pattern_execution_state(exec); 

	//multisite this? 
	if (exec == 1){		//1 = PATTERN_EXECUTION_STATE_IDLE
		patt_state = 0;	//pass
	}else{
		patt_state = 1; //fail
	}
	//3. results from "set_defaults" to stop pattern
	test_num = test_num+1;
	smartDatalog(patt_state,   POWER_UNIT, test_num, pin.DummyPin, DATALOG_AVG);

	//-------------------------------
	// check clocks are synchronized 
	// Oscilloscope on TH t0,c0,a0,a1
	//-------------------------------
	status = hw.ddp->enable_loadboard_clocks();

	//---------------------------------------------------------------
	//     stop(); API check Keep Alive stops
	//---------------------------------------------------------------
	//setup levels, timing, load pattern
	set_levels_tool(ours->levels_file);
	set_timing_tool(ours->timing_file, "Reset_mode", ours->pattern_name, ours->tset_name, load_patt);

	//setup KA
	keep_alive_setup(patt_path, tset_name);
	hw.ddp->get_pattern_execution_state(exec); //IDLE
	hw.ddp->enable_keep_alive(pin_group.Drive_Pins); 
	hw.ddp->start_keep_alive();
	status = hw.ddp->get_pattern_execution_state(exec); //KA Running

	//!!!!!!!!!!!!!!!!!!!!!!
	status = hw.ddp->stop();
	//!!!!!!!!!!!!!!!!!!!!!!
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time); 

	//multisite this? 
	if (exec == 1){	  //1 = PATTERN_EXECUTION_STATE_IDLE
		ka_state = 0; //pass
	}else{
		ka_state = 1; //fail
	}
	//4. results from "stop" to check keep alive stopped
	test_num = test_num + 1;
	smartDatalog(ka_state,   POWER_UNIT, test_num, pin.DummyPin, DATALOG_AVG);

	//---------------------------------------------------------------
	//     stop(); API check that Pattern stops
	//---------------------------------------------------------------
	HRAM_setup(ours->pattern_name, "loop_patt", 0, hist_mode, use_vector); // 0=offset vector
	status = hw.ddp->start_pattern(patt_path, "loop_patt"); //loop pattern to see real t0, c0 at TH
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time); 

	//!!!!!!!!!!!!!!!!!!!!!!
	status = hw.ddp->stop(); //stops pattern & ka
	//!!!!!!!!!!!!!!!!!!!!!!
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time); 

	//multisite this? 
	if (exec == 1){		//1 = PATTERN_EXECUTION_STATE_IDLE
		patt_state = 0;	//pass
	}else{
		patt_state = 1; //fail
	}

	//5. results from "stop" to check pattern stopped
	test_num = test_num + 1;
	smartDatalog(patt_state,   POWER_UNIT, test_num, pin.DummyPin, DATALOG_AVG);

	//---------------------------------------------------------------
	//     stop(); API check that Seq Flags clear
	//---------------------------------------------------------------
	//preset pins for pattern control
	status = hw.ddp->halt_pattern();
	hw.ddp->set_pin_control(pin_group.Drive_Pins,  PIN_STATE_CONTROL_PATTERN, DRIVE_STATE_HIGH, LOAD_STATE_OFF);
	hw.ddp->set_pin_control(pin_group.Compare_Pins,PIN_STATE_CONTROL_PATTERN, DRIVE_STATE_HI_Z, LOAD_STATE_ON);

	//check out C1 & C2 flags ------------
	status = hw.ddp->clear_seq_flag(true, true);//setting true will clear S1 & S2 (meaning they'll be set false)
	status = hw.ddp->get_seq_flag(seq1, seq2);  //want false false. pattern will set S1 true

	cpu_c1 = false;
	cpu_c2 = false;
	status = hw.ddp->set_cpu_flag(cpu_c1,cpu_c2);

	HRAM_setup(ours->pattern_name, "cpu_flag_ck", 0, hist_mode, use_vector); // 0=offset vector
	status = hw.ddp->start_pattern(patt_path, "cpu_flag_ck");
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time); //gives patt time to finish

	UF.Timer.Delay(10e-3);

	cpu_c1 = true;
	cpu_c2 = true;
	status = hw.ddp->set_cpu_flag(cpu_c1,cpu_c2);
	UF.Timer.Delay(10e-3);
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time);

	//multisite this?
	if (exec != 1)
		status = hw.ddp->halt_pattern(); //deal with this problem later. C1 not set in pattern

	status = hw.ddp->get_seq_flag(seq1, seq2);  //want true false. pattern sets S1 true

	HRAM_setup(ours->pattern_name, ours->label_name, 0, hist_mode, use_vector); // 0=offset vector
	status = hw.ddp->start_pattern(patt_path, "loop_patt"); //loop pattern to see real t0, c0 at TH

	//!!!!!!!!!!!!!!!!!!!!!!
	status = hw.ddp->stop(); //stops pattern & ka
	//!!!!!!!!!!!!!!!!!!!!!!
	status = hw.ddp->get_seq_flag(seq1, seq2);  //want false false. stop() cleared them

	//open DDP Pattern Debugger --> Levels Tab and check:
	//1. Controlled by Pattern
	//2. Driver State is Hi-Z (Off). In Patt Debugger is Driver & Load State the preset condition?
	//3. Load State is Off

	//multisite this?
	if (seq1){
		seq_flags = 1; //fail
	}else if (seq2){
		seq_flags = 1; //fail
	}else{
		seq_flags = 0; //pass
	}
		
	//6. results from "stop" to check Seq Flags S1 and S2
	test_num = test_num + 1;
	smartDatalog(patt_state,   POWER_UNIT, test_num, pin.DummyPin, DATALOG_AVG);

	//put pins in static mode and controlled by program instead of pattern
	hw.ddp->set_pin_control(pin_group.Drive_Pins,  PIN_STATE_CONTROL_PROGRAM, DRIVE_STATE_LOW, LOAD_STATE_OFF);
	hw.ddp->set_pin_control(pin_group.Compare_Pins,PIN_STATE_CONTROL_PROGRAM, DRIVE_STATE_HI_Z, LOAD_STATE_ON); 

	//check out C1 & C2 flags ------------
	status =  hw.ddp->set_data_format(pin_group.Drive_Pins, RZ);
	cpu_c1 = false;
	cpu_c2 = false;
	status = hw.ddp->set_cpu_flag(cpu_c1,cpu_c2);
	HRAM_setup(ours->pattern_name, "cpu_flag_ck", 0, hist_mode, use_vector); // 0=offset vector
	status = hw.ddp->start_pattern(patt_path, "cpu_flag_ck");
	status = hw.ddp->get_pattern_execution_state(exec);

	//---------------------------------------------------------------
	//     check stop(); API check that DTMU is ranged to 3.2uS
	//---------------------------------------------------------------
	cID			 = VOH; //use the high comparator to drive dtmu
	dtmu_slope_p = SLOPE_POSITIVE; //SLOPE_POSITIVE;
	dtmu_slope_n = SLOPE_NEGATIVE; //SLOPE_NEGATIVE;
	max_time	 = 5e-6;
	stop_holdoff = 0;

	hw.ddp->dtmu_arm_immediate(hDTMU_Arm);
	hw.ddp->dtmu_start(pin.DD_CH9, cID, dtmu_slope_p, hDTMU_Start); //use HI COMP (VOH) to start
	hw.ddp->dtmu_stop (pin.DD_CH9, cID, dtmu_slope_n, hDTMU_Stop);  //use HI COMP (VOH) to stop
	status = hw.ddp->dtmu_setup_interval_measurement(hDTMU_Arm,hDTMU_Start,hDTMU_Stop,max_time,stop_holdoff);

	status = hw.ddp->stop(); //stops pattern & ka
	UF.Timer.Delay(0);

	//----------------------------------------------------------
	//Check Out Synchronization
	//----------------------------------------------------------
	//Scope these signals  	 ASL1K Legacy LB		 New Native LB
	//DPSEQ_0_DUT_T0_CLK -		J2-B11					J1-F58
	//DPSEQ_0_DUT_C0_CLK -		J2-B13					J1 F-48	
	//DPSEQ_0_DUT_A0_CLK -		J2-B7					J1 G-48
	//DPSEQ_0_DUT_A1_CLK -		J2-B9					J1 H-48
	//DPSEQ_0_SCOPE_SYNC -		J2-B15					J1 G-58		

	//-----------------------------
	// clocks CAN go out of sync
	//-----------------------------
	//setup levels, timing, load pattern
	set_levels_tool(ours->levels_file);
	set_timing_tool(ours->timing_file, "Initialize_time", ours->pattern_name, ours->tset_name, load_patt);

	hw.ddp->set_pin_control(pin_group.Drive_Pins,  PIN_STATE_CONTROL_PATTERN, DRIVE_STATE_LOW,  LOAD_STATE_OFF);
	hw.ddp->set_pin_control(pin_group.Compare_Pins,PIN_STATE_CONTROL_PATTERN, DRIVE_STATE_HI_Z, LOAD_STATE_ON);

	status = hw.ddp->start_pattern(patt_path, "loop_patt"); //loop pattern to see real t0, c0 at TH
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time);

	stop_holdoff = 1e-6;
	status = hw.ddp->dtmu_setup_interval_measurement(hDTMU_Arm,hDTMU_Start,hDTMU_Stop,max_time,stop_holdoff);
	hw.ddp->dtmu_arm_pattern(hDTMU_Arm); //use HI COMP (VOH) to start
	//open Visualize and check DTMU holdoff status = 0 after set_default

	hist_mode = HISTORY_LOG_ALL_VECTORS;
	HRAM_setup(ours->pattern_name, "just_run", 0, hist_mode, use_vector); // 0=offset vector
	//check Pattern Debugger HRAM tab for this to get set to Cycles after set_default

	//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	status = hw.ddp->set_defaults();//SET BP HERE
	//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	status = hw.ddp->enable_loadboard_clocks();//clocks all in sync
	status = hw.ddp->stop();				   //stops pattern & ka

	//---------------------------------------------
	//changing clocks causes them to go out of sync
	//---------------------------------------------
	set_levels_tool(ours->levels_file);
	set_timing_tool(ours->timing_file, "Initialize_time", ours->pattern_name, ours->tset_name, load_patt);
	//-----------------------------
	// clocks MAY go into sync
	//-----------------------------
	status = hw.ddp->start_pattern(patt_path, "loop_patt"); //a0, a1 out of sync with t0,c0 (they were changed)
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time);
	status = hw.DSQ->synchronize_clocks(alias.DDP_DSQ); //may have to repeat many times, but it'll sync

	//-------------------------------------------------------
	//BREAK on wait_pattern_event below
	//scope shows t0, c0 in sync
	//scope shows a0, t0 in sync, but delayed 24nS or so
	//-------------------------------------------------------
	status = hw.ddp->stop(); //cause clks to got out of sync when patt starts again
	status = hw.ddp->start_pattern(patt_path, "loop_patt"); //loop pattern to see real t0, c0 at TH
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time);
	status = hw.DSQ->synchronize_clocks(alias.DDP_DSQ);//may have to repeat many times, but it'll sync

	//wrap it up
	HRAM_setup(ours->pattern_name, "just_run", 0, hist_mode, use_vector); // 0=offset vector
	status = hw.ddp->halt_pattern(); //Halts pattern execution immediately
	set_levels_tool(ours->levels_file);
	set_timing_tool(ours->timing_file, "Time_KJ", ours->pattern_name, ours->tset_name, load_patt);
	status = hw.DSQ->synchronize_clocks(alias.DDP_DSQ);
	status = hw.ddp->start_pattern(patt_path, "just_run"); //loop pattern to see real t0, c0 at TH

	//************************
	hw.ddp->stop_keep_alive(); 
	//************************
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time); //pattern is idle
	hw.ddp->disable_keep_alive(pin_group.Drive_Pins);

	status = hw.ddp->halt_pattern();
	status = hw.ddp->disable_loadboard_clocks();

	hw.ddp->set_pin_control(pin_group.Drive_Pins,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_LOW);
	hw.ddp->disconnect_all(pin_group.All_Digital_Pins); //verified with visualISE

}
