//==============================================================================
// Run_Func_Patt.cpp (User function)
//
//	void Run_Func_Patt_user_init(test_function& func)
//	void Run_Func_Patt(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Run_Func_Patt.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Run_Func_Patt_user_init(test_function& func)
{
	Run_Func_Patt_params *ours;
	ours = (Run_Func_Patt_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Run_Func_Patt(test_function& func)
{
	// The two lines below must be the first two in the function.
	Run_Func_Patt_params *ours;
	ours = (Run_Func_Patt_params *)func.params;

	msDouble datalog_val(pin.DummyPin),datalog_val_1(pin.DummyPin);
	msDouble datalog_val_2(pin_group.Compare_Pins);
	char proj_path[180]	= "";
	char dir_name[20]	= {"Data_Files\\"};
	char dir_pattern[20]= {"Patterns\\"};
	char patt_path[180] = "";
	char patt_name[20]  = "";
	char tset_name[30]	= "Timing_acqm"; 
	char patt_list[180] = "";

	char time_file[20]  = "DDP_TT.txt";
	char time_path[180] = "";
	char test_name[25]	= "Parallel_Send_Acq";

	UINT32				failure_count, cycles, stop_vect;
	bool				p_flag, use_vector = true;
	unsigned int		test_num = 0;
	msBool				f_flag(pin.DummyPin),
						cState(pin.DD_CH1); 
	msUInt				pin_f_count(pin_group.Compare_Pins);
	msDouble			T_Time(pin.DummyPin);// test time

	double				mclk = 100e6, c0=100, t0=1, drva=0, drvb=1e-6, cmpa=450e-9, cmpb=550e-9;

	UF.FlowManagement.GetProjectDirectoryLocation(proj_path, 100);
	strcat(proj_path, dir_name); //strcat: concatenate strings
	strcat(patt_path, proj_path); 
	strcat(patt_path, dir_pattern);
	strcat(patt_path, ours->pattern_name);

	//start timer
	//write_time_file = true;
	tm1 = UF.Timer.GetTimeMarker(0);

	hw.ddp->unmask_fails(pin_group.Compare_Pins);

	execute_this = false;
	if (execute_this)
	{
		UF.Site.EnableAllSites();
		UF.Site.DisableSite(1);
		UF.Site.DisableSite(3);
		hw.ddp->disable(); //will apply to active ddp sites (2)
		UF.Site.EnableSite(1);
		UF.Site.DisableSite(2);
		UF.Site.EnableSite(3);
	}

	//setup levels
	set_levels_tool(ours->levels_file);
	timing_with_api = ours->use_api_timing; 
	if (timing_with_api){
		//load pattern
		status = hw.ddp->load_pattern(patt_path);
		status = hw.ddp->select_pattern(patt_path);

		//setup timing
		set_timing_api(ours->timing_file, ours->pattern_name, tset_name, mclk, c0, t0, drva,drvb,cmpa,cmpb);
		t0=20;//t0 period = 20us (50KHz)
		drva = 0;
		drvb = 20e-6;
		cmpa = 20e-6*0.45;
		cmpb = 20e-6*0.55;
		set_timing_api(ours->timing_file, ours->pattern_name, "Cadence_chg", mclk, c0, t0, drva,drvb,cmpa,cmpb);

		//setup formating
		DDP_DRIVE_DATA_FORMAT_e format;
		format = NRZ;
		status = hw.ddp->set_data_format(pin_group.Drive_Pins,format);
		format = OFF;
		status = hw.ddp->set_data_format(pin_group.Compare_Pins,format);

	}else{
		tm_start = UF.Timer.GetTimeMarker(0); // time 0	datalog_val_2 = 0;
		load_patt = true;
		set_timing_tool(ours->timing_file, "Time_KJ", ours->pattern_name, tset_name, load_patt);
		load_patt = false;
		tm_stop = UF.Timer.GetTimeMarker(0);
		timval  = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);// measured time
	}

	test_num = test_num+1;
	T_Time.set_value(timval); //elapse time from when tm was started above
	smartDatalog(T_Time, POWER_MILLI, test_num, pin.DummyPin);
	
	//-----------------------------------------------------------------------------------------
	//--------------- setup Digital Send ------------------------------------------------------
	//-----------------------------------------------------------------------------------------
	DDP_WF_HANDLE		send_handle;
	DDP_WF_TYPE_e		wave_type;
	DDP_WF_TRIGGER_e	trig_type;

	msWaveForm	s_data(pin.DummyPin,8,RRECT,"send_memory"); //only DummyPin & RRECT supported in WaveForms arrays
	msUInt		ms_s_data(pin.DummyPin,8), ms_r_data(pin.DummyPin,8), read_count(pin.DummyPin);
	msUShort	send_status(pin.DummyPin);
	UINT32		samp = 8, bits_samp	= 8, offset = 0, count = 8;

	// SITE LOOP
	START_SERIALIZATION;
		ms_s_data.set_site_pin_sample_value(SiteI,pin.DummyPin,0,0x0001); //1
		ms_s_data.set_site_pin_sample_value(SiteI,pin.DummyPin,1,0x0002); //2
		ms_s_data.set_site_pin_sample_value(SiteI,pin.DummyPin,2,0x0004); //4
		ms_s_data.set_site_pin_sample_value(SiteI,pin.DummyPin,3,0x0008); //8
		ms_s_data.set_site_pin_sample_value(SiteI,pin.DummyPin,4,0x0010); //16
		ms_s_data.set_site_pin_sample_value(SiteI,pin.DummyPin,5,0x0020); //32
		ms_s_data.set_site_pin_sample_value(SiteI,pin.DummyPin,6,0x0040); //64
		ms_s_data.set_site_pin_sample_value(SiteI,pin.DummyPin,7,0x0080); //128
	END_SERIALIZATION;

	wave_type	= DDP_WF_PARALLEL;
	trig_type	= DDP_PATTERN_NEXT;//DDP_PATTERN_START
	samp		= 8;
	bits_samp	= 8;
	offset		= 0;
	count		= 8; //NOT THE COUNT IN "query_waveform" API
	ms_r_data	= 1; // init for debug

	status = hw.ddp->define_send_waveform("send_me", wave_type, samp, pin_group.Drive_Pins, bits_samp, send_handle); 
	//opens Drive_Pins DUT and DRIVER relay. get closed with hw.ddp->arm_waveform
	status = hw.ddp->load_waveform (send_handle, ms_s_data, offset, count);
	status = hw.ddp->load_waveform (send_handle, ms_s_data, offset, 6);
	status = hw.ddp->read_waveform (send_handle, ms_r_data, offset, count); //causes big trouble when sites are disabled
	status = hw.ddp->query_waveform(send_handle, send_status, read_count);
	status = hw.ddp->arm_waveform  (send_handle, offset, count, trig_type); //closes DUT, DRIVER relay

	//-----------------------------------------------------------------------------------------
	//--------------- setup Digital Recv ------------------------------------------------------
	//-----------------------------------------------------------------------------------------
	DDP_WF_HANDLE recv_handle;

	msWaveForm	blank_data(pin.DummyPin,8,RRECT,"acq_memory"); //only DummyPin & RRECT supported in WaveForms arrays
	msUInt		ms_blank_data(pin.DummyPin,8);
	msUShort	recv_status(pin.DummyPin);

	wave_type		= DDP_WF_PARALLEL;
	blank_data		= 0; //msWaveForm
	ms_blank_data	= 0; //msUInt
	samp			= 8;
	bits_samp		= 8;
	offset			= 0;
	count			= 8;

	//status = hw.ddp->connect(pin_group.Drive_Pins);
	status = hw.ddp->define_receive_waveform("acq_memory" , wave_type, samp, pin_group.Compare_Pins, bits_samp, recv_handle);
	status = hw.ddp->load_waveform(recv_handle, ms_blank_data, offset, count); 
	status = hw.ddp->read_waveform(recv_handle, ms_r_data, offset, count);
	status = hw.ddp->arm_waveform(recv_handle,offset,count);
	//------------------------------------------------------------------------------------------

	PATTERN_EXECUTION_STATE_e	exec;
	FAIL_MODE_RESPONSE_e		fail_mode; 
	HISTORY_MODE_e				hist_mode;
	COMPARATOR_ID_e				cID; //enums available: VOH (high comparator), VOL (low comparator)

	//------------------ setup fail mem ------------
	fail_mode = CONTINUE_ON_FAIL; // HALT_ON_FAIL;
	status = hw.ddp->clear_fails(pin_group.Compare_Pins);
	status = hw.ddp->set_fail_mode(fail_mode);
	UF.Timer.Delay(0.01);

	//------------------ setup HRAM ------------
	hist_mode = HISTORY_LOG_ALL_CYCLES;
	HRAM_setup(ours->pattern_name, ours->label_name, 0, hist_mode, use_vector); // 0=offset vector
//	HRAM_setup(ours->pattern_name, ours->label_name, 0, hist_mode, use_vector); // 0=offset vector
	if(ours->force_patt_fail){
		//------------------ check out cycle count problem ----
		UF.Timer.Delay(0.1);

		status = hw.ddp->set_history_trigger(patt_path,"mike_exp"); //req'd for 'get_pattern_stop_vector_number' API
		status = hw.ddp->run_pattern(patt_path,"mike_exp",exec,1);	//just_run mike_exp pos_pulse

		//------------------ get fail data ------------
		status = hw.ddp->did_pattern_pass(p_flag);
		status = hw.ddp->get_pattern_fail_count(failure_count);		//max fail count on any pin
		status = hw.ddp->did_pattern_fail(f_flag);					//msBool  
		status = hw.ddp->get_pin_fail_count(pin_f_count);			//msUInt 
		status = hw.ddp->get_pattern_stop_vector_number(stop_vect);	//UINT32 
		status = hw.ddp->get_pattern_cycle_count(cycles);			//UINT32  
	}
	else{
		tm_start = UF.Timer.GetTimeMarker(0);
		status = hw.ddp->start_pattern(patt_path,ours->label_name); 

		tm_stop = UF.Timer.GetTimeMarker(0);
		timval  = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);// measured time

		//------------------ get fail data  ------------
		tm_start = UF.Timer.GetTimeMarker(0);
		status = hw.ddp->did_pattern_pass(p_flag);
		tm_stop = UF.Timer.GetTimeMarker(0);
		timval  = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);// measured time

		tm_start = UF.Timer.GetTimeMarker(0);
		status = hw.ddp->get_pattern_fail_count(failure_count);		//max fail count on any pin
		tm_stop = UF.Timer.GetTimeMarker(0);
		timval  = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);// measured time

		tm_start = UF.Timer.GetTimeMarker(0);
		status = hw.ddp->did_pattern_fail(f_flag);					//msBool 
		tm_stop = UF.Timer.GetTimeMarker(0);
		timval  = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);// measured time

		tm_start = UF.Timer.GetTimeMarker(0);
		status = hw.ddp->get_pin_fail_count(pin_f_count);			//msUInt 
		tm_stop = UF.Timer.GetTimeMarker(0);
		timval  = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);// measured time

		tm_start = UF.Timer.GetTimeMarker(0);
		status = hw.ddp->get_pattern_stop_vector_number(stop_vect);	//UINT32 
		tm_stop = UF.Timer.GetTimeMarker(0);
		timval  = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);// measured time

		tm_start = UF.Timer.GetTimeMarker(0);
		status = hw.ddp->get_pattern_cycle_count(cycles);			//UINT32  
		tm_stop = UF.Timer.GetTimeMarker(0);
		timval  = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);// measured time
	}
	//------------------ get receive memory ------------------ 
	status = hw.ddp->query_waveform(send_handle, send_status, read_count);
	status = hw.ddp->read_waveform (recv_handle, ms_r_data, offset, count); //ms_blank_data

	// SITE LOOP - DLOG multisite array (8 elements) "msUInt ms_r_data(pin.DummyPin,8)"
	unsigned int int_datalog_val;
	datalog_val = 0;

	for (samp_num=0; samp_num < samp; samp_num++) {
		test_num = test_num + 1;
		START_SERIALIZATION;
			ms_r_data.get_site_pin_sample_value_by_index(SiteI, 0, samp_num,&int_datalog_val);
			datalog_val.set_site_value(SiteI,int_datalog_val);
			smartDatalog(datalog_val, POWER_UNIT, test_num, pin.DummyPin, DATALOG_AVG);
		END_SERIALIZATION;
	}

	// SITE LOOP - DLOG multisite (single element) "msUInt pin_f_count(pin_group.Compare_Pins)"
	datalog_val_2 = 0;

	for (int pin_num=0; pin_num < 8; pin_num++) {
		test_num = test_num + 1;
		START_SERIALIZATION;
			pin_f_count.get_site_pin_sample_value(SiteI,(pin_num+8),0,&int_datalog_val);
			datalog_val_2.set_site_value(SiteI,int_datalog_val);
			smartDatalog(datalog_val_2,	POWER_UNIT, test_num,(pin_num+8),DATALOG_AVG);
		END_SERIALIZATION;
	}

	//----------------------------------------------------------
	// modify pattern and micro code
	//----------------------------------------------------------
	status = hw.ddp->start_pattern(patt_path,ours->label_name); //just check'n it
	//t0_div = 20;
	//set_timing_tool(ours->timing_file, "Time_KJ", ours->pattern_name, "Cadence_chg", load_patt);

	bool chng_tset = true;
	modify_micro_code(chng_tset, ours->pattern_name);
	
	//------------------ setup fail mem ------------
	fail_mode = CONTINUE_ON_FAIL; // HALT_ON_FAIL;
	status = hw.ddp->clear_fails(pin_group.Compare_Pins);
	status = hw.ddp->set_fail_mode(fail_mode);

	//------------------ setup HRAM ------------
	hist_mode = HISTORY_LOG_ALL_CYCLES;
	HRAM_setup(ours->pattern_name, ours->label_name, 0, hist_mode, use_vector); // 0=offset vector

	//------------------ clear out fail flags
	status=hw.ddp->clear_fails(pin_group.Compare_Pins);
	status = hw.ddp->did_pattern_fail(f_flag);

	exec = PATTERN_EXECUTION_STATE_PAUSED;
	status = hw.ddp->start_pattern(patt_path,ours->label_name); //just_run  mike_exp
	status = hw.ddp->wait_pattern_event(cleanup,exec,10);
	status = hw.ddp->get_pattern_execution_state(exec);

	//------------------ get fail data  ------------
	status = hw.ddp->did_pattern_pass(p_flag);					//supposed to fail
	status = hw.ddp->get_pattern_fail_count(failure_count);		//lucky 7
	status = hw.ddp->did_pattern_fail(f_flag);
	status = hw.ddp->get_pin_fail_count(pin_f_count);
	status = hw.ddp->get_pattern_stop_vector_number(stop_vect); //6
	status = hw.ddp->get_pattern_cycle_count(cycles);			//27 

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
	//---------------------------------------------------
	//----------------- get compare results -------------
	//---------------------------------------------------
	hw.ddp->set_pin_control(pin.DD_CH1,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_HIGH);
	cID = VOH;
	hw.ddp->get_compare_result(pin.DD_CH1,cID,cState); //just debugg'n

	test_num = test_num + 1;
	smartDatalog(cState,POWER_UNIT, test_num, pin.DD_CH1, DATALOG_AVG);

	cID = VOL;
	hw.ddp->get_compare_result(pin.DD_CH1,cID,cState); //just debugg'n

	test_num = test_num + 1;
	smartDatalog(cState,POWER_UNIT, test_num, pin.DD_CH1, DATALOG_AVG);

	hw.ddp->set_pin_control(pin.DD_CH1,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_LOW);
	cID = VOH;
	hw.ddp->get_compare_result(pin.DD_CH1,cID,cState); //just debugg'n
	test_num = test_num + 1;
	smartDatalog(cState,POWER_UNIT, test_num, pin.DD_CH1, DATALOG_AVG);

	cID = VOL;
	hw.ddp->get_compare_result(pin.DD_CH1,cID,cState); //just debugg'n

	test_num = test_num + 1;
	smartDatalog(cState,POWER_UNIT, test_num, pin.DD_CH1, DATALOG_AVG);

	UF.Timer.Delay(0.001);
	hw.ddp->set_pin_control(pin_group.Drive_Pins,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_HIGH);//presets pin
	hw.ddp->set_pin_control(pin_group.Drive_Pins,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_LOW); //presets pin

	// wrap it up
	UF.Site.EnableAllSites(); 

	//t0_div = 1; //reset the time from t0_div = 20
	set_timing_tool(ours->timing_file, "Time_KJ", ours->pattern_name, "Timing_acqm", load_patt);

	hw.ddp->abort_waveform(recv_handle); 

	hw.ddp->release_waveform(recv_handle);
	hw.ddp->release_waveform(send_handle);

	status = hw.ddp->halt_pattern();
	status = hw.ddp->unload_pattern(patt_path); //have to unload to reload pattern
	status = hw.ddp->load_pattern(patt_path);	// reload as patt was "modified"

	hw.ddp->set_pin_control(pin_group.Drive_Pins,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_HIGH);
	status = hw.ddp->disconnect_all(pin_group.All_Digital_Pins); //verified with visualISE
	status = hw.ddp->unload_pattern(patt_path);

	//=========================================================
	//stop timer and calc time difference, d1
	//=========================================================
	tm2 = UF.Timer.GetTimeMarker(0);
	d1  = UF.Timer.TimeMarkerDelta(tm1, tm2);

	strcat(time_path, proj_path); //strcat: concatenate strings
	strcat(time_path, time_file);
	strcat(test_name,"\t%f \n"); //t=tab n=nothing %f=decimal when writing to file
	//write_time_file = false;
	if (write_time_file){
		close_tt_file = false; //WARNING set true if last test being run
		write_this_file(time_path, test_name, d1);
	}else{
		printf(test_name,d1);//print to testdbg2 window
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
	//printf("Parallel_Send_Acq = %g\n", timval);//n=new line
}
