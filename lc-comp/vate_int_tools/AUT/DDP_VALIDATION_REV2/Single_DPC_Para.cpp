//==============================================================================
// Single_DPC_Para.cpp (User function)
//
//	void Single_DPC_Para_user_init(test_function& func)
//	void Single_DPC_Para(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Single_DPC_Para.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Single_DPC_Para_user_init(test_function& func)
{
	Single_DPC_Para_params *ours;
	ours = (Single_DPC_Para_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Single_DPC_Para(test_function& func)
{
	// The two lines below must be the first two in the function.
	Single_DPC_Para_params *ours;
	ours = (Single_DPC_Para_params *)func.params;

	//--------------------------------------------------------------------------------------------
	//this function tests single DPC assigned to multiple site, e.g., S1 = DD_CH1 S2 = DD_CH2, etc.
	//In this case 3 DPC bds are used with each bd assigned to multiple sites, i.e., there's no 
	//restriction to one site having to be assigned to one DPC. 
	//
	//Here the Send and Receive memories are in 16 bits parallel mode. Use the Resource Map 
	//ddp_scenario_3 to test.
	//--------------------------------------------------------------------------------------------
	msDouble datalog_val_2(pin_group.Compare_Pins);
	char proj_path[180]	= "";
	char dir_name[20]	= {"Data_Files\\"};
	char dir_pattern[20]= {"Patterns\\"};
	char patt_path[180] = "";
	char patt_name[20]  = "";
	char tset_name[30]	= "T1";
	char patt_list[180] = "";

	UINT32			failure_count, cycles, stop_vect;
	bool			p_flag, use_vector = true;
	msBool			f_flag(pin.DummyPin);
	unsigned int	test_num = 0;
	msUInt			pin_f_count(pin_group.Compare_Pins);
	double			p_time;
	bool			wide_mode = false;

	hw.ddp->unmask_fails(pin_group.Compare_Pins);

	UF.FlowManagement.GetProjectDirectoryLocation(proj_path, 100);
	strcat(proj_path, dir_name); //strcat: concatenate strings
	strcat(patt_path, proj_path);
	strcat(patt_path, dir_pattern);
	if (wide_mode){
		strcat(patt_path, ours->pattern_name);
	}else{
		strcat(patt_path, "Single_DPC_narrow.do");
	}

	PATTERN_EXECUTION_STATE_e exec;
	FAIL_MODE_RESPONSE_e fail_mode; 
	HISTORY_MODE_e hist_mode;

	//-----------------------------------------------------------------------------------------
	//--------------- setup Digital Send ------------------------------------------------------
	//-----------------------------------------------------------------------------------------
	DDP_WF_HANDLE send_handle;
	DDP_WF_TRIGGER_e trig_type;
	char send_wave_name[100] = "wide_send";

	msWaveForm	s_data(pin.DummyPin,8,RRECT,send_wave_name); //only DummyPin & RRECT supported in WaveForms arrays
	msUInt		ms_s_data(pin.DummyPin,8), ms_r_data(pin.DummyPin,8), read_count(pin.DummyPin);
	msUShort	send_status(pin.DummyPin);
	UINT32		samp, bits_samp, offset, count;

	// SITE LOOP
	if(UF.Site.GetSiteCount(max_sites) && max_sites > 0 )
	{ 
		for(int s=1; s < max_sites+1; s++)
		{
			if(s == 1)
			{ //sendPins[1]: 34 33 18 17 2 1 ; Site 1
				ms_s_data.set_site_pin_sample_value(s,pin.DummyPin,0,0x0011); //01 0001
				ms_s_data.set_site_pin_sample_value(s,pin.DummyPin,1,0x0022); //10 0010
				ms_s_data.set_site_pin_sample_value(s,pin.DummyPin,2,0x0023); //10 0011
				ms_s_data.set_site_pin_sample_value(s,pin.DummyPin,3,0x0014); //01 0100
				ms_s_data.set_site_pin_sample_value(s,pin.DummyPin,4,0x0025); //10 0101
				ms_s_data.set_site_pin_sample_value(s,pin.DummyPin,5,0x0006); //00 0110
				ms_s_data.set_site_pin_sample_value(s,pin.DummyPin,6,0x0007); //00 0111
				ms_s_data.set_site_pin_sample_value(s,pin.DummyPin,7,0x0008); //00 1000
			}
			if(s == 2)
			{ //sendPins[2]: 36 35 20 19 4 3 ; Site 2
				ms_s_data.set_site_pin_sample_value(s,pin.DummyPin,0,0x0012); //01 0010
				ms_s_data.set_site_pin_sample_value(s,pin.DummyPin,1,0x0023); //10 0011 
				ms_s_data.set_site_pin_sample_value(s,pin.DummyPin,2,0x0024); //10 1000
				ms_s_data.set_site_pin_sample_value(s,pin.DummyPin,3,0x0015); //01 0101 
				ms_s_data.set_site_pin_sample_value(s,pin.DummyPin,4,0x0026); //10 0110 
				ms_s_data.set_site_pin_sample_value(s,pin.DummyPin,5,0x0007); //00 0111
				ms_s_data.set_site_pin_sample_value(s,pin.DummyPin,6,0x0008); //00 1000 
				ms_s_data.set_site_pin_sample_value(s,pin.DummyPin,7,0x0009); //00 1001
			}
			if(s == 3)
			{ //sendPins[3]: 38 37 22 21 6 5 ; Site 3
				ms_s_data.set_site_pin_sample_value(s,pin.DummyPin,0,0x0013); //01 0000
				ms_s_data.set_site_pin_sample_value(s,pin.DummyPin,1,0x0024); //10 0100
				ms_s_data.set_site_pin_sample_value(s,pin.DummyPin,2,0x0025); //10 0101
				ms_s_data.set_site_pin_sample_value(s,pin.DummyPin,3,0x0016); //01 0110
				ms_s_data.set_site_pin_sample_value(s,pin.DummyPin,4,0x0027); //10 0111
				ms_s_data.set_site_pin_sample_value(s,pin.DummyPin,5,0x0008); //00 1000
				ms_s_data.set_site_pin_sample_value(s,pin.DummyPin,6,0x0009); //00 1001
				ms_s_data.set_site_pin_sample_value(s,pin.DummyPin,7,0x000a); //00 1010
			}

		}
	}
	trig_type	= DDP_PATTERN_NEXT;
	samp		= 8;
	bits_samp	= 6;
	offset		= 0;
	count		= 8; //NOT THE COUNT IN "query_waveform" API
	ms_r_data	= 1; // init for debug

	UF.Site.EnableAllSites();

	status = hw.ddp->define_send_waveform(send_wave_name, DDP_WF_PARALLEL, samp, pin_group.sendPins, bits_samp, send_handle); 
	status = hw.ddp->load_waveform (send_handle, ms_s_data, offset, count);
	status = hw.ddp->arm_waveform  (send_handle, offset, count, trig_type); 
//	status = hw.ddp->read_waveform (send_handle, ms_r_data, offset, count); //causes big trouble when sites are disabled
	status = hw.ddp->query_waveform(send_handle, send_status, read_count);

	//------------------------------------------
	//--------------- setup Digital Recv -------
	//------------------------------------------
	DDP_WF_HANDLE recv_handle;
	char recv_wave_name[100] = "wide_recv";

	msUInt		ms_blank_data(pin.DummyPin,8);
	msUShort	recv_status(pin.DummyPin);
	msUInt		recv_count(pin.DummyPin);
	BOOL		test_recv = false;

	ms_blank_data	= 0; //msUInt
	samp			= 8;
	bits_samp		= 6;
	offset			= 0;
	count			= 8;

	status = hw.ddp->define_receive_waveform(recv_wave_name, DDP_WF_PARALLEL, samp, pin_group.ReceivePins, bits_samp, recv_handle);
	status = hw.ddp->load_waveform(recv_handle, ms_blank_data, offset, count); 
	status = hw.ddp->query_waveform(recv_handle, recv_status, recv_count);

	//setup levels, timing, load pattern
	set_levels_tool(ours->levels_file);
	if (wide_mode){
		set_timing_tool(ours->timing_file, "Time_wide_load", ours->pattern_name, tset_name, load_patt=true);
	}else{
		set_timing_tool(ours->timing_file, "Time_wide_load", "Single_DPC_narrow.do", tset_name, load_patt=true);
	}
	p_time = 2*65535/1e6; //see pattern ... this is 20ms

	//------------------ setup fail mem ------------
	fail_mode = CONTINUE_ON_FAIL; // HALT_ON_FAIL;
	status = hw.ddp->clear_fails(pin_group.Compare_Pins);
	status = hw.ddp->set_fail_mode(fail_mode);
	//------------------ setup HRAM ------------
	//hist_mode = HISTORY_LOG_ALL_CYCLES;
	hist_mode = HISTORY_LOG_FAILING_CYCLES;
	hist_mode = HISTORY_LOG_ALL_CYCLES;
	if (wide_mode){
		HRAM_setup(ours->pattern_name, ours->label_name, 0, hist_mode, use_vector);
	}else{
		HRAM_setup("Single_DPC_narrow.do", "narrow_par", 0, hist_mode, use_vector);
	}

	//---------------- run Wide Pattern --------
	ms_r_data = 0;
	hw.ddp->arm_waveform(recv_handle,offset,count);
	if (wide_mode){
		hw.ddp->run_pattern(patt_path,ours->label_name,exec,p_time);
	}else{
		hw.ddp->run_pattern(patt_path, "narrow_par",exec,p_time);
	}

	hw.ddp->read_waveform (recv_handle, ms_r_data, offset, count); //ms_blank_data
	UF.Timer.Delay(0.0);

	//------------------ get fail data  ------------
	status = hw.ddp->did_pattern_pass(p_flag); //pattern forces failures
	status = hw.ddp->get_pattern_fail_count(failure_count);
	status = hw.ddp->did_pattern_fail(f_flag);
	status = hw.ddp->get_pin_fail_count(pin_f_count);
	status = hw.ddp->get_pattern_stop_vector_number(stop_vect);
	status = hw.ddp->get_pattern_cycle_count(cycles);

	// SITE LOOP - DLOG multisite (single element) "msUInt pin_f_count(pin_group.Compare_Pins)"
	unsigned int int_datalog_val;
	datalog_val_2 = 0;
	msDouble datalog_val(pin.DummyPin);

	if(UF.Site.GetSiteCount(max_sites) && max_sites > 0 ) { 
		for (samp_num=0; samp_num < samp; samp_num++) {
			test_num = test_num + 1; 
			for(int s=1; s < max_sites+1; s++) {
				if(IsSiteActive(s) != 1)										
					continue; //if site active, then continue site loop. else exit site loop
														//	site, pin_idx,samp_n,value
					ms_r_data.get_site_pin_sample_value_by_index(s, 0, samp_num,&int_datalog_val);
					datalog_val.set_site_value(s,int_datalog_val);
					smartDatalog(datalog_val, POWER_HEX, test_num, pin.DummyPin, DATALOG_AVG);
			}
		}
	}

	// wrap it up ------------
	UF.Site.EnableAllSites();

	hw.ddp->abort_waveform(recv_handle);
	hw.ddp->release_waveform(send_handle);
	hw.ddp->release_waveform(recv_handle);

	status = hw.ddp->halt_pattern();
	status = hw.ddp->unload_pattern(patt_path);

	hw.ddp->release_patterns_and_waveforms();
	status = hw.ddp->disconnect();
	status = hw.ddp->disconnect_all(pin_group.All_Digital_Pins);
}
