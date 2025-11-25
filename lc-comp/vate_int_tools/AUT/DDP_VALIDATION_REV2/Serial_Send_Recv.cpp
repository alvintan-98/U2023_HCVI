//==============================================================================
// Serial_Send_Recv.cpp (User function)
//
//	void Serial_Send_Recv_user_init(test_function& func)
//	void Serial_Send_Recv(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Serial_Send_Recv.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Serial_Send_Recv_user_init(test_function& func)
{
	Serial_Send_Recv_params *ours;
	ours = (Serial_Send_Recv_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Serial_Send_Recv(test_function& func)
{
	// The two lines below must be the first two in the function.
	Serial_Send_Recv_params *ours;
	ours = (Serial_Send_Recv_params *)func.params;

	char			proj_path[180]	= "";
	char			dir_name[20]	= {"Data_Files\\"};
	char			dir_pattern[20]	= {"Patterns\\"};
	char			patt_path[180]	= "";
	char			patt_name[20]	= "";
	char			tset_name[30]	= "Timing_acqm";
	char			patt_list[180]	= "";
	char			vcd_file[20]	= "Waveforms";

	char			time_file[20]	= "DDP_TT.txt";
	char			time_path[180]	= "";
	char			test_name[25]	= "Serial_Send_Recv";

	UINT32			failure_count, cycles, hram_count, stop_vect;
	double			p_time;
	bool			AFL=false; ////Accumulate Fail Latch (1 bit per DSQ set by any failing pin)
	bool			use_vector = true;
	unsigned int	test_num = 0;

	msBool			AFR(pin.DummyPin); //Accumulate Fail Register (1 bit register per chan set by a failure)
	msUInt			pin_f_count(pin_group.Compare_Pins);
	msDouble		datalog_val(pin.DummyPin), datalog_pin_val(pin.DD_CH9);
	msDouble		datalog_val_2(pin_group.Compare_Pins);
	msDouble		initialize_status(pin.DummyPin);
	msDouble		T_Time(pin.DummyPin);// test time

	UF.FlowManagement.GetProjectDirectoryLocation(proj_path, 100);
	strcat(proj_path, dir_name); //strcat: concatenate strings
	strcat(patt_path, proj_path);
	strcat(patt_path, dir_pattern);
	strcat(patt_path, ours->pattern_name);

	//start timer
	tm1 = UF.Timer.GetTimeMarker(0);

	//setup levels, timing, load pattern
	set_levels_tool(ours->levels_file);

	tm_start = UF.Timer.GetTimeMarker(0);//start timer

	if (timing_with_api){
	}else{
		load_patt = true;
		set_timing_tool(ours->timing_file, "Time_KJ", ours->pattern_name, ours->tset_name, load_patt);
		load_patt = false;
	}

	tm_stop = UF.Timer.GetTimeMarker(0); //stop timer
	timval  = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);// measured time
	p_time = 16*8*1e-6*2; //pattern run time 

	//-----------------------------------------------------------------------------------------
	//--------------- setup Serial Send ------------------------------------------------------
	//-----------------------------------------------------------------------------------------
	DDP_WF_HANDLE		send_handle;
	DDP_WF_TYPE_e		wave_type;
	DDP_WF_TRIGGER_e	trig_type;

	msUInt				ms_s_data(pin.DD_CH1,8);
	msUInt				ms_r_data(pin.DD_CH1,8); 
	msUInt				send_count(pin.DD_CH1);
	msUShort			send_status(pin.DD_CH1);
	UINT32				samp = 8, bits_samp	= 16, offset = 0, count = 8;
	bool				send_msb = true;

	// SITE LOOP
	START_SERIALIZATION;
		ms_s_data.set_site_pin_sample_value(SiteI,pin.DD_CH1,0,0xAAAA); //1010 (43690)
		ms_s_data.set_site_pin_sample_value(SiteI,pin.DD_CH1,1,0xFFFF); //1111 (65535)
		ms_s_data.set_site_pin_sample_value(SiteI,pin.DD_CH1,2,0x0000); //0000 (0)
		ms_s_data.set_site_pin_sample_value(SiteI,pin.DD_CH1,3,0xAAAA); //1010 (43690)
		ms_s_data.set_site_pin_sample_value(SiteI,pin.DD_CH1,4,0xBBBB); //1011 (48059)
		ms_s_data.set_site_pin_sample_value(SiteI,pin.DD_CH1,5,0xCCCC); //1100 (52428)
		ms_s_data.set_site_pin_sample_value(SiteI,pin.DD_CH1,6,0x5555); //0101 (21845)
		ms_s_data.set_site_pin_sample_value(SiteI,pin.DD_CH1,7,0xDDDD); //1101 (56797)
	END_SERIALIZATION;

	samp		= 8;
	bits_samp	= 16;
	offset		= 0;
	count		= samp; //NOT THE COUNT IN "query_waveform" API
	ms_r_data	= 0; // init for debug
	trig_type	= DDP_PATTERN_START;
	trig_type	= DDP_CPU;

	send_msb = true; //if false tests will fail. that's ok, but must pass when set true
	if (send_msb)	//SPR: MSB and LSB mode reversed on Send Memory 
		wave_type	= DDP_WF_SERIAL_MSB; 
	else
		wave_type	= DDP_WF_SERIAL_LSB; 

	status = hw.ddp->define_send_waveform("serial_data", wave_type, samp,pin.DD_CH1, bits_samp, send_handle); 
	//									!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	//opens DD_CH1 DUT and Driver relay !!!!!dec 12 build !!!!!!!!!!!!!
	//									!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	status = hw.ddp->load_waveform (send_handle, ms_s_data, offset, count);

	status = hw.ddp->read_waveform (send_handle, ms_r_data, offset, count);
	status = hw.ddp->query_waveform(send_handle, send_status, send_count);

	status = hw.ddp->arm_waveform  (send_handle, offset, count, trig_type); //closes DD_CH1 DUT & DRIVER relay

	//---------------------------------------------------------------------
	//--------------- setup Digital Recv MSB MODE -------------------------
	//---------------------------------------------------------------------
	DDP_WF_HANDLE recv_handle;

	msUInt		ms_blank_data(pin.DD_CH9,8), ms_serial_data(pin.DD_CH9,8);
	msUShort	recv_status(pin.DD_CH9);
	msUInt		recv_count(pin.DD_CH9);

	ms_blank_data	= 0; //msUInt
	offset			= 0;

	//PUT INTO MSB MODE
	wave_type	= DDP_WF_SERIAL_MSB; //Send data read back incorrectly as LSB

	status = hw.ddp->define_receive_waveform("serial_memory" , wave_type, samp, pin.DD_CH9, bits_samp, recv_handle);
	status = hw.ddp->abort_waveform(recv_handle);//jic
	status = hw.ddp->load_waveform(recv_handle, ms_blank_data, offset, count); //init memory

	status = hw.ddp->read_waveform(recv_handle, ms_serial_data, offset, count);
	status = hw.ddp->query_waveform(recv_handle, recv_status, recv_count);//2=DDP_WF_RUNNING 
	status = hw.ddp->arm_waveform(recv_handle,offset,count);//works fine with Recv memory
	//---------------------------------------------------------------------
	PATTERN_EXECUTION_STATE_e	exec;
	FAIL_MODE_RESPONSE_e		fail_mode; 
	HISTORY_MODE_e				hist_mode;

	//------------------ setup fail mem ------------
	fail_mode = CONTINUE_ON_FAIL; // HALT_ON_FAIL;
	status = hw.ddp->clear_fails(pin_group.Compare_Pins);
	status = hw.ddp->set_fail_mode(fail_mode);

	//------------------ setup HRAM ------------
	hist_mode = HISTORY_LOG_ALL_CYCLES;
	HRAM_setup(ours->pattern_name, ours->label_name, 0, hist_mode, use_vector); // 0=offset vector

	//------- start pattern SEND = MSB + RECV = MSB ----------
	status = hw.ddp->arm_waveform(send_handle, offset, count, trig_type); //closes DD_CH1 DUT & DRIVER relay
	status = hw.ddp->arm_waveform(recv_handle, offset, count);//works fine with Recv memory

	status = hw.ddp->start_pattern(patt_path, ours->label_name);
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time);

	//------------ get receive memory (MSB)-------
	status = hw.ddp->query_waveform(send_handle, send_status, send_count);//0=DDP_WF_ABORTED 
	status = hw.ddp->query_waveform(recv_handle,recv_status, recv_count); //3=DDP_WF_DONE
	status = hw.ddp->read_waveform (recv_handle, ms_serial_data, offset, count); 

	//-------------- get fail data  ------------
	status = hw.ddp->did_pattern_pass(AFL);
	status = hw.ddp->get_pattern_fail_count(failure_count);	
	status = hw.ddp->did_pattern_fail(AFR); 
	status = hw.ddp->get_pin_fail_count(pin_f_count); 

	// SITE LOOP - DLOG multisite array (8 elements) "msUInt ms_serial_data(pin.DummyPin,8)"
	unsigned int int_datalog_val = 0;
	datalog_val = 0;
	for (samp_num=0; samp_num < samp; samp_num++) {
		test_num = test_num + 1;
		START_SERIALIZATION;
			ms_serial_data.get_site_pin_sample_value(SiteI,pin.DD_CH9,samp_num,&int_datalog_val);
			datalog_pin_val.set_site_value(SiteI,int_datalog_val);
			smartDatalog(datalog_pin_val, POWER_UNIT, test_num, pin.DD_CH9, DATALOG_AVG);
		END_SERIALIZATION;
	}
	//---------------------------------------------------------------------
	//--------------- setup Digital Recv LSB MODE -------------------------
	//---------------------------------------------------------------------
	//PUT INTO LSB MODE
	wave_type	= DDP_WF_SERIAL_LSB; //Send data read back incorrectly as MSB

	status = hw.ddp->define_receive_waveform("serial_memory_b" , wave_type, samp, pin.DD_CH9, bits_samp, recv_handle);
	status = hw.ddp->load_waveform(recv_handle, ms_blank_data, offset, count); //init memory

	//------- start pattern SEND = MSB + RECV = LSB -----------
	status = hw.ddp->arm_waveform(send_handle, offset, count, trig_type); //closes DD_CH1 DUT & DRIVER relay
	status = hw.ddp->arm_waveform(recv_handle, offset, count);//works fine with Recv memory

	status = hw.ddp->start_pattern(patt_path, ours->label_name);
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time);

	//--------------- get receive memory (LSB)-------
	status = hw.ddp->read_waveform (recv_handle, ms_serial_data, offset, count);
	status = hw.ddp->query_waveform(send_handle, send_status, send_count);//0=DDP_WF_ABORTED 
	status = hw.ddp->query_waveform(recv_handle,recv_status, recv_count); //3=DDP_WF_DONE 

	UF.Timer.Delay(0e-3);

	// SITE LOOP - DLOG multisite array (8 elements) "msUInt ms_serial_data(pin.DummyPin,8)"
	int_datalog_val = 0;
	datalog_val = 0;

	for (samp_num=0; samp_num < samp; samp_num++) {
		test_num = test_num + 1;
		START_SERIALIZATION;
			ms_serial_data.get_site_pin_sample_value(SiteI,pin.DD_CH9,samp_num,&int_datalog_val);
			datalog_pin_val.set_site_value(SiteI,int_datalog_val);
			smartDatalog(datalog_pin_val, POWER_UNIT, test_num, pin.DD_CH9, DATALOG_AVG);
		END_SERIALIZATION;
	}
	//--------------------------------------------
	//check out API release_patterns_and_waveforms
	//--------------------------------------------
	HRAM_setup(ours->pattern_name, "just_run", 0, hist_mode, use_vector); // 0=offset vector
	status = hw.ddp->start_pattern(patt_path, "just_run"); //intentionally fail the pattern
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time);

	//--------------- get receive memory -------
	status = hw.ddp->query_waveform(send_handle, send_status, send_count);
	status = hw.ddp->query_waveform(recv_handle,recv_status, recv_count);
	status = hw.ddp->read_waveform (recv_handle, ms_serial_data, offset, count); //ms_blank_data

	hw.ddp->abort_waveform(recv_handle);

	status = hw.ddp->did_pattern_pass(AFL); //1st check for global failure with the DSQ
	status = hw.ddp->did_pattern_fail(AFR);	//2nd check for local pin failure on each pin card 
	status = hw.ddp->get_pattern_fail_count(failure_count); //max fail count on any pin
	status = hw.ddp->get_pin_fail_count(pin_f_count);		//msUInt 
	status = hw.ddp->get_pattern_cycle_count(cycles);		//UINT32 

	status = hw.ddp->get_pattern_stop_vector_number(stop_vect);
	status = hw.ddp->get_history_count(hram_count);

	hw.ddp->release_patterns_and_waveforms(); //error msg 3-8-11 build unloads patterns and deallocates all send/recv waveform

	//open DDP Pattern Debugger. try and load pattern. since patterns are released nothing loads 
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time);

	//------------------ get fail data  ------------
	status = hw.ddp->did_pattern_pass(AFL);	
	status = hw.ddp->did_pattern_fail(AFR);
	status = hw.ddp->get_pattern_fail_count(failure_count);
	status = hw.ddp->get_pin_fail_count(pin_f_count);		//Per Pin Fail Count in DPC Fails to Work SPR filed
	status = hw.ddp->get_pattern_cycle_count(cycles);

	status = hw.ddp->get_pattern_stop_vector_number(stop_vect);
	status = hw.ddp->get_history_count(hram_count);
	
	if(!AFL || failure_count || cycles){	//|| = OR Statement. if either > 0 statement true	
		initialize_status = 1;//fail pattern
	}else{
		initialize_status = 0;//pass pattern
	}
	test_num = test_num + 1;//17. Global FF + Count
	smartDatalog(initialize_status,   POWER_UNIT, test_num, pin.DummyPin, DATALOG_AVG);//Global Fail Flag

	test_num = test_num + 1;//18. Per Pin Fail Flag
	smartDatalog(AFR,   POWER_UNIT, test_num, pin.DummyPin, DATALOG_AVG);//Pin Fail Flag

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

	//--------------------------------------------
	//check out DSQ Initialize
	//--------------------------------------------
	set_levels_tool(ours->levels_file);
	load_patt = true;
	set_timing_tool(ours->timing_file, "Time_KJ", ours->pattern_name, ours->tset_name, load_patt);
	load_patt = false;

	//=============================================
	//		  1st Check HRAM Record Count
	//		HRAM Count is Read Only Register
	//=============================================
	//HRAM count is reset at start of pattern so it'll always come back w/a value
	HRAM_setup(ours->pattern_name, "mike_exp", 0, hist_mode, use_vector);
	status = hw.ddp->run_pattern(patt_path,"mike_exp",exec,10e-3);//HRAM count reset by pattern start
	status = hw.ddp->did_pattern_pass(AFL); 
	status = hw.ddp->get_history_count(hram_count);//should be 22

	HRAM_setup(ours->pattern_name, "mike_exp", 0, hist_mode, use_vector);
	status = hw.ddp->run_pattern(patt_path,"fail_check",exec,10e-3);//HRAM count reset by pattern start
	status = hw.ddp->get_history_count(hram_count);//should be 0
	status = hw.ddp->did_pattern_pass(AFL); 

	status = hw.ddp->set_defaults();
	status = hw.ddp->did_pattern_pass(AFL); 
	initialize_status = 0;
	if(hram_count){	//if > 0 statement true	
		initialize_status = 1;//fail 
	}else{
		initialize_status = 0;//pass 
	}
	test_num = test_num + 1;//27. HRAM Count
	smartDatalog(initialize_status,   POWER_UNIT, test_num, pin.DummyPin, DATALOG_AVG);//Global Fail Flag
	//==========================================================================
	hw.ddp->enable_loadboard_clocks();
	HRAM_setup(ours->pattern_name, "just_run", 0, hist_mode, use_vector); // 0=offset vector

	hw.ddp->run_pattern(patt_path,"just_run",exec,p_time);	
	status = hw.ddp->did_pattern_pass(AFL);

	//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
	status = hw.DSQ->initialize(alias.DDP_DSQ);
	//!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!

	status = hw.ddp->did_pattern_pass(AFL);					//Global Fail Flag stays same fixed (SPR 133302)
	status = hw.ddp->get_pattern_fail_count(failure_count); //Global Fail Count stays same still(SPR 133303) - read only register
	status = hw.ddp->get_pattern_cycle_count(cycles);		//cycle count in DSQ stays same still(SPR 133303)- read only register

	//make multisite loop
	if(!AFL || failure_count || cycles){	//if either > 0 statement true	
		initialize_status = 1;		//fail pattern
	}else{
		initialize_status = 0;		//pass pattern
	}
	test_num = test_num + 1;//28. Global FF + Count
	smartDatalog(initialize_status,   POWER_UNIT, test_num, pin.DummyPin, DATALOG_AVG);//Global FF+Count (189-192-194)

	//--------------------------------------------
	//check out DPC Initialize
	//--------------------------------------------
	load_patt = true;
	set_timing_tool(ours->timing_file, "Time_KJ", ours->pattern_name, ours->tset_name, load_patt);
	hw.ddp->run_pattern(patt_path,"just_run",exec,p_time);	
	status = hw.ddp->did_pattern_fail(AFR);	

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

	status = hw.ddp->did_pattern_fail(AFR);					//Pin Fail Flag in DPC gets cleared
	status = hw.ddp->get_pin_fail_count(pin_f_count);		//Per Pin Fail Count in DPC (SPR 133066)

	test_num = test_num + 1;//29. Per Pin Fail Flag
	smartDatalog(AFR,   POWER_UNIT, test_num, pin.DummyPin, DATALOG_AVG);//Per Pin Fail Flag (190-AFR)

	// SITE LOOP - DLOG multisite PP Fail Count(per pin fail count) "msUInt pin_f_count(pin_group.Compare_Pins)"
	datalog_val_2 = 0;
	for (int pin_num=0; pin_num < 8; pin_num++) {
		test_num = test_num + 1;//30.- 37.
		START_SERIALIZATION;
			pin_f_count.get_site_pin_sample_value(SiteI,(pin_num+8),0,&int_datalog_val);
			datalog_val_2.set_site_value(SiteI,int_datalog_val);
			smartDatalog(datalog_val_2,	POWER_UNIT, test_num,(pin_num+8),DATALOG_AVG);
			//PP Fail Count CH09 (193)
		END_SERIALIZATION;
	}
	// wrap it up now done in HOOK_EOT

	//=======================================
	//stop timer and calc time difference, d1
	//=======================================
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

	test_num = 37;
	T_Time.set_value(d1); //elapse time from when tm was started above
	smartDatalog(T_Time, POWER_MILLI, ++test_num, pin.DummyPin);
	UF.Site.EnableAllSites();
}
