//==============================================================================
// Initialize_API.cpp (User function)
//
//	void Initialize_API_user_init(test_function& func)
//	void Initialize_API(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Initialize_API.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Initialize_API_user_init(test_function& func)
{
	Initialize_API_params *ours;
	ours = (Initialize_API_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Initialize_API(test_function& func)
{
	// The two lines below must be the first two in the function.
	Initialize_API_params *ours;
	ours = (Initialize_API_params *)func.params;

	char			proj_path[180]	= "";
	char			dir_name[20]	= {"Data_Files\\"};
	char			dir_pattern[20]	= {"Patterns\\"};
	char			patt_path[180]	= "";
	char			patt_name[20]	= "";
	char			tset_name[30]	= "Timing_acqm";
	char			patt_list[180]	= "";
	char			vcd_file[20]	= "Waveforms";

	UINT32			failure_count, cycles, hram_count;
	double			p_time;
	bool			AFL=false; ////Accumulate Fail Latch (1 bit per DSQ set by any failing pin)
	bool			use_vector = true, debug_spr=false;
	unsigned int	test_num = 0;
 
	msBool			AFR(pin.DummyPin); //Accumulate Fail Register (1 bit register per chan set by a failure)
	msUInt			pin_f_count(pin_group.Compare_Pins);
	msDouble		datalog_val(pin.DummyPin);
	msDouble		initialize_status(pin.DummyPin);

	msUInt			first_fail(pin.DummyPin);
	msChar			dlog_data(pin_group.Compare_Pins);
	msUInt			first_cyc_fail(pin.DummyPin),first_loop_count(pin.DummyPin), hram_index(pin.DummyPin);
	msUInt			seq_flags(pin_group.Compare_Pins);
	msBool			fail_mask(pin_group.Compare_Pins);

	double			mclk_val;
	UINT32			c0_val, t0_val, a0_val, a1_val;
	msDouble		T_Time(pin.DummyPin);// test time

	//start timer
	tm1 = UF.Timer.GetTimeMarker(0);

	UF.FlowManagement.GetProjectDirectoryLocation(proj_path, 100);
	strcat(proj_path, dir_name); //strcat: concatenate strings
	strcat(patt_path, proj_path);
	strcat(patt_path, dir_pattern);
	strcat(patt_path, ours->pattern_name);

	//setup levels, timing, load pattern
	set_levels_tool(ours->levels_file);
	load_patt = true;
	set_timing_tool(ours->timing_file, "Initialize_time", ours->pattern_name, ours->tset_name, load_patt);
	load_patt = false;

	p_time = 16*8*1e-6*4; //pattern run time 

	//---------------------------------------------------------------------
	//--------------- setup Digital Recv MSB MODE -------------------------
	//---------------------------------------------------------------------
	DDP_WF_HANDLE	recv_handle;
	DDP_WF_TYPE_e	wave_type;

	msUInt			ms_blank_data(pin.DD_CH9,8), ms_serial_data(pin.DD_CH9,8);
	msUShort		recv_status(pin.DD_CH9);
	msUInt			recv_count(pin.DD_CH9);
	UINT32			samp = 8, bits_samp	= 16, offset = 0, count = 8;

	ms_blank_data	= 0; //msUInt
	offset			= 0;

	//PUT INTO MSB MODE
	wave_type	= DDP_WF_SERIAL_MSB; //Send data read back incorrectly as LSB

	status = hw.ddp->define_receive_waveform("init_tests" , wave_type, samp, pin.DD_CH9, bits_samp, recv_handle);
	status = hw.ddp->abort_waveform(recv_handle); //why does this need to be here sometimes
	status = hw.ddp->load_waveform(recv_handle, ms_blank_data, offset, count); //init memory
	//---------------------------------------------------------------------
	PATTERN_EXECUTION_STATE_e	exec;
	FAIL_MODE_RESPONSE_e		fail_mode; 
	HISTORY_MODE_e				hist_mode;
	DDP_MCLK_SOURCE_e			clk_source;

	//------------------ setup fail mem --------
	fail_mode = CONTINUE_ON_FAIL; // HALT_ON_FAIL;
	status = hw.ddp->clear_fails(pin_group.Compare_Pins);
	status = hw.ddp->set_fail_mode(fail_mode);
	status = hw.ddp->get_pin_fail_mask(fail_mask); //mask pin failures (enable = 1) or (disabled = 0)

	//------------------ setup HRAM ------------
	hist_mode = HISTORY_LOG_ALL_CYCLES;
	HRAM_setup(ours->pattern_name, "serial_data", 0, hist_mode, use_vector); // 0=offset vector

	//---------just run a pattern -------------
	status = hw.ddp->start_pattern(patt_path, "serial_data"); //intentionally fail the pattern
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time);
	//if (strcmp (exec, "PATTERN_EXECUTION_IDLE") == 0 ){ // compare strings
	execute_this=true;
	if (execute_this){
		UF.Timer.Delay(10e-3);
	}
	status = hw.ddp->read_waveform(recv_handle, ms_serial_data, offset, count);
	status = hw.ddp->query_waveform(recv_handle, recv_status, recv_count);//2=DDP_WF_RUNNING 

	//----------------------------------------------------------
	//Check Out DSQ Initialize
	//----------------------------------------------------------
	//Scope these signals  	 ASL1K Legacy LB		 New Native LB
	//DPSEQ_0_DUT_T0_CLK -		J2-B11					J1-F58
	//DPSEQ_0_DUT_C0_CLK -		J2-B13					J1 F-48	
	//DPSEQ_0_DUT_A0_CLK -		J2-B7					J1 G-48
	//DPSEQ_0_DUT_A1_CLK -		J2-B9					J1 H-48
	//DPSEQ_0_SCOPE_SYNC -		J2-B15					J1 G-58		

	//hist_mode = HISTORY_LOG_ALL_VECTORS;
	HRAM_setup(ours->pattern_name, "just_run", 0, hist_mode, use_vector); // 0=offset vector
	status = hw.ddp->start_pattern(patt_path, "just_run"); //intentionally fail the pattern
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time);

	status = hw.ddp->did_pattern_pass(AFL); //1st check for global failure with the DSQ
	status = hw.ddp->did_pattern_fail(AFR);	//2nd check for local pin failure on each pin card 
	status = hw.ddp->get_pattern_fail_count(failure_count); //max fail count on any pin
	status = hw.ddp->get_pin_fail_count(pin_f_count);		//msUInt 
	status = hw.ddp->get_pattern_cycle_count(cycles);		//UINT32 
	status = hw.ddp->get_history_count(hram_count);
	status = hw.ddp->start_pattern(patt_path, "loop_patt"); //loop pattern to see real t0, c0 at TH
	//---------------------------------------------------------
	//BREAK on wait_pattern_event below
	//scope shows t0, c0 in sync
	//scope shows a0, a1 out of sync w/each other plus t0, c0
	//---------------------------------------------------------
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time);

	//---------------------------------------------
	//synchronize clocks
	//---------------------------------------------
	status = hw.DSQ->synchronize_clocks(alias.DDP_DSQ);//clks only sync if pattern running
	//---------------------------------------------
	//BREAK on synchronize_clocks above then step through to stop();
	//watch a0, a1 align with each other, but delayed ~25nS from t0, c0
	//scope shows t0, c0 in sync
	//clks only sync if pattern running
	//---------------------------------------------
	status = hw.ddp->stop();
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time);

	//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	status = hw.DSQ->initialize(alias.DDP_DSQ);	//AFL stays the same .... SPR
	//status = hw.ddp->set_defaults();			//this clears AFL 
	//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	status = hw.ddp->did_pattern_pass(AFL);					//Global Fail Flag (SPR 133302)
	status = hw.ddp->get_pattern_fail_count(failure_count); //Global Fail Count
	status = hw.ddp->get_pin_fail_count(pin_f_count);		//Per Pin Fail Count

	//check that SCOPE_SYNC is disconnected
	status = hw.ddp->enable_loadboard_clocks();
	//------------------------------------------------------------------------
	//BREAK on then step thru enable_loadboard_clocks(); above
	//scope shows c0 (div 4) t0 (div 1) in sync at 25MHz (DDP Pattern Debugger)
	//scope shows a0 (div 4), a1(div 4) in sync at 25MHz (DDP Pattern Debugger)
	//everybody still in synch, but will go out of sync when A0, A1 reprogrammed.
	//a "hw.DSQ->synchronize_clocks" must be done to sync again.
	//-------------------------------------------------------------------------

	//check Pattern Debugger for HALT_ON_FAIL mode. HRAM should stop on 1st failure.
	//SPR 131882 against HALT_ON_FAIL. So skip for now.
	HRAM_setup(ours->pattern_name, "just_run", 0, hist_mode, use_vector); // 0=offset vector
	status = hw.ddp->start_pattern(patt_path, "just_run"); //intentionally fail the pattern
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time);

	status = hw.ddp->start_pattern(patt_path, "loop_patt"); //loop pattern to see real t0, c0 at TH
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time);

	status = hw.DSQ->get_mclk_frequency(alias.DDP_DSQ, mclk_val,clk_source);
	status = hw.DSQ->get_c0_divider(alias.DDP_DSQ, tset_name, c0_val);
	status = hw.DSQ->get_t0_divider(alias.DDP_DSQ, tset_name, t0_val); 
	status = hw.DSQ->get_a0_divider(alias.DDP_DSQ,a0_val); 
	status = hw.DSQ->get_a1_divider(alias.DDP_DSQ,a1_val); 

	status = hw.ddp->stop();//stops pattern & ka
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time);

	UF.Site.EnableAllSites();
	START_SERIALIZATION;
		UF.Site.DisableSite(SiteI);
		hw.ddp->disable(); //will apply to active ddp sites 
		UF.Site.DisableAllSites();
		UF.Site.EnableSite(SiteI);

		if((clk_source != INTERNAL) || (mclk_val != 100e6) || (c0_val != 4)) { //|| = OR Statement. if either > 0 statement true	
			initialize_status.set_site_value(SiteI,1); //fail
		}else if ((t0_val != 1) || (a0_val != 4) || (a1_val != 4)) {		   // != if not statement   	
			initialize_status.set_site_value(SiteI,1); //fail
		}else{
			initialize_status.set_site_value(SiteI,0);//pass			
		}
		break; //only want 1 site enabled for dlog
	END_SERIALIZATION;

	//1. results from "DSQ->initialize"
	test_num = test_num+1;
	smartDatalog(initialize_status, POWER_UNIT, test_num, pin.DummyPin, DATALOG_AVG);

	//turn all site on
	UF.Site.EnableAllSites();
	hw.ddp->enable();
	status = hw.ddp->stop();

	execute_this = true;
	if (execute_this){
		//changing t0, c0, a0, a1 causes them to go out of sync
		set_timing_tool(ours->timing_file, "Initialize_time", ours->pattern_name, ours->tset_name, load_patt);
	}else{
		status = hw.DSQ->set_c0_divider(alias.DDP_DSQ,patt_path,tset_name,100);
		status = hw.DSQ->set_t0_divider(alias.DDP_DSQ,patt_path,tset_name,50);
		status = hw.DSQ->set_a0_divider(alias.DDP_DSQ,10);
		status = hw.DSQ->set_a1_divider(alias.DDP_DSQ,25);
	}

	//status = hw.ddp->stop();
	HRAM_setup(ours->pattern_name, "loop_patt", 0, hist_mode, use_vector); // 0=offset vector
	status = hw.ddp->halt_pattern();
	status = hw.ddp->stop();		 //cause clks to got out of sync when patt starts again

	status = hw.ddp->start_pattern(patt_path, "loop_patt"); //a0, a1 out of sync with t0,c0 (they were changed)
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time);
	UF.Timer.Delay(0e-3);
	status = hw.DSQ->synchronize_clocks(alias.DDP_DSQ);		//a0, a1 go into sync with t0,c0

	status = hw.ddp->stop();		 //cause clks to got out of sync when patt starts again
	status = hw.ddp->start_pattern(patt_path, "loop_patt"); //a0, a1 out of sync with t0,c0
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time);

	status = hw.DSQ->synchronize_clocks(alias.DDP_DSQ);		//a0, a1 go into sync with t0,c0

	status = hw.ddp->stop(); //cause clks to got out of sync when patt starts again
	status = hw.DSQ->synchronize_clocks(alias.DDP_DSQ);		//a0, a1 supposed to go into sync with t0,c0
	status = hw.ddp->start_pattern(patt_path, "just_run");
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time);
	status = hw.ddp->start_pattern(patt_path, "loop_patt");
	status = hw.DSQ->synchronize_clocks(alias.DDP_DSQ);		//a0, a1 now in sync with t0,c0
	//-------------------------------------------------------
	//BREAK on wait_pattern_event below
	//scope shows t0, c0 in sync
	//scope shows a0, t0 in sync, but delayed 24nS or so
	//-------------------------------------------------------
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time);
	status = hw.ddp->stop();
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time);

	//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	//check DPC Initialize
	//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	//setup levels, timing, load pattern
	set_levels_tool(ours->levels_file);
	set_timing_tool(ours->timing_file, "Time_KJ", ours->pattern_name, ours->tset_name, load_patt);
	HRAM_setup(ours->pattern_name, "fail_check", 0, hist_mode, use_vector); // 0=offset vector

	status = hw.ddp->start_pattern(patt_path, "fail_check"); //intentionally fail the pattern 
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time);

	status = hw.ddp->did_pattern_pass(AFL); //1st check for global failure with the DSQ
	status = hw.ddp->get_pattern_fail_count(failure_count); //max failure count on any pin
	status = hw.ddp->get_pattern_cycle_count(cycles);
	status = hw.ddp->get_history_count(cycles);
	status = hw.ddp->get_pin_fail_count(pin_f_count); //# of failures on each pin

	status = hw.ddp->get_pin_fail_mask(fail_mask); //mask pin failures (enable = 1) or (disabled = 0)
	status = hw.ddp->disable(); //affects active site
	status = hw.ddp->get_pin_fail_mask(fail_mask); //mask pin failures (enable = 1) or (disabled = 0)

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

	status = hw.ddp->did_pattern_fail(AFR);	//2nd check for local pin failure on each pin card 
	status = hw.ddp->get_pin_fail_count(pin_f_count); 
	status = hw.ddp->get_pin_fail_mask(fail_mask);
	status = hw.ddp->enable(); //affects active site

	//2. results from "DSQ->initialize"
	int			pin_num;
	int			int_datalog_val;
	UINT32		uint_datalog_val;
	msDouble	datalog_val_2(pin_group.Compare_Pins);

	for (int pin_num=0; pin_num < 8; pin_num++) {
		test_num = test_num + 1;
		START_SERIALIZATION;
			fail_mask.get_site_pin_sample_value(SiteI,(pin_num+8),0,&int_datalog_val);
			datalog_val_2.set_site_value(SiteI,int_datalog_val);
			smartDatalog(datalog_val_2,	POWER_UNIT, test_num,(pin_num+8),DATALOG_AVG);
		END_SERIALIZATION;
	}

	//3. results from "DPC->initialize"
	for (int pin_num=0; pin_num < 8; pin_num++) {
		test_num = test_num + 1;
		START_SERIALIZATION;
			pin_f_count.get_site_pin_sample_value(SiteI,(pin_num+8),0,&uint_datalog_val);
			datalog_val_2.set_site_value(SiteI,int_datalog_val);
			smartDatalog(datalog_val_2,	POWER_UNIT, test_num,(pin_num+8),DATALOG_AVG);
		END_SERIALIZATION;
	}
	use_vate7_1 = false;
	if (use_vate7_1){
		//--------------------------------------------
		//check out API release_patterns_and_waveforms
		//--------------------------------------------
		set_levels_tool(ours->levels_file);
		set_timing_tool(ours->timing_file, "Time_KJ", ours->pattern_name, ours->tset_name, load_patt);
		status = hw.ddp->start_pattern(patt_path, "just_run"); //intentionally fail the pattern
		status = hw.ddp->wait_pattern_event(cleanup,exec,p_time);

		status = hw.ddp->did_pattern_pass(AFL); //1st check for global failure with the DSQ
		status = hw.ddp->did_pattern_fail(AFR);	//2nd check for local pin failure on each pin card 
		status = hw.ddp->get_pattern_fail_count(failure_count); //max fail count on any pin
		status = hw.ddp->get_pin_fail_count(pin_f_count);		//msUInt 
		status = hw.ddp->get_pattern_cycle_count(cycles);		//UINT32 
		status = hw.ddp->get_history_count(hram_count);

		//vcd_file = "Waveforms";
		strcat(proj_path, vcd_file);

						//length,svcd location,create layout, layout location
		//status = hw.ddp->save_pattern_results_vcd(cycles,proj_path,true,proj_path);//use this to get hram_count

		hw.ddp->release_patterns_and_waveforms(); //unloads patterns and deallocates all send/recv waveform
		//open DDP Pattern Debugger. try and load pattern. since patterns are released nothing loads 

		//------------------ get fail data  ------------
		//!!!!!!!!!!!!!!! Fails to be reset !!!!!!!!!!!!
		status = hw.ddp->wait_pattern_event(cleanup,exec,p_time);
		status = hw.ddp->did_pattern_pass(AFL); //1st check for global failure with the DSQ (SPR 133302)
		status = hw.ddp->did_pattern_fail(AFR);	//2nd check for local pin failure on each pin card 
		status = hw.ddp->get_pattern_fail_count(failure_count); //max failure count on any pin
		status = hw.ddp->get_pattern_cycle_count(cycles);
		status = hw.ddp->get_history_count(cycles);
		status = hw.ddp->get_pin_fail_count(pin_f_count);		//# of failures on each pin
	}

	// wrap it up
	load_patt = true;	
	set_timing_tool(ours->timing_file, "Initialize_time", ours->pattern_name, ours->tset_name, load_patt);
	load_patt = false;
	hw.ddp->set_pin_control(pin_group.Drive_Pins,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_LOW);
	status = hw.ddp->disconnect();
	status = hw.ddp->disconnect_all(pin_group.All_Digital_Pins); //verified with visualISE
	status = hw.ddp->disable_loadboard_clocks();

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

	//check detail failures
	//status = hw.ddp->read_pattern_result(AFR,first_fail,dlog_data,first_cyc_fail,first_loop_count,seq_flags,hram_index);
									//	  1			 2		   3		  4				 5				6			7
}
