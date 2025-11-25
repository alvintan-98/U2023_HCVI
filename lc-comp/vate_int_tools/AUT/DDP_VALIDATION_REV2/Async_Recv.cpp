//==============================================================================
// Async_Recv.cpp (User function)
//
//	void Async_Recv_user_init(test_function& func)
//	void Async_Recv(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Async_Recv.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Async_Recv_user_init(test_function& func)
{
	Async_Recv_params *ours;
	ours = (Async_Recv_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Async_Recv(test_function& func)
{
	// The two lines below must be the first two in the function.
	Async_Recv_params *ours;
	ours = (Async_Recv_params *)func.params;

	msDouble		datalog_val(pin.DummyPin), zeros(pin.DummyPin), ones(pin.DummyPin), alternate(pin.DummyPin);
	char			proj_path[180]	= "";
	char			dir_name[20]	= {"Data_Files\\"};
	char			dir_pattern[20]= {"Patterns\\"};
	char			patt_path[180] = "";
	char			patt_name[20]  = "";
	char			tset_name[30]	= "TSET3";
	char			patt_list[180] = "";

	char			time_file[20]	= "DDP_TT.txt";
	char			time_path[180]	= "";			    //
	char			test_name[25]	= "Async_Recv       ";

	UINT32			failure_count;
	double			p_time;
	bool			p_flag, use_vector = true,
					test_arec = true;
	unsigned int	test_num = 0;
	msBool			f_flag(pin.DummyPin);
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

	//setup levels, timing, load pattern
	set_levels_tool(ours->levels_file);
	load_patt = true;
	if (test_arec){
		set_timing_tool(ours->timing_file, "AREC_mode", ours->pattern_name, ours->tset_name, load_patt);
	}
	else{
		set_timing_tool(ours->timing_file, "Time_KJ", ours->pattern_name, ours->tset_name, load_patt);
	}
	load_patt = false;
	p_time = 50*1e-6; //pattern run time 
	//-----------------------------------------------------------------------------------------
	//--------------- setup Async Recv ------------------------------------------------------
	//-----------------------------------------------------------------------------------------
	DDP_WF_TYPE_e		wave_type;
	DDP_WF_HANDLE		arec_handle;
	DDP_WF_TRIGGER_e	trig_type;
	
	UINT32		samp		= 13, 
				bits_samp	= 7, //DDP15..DDP9
				offset		= 0,
				count		= samp;
	msBool		inverted	 (pin_group.Async_Strobe); 
	msUInt		ms_blank_data(pin.DummyPin, samp),
				ms_arec_data (pin.DummyPin, samp),
				ms_read_count(pin.DummyPin);
	msUShort	ms_arec_status(pin.DummyPin);
	msUInt		ms_r_data(pin.DummyPin,8);
	inverted = false;
	wave_type = DDP_WF_ASYNC_RECEIVE; 
	trig_type = DDP_PATTERN;

	ms_blank_data.set_site_pin_sample_value(1,pin.DummyPin,0,0x0000);//0
	ms_blank_data.set_site_pin_sample_value(1,pin.DummyPin,1,0x0011);//17
	ms_blank_data.set_site_pin_sample_value(1,pin.DummyPin,2,0x0022);//34
	ms_blank_data.set_site_pin_sample_value(1,pin.DummyPin,3,0x0000);//0
	ms_blank_data.set_site_pin_sample_value(1,pin.DummyPin,4,0x0022);//34
	ms_blank_data.set_site_pin_sample_value(1,pin.DummyPin,5,0x0011);//17
	ms_blank_data.set_site_pin_sample_value(1,pin.DummyPin,6,0x0022);//34
	ms_blank_data.set_site_pin_sample_value(1,pin.DummyPin,7,0x0000);//0
	ms_blank_data.set_site_pin_sample_value(1,pin.DummyPin,8,0x0000);//0

	ms_blank_data.set_site_pin_sample_value(2,pin.DummyPin,0,0x0011);//17
	ms_blank_data.set_site_pin_sample_value(2,pin.DummyPin,1,0x0022);//34
	ms_blank_data.set_site_pin_sample_value(2,pin.DummyPin,2,0x0000);//0
	ms_blank_data.set_site_pin_sample_value(2,pin.DummyPin,3,0x0022);//34
	ms_blank_data.set_site_pin_sample_value(2,pin.DummyPin,4,0x0011);//17
	ms_blank_data.set_site_pin_sample_value(2,pin.DummyPin,5,0x0022);//34
	ms_blank_data.set_site_pin_sample_value(2,pin.DummyPin,6,0x0000);//0
	ms_blank_data.set_site_pin_sample_value(2,pin.DummyPin,7,0x0022);//34
	ms_blank_data.set_site_pin_sample_value(2,pin.DummyPin,8,0x0022);//34

	ms_blank_data.set_site_pin_sample_value(3,pin.DummyPin,0,0x0000);//0
	ms_blank_data.set_site_pin_sample_value(3,pin.DummyPin,1,0x0000);//0
	ms_blank_data.set_site_pin_sample_value(3,pin.DummyPin,2,0x0011);//17
	ms_blank_data.set_site_pin_sample_value(3,pin.DummyPin,3,0x0022);//34
	ms_blank_data.set_site_pin_sample_value(3,pin.DummyPin,4,0x0000);//0
	ms_blank_data.set_site_pin_sample_value(3,pin.DummyPin,5,0x0022);//34
	ms_blank_data.set_site_pin_sample_value(3,pin.DummyPin,6,0x0011);//17
	ms_blank_data.set_site_pin_sample_value(3,pin.DummyPin,7,0x0022);//34
	ms_blank_data.set_site_pin_sample_value(3,pin.DummyPin,8,0x0022);//34

	status = hw.ddp->define_receive_waveform("async_memory", wave_type, samp, pin_group.Async_Compare, bits_samp, arec_handle);
	status = hw.ddp->load_waveform(arec_handle, ms_blank_data, offset, count);
	status = hw.ddp->read_waveform(arec_handle, ms_arec_data,  offset, count); //*****ONLY SITE 1 LOADS **********

	PATTERN_EXECUTION_STATE_e	exec;
	FAIL_MODE_RESPONSE_e		fail_mode; 
	HISTORY_MODE_e				hist_mode;

	//setup HRAM 
	hist_mode = HISTORY_LOG_ALL_CYCLES;
	HRAM_setup(ours->pattern_name, ours->label_name, 0, hist_mode, use_vector); // 0=offset vector

	//setup fail mem
	fail_mode = CONTINUE_ON_FAIL; // HALT_ON_FAIL;
	status = hw.ddp->unmask_fails(pin_group.Async_Compare);
	status = hw.ddp->clear_fails(pin_group.Async_Compare);
	status = hw.ddp->set_fail_mode(fail_mode);

	status = hw.ddp->unmask_fails(pin_group.Async_Strobe);
	status = hw.ddp->clear_fails(pin_group.Async_Strobe);
	status = hw.ddp->set_fail_mode(fail_mode);

	hw.ddp->set_pin_control(pin_group.Drive_Pins,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_LOW);

	//------------------------------------------- 
	//check out Asynchronous Recveive
	//-------------------------------------------
	hw.ddp->config_waveform_strobe(arec_handle,pin.DD_CH16, inverted); //kb
	//!!!!WARNING loses execution pntr on pin_group!!!! 

	if (trig_type==DDP_PIN){ 
		hw.ddp->arm_waveform(arec_handle, trig_type, pin.DD_CH1);//trigger pin (enables strobe when pin goes hi)
	}else{	
		hw.ddp->arm_waveform(arec_handle, trig_type);//trigger pin (enables strobe when pin goes hi)
	}
	/////////////////
	//check all zeros 
	/////////////////
	status = hw.ddp->start_pattern(patt_path,ours->label_name);
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time);

	status = hw.ddp->read_waveform (arec_handle, ms_arec_data, offset, count); //10-12 same data there that was loaded above
	status = hw.ddp->query_waveform(arec_handle, ms_arec_status, ms_read_count);

	//------------------ get fail data  ------------
	status = hw.ddp->did_pattern_pass(p_flag);
	status = hw.ddp->get_pattern_fail_count(failure_count);
	status = hw.ddp->did_pattern_fail(f_flag);

	unsigned int	int_datalog_val;
	double			s_fail = 0;
	
	// SITE LOOP - Zeros
	zeros = 1;//init
	s_fail	= 0;

	for (samp_num=0; samp_num < samp; samp_num++) {
		START_SERIALIZATION;
			ms_arec_data.get_site_pin_sample_value_by_index(SiteI, 0, samp_num,&int_datalog_val);
			if (int_datalog_val == 0){
				zeros.set_site_value(SiteI,0);//pass
			}else{
				zeros.set_site_value(SiteI,1);//fail
				s_fail = 1;
			}
		END_SERIALIZATION;
			if (s_fail == 1)
				break; //a site failed, get out of loop completely
	}
	smartDatalog(zeros, POWER_UNIT, ++test_num, pin.DummyPin, DATALOG_AVG);//1

	/////////////////
	//check all ones 
	////////////////
	if (trig_type==DDP_PIN){ 
		hw.ddp->arm_waveform(arec_handle, trig_type, pin.DD_CH1);//DD_CH1 ....trigger pin (enables strobe when pin goes hi)
	}else{	
		hw.ddp->arm_waveform(arec_handle, trig_type);//trigger pin (enables strobe when pin goes hi)
	}
	hw.ddp->config_waveform_strobe(arec_handle,pin.DD_CH16, inverted); //kb

	HRAM_setup(ours->pattern_name, "async_ones", 0, hist_mode, use_vector); // 0=offset vector

	status = hw.ddp->start_pattern(patt_path,"async_ones"); 
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time);
	status = hw.ddp->read_waveform (arec_handle, ms_arec_data, offset, count); //10-12 same data there that was loaded above
	status = hw.ddp->did_pattern_pass(p_flag);

	// SITE LOOP - Ones
	ones	= 1;//init
	s_fail	= 0;

	for (samp_num=0; samp_num < samp; samp_num++) {
		START_SERIALIZATION;
			ms_arec_data.get_site_pin_sample_value_by_index(SiteI, 0, samp_num,&int_datalog_val);
			if (int_datalog_val == 127){
				ones.set_site_value(SiteI,0);//pass
			}else{
				ones.set_site_value(SiteI,1);//fail
				s_fail = 1;
			}
		END_SERIALIZATION;
			if (s_fail == 1)
				break; //a site failed, get out of loop completely
	}

	smartDatalog(ones, POWER_UNIT, ++test_num, pin.DummyPin, DATALOG_AVG);//2
	////////////////////////
	//check alternating data
	////////////////////////
	status = hw.ddp->load_waveform(arec_handle, ms_blank_data, offset, count);
	status = hw.ddp->read_waveform(arec_handle, ms_arec_data,  offset, count); 

	if (trig_type==DDP_PIN){ 
		hw.ddp->arm_waveform(arec_handle, trig_type, pin.DD_CH1);//trigger pin (enables strobe when pin goes hi)
	}else{	
		hw.ddp->arm_waveform(arec_handle, trig_type);//trigger pin (enables strobe when pin goes hi)
	}
	hw.ddp->config_waveform_strobe(arec_handle,pin.DD_CH16, inverted); //kb

	HRAM_setup(ours->pattern_name, "async_alternate", 0, hist_mode, use_vector); // 0=offset vector

	status = hw.ddp->start_pattern(patt_path,"async_alternate"); 
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time);
	status = hw.ddp->read_waveform (arec_handle, ms_arec_data, offset, count); //10-12 same data there that was loaded above

	// SITE LOOP - Alternate
	alternate	= 1;//init
	s_fail		= 0;

	for (samp_num=0; samp_num < samp; samp_num++) {
		START_SERIALIZATION;
			ms_arec_data.get_site_pin_sample_value_by_index(SiteI, 0, samp_num,&int_datalog_val);
			if (int_datalog_val == 127){
				alternate.set_site_value(SiteI,0);//pass
			}else if (int_datalog_val == 0){
				alternate.set_site_value(SiteI,0);//pass
			}else{
				alternate.set_site_value(SiteI,1);//fail
				s_fail = 1;
			}
		END_SERIALIZATION;
			if (s_fail == 1)
				break; //a site failed, get out of loop completely
	}
	smartDatalog(alternate, POWER_UNIT, ++test_num, pin.DummyPin, DATALOG_AVG);//3

	////////////////////
	//check walking data
	////////////////////
	if (trig_type==DDP_PIN){ 
		hw.ddp->arm_waveform(arec_handle, trig_type, pin.DD_CH1);//trigger pin (enables strobe when pin goes hi)
	}else{	
		hw.ddp->arm_waveform(arec_handle, trig_type);//trigger pin (enables strobe when pin goes hi)
	}
	hw.ddp->config_waveform_strobe(arec_handle,pin.DD_CH16, inverted); //kb

	HRAM_setup(ours->pattern_name, "async_walk", 0, hist_mode, use_vector); // 0=offset vector

	status = hw.ddp->start_pattern(patt_path,"async_walk");
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time);
	status = hw.ddp->read_waveform (arec_handle, ms_arec_data, offset, count); //10-12 same data there that was loaded above

	// SITE LOOP - DLOG multisite array (8 elements) "msUInt ms_r_data(pin.DummyPin,8)"
	datalog_val = 0;
	for (samp_num=0; samp_num < samp; samp_num++) {
		test_num = test_num + 1;
		START_SERIALIZATION;
			ms_arec_data.get_site_pin_sample_value_by_index(SiteI, 0, samp_num,&int_datalog_val);
			datalog_val.set_site_value(SiteI,int_datalog_val);
			smartDatalog(datalog_val, POWER_UNIT, test_num, pin.DummyPin, DATALOG_AVG);
		END_SERIALIZATION;
	}

	// wrap it up
	UF.Site.EnableAllSites();
	if (test_arec)
	{
		hw.ddp->release_waveform(arec_handle);
	}
	status = hw.ddp->halt_pattern();
	status = hw.ddp->unload_pattern(patt_path);

	status = hw.ddp->connect();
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
		close_tt_file = true; //WARNING set true if last test being run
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

	//=========================================================}

}
