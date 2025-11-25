//==============================================================================
// Misc_API.cpp (User function)
//
//	void Misc_API_user_init(test_function& func)
//	void Misc_API(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Misc_API.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Misc_API_user_init(test_function& func)
{
	Misc_API_params *ours;
	ours = (Misc_API_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Misc_API(test_function& func)
{
	// The two lines below must be the first two in the function.
	Misc_API_params *ours;
	ours = (Misc_API_params *)func.params;

	//this routine checks out the reset type of api's including both macro and LL. 
	char			proj_path[180]	= "";
	char			dir_name[20]	= {"Data_Files\\"};
	char			dir_pattern[20]= {"Patterns\\"};
	char			patt_path[180] = "";
	char			patt_name[20]  = "";
	char			tset_name[30]	= "Timing_acqm";
	char			patt_list[180] = "";

	UINT32			failure_count, cycles;
	double			p_time;
	bool			p_flag = true, use_vector = true, testing_seq_spr = true;
	bool			AFL=false; //Accumulate Fail Latch (1 bit per DSQ set by any failing pin)
	unsigned int	test_num = 0;
	msBool			AFR(pin.DummyPin); //Accumulate Fail Register (1 bit register per chan set by a failure)
	msUInt			pin_f_count(pin_group.Compare_Pins);
	unsigned int	int_datalog_val;
	msDouble		T_Time(pin.DummyPin);// test time

	//start timer
	tm_start = UF.Timer.GetTimeMarker(0.0);	// Start marker (corresponds to 0)
	tm1 = UF.Timer.GetTimeMarker(0);

	UF.FlowManagement.GetProjectDirectoryLocation(proj_path, 100);
	strcat(proj_path, dir_name); //strcat: concatenate strings
	strcat(patt_path, proj_path);
	strcat(patt_path, dir_pattern);
	strcat(patt_path, ours->pattern_name);

	//setup levels, timing, load pattern
	set_levels_tool(ours->levels_file);
	load_patt = true;
	set_timing_tool(ours->timing_file, "Time_KJ", ours->pattern_name, ours->tset_name, load_patt);
	p_time = 7*1e-6*10; //pattern run time 

	FAIL_MODE_RESPONSE_e fail_mode; 
	HISTORY_MODE_e		 hist_mode;

	hist_mode = HISTORY_LOG_ALL_CYCLES;
	HRAM_setup(ours->pattern_name, ours->label_name, 0, hist_mode, use_vector); // 0=offset vector
	hw.ddp->start_pattern(patt_path, "mike_exp");
	//!!!!!!!!!!!!!!!!!!!!!
	hw.ddp->reset_levels();
	//!!!!!!!!!!!!!!!!!!!!!
	//open DDP Pattern Debugger --> Levels Tab and check all levels are cleared out
	//open DDP in VisualIZe		--> check all leves are cleared

	//-----------------------------------------------------------------
	//------------------ Miscellaneous API Tests ----------------------
	//-----------------------------------------------------------------
	//----------------------------------------------------------------------------------
	//check out:
	//1. reset_clocks
	//2. set_mclk_frequency, set_c0_divider, set_t0_divider, set_a0_divider, set_a1_divider
	//3. get_mclk_frequency, get_c0_divider, get_t0_divider, get_a0_divider, get_a1_divider
	//----------------------------------------------------------------------------------

	DTMU_ARM_HANDLE			hDTMU_Arm;
	DTMU_TRIGGER_HANDLE		hDTMU_Start;
	DTMU_TRIGGER_HANDLE		hDTMU_Stop;
	SLOPE_e					dtmu_slope_p;
	SLOPE_e					dtmu_slope_n;
	COMPARATOR_ID_e			cID; //enums available: VOH (high comparator), VOL (low comparator)
	DDP_MCLK_SOURCE_e		clk_source;
	PATTERN_EXECUTION_STATE_e exec;

	double					max_time, max_freq, stop_holdoff, aperture,
							mclk_on, mclk_off, mclk_diff;
	double					blank = 0;
	msDouble				freq_pack(pin.DD_CH9), absolute_pulse(pin.DD_CH9),
							relative_pulse(pin.DD_CH9), reset_pulse(pin.DD_CH9),
							reset_chan(pin.DD_CH9);
	msInt					dtmu_status	(pin.DD_CH9);
	msBool					fail_mask(pin_group.Compare_Pins);
	boolean					roll_over = false;
	bool					seq1 = true, seq2 = true;

	double					mclk_val,
							mclk_per,
							reset_mclk,
							diff_mclk;
	UINT32					c0_val, t0_val, a0_val, a1_val,
							reset_c0, reset_t0, reset_a0, reset_a1,
							diff_c0, diff_t0, diff_a0, diff_a1;
	msDouble				reset_timing_status(pin.DummyPin),
							inialize_status(pin.DummyPin);
	msDouble				datalog_val_2(pin_group.Compare_Pins);
	UINT32					stop_vect;

	max_freq			= 1.0e6;
	aperture			= 120e-6; //sys calcs # of pulses (120us/1us) expected over aperture (gate) time
	clk_source			= INTERNAL;

	set_levels_tool(ours->levels_file);
	set_timing_tool(ours->timing_file, "DTMU_mode", ours->pattern_name, ours->tset_name, load_patt);
	keep_alive_setup(patt_path, tset_name);

	hw.ddp->enable_keep_alive(pin_group.Drive_Pins); 
	hw.ddp->start_keep_alive();

	hw.ddp->stop_keep_alive();

	//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	//!!!! WARNING !!!!!!!! WARNING !!!!!!!! WARNING !!!!!!!!!! WARNING !!!!!!!!!!!!!!!!!!!!!! 
	//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	clk_source = INTERNAL; //EXTERNAL mode makes clock source go away forever - REBOOT tester;	
	status = hw.DSQ->set_mclk_frequency(alias.DDP_DSQ, 95e6, clk_source);//set mclk to 95MHz
	//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

	status = hw.DSQ->set_c0_divider(alias.DDP_DSQ,patt_path,tset_name, 50);	//set c0 to 50 
	status = hw.DSQ->set_t0_divider(alias.DDP_DSQ,patt_path,tset_name, 2);	//set t0 to 2
	status = hw.DSQ->set_a0_divider(alias.DDP_DSQ, 8);						//set a0 to 8
	status = hw.DSQ->set_a1_divider(alias.DDP_DSQ, 16);						//set a1 to 16

	status = hw.DSQ->get_mclk_frequency(alias.DDP_DSQ, mclk_val,clk_source);//passes back clk_source
	status = hw.DSQ->get_c0_divider(alias.DDP_DSQ, tset_name, c0_val);
	status = hw.DSQ->get_t0_divider(alias.DDP_DSQ, tset_name, t0_val);
	status = hw.DSQ->get_a0_divider(alias.DDP_DSQ, a0_val);
	status = hw.DSQ->get_a1_divider(alias.DDP_DSQ, a1_val);

	hw.ddp->start_pattern(patt_path, "mike_exp");
	hw.ddp->start_keep_alive(); //1us t0 rate

	//-------------------------------------------
	//---			 reset_clocks			 ----
	//--- get_mclk_frequency, get_c0_divider ----
	//--- get_t0_divider, get_a0_divider	 ----
	//---			 get_a1_divider			 ----
	//-------------------------------------------

	//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	hw.ddp->reset_clocks(); //STOPS KEEP ALIVE!!!
	//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	//Master clock source=internal,Master clock frequency=100MHz,A0 divider=A1 divider=4,
	//C0 divider=4, T0 divider=1,clock sync=synchronized,loadboard clocks=disabled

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

	msDouble	mclk_reset(pin.DummyPin), c0_reset(pin.DummyPin), t0_reset(pin.DummyPin), 
				a0_reset(pin.DummyPin),a1_reset(pin.DummyPin);

	mclk_reset.set_site_pin_sample_value(1,pin.DummyPin,0,diff_mclk);	//500K
	c0_reset.set_site_pin_sample_value(1,pin.DummyPin,0,diff_c0);		//46
	t0_reset.set_site_pin_sample_value(1,pin.DummyPin,0,diff_t0);		//1
	a0_reset.set_site_pin_sample_value(1,pin.DummyPin,0,diff_a0);		//4
	a1_reset.set_site_pin_sample_value(1,pin.DummyPin,0,diff_a1);		//12
	//dlog done below

	//Single Site tests
	UF.Site.EnableAllSites();
	START_SERIALIZATION;
		UF.Site.DisableSite(SiteI);
		hw.ddp->disable(); //will apply to active ddp sites 
		UF.Site.DisableAllSites();
		//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
		UF.Site.EnableSite(SiteI); //  ONLY SITE 1 ACTIVE BELOW
		//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

		if((clk_source != INTERNAL) || (diff_mclk != 5e6) || (diff_c0 != 46)) { //|| = OR Statement. if either > 0 statement true	
			reset_timing_status.set_site_value(SiteI,1); //fail
		}else if ((diff_t0 != 1) || (diff_a0 != 4) || (diff_a1 != 12)) {		   // != if not statement   	
			reset_timing_status.set_site_value(SiteI,1); //fail
		}else{
			reset_timing_status.set_site_value(SiteI,0);//pass			
		}
		break; //only want 1 site enabled
	END_SERIALIZATION;

	//1. results from "reset_clocks", "get_mclk_frequency", "get_c0_divider", and the like
	test_num = test_num+1;
	smartDatalog(reset_timing_status, POWER_UNIT, test_num, pin.DummyPin, DATALOG_AVG);

	hw.ddp->stop_keep_alive();
	hw.ddp->disable_keep_alive(pin_group.Drive_Pins); //causes error msg on read_dtmu
	hw.ddp->set_pin_control(pin_group.Drive_Pins,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_LOW);

	//---------------------------
	// Timing API:
	//---- set_mclk_period ------
	//---- get_mclk_period ------
	//--- set_period_source_t0 --
	//--- set_period_source_c0 --
	//---------------------------
	set_timing_tool(ours->timing_file, "DTMU_mode", ours->pattern_name, ours->tset_name, load_patt);
	status = hw.DSQ->set_t0_divider(alias.DDP_DSQ,patt_path,tset_name, 2);	//set t0 to 2 = 500KHz 

	mclk_per = 1/95e6; //40e-9

	status = hw.DSQ->set_mclk_period(alias.DDP_DSQ, mclk_per,clk_source); //t0 rate = 95MHz/100(c0)/2(t0) = 475KHz
	status = hw.DSQ->get_mclk_period(alias.DDP_DSQ, mclk_val,clk_source);//confirmed with DDP Pattern Debugger too
	
	mclk_val = 1/mclk_val;//95MHz
	status = hw.DSQ->get_c0_divider(alias.DDP_DSQ, tset_name, c0_val);
	status = hw.DSQ->get_t0_divider(alias.DDP_DSQ, tset_name, t0_val);

	execute_this = true;
	if (execute_this)
		hw.ddp->set_period_source_t0(pin_group.All_Digital_Pins);
	else
		status = hw.DSQ->set_t0_divider(alias.DDP_DSQ,patt_path,tset_name, 2);	//set t0 to 2 = 500KHz 

	keep_alive_setup(patt_path, tset_name);//changes drive timing to stop 600ns
	UF.Timer.Delay(2e-3);

	max_freq = mclk_val/c0_val/t0_val; //475KHz
	aperture = 120e-6*2; //sys calcs # of pulses (120us/1us) expected over aperture (gate) time
	aperture = 1/max_freq*100; //sys calcs # of pulses (120us/1us) expected over aperture (gate) time

	hw.ddp->start_keep_alive();
	UF.Timer.Delay(2e-3);

	hw.ddp->dtmu_arm_immediate(hDTMU_Arm);//patt ends KA
	hw.ddp->dtmu_measure_frequency(pin.DD_CH9,aperture,max_freq,hDTMU_Arm,patt_path,"ka_strt","ka_strt",0,10e-3,freq_pack,dtmu_status);

	//2. results from "set_period_source_t0", "set_mclk_period", "get_mclk_period"
	test_num = test_num+1;
	smartDatalog(freq_pack, POWER_KILO, test_num, pin.DD_CH9, DATALOG_AVG);

	hw.ddp->stop_keep_alive();
	
	execute_this = true;
	if (execute_this)
		hw.ddp->set_period_source_c0(pin_group.All_Digital_Pins);
	else
		status = hw.DSQ->set_t0_divider(alias.DDP_DSQ,patt_path,tset_name, 1);	//set t0 to 1 = 1MHz

	hw.ddp->start_keep_alive();
	UF.Timer.Delay(5e-3);

	max_freq = mclk_val/c0_val; //950KHz
	aperture = 240e-6*2; //sys calcs # of pulses (120us/1us) expected over aperture (gate) time
	aperture = 1/max_freq*100; //sys calcs # of pulses (120us/1us) expected over aperture (gate) time
	hw.ddp->dtmu_arm_immediate(hDTMU_Arm);
	hw.ddp->dtmu_measure_frequency(pin.DD_CH9,aperture,max_freq,hDTMU_Arm,patt_path,"pos_pulse","pos_pulse_end",0,10e-3,freq_pack,dtmu_status);

	//3. results from "set_period_source_c0"
	test_num = test_num+1;
	smartDatalog(freq_pack, POWER_KILO, test_num, pin.DD_CH9, DATALOG_AVG);

	//-------------------------------------------------------------
	// Timing API:
	// mclk_off(alias.DDP_DSQ);
	// Problem: DDP Pattern Debug Timing Master Clock data never   
	// gets updated. The tool is missing a refresh or update button 
	//-------------------------------------------------------------

	hw.DSQ->get_mclk_frequency(alias.DDP_DSQ, mclk_on,clk_source);//95MHz
	hw.DSQ->mclk_off(alias.DDP_DSQ); //results are not updated in DDP Pattern Debugger
	hw.DSQ->get_mclk_frequency(alias.DDP_DSQ, mclk_off,clk_source);//0MHz and KA stops

	mclk_diff = mclk_on - mclk_off;

	if (mclk_diff != 95e6){
		reset_timing_status = 1;//fail
	}else if (clk_source != SOURCE_OFF){
		reset_timing_status = 1;//fail
	}else{
		reset_timing_status = 0;//pass
	}
	//4. results from "mclk_off"
	test_num = test_num+1;
	smartDatalog(reset_timing_status, POWER_UNIT, test_num, pin.DummyPin, DATALOG_AVG);

	//-------------------------------------------
	//------------- reset_timing ----------------
	//-------------------------------------------
	hw.ddp->stop_keep_alive();
	clk_source = INTERNAL;
	set_levels_tool(ours->levels_file);
	//!!!!!!!!!!!!!! FIX timing file "if (Reset_mode)
	set_timing_tool(ours->timing_file, "Reset_mode", ours->pattern_name, ours->tset_name, load_patt);

	hw.DSQ->get_mclk_frequency(alias.DDP_DSQ, mclk_val,clk_source);//100MHz
	hw.DSQ->get_c0_divider(alias.DDP_DSQ, tset_name, c0_val);
	hw.DSQ->get_t0_divider(alias.DDP_DSQ, tset_name, t0_val);
	hw.DSQ->get_a0_divider(alias.DDP_DSQ, a0_val);
	hw.DSQ->get_a1_divider(alias.DDP_DSQ, a1_val);

	hw.ddp->set_period_source_t0(pin_group.All_Digital_Pins); 
	hw.ddp->set_period_source_c0(pin_group.All_Digital_Pins); 

	hw.ddp->set_pin_control(pin_group.Drive_Pins,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_LOW);
	HRAM_setup(ours->pattern_name, ours->label_name, 0, hist_mode, use_vector); // 0=offset vector

	hw.ddp->run_pattern(patt_path,ours->label_name,exec,0.005);	
	hw.ddp->did_pattern_pass(p_flag); //supposed to pass

	hw.ddp->set_multiplex_mode(pin.DD_CH1,true);

	//!!!!!!!!!!!!!!!!!!!!!
	hw.ddp->reset_timing();
	//!!!!!!!!!!!!!!!!!!!!!

	//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	//Use DDP Pattern Debugger to check:  !
	//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	//1. Format=off, Period Source=T0, mux mode=off,
	//2. drive		begin = start cycle, drive end		= end cycle
	//3. inhibit	begin = start_cycle, inhibit end	= end_cycle,
	//4. compare	begin = start_cycle, compare end	= end_cycle

	hw.DSQ->get_mclk_frequency(alias.DDP_DSQ, reset_mclk,clk_source);//confirmed with DDP Pattern Debugger too
	hw.DSQ->get_c0_divider(alias.DDP_DSQ, tset_name, reset_c0);	     //confirmed with DDP Pattern Debugger too
	hw.DSQ->get_t0_divider(alias.DDP_DSQ, tset_name, reset_t0);	     //confirmed with DDP Pattern Debugger too 
	hw.DSQ->get_a0_divider(alias.DDP_DSQ, reset_a0);				 //confirmed with DDP Pattern Debugger too
	hw.DSQ->get_a1_divider(alias.DDP_DSQ, reset_a1);				 //confirmed with DDP Pattern Debugger too

	diff_mclk	= reset_mclk - mclk_val; //all diff values = 0, i.e., they stay the same
	diff_c0		= c0_val - reset_c0;
	diff_t0		= t0_val - reset_t0;
	diff_a0		= a0_val - reset_a0;
	diff_a1		= a1_val - reset_a1;

	hw.ddp->set_pin_control(pin_group.Drive_Pins,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_LOW);
	HRAM_setup(ours->pattern_name, ours->label_name, 0, hist_mode, use_vector); // 0=offset vector

	fail_mode = CONTINUE_ON_FAIL;  
	status = hw.ddp->set_fail_mode(fail_mode);
	status = hw.ddp->get_pin_fail_mask(fail_mask);

	hw.ddp->run_pattern(patt_path,ours->label_name,exec,1);	
	hw.ddp->did_pattern_pass(p_flag); //supposed to fail .. no formats and timing markers reset

	hw.ddp->set_data_format(pin_group.Drive_Pins, NRZ);
	hw.ddp->set_pin_control(pin_group.Drive_Pins,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_LOW);

	set_timing_tool(ours->timing_file, "Reset_mode", ours->pattern_name, ours->tset_name, load_patt);

	hw.ddp->run_pattern(patt_path,ours->label_name,exec,p_time);	
	hw.ddp->did_pattern_pass(p_flag); //supposed to pass again
	hw.ddp->did_pattern_fail(AFR);    //supposed to pass again
	hw.ddp->get_pattern_fail_count(failure_count);//max fail count on any pin
	hw.ddp->get_pattern_stop_vector_number(stop_vect);	//UINT32 
	hw.ddp->get_pattern_cycle_count(cycles);			//UINT32  

	if (diff_mclk != 0){ // != if not statement
		reset_timing_status = 1;//fail
	}else if (diff_c0 != 0){
		reset_timing_status = 1;//fail
	}else if (diff_t0 != 0){
		reset_timing_status = 1;//fail
	}else if (diff_a0 != 0){
		reset_timing_status = 1;//fail
	}else if (diff_a1 != 0){
		reset_timing_status = 1;//fail
	}else if (!p_flag){
		reset_timing_status = 1;//fail
	}else{
		reset_timing_status = 0;//pass
	}

	//5. results from "reset_timing"
	test_num = test_num+1;
	smartDatalog(reset_timing_status, POWER_UNIT, test_num, pin.DummyPin, DATALOG_AVG);

	//---------------------------------------------
	//-------- set_absolute_timing_mode -----------
	//-------- set_relative_timing_mode -----------
	//---------------- reset ----------------------
	//---------------------------------------------
	set_timing_tool(ours->timing_file, "DTMU_mode", ours->pattern_name, ours->tset_name, load_patt);
	keep_alive_setup(patt_path, tset_name);
	hw.ddp->enable_keep_alive(pin_group.Drive_Pins); 
	hw.ddp->start_keep_alive();
	hw.ddp->stop_keep_alive();

	//absolute timing check - 600ns pulse
	//absolute mode: edge delay values represent timin in seconds from start of period
	status = hw.ddp->set_absolute_timing_mode(pin_group.All_Digital_Pins,patt_path, tset_name);
	status = hw.ddp->set_drive_timing(pin_group.Drive_Pins,patt_path,tset_name,0e-3,600e-9);
	//hw.ddp->start_keep_alive(); //600ns pulse width
	
	stop_holdoff = 100e-9; //use HI COMP (VOH) to start  + HI COMP (VOH) to stop
	max_time = 600e-9;
	hw.ddp->dtmu_arm_immediate(hDTMU_Arm);
	hw.ddp->dtmu_measure_pos_pulse(pin.DD_CH9,stop_holdoff,max_time,hDTMU_Arm,patt_path,"ka_only","ka_strt",0,20e-6,absolute_pulse,dtmu_status);
	absolute_pulse.get_site_pin_sample_value(1,pin.DD_CH9,0,&blank);

	if (blank > 700e-9){
		UF.Timer.Delay(0);//break for debug
	}
	//hw.ddp->stop_keep_alive();

	//6. results from set_absolute_timing_mode- 600ns pulse
	test_num = test_num+1;
	smartDatalog(absolute_pulse, POWER_NANO, test_num, pin.DD_CH9, DATALOG_AVG);

	//relative timing check - 250ns pulse
	//relative mode: edge delay values represent a percent of the period (0<X<100)

	HRAM_setup(ours->pattern_name, "ka_only", 0, hist_mode, use_vector); // 0=offset vector
	status = hw.ddp->set_relative_timing_mode(pin_group.All_Digital_Pins,patt_path, tset_name);
	status = hw.ddp->set_drive_timing(pin_group.Drive_Pins,patt_path,tset_name,25,50);//pgm in % of period
	//hw.ddp->start_keep_alive();//250ns pulse width
	UF.Timer.Delay(1e-3);
	
	stop_holdoff = 100e-9; //use HI COMP (VOH) to start  + HI COMP (VOH) to stop
	max_time = 250e-9;
	hw.ddp->dtmu_arm_immediate(hDTMU_Arm);
	hw.ddp->dtmu_measure_pos_pulse(pin.DD_CH9,stop_holdoff,max_time,hDTMU_Arm,patt_path,"ka_only","ka_strt",0,20e-6,relative_pulse,dtmu_status);

	relative_pulse.get_site_pin_sample_value(1,pin.DD_CH9,0,&blank);

	if (blank > 300e-9){
		UF.Timer.Delay(0);//break for debug
	}
	hw.ddp->stop_keep_alive();

	//7. results from set_relative_timing_mode - 250ns pulse 
	test_num = test_num+1;
	smartDatalog(relative_pulse, POWER_NANO, test_num, pin.DD_CH9, DATALOG_AVG);
	
	//------------------------------------
	//-------------- reset ---------------
	//------------------------------------
	status = hw.ddp->reset();//out of relative and into absolute timing mode
	status = hw.ddp->set_drive_timing(pin_group.Drive_Pins,patt_path,tset_name,0e-3,500e-9);
	//hw.ddp->start_keep_alive(); //500ns pulse width
	
	//reset puts ddp in absolute timing mode
	max_time = 500e-9;
	hw.ddp->dtmu_arm_immediate(hDTMU_Arm);
	hw.ddp->dtmu_measure_pos_pulse(pin.DD_CH9,stop_holdoff,max_time,hDTMU_Arm,patt_path,"ka_only","ka_strt",0,20e-6,reset_pulse,dtmu_status);
	
	reset_pulse.get_site_pin_sample_value(1,pin.DD_CH9,0,&blank);

	if (blank > 600e-9){
		UF.Timer.Delay(0);//break for debug
	}
	hw.ddp->stop_keep_alive();

	//8. results from "reset" - 500ns pulse 
	test_num = test_num+1;
	smartDatalog(reset_pulse, POWER_NANO, test_num, pin.DD_CH9, DATALOG_AVG);

	//---------------------------------------------
	//---------------- reset_dtmu -----------------
	//---------------------------------------------
	cID			 = VOH; //use the high comparator to drive dtmu
	dtmu_slope_p = SLOPE_POSITIVE; //SLOPE_POSITIVE;
	dtmu_slope_n = SLOPE_NEGATIVE; //SLOPE_NEGATIVE;
	max_time	 = 3e-6;
	stop_holdoff = 0e-9; //>301ns causes dtmu_status = 4 (DTMU__NOT_STOPPED) 

	hw.ddp->dtmu_arm_pattern(hDTMU_Arm); //use HI COMP (VOH) to start
	hw.ddp->dtmu_arm_channel(pin.DD_CH10, cID, dtmu_slope_n, hDTMU_Arm);  //uses COMPHIGH
	hw.ddp->dtmu_start(pin.DD_CH9, cID, dtmu_slope_p, hDTMU_Start); //use HI COMP (VOH) to start
	hw.ddp->dtmu_stop (pin.DD_CH9, cID, dtmu_slope_n, hDTMU_Stop);  //use HI COMP (VOH) to stop
	hw.ddp->dtmu_setup_interval_measurement(hDTMU_Arm,hDTMU_Start,hDTMU_Stop, max_time,stop_holdoff);

	HRAM_setup(ours->pattern_name, "arm_chan", 0, hist_mode, use_vector); // 0=offset vector
	hw.ddp->start_pattern(patt_path,"arm_chan"); 
	hw.ddp->dtmu_read(p_time,reset_chan,dtmu_status);

	max_time	 = 6.5e-3; //just pgming range to check hw.ddp->reset_dtmu 
	stop_holdoff = 300e-9; //just pgming hold off to check hw.ddp->reset_dtmu 
	hw.ddp->dtmu_setup_interval_measurement(hDTMU_Arm,hDTMU_Start,hDTMU_Stop, max_time,stop_holdoff);

	//open DSQ in visualIZE and check:
	//1. Arm_Source		= DTMU_Bus
	//2. Holdoff Time	= 300e-9
	//3. Range Sec		= 6.5e-3 
	//4. Error Status	= No Error
	//5. DTMU arm Section:
	//		5a. DPC unit	= DPC_16	
	//		5b. channel		= CHANNEL_10
	//		5c. comparator	= DDP_TMU_COMP_HIGH
	//		5d. slope		= DDP_TMU_FALLING

	//!!!!!!!!!!!!!!!!!!!
	hw.ddp->reset_dtmu();
	//!!!!!!!!!!!!!!!!!!!
	hw.ddp->dtmu_read(p_time,reset_chan,dtmu_status);//dtmu_status=3 (DTMU_NOT_STARTED)

	max_time = 3.2e-6;
//	hw.ddp->start_keep_alive(); //500ns pulse width
	hw.ddp->dtmu_arm_immediate(hDTMU_Arm);

	hw.ddp->dtmu_setup_interval_measurement(hDTMU_Arm,hDTMU_Start,hDTMU_Stop, max_time,stop_holdoff);
	hw.ddp->start_pattern(patt_path,"arm_reset"); 

	hw.ddp->dtmu_read(p_time,reset_chan,dtmu_status);//dtmu_status=4 (DTMU_NOT_STOPPED)
	UF.Timer.Delay(0);
	//in visualIZE and check:
	//1. Arm_Source		= CPU
	//2. Holdoff Time	= 0
	//3. Range Sec		= 3.2e-6 
	//4. Error Status	= No Error
	//5. DTMU arm Section:
	//		5a. DPC unit	= N/A	
	//		5b. channel		= N/A
	//		5c. comparator	= N/A
	//		5d. slope		= N/A

	//9. results from "reset"  
	test_num = test_num+1;
	smartDatalog(dtmu_status, POWER_UNIT, test_num, pin.DD_CH9, DATALOG_AVG);

	//---------------------------------------
	//------------ disable() API ------------
	//---------------------------------------
	//All site should be active - multisite test
	UF.Site.EnableSite(1); 
	UF.Site.EnableSite(2);
	UF.Site.EnableSite(3);
	hw.ddp->enable(); //will apply to active ddp sites

	status = hw.ddp->stop_keep_alive();
	status = hw.ddp->disable_keep_alive(pin_group.Drive_Pins);

	status = hw.ddp->get_pin_fail_mask(fail_mask); //are mask pin failures enabled (0=false)
	status = hw.ddp->disable(); //affects active site (masks failures, hiz drvr, loads off)
	status = hw.ddp->get_pin_fail_mask(fail_mask); //are mask pin failures enabled (1=true)
	UF.Timer.Delay(0);

	//open DDP Pattern Debugger --> Levels Tab and check:
	//1. Controlled by Program
	//2. Driver State is Hi-Z (Off)
	//3. Loads is off
	//4. Mask Pin Failures are Enabled (fail_mask = 1)

	//10. results from "disable"  
	test_num = test_num+1;
	smartDatalog(fail_mask, POWER_UNIT, test_num, pin.DD_CH9, DATALOG_AVG);

	//---------------------------------------
	//---------------- enable ---------------
	//---------------------------------------
	set_levels_tool(ours->levels_file);
	set_timing_tool(ours->timing_file, "DTMU_mode", ours->pattern_name, ours->tset_name, load_patt);
	//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	status = hw.ddp->enable(); //affects active site
	//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	status = hw.ddp->get_pin_fail_mask(fail_mask);//check if mask pin failures are disabled (0)

	//with Levels tab still active, check:
	//1. Controlled by Pattern
	//2. Driver State is Hi-Z (Off)
	//3. Loads is off
	//4. Mask Pin Failures are Disabled  (fail_mask = 0)

	//11. results from "enable"  
	test_num = test_num+1;
	smartDatalog(fail_mask, POWER_UNIT, test_num, pin.DD_CH9, DATALOG_AVG);

	//---------------------------------------
	//------------- initialize --------------
	//------------- DSQ + DPC ---------------
	//---------------------------------------
	//setup levels, timing, load pattern
	UF.Site.EnableAllSites();

	set_levels_tool(ours->levels_file);
	set_timing_tool(ours->timing_file, "Time_KJ", ours->pattern_name, tset_name, load_patt);
	p_time = 50*1e-6; //pattern run time for 32k vectors

	//------------------ setup HRAM ------------
	hist_mode  = HISTORY_LOG_ALL_CYCLES;
	//hist_mode  = HISTORY_LOG_ALL_VECTORS;
	use_vector = true;
	HRAM_setup(ours->pattern_name, "fail_check", 0, hist_mode, use_vector); // 0=offset vector
	//roll_over = false; //Stop when Full in DDP Patt Debug'r
	//hist_mode  = HISTORY_LOG_ALL_CYCLES;
	//status = hw.ddp->set_history_mode(hist_mode,roll_over);

	//-------------- setup Fail Memory ---------
	status = hw.ddp->unmask_fails(pin_group.Compare_Pins);
	status = hw.ddp->clear_fails(pin_group.Compare_Pins);
	fail_mode = HALT_ON_FAIL;  
	status = hw.ddp->set_fail_mode(fail_mode);
	status = hw.ddp->get_pin_fail_mask(fail_mask);

	status = hw.ddp->start_pattern(patt_path,"fail_check"); //intentionally cause failures
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time); 
	
	//------------------ get fail data ------------
	status = hw.ddp->get_pin_fail_mask(fail_mask); //mask pin failures (enable = 1) or (disabled = 0)
	status = hw.ddp->did_pattern_pass(p_flag);
	status = hw.ddp->get_pattern_fail_count(failure_count);
	status = hw.ddp->did_pattern_fail(AFR);
	status = hw.ddp->get_pin_fail_count(pin_f_count);

	//more setup to test 'initialize'
	max_time = 5e-6;
	status = hw.ddp->dtmu_arm_channel(pin.DD_CH10, cID, dtmu_slope_n, hDTMU_Arm);  //uses COMPHIGH
	hw.ddp->dtmu_start(pin.DD_CH1,cID,dtmu_slope_p,hDTMU_Start);
	hw.ddp->dtmu_stop (pin.DD_CH1,cID,dtmu_slope_n,hDTMU_Stop);
	hw.ddp->dtmu_setup_interval_measurement(hDTMU_Arm,hDTMU_Start,hDTMU_Stop, max_time,stop_holdoff);

	//setup for DPC->initialize
	status = hw.ddp->set_pmu_fimv(pin.DD_CH9,1e-9,1e-6);
	status = hw.ddp->connect_pmu(pin.DD_CH9);	 //conn pmu, BUS relay

	status = hw.ddp->set_period_source_c0(pin_group.All_Digital_Pins);//after initialization only Compare_Pins correct
	status = hw.ddp->set_drive_timing  (pin_group.Drive_Pins,  patt_path,tset_name,1e-9,500e-9);
	status = hw.ddp->set_inhibit_timing(pin_group.Compare_Pins,patt_path,tset_name,1e-9,10e-9);
	
	status = hw.ddp->set_data_format(pin.DD_CH1,RZ);

	status = hw.ddp->enable_keep_alive(pin_group.Drive_Pins);
	status = hw.ddp->start_keep_alive();

	status = hw.ddp->set_load_levels(pin_group.Compare_Pins,11e-6,11e-6,2.5);//IOH,IOL,VCC
	status = hw.ddp->set_multiplex_mode(pin_group.mux_drv_odd, true); //set mux mode after timing

	fail_mask = true;
	status = hw.ddp->did_pattern_fail(AFR);
	status = hw.ddp->clear_fails(pin_group.Compare_Pins);
	status = hw.ddp->did_pattern_fail(AFR); //pass ... site was just hw.ddp->disable();

	status = hw.ddp->set_defaults(); //this code could be used for this API too

	status = hw.ddp->enable_loadboard_clocks();
	status = hw.ddp->start_pattern(patt_path,"fail_check"); //intentionally cause failures
	status = hw.ddp->wait_pattern_event(cleanup, exec, p_time);
	status = hw.ddp->start_keep_alive();

	status = hw.ddp->did_pattern_pass(AFL); //1st check for global failure with the DSQ - stays same
	status = hw.ddp->did_pattern_fail(AFR); //2nd check for pin fail flag with the DDP  - stays same
	status = hw.ddp->get_pattern_fail_count(failure_count); //max failure count on any pin - stays same
	status = hw.ddp->get_pattern_cycle_count(cycles);		//stays same
	status = hw.ddp->get_history_count(cycles);				//stays same

	status = hw.ddp->get_pin_fail_mask(fail_mask);   //mask pin failures (enable = 1) or (disabled = 0)
	status = hw.ddp->get_pin_fail_count(pin_f_count);//initialize should set to 0

	status = hw.DSQ->set_mclk_frequency(alias.DDP_DSQ,95e6,INTERNAL);
	//status = hw.DSQ->mclk_off(alias.DDP_DSQ);
	status = hw.DSQ->set_c0_divider(alias.DDP_DSQ,patt_path,tset_name,75);
	status = hw.DSQ->set_t0_divider(alias.DDP_DSQ,patt_path,tset_name,2);
	status = hw.DSQ->set_a0_divider(alias.DDP_DSQ,8);
	status = hw.DSQ->set_a1_divider(alias.DDP_DSQ,6);

	hw.DSQ->get_mclk_frequency(alias.DDP_DSQ, mclk_off,clk_source);//0MHz and KA stops
	hw.ddp->start_keep_alive();
	hw.ddp->set_serial_match("1010101011010101");//hit load pattern button in Patt Debugger
	//hw.ddp->set_serial_match("XXXXXXXXXXXXXXXX");//hit load pattern button in Patt Debugger

	hw.ddp->set_pattern_pause(patt_path,"fail_check",1);//sets a breakpoint at this label 
	hw.ddp->enable_pattern_pause_locations();
	HRAM_setup(ours->pattern_name, "fail_check", 0, hist_mode, use_vector); // 0=offset vector

	hw.ddp->start_pattern(patt_path,"fail_check"); //intentionally cause failures
	hw.ddp->wait_pattern_event(cleanup,exec,p_time); //pattern is paused

	//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	status = hw.ddp->set_defaults();
	//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

	hw.ddp->get_pattern_execution_state(exec);				//check for patt to be out of pause
	status = hw.ddp->did_pattern_pass(AFL);					//1st check global failure w/DSQ - true
	status = hw.ddp->did_pattern_fail(AFR);					//2nd check pin fail flag w/DDP  - false
	status = hw.ddp->get_pin_fail_count(pin_f_count);		//should set to 0
	status = hw.ddp->get_pattern_fail_count(failure_count); //max failure count on any pin - 0
	status = hw.ddp->get_pattern_cycle_count(cycles);		//0
	status = hw.ddp->get_history_count(cycles);				//stays same - 16

	//check pattern pause locations cleared
	hw.DSQ->get_mclk_frequency(alias.DDP_DSQ, mclk_off,clk_source);//0MHz and KA stops
	status = hw.ddp->get_pattern_execution_state(exec);
	status = hw.ddp->get_seq_flag(seq1, seq2);  //want false false. only patt can set S1 true

	HRAM_setup(ours->pattern_name, "fail_check", 0, hist_mode, use_vector); // 0=offset vector
	status = hw.ddp->start_pattern(patt_path,"fail_check"); //check loadboard clks disco'd 
	status = hw.ddp->wait_pattern_event(cleanup, exec, p_time);
	status = hw.ddp->enable_loadboard_clocks();

	status = hw.ddp->start_pattern(patt_path,"fail_check"); //check loadboard clks connected

	status = hw.ddp->did_pattern_fail(AFR);			 //AFR gets cleared by initialize or clear_fails API
	status = hw.ddp->get_pin_fail_count(pin_f_count);//initialize should set to 0

	//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	//best practice: be sure to initialize only sites that are active 
	//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	START_SERIALIZATION;
		if (SiteI==1){
			status = hw.DPC->initialize(alias.DDP_Site1); 
		}else if (SiteI==2){
			status = hw.DPC->initialize(alias.DDP_Site2);
		}else{
			status = hw.DPC->initialize(alias.DDP_Site3);
		}
	END_SERIALIZATION;

	//things DPC->initialize fails to initialize:
	status = hw.ddp->reset_dtmu(); //partially does what initialize was supposed to

	//things that can be checked with API:
	status = hw.ddp->get_pin_fail_mask(fail_mask);	 //was enabled, now disabled (0)
	status = hw.ddp->did_pattern_fail(AFR);			 //AFR gets cleared by initialize or clear_fails API
	status = hw.ddp->get_pin_fail_count(pin_f_count);//initialize should set to 0

	//12. results from "Fail Mask (176)"  
	test_num = test_num+1;
	smartDatalog(fail_mask, POWER_UNIT, test_num, pin.DD_CH9, DATALOG_AVG);//Fail Mask (176)

	//13. results from "Per Pin Fail Flag (190-AFR)"  
	test_num = test_num + 1;
	smartDatalog(AFR,   POWER_UNIT, test_num, pin.DummyPin, DATALOG_AVG);//Per Pin Fail Flag (190-AFR)

	//rest of what can be checked can be done w/DDP Pattern Debugger and visualIZE graphic display

	//14. results from "Per Pin Fail Count (194)"  
	// SITE LOOP - DLOG multisite PP Fail Count(per pin fail count) "msUInt pin_f_count(pin_group.Compare_Pins)"
	datalog_val_2 = 0;
	for (int pin_num=0; pin_num < 8; pin_num++) {
		test_num = test_num + 1;
		START_SERIALIZATION;
			pin_f_count.get_site_pin_sample_value(SiteI,(pin_num+8),0,&int_datalog_val);
			datalog_val_2.set_site_value(SiteI,int_datalog_val);
			smartDatalog(datalog_val_2,	POWER_UNIT, test_num,(pin_num+8),DATALOG_AVG);
		END_SERIALIZATION;
	}

	//wrap it up
	UF.Site.EnableAllSites();
	set_timing_tool(ours->timing_file, "Time_KJ", ours->pattern_name, ours->tset_name, load_patt);
	hw.ddp->stop_keep_alive();
	hw.ddp->disable_keep_alive(pin_group.Drive_Pins);
	status = hw.ddp->halt_pattern();

	hw.ddp->set_pin_control(pin_group.Drive_Pins,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_LOW);
	status = hw.ddp->disconnect_all(pin_group.All_Digital_Pins); //verified with visualISE
	hw.ddp->unload_pattern(patt_path);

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
	smartDatalog(T_Time, POWER_UNIT, ++test_num, pin.DummyPin);
	UF.Site.EnableAllSites();
}

