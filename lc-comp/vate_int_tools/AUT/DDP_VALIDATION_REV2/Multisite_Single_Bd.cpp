//==============================================================================
// Multisite_Single_Bd.cpp (User function)
//
//	void Multisite_Single_Bd_user_init(test_function& func)
//	void Multisite_Single_Bd(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Multisite_Single_Bd.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Multisite_Single_Bd_user_init(test_function& func)
{
	Multisite_Single_Bd_params *ours;
	ours = (Multisite_Single_Bd_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Multisite_Single_Bd(test_function& func)
{
	// The two lines below must be the first two in the function.
	Multisite_Single_Bd_params *ours;
	ours = (Multisite_Single_Bd_params *)func.params;
	char			proj_path[180]	= "";
	char			dir_name[20]	= {"Data_Files\\"};
	char			dir_pattern[20]	= {"Patterns\\"};
	char			patt_path[180]	= "";
	char			patt_name[20]	= "";
	char			tset_name[30]	= "TSET4";
	char			patt_list[180]	= "";

	UINT32			failure_count, cycle_count;
	double			p_time;
	bool			AFL=false; ////Accumulate Fail Latch (1 bit per DSQ set by any failing pin)
	bool			use_vector = true;
	bool			p_flag = true;
	unsigned int	test_num = 0;
 
	msDouble		datalog_val(pin.DummyPin);
	msDouble		initialize_status(pin.DummyPin);
	msBool			AFR(pin.DummyPin); //Accumulate Fail Register (1 bit register per chan set by a failure)
	msUInt			pin_f_count(pin_group.Compare_Pins);
	msDouble		T_Time(pin.DummyPin);// test time

	//start timer
	tm1 = UF.Timer.GetTimeMarker(0);

	PATTERN_EXECUTION_STATE_e	exec;
	FAIL_MODE_RESPONSE_e		fail_mode; 
	HISTORY_MODE_e				hist_mode;

	UF.FlowManagement.GetProjectDirectoryLocation(proj_path, 100);
	strcat(proj_path, dir_name); //strcat: concatenate strings
	strcat(patt_path, proj_path);
	strcat(patt_path, dir_pattern);
	strcat(patt_path, ours->pattern_name);

	//start timer
	tm1 = UF.Timer.GetTimeMarker(0);

	execute_this = false;
	//only want to load the pattern into a single dpc (site 1). that was so the other DPCs 
	//didn't get loaded with any data. they all still get loaded if memory serves. 
	if (execute_this){
		UF.Site.EnableAllSites();
		UF.Site.DisableSite(1);
		hw.ddp->disable(); //applys to only the active sites (2,3) which was completely disabled
		UF.Site.EnableSite(1);
		UF.Site.DisableSite(2);
		UF.Site.DisableSite(3);
		status = hw.ddp->load_pattern(patt_path);//supposed to load into 1 dpc, but does all 3
		status = hw.ddp->select_pattern(patt_path);
	}else{
		UF.Site.EnableAllSites();
		status = hw.ddp->load_pattern(patt_path);
		status = hw.ddp->select_pattern(patt_path);
	}
	//-----------------------------------------------------------------------------------------
	//--------------- setup Digital Send ------------------------------------------------------
	//-----------------------------------------------------------------------------------------
	msUInt			shift_site_data_in(pin.DummyPin,8);
	msDouble		shift_data_dlog(pin.DummyPin);
	msWaveForm		s_data(pin.DummyPin,8,RRECT,"send_same_dpc"); //only DummyPin & RRECT supported in WaveForms arrays
	msUInt			ms_s_data(pin.DummyPin,8), ms_r_data(pin.DummyPin,8), read_count(pin.DummyPin);
	msUShort		send_status(pin.DummyPin);
	UINT32			samp = 8, bits_samp	= 8, offset = 0, count = 8;
	DDP_WF_TYPE_e	wave_type;
	DDP_WF_HANDLE	send_handle;
	DDP_WF_TRIGGER_e	trig_type;
	// SITE LOOP
	// SITE LOOP
	START_SERIALIZATION;
		ms_s_data.set_site_pin_sample_value(SiteI,pin.DummyPin,0,0x0001); //1 [ms_s_data(pin.DummyPin,8)]
		ms_s_data.set_site_pin_sample_value(SiteI,pin.DummyPin,1,0x0002); //2
		ms_s_data.set_site_pin_sample_value(SiteI,pin.DummyPin,2,0x0004); //4
		ms_s_data.set_site_pin_sample_value(SiteI,pin.DummyPin,3,0x0002); //2
		ms_s_data.set_site_pin_sample_value(SiteI,pin.DummyPin,4,0x0001); //1
		ms_s_data.set_site_pin_sample_value(SiteI,pin.DummyPin,5,0x0002); //2 				  SSS
		ms_s_data.set_site_pin_sample_value(SiteI,pin.DummyPin,6,0x0004); //4				  321
		ms_s_data.set_site_pin_sample_value(SiteI,pin.DummyPin,7,0x0002); //0x0000 0000 0000 0000 (Bin)
		//Site 3 = Bit 3	Site 2 = Bit 2	Site 1 = Bit 1 (LSB)
	END_SERIALIZATION;

	wave_type	= DDP_WF_PARALLEL;
	trig_type	= DDP_PATTERN_NEXT;//DDP_PATTERN_START
	samp		= 8;
	bits_samp	= 3;
	offset		= 0;
	count		= 8; //NOT THE COUNT IN "query_waveform" API
	ms_r_data	= 1; // init for debug

	status = hw.ddp->define_send_waveform("send_same_dpc", wave_type, samp, pin_group.Send_mem_3, bits_samp, send_handle); 
	//opens Drive_Pins DUT and DRIVER relay. get closed with hw.ddp->arm_waveform
	status = hw.ddp->load_waveform (send_handle, ms_s_data, offset, count);
	status = hw.ddp->read_waveform (send_handle, ms_r_data, offset, count); //causes big trouble when sites are disabled
	status = hw.ddp->query_waveform(send_handle, send_status, read_count);
	status = hw.ddp->arm_waveform  (send_handle, offset, count, trig_type); //closes DUT, DRIVER relay

	//-----------------------------------------------------------------------------------------
	//--------------- setup Digital Recv ------------------------------------------------------
	//-----------------------------------------------------------------------------------------
	DDP_WF_HANDLE	recv_handle;

	msWaveForm	blank_data(pin.DummyPin,8,RRECT,"capt_same_dpc"); //only DummyPin & RRECT supported in WaveForms arrays
	msUInt		ms_blank_data(pin.DummyPin,8);
	msUShort	recv_status(pin.DummyPin);

	wave_type		= DDP_WF_PARALLEL;
	blank_data		= 0; //msWaveForm
	ms_blank_data	= 0; //msUInt
	samp			= 8;
	bits_samp		= 3;
	offset			= 0;
	count			= 8;

	status = hw.ddp->define_receive_waveform("capt_same_dpc" , wave_type, samp, pin_group.Recv_mem_3, bits_samp, recv_handle);
	status = hw.ddp->load_waveform(recv_handle, ms_blank_data, offset, count); 
	status = hw.ddp->read_waveform(recv_handle, ms_r_data, offset, count);
	status = hw.ddp->arm_waveform(recv_handle,offset,count);

	UF.Site.EnableAllSites(); //sites 2 and 3 were disabled

	//setup levels, timing, load pattern
	set_levels_tool(ours->levels_file);
	set_timing_tool(ours->timing_file, "Multisite_a_Bd", ours->pattern_name, ours->tset_name, load_patt);
	p_time = 16*8*1e-6*4; //pattern run time 

	//------------------ setup fail mem --------
	fail_mode = CONTINUE_ON_FAIL; // HALT_ON_FAIL;
	status = hw.ddp->clear_fails(pin_group.Compare_Pins);
	status = hw.ddp->set_fail_mode(fail_mode);

	//------------------ setup HRAM ------------
	hist_mode = HISTORY_LOG_ALL_CYCLES;
	HRAM_setup(ours->pattern_name, "aqcuire_ones", 0, hist_mode, use_vector); // 0=offset vector

	hw.ddp->set_pin_control(pin_group.Send_mem_3,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_HIGH);//uses Resource Map
	hw.ddp->set_pin_control(pin_group.Send_mem_3,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_LOW); //uses Resource Map
	hw.ddp->set_pin_control(pin_group.Drive_Pins,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_HIGH);
	hw.ddp->set_pin_control(pin_group.Drive_Pins,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_LOW);

	//acquire ones -----------------------------------------
	status = hw.ddp->run_pattern(patt_path,"aqcuire_ones",exec,p_time);
	status = hw.ddp->read_waveform (recv_handle, ms_r_data, offset, count);
	//------------------ get fail data ------------------ 
	status = hw.ddp->did_pattern_pass(AFL);					//check for global failure in the DSQ
	status = hw.ddp->did_pattern_fail(AFR);					//Pin Fail Flag in DPC
	status = hw.ddp->get_pattern_fail_count(failure_count); //max fail count on any pin in DSQ
	status = hw.ddp->get_pin_fail_count(pin_f_count);		//Per Pin Fail Count in DPC
	status = hw.ddp->get_pattern_cycle_count(cycle_count);	//cycle count in DSQ

	//make multisite loop
	if(!AFL || failure_count){	//if either > 0 statement true	
		initialize_status = 1;		//fail pattern
	}else{
		initialize_status = 0;		//pass pattern
	}
	test_num = test_num + 1;//1. Global FF + Count
	smartDatalog(initialize_status,   POWER_UNIT, test_num, pin.DummyPin, DATALOG_AVG);//Global FF+Count (189-192-194)

	//acquire zeros -----------------------------------------
	HRAM_setup(ours->pattern_name, "aqcuire_zeros", 0, hist_mode, use_vector); // 0=offset vector
	status = hw.ddp->arm_waveform(recv_handle,offset,count);

	status = hw.ddp->run_pattern(patt_path,"aqcuire_zeros",exec,p_time);
	status = hw.ddp->read_waveform (recv_handle, ms_r_data, offset, count); //ms_blank_data
	status = hw.ddp->did_pattern_pass(AFL);					//check for global failure in the DSQ
	status = hw.ddp->get_pattern_fail_count(failure_count); //max fail count on any pin

	//make multisite loop
	if(!AFL || failure_count){	//if either > 0 statement true	
		initialize_status = 1;		//fail pattern
	}else{
		initialize_status = 0;		//pass pattern
	}
	test_num = test_num + 1;//2. Global FF + Count
	smartDatalog(initialize_status,   POWER_UNIT, test_num, pin.DummyPin, DATALOG_AVG);//Global FF+Count (189-192-194)

	//acquire alternate ---------------------------------------
	HRAM_setup(ours->pattern_name, "aqcuire_alternate", 0, hist_mode, use_vector); // 0=offset vector
	status = hw.ddp->arm_waveform(recv_handle,offset,count);

	status = hw.ddp->run_pattern(patt_path,"aqcuire_alternate",exec,p_time);
	status = hw.ddp->read_waveform (recv_handle, ms_r_data, offset, count); //ms_blank_data
	status = hw.ddp->did_pattern_pass(AFL);					//check for global failure in the DSQ
	status = hw.ddp->get_pattern_fail_count(failure_count); //max fail count on any pin

	//make multisite loop
	if(!AFL || failure_count){	//if either > 0 statement true	
		initialize_status = 1;		//fail pattern
	}else{
		initialize_status = 0;		//pass pattern
	}
	test_num = test_num + 1;//3. Global FF + Count
	smartDatalog(initialize_status,   POWER_UNIT, test_num, pin.DummyPin, DATALOG_AVG);//Global FF+Count (189-192-194)

	//acquire walking ---------------------------------------
	HRAM_setup(ours->pattern_name, "aqcuire_walk", 0, hist_mode, use_vector); // 0=offset vector
	status = hw.ddp->arm_waveform(recv_handle,offset,count);

	status = hw.ddp->run_pattern(patt_path,"aqcuire_walk",exec,p_time);
	status = hw.ddp->read_waveform (recv_handle, ms_r_data, offset, count); //ms_blank_data
	status = hw.ddp->did_pattern_pass(AFL);					//check for global failure in the DSQ
	status = hw.ddp->did_pattern_fail(AFR);
	status = hw.ddp->get_pattern_fail_count(failure_count); //max fail count on any pin

	unsigned int shifted_bits, old_shifted_bits;
	int			 s;
	msUInt		 shift_int(pin.DummyPin), shift_hold(pin.DummyPin), store_shift(pin.DummyPin);
	old_shifted_bits = 0;

	//Shift data into sites 1,2,3
	//this is an application solution to make a single dpc into a multisite instrument. here, we're
	//placing data from pins DD_CH1, 2, 3 into 3 separate sites. remember the sites have been changed
	//to use a single dpc for multisite w/S1=DD_CH1, S2=DD_CH2, S3=DD_CH3. good luck.

	UF.Site.EnableAllSites(); //sites 2 and 3 were disabled
	if(UF.Site.GetSiteCount(max_sites) && max_sites > 0 ) {  
		for(s=1; s < max_sites+1; s++) {
			if(IsSiteActive(s) != 1)										
				continue; //if site active, then continue site loop. else exit site loop
				for (int samp_num=7; samp_num > -1; samp_num--) {
					ms_r_data.get_site_pin_sample_value_by_index(1, 0, samp_num,&shifted_bits);
					shifted_bits = shifted_bits>>(s-1);
					shifted_bits = shifted_bits & 1;
					shifted_bits = shifted_bits << (7 - samp_num);
					store_shift.set_site_value(s,(shifted_bits | old_shifted_bits));// | = OR funtion
					old_shifted_bits = old_shifted_bits | shifted_bits;
				}
				old_shifted_bits = 0; //clear for next site
		}
	}
	//make multisite loop
	if(!AFL || failure_count){	// || = if either > 0 statement true	
		initialize_status = 1;		//fail pattern
	}else{
		initialize_status = 0;		//pass pattern
	}

	test_num = test_num + 1;//4. Global FF + Count
	smartDatalog(initialize_status,   POWER_UNIT, test_num, pin.DummyPin, DATALOG_AVG);//Global FF+Count (189-192-194)

	test_num = test_num + 1; // 5. multisite a single dpc bd
	smartDatalog(store_shift, POWER_HEX, test_num, pin.DummyPin, DATALOG_AVG);

	//wrap it up
	UF.Site.EnableAllSites();
	status = hw.ddp->abort_waveform(recv_handle);
	status = hw.ddp->unload_pattern(patt_path);
	status = hw.ddp->disconnect_all();
	status = hw.ddp->set_levels(pin_group.All_Digital_Pins,"Shut_down"); 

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
}
