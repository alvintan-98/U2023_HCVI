//==============================================================================
// Wide_Patt.cpp (User function)
//
//	void Wide_Patt_user_init(test_function& func)
//	void Wide_Patt(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Wide_Patt.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Wide_Patt_user_init(test_function& func)
{
	Wide_Patt_params *ours;
	ours = (Wide_Patt_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Wide_Patt(test_function& func)
{
	// The two lines below must be the first two in the function.
	Wide_Patt_params *ours;
	ours = (Wide_Patt_params *)func.params;

	msDouble datalog_val_2(pin_group.Compare_Pins);
	char			proj_path[180]	= "";
	char			dir_name[20]	= {"Data_Files\\"};
	char			dir_pattern[20]= {"Patterns\\"};
	char			patt_path[180] = "";
	char			patt_name[20]  = "";
	char			tset_name[30]	= "T1";
	char			patt_list[180] = "";

	char			time_file[20]	= "DDP_TT.txt";
	char			time_path[180]	= "";			    //
	char			test_name[25]	= "Wide_Patt        ";

	UINT32			failure_count, cycles, stop_vect;
	bool			p_flag, use_vector = true;
	msBool			f_flag(pin.DummyPin);
	unsigned int	test_num = 0;
	msUInt			pin_f_count(pin_group.Compare_Pins);
	double			p_time;
	msDouble		T_Time(pin.DummyPin);// test time


	UF.FlowManagement.GetProjectDirectoryLocation(proj_path, 100);
	strcat(proj_path, dir_name); //strcat: concatenate strings
	strcat(patt_path, proj_path);
	strcat(patt_path, dir_pattern);
	strcat(patt_path, ours->pattern_name);

	PATTERN_EXECUTION_STATE_e exec;
	FAIL_MODE_RESPONSE_e fail_mode; 
	HISTORY_MODE_e hist_mode;

	//===========
	//start timer
	//===========
	tm1 = UF.Timer.GetTimeMarker(0);
	UF.Timer.Delay(2e-3);

	hw.ddp->unmask_fails(pin_group.Compare_Pins);

	//-----------------------------------------------------------------------------------------
	//--------------- setup Digital Send ------------------------------------------------------
	//-----------------------------------------------------------------------------------------
	DDP_WF_HANDLE send_handle;
	DDP_WF_TYPE_e wave_type;
	DDP_WF_TRIGGER_e trig_type;
	char send_wave_name[100] = "wide_send";

	msWaveForm	s_data(pin.DummyPin,8,RRECT,send_wave_name); //only DummyPin & RRECT supported in WaveForms arrays
	msUInt		ms_s_data(pin.DummyPin,8), ms_r_data(pin.DummyPin,8), read_count(pin.DummyPin);
	msUShort	send_status(pin.DummyPin);
	UINT32		samp = 8, bits_samp	= 8, offset = 0, count = 8;

	// SITE LOOP
	START_SERIALIZATION;
		ms_s_data.set_site_pin_sample_value(SiteI,pin.DummyPin,0,0xAAAA); //1010 1010 1010 1010
		ms_s_data.set_site_pin_sample_value(SiteI,pin.DummyPin,1,0x5555); //0101 0101 0101 0101
		ms_s_data.set_site_pin_sample_value(SiteI,pin.DummyPin,2,0xAAAA); //1010 1010 1010 1010
		ms_s_data.set_site_pin_sample_value(SiteI,pin.DummyPin,3,0x5555); //0101 0101 0101 0101
		ms_s_data.set_site_pin_sample_value(SiteI,pin.DummyPin,4,0xAAAA); //1010 1010 1010 1010
		ms_s_data.set_site_pin_sample_value(SiteI,pin.DummyPin,5,0x5555); //0101 0101 0101 0101
		ms_s_data.set_site_pin_sample_value(SiteI,pin.DummyPin,6,0xAAAA); //1010 1010 1010 1010
		ms_s_data.set_site_pin_sample_value(SiteI,pin.DummyPin,7,0x5555); //0101 0101 0101 0101
	END_SERIALIZATION;

	wave_type	= DDP_WF_PARALLEL;
	trig_type	= DDP_PATTERN_NEXT;
	samp		= 8;
	bits_samp	= 8;
	offset		= 0;
	count		= 8; //NOT THE COUNT IN "query_waveform" API
	ms_r_data	= 1; // init for debug

	status = hw.ddp->define_send_waveform(send_wave_name, wave_type, samp, pin_group.Drive_Pins, bits_samp, send_handle); 
	status = hw.ddp->load_waveform (send_handle, ms_s_data, offset, count);
	status = hw.ddp->arm_waveform  (send_handle, offset, count, trig_type); 
	status = hw.ddp->read_waveform (send_handle, ms_r_data, offset, count); //causes big trouble when sites are disabled
	status = hw.ddp->query_waveform(send_handle, send_status, read_count);

	//------------------------------------------
	//--------------- setup Digital Recv -------
	//------------------------------------------
	DDP_WF_HANDLE recv_handle;
	char recv_wave_name[100] = "wide_recv1";

	msWaveForm	blank_data(pin.DummyPin,8,RRECT,recv_wave_name); //only DummyPin & RRECT supported in WaveForms arrays
	msUInt		ms_blank_data(pin.DummyPin,8);
	msUShort	recv_status(pin.DummyPin);
	BOOL		test_recv = false;

	wave_type		= DDP_WF_PARALLEL;
	blank_data		= 0; //msWaveForm
	ms_blank_data	= 0; //msUInt
	samp			= 8;
	bits_samp		= 8;
	offset			= 0;
	count			= 8;

	status = hw.ddp->define_receive_waveform(recv_wave_name, wave_type, samp, pin_group.Compare_Pins, bits_samp, recv_handle);
	status = hw.ddp->load_waveform(recv_handle, ms_blank_data, offset, count); 
	status = hw.ddp->read_waveform(recv_handle, ms_r_data, offset, count);
	status = hw.ddp->arm_waveform(recv_handle,offset,count);

	//setup levels, timing, load pattern
	set_levels_tool(ours->levels_file);
	load_patt = true;
	set_timing_tool(ours->timing_file, "Time_wide_load", ours->pattern_name, tset_name, load_patt);
	load_patt = false;
	p_time = 2*65535/1e6; //see pattern ... this is 20ms

	//------------------ setup fail mem ------------
	fail_mode = CONTINUE_ON_FAIL; // HALT_ON_FAIL;
	status = hw.ddp->clear_fails(pin_group.Compare_Pins);
	status = hw.ddp->set_fail_mode(fail_mode);
	UF.Timer.Delay(0.01);

	//------------------ setup HRAM ------------
	//hist_mode = HISTORY_LOG_ALL_CYCLES;
	hist_mode = HISTORY_LOG_FAILING_CYCLES;
	hist_mode = HISTORY_LOG_ALL_CYCLES;
	HRAM_setup(ours->pattern_name, ours->label_name, 0, hist_mode, use_vector); // 0=offset vector

	//---------------- run Wide Pattern --------
	status = hw.ddp->start_pattern(patt_path,ours->label_name); 
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time); //gives patt time to finish

	status = hw.ddp->get_pattern_execution_state(exec);

	//------------------ get fail data  ------------
	status = hw.ddp->did_pattern_pass(p_flag); //pattern forces failures
	status = hw.ddp->get_pattern_fail_count(failure_count);
	status = hw.ddp->did_pattern_fail(f_flag);
	status = hw.ddp->get_pin_fail_count(pin_f_count);
	status = hw.ddp->get_pattern_stop_vector_number(stop_vect);
	status = hw.ddp->get_pattern_cycle_count(cycles);
 
	if ( strcmp (ours->label_name, "start_it" ) == 0 ){ // compare strings
	} //recv memory is out of the test
	else{
		status = hw.ddp->read_waveform (recv_handle, ms_r_data, offset, count); //ms_blank_data
	}
		UF.Timer.Delay(0.0);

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
	
	// wrap it up ------------
	UF.Site.EnableAllSites();
	hw.ddp->abort_waveform(recv_handle);
	hw.ddp->release_waveform(send_handle);
	hw.ddp->release_waveform(recv_handle);

	status = hw.ddp->halt_pattern();
	status = hw.ddp->unload_pattern(patt_path);

	status = hw.ddp->disconnect();
	status = hw.ddp->disconnect_all(pin_group.All_Digital_Pins);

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
	//=========================================================}
}