//==============================================================================
// HRAM_Check.cpp (User function)
//
//	void HRAM_Check_user_init(test_function& func)
//	void HRAM_Check(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "HRAM_Check.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void HRAM_Check_user_init(test_function& func)
{
	HRAM_Check_params *ours;
	ours = (HRAM_Check_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void HRAM_Check(test_function& func)
{
	// The two lines below must be the first two in the function.
	HRAM_Check_params *ours;
	ours = (HRAM_Check_params *)func.params;

	msDouble		datalog_val(pin.DummyPin);
	msDouble		datalog_val_2(pin_group.Compare_Pins);

	char			proj_path [180]= "";
	char			dir_name [20]  = {"Data_Files\\"};
	char			dir_pattern[20]= {"Patterns\\"};
	char			patt_path[180] = "";
	char			patt_name[20]  = "";
	char			tset_name[30]	= "T3";

	char			time_file[20]	= "DDP_TT.txt";
	char			time_path[180]	= "";			    //
	char			test_name[25]	= "HRAM_Check       ";

	short			offset_vector = ours->offset_vector;
	double			p_time;
	char			label_name[20] = "start_up";
	BOOL			roll_over=FALSE, use_vector =TRUE;
	bool			p_flag, force_fail = false;
	unsigned int	test_num = 0;
	msUInt			pin_f_count(pin_group.Compare_Pins);

	msDouble		drv_start(pin_group.Drive_Pins), drv_stop(pin_group.Drive_Pins);
	msDouble		cmp_start(pin_group.Compare_Pins), cmp_stop(pin_group.Compare_Pins);

	msUInt			seq_flags(pin_group.Compare_Pins);
	msChar			func_dlog_info(pin_group.Compare_Pins);

	UINT16			lable_size;
	INT32			lable_offset;
	UINT32			stop_vect, hram_count; 
	UINT32			hram_idx, vector_idx, cyc_count, lp_count; 
	UINT16			buff_size;
	msDouble		T_Time(pin.DummyPin);// test time

	//setup paths for levels, timing
	UF.FlowManagement.GetProjectDirectoryLocation(proj_path, 100);
	strcat(proj_path, dir_name); //strcat: concatenate strings
	strcat(patt_path, proj_path); 
	strcat(patt_path, dir_pattern);
	strcat(patt_path, ours->pattern_name);

	//===========
	//start timer
	//===========
	tm1 = UF.Timer.GetTimeMarker(0);//time 0
	UF.Timer.Delay(2e-3);

	//-----------------------------------------------------------------------------------------
	//--------------- setup Digital Recv ------------------------------------------------------
	//-----------------------------------------------------------------------------------------
	DDP_WF_HANDLE recv_handle;
	DDP_WF_TYPE_e wave_type;

	msWaveForm	blank_data(pin.DummyPin,8,RRECT,"hram_memory"); //only DummyPin & RRECT supported in WaveForms arrays
	msUInt		ms_blank_data(pin.DummyPin,8), ms_r_data(pin.DummyPin,8), read_count(pin.DummyPin);
	msUShort	recv_status(pin.DummyPin);
	UINT32		samp = 8, bits_samp	= 8, offset = 0, count = 8;

	wave_type		= DDP_WF_PARALLEL;
	blank_data		= 0; //msWaveForm
	ms_blank_data	= 0; //msUInt
	samp			= 8;
	bits_samp		= 8;
	offset			= 0;
	count			= 8;

	status = hw.ddp->define_receive_waveform("hram_memory" , wave_type, samp, pin_group.Compare_Pins, bits_samp, recv_handle);
	status = hw.ddp->load_waveform(recv_handle, ms_blank_data, offset, count); 
	status = hw.ddp->read_waveform(recv_handle, ms_r_data, offset, count);
	status = hw.ddp->arm_waveform(recv_handle,offset,count);
	//------------------------------------------------------------------------------------------

	//levels, timing, load pattern
	set_levels_tool(ours->levels_file);

	//=============================================================
	//on 1st run >1sec to load 32K pattern .. x series takes <700ms
	//on 2nd run ~300ms to load 32K pattern
	//=============================================================
	tm_start = UF.Timer.GetTimeMarker(0); // time 0
	load_patt = true;
	set_timing_tool(ours->timing_file, "Time_hram_32k", ours->pattern_name, tset_name, load_patt);
	load_patt =  false;
	tm_stop = UF.Timer.GetTimeMarker(0);
	timval  = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);// measured time

	//log time ... Want only 1 site active to log test time
	START_SERIALIZATION;
		UF.Timer.Delay(0);
		UF.Site.DisableAllSites();
		UF.Site.EnableSite(SiteI);
		break; //only want 1 site active for dlog of test time
	END_SERIALIZATION;

	T_Time.set_value(timval); //elapse time
	smartDatalog(T_Time, POWER_MILLI, ++test_num, pin.DummyPin);//load time
	UF.Site.EnableAllSites();

	PATTERN_EXECUTION_STATE_e exec;
	FAIL_MODE_RESPONSE_e fail_mode; 
	HISTORY_MODE_e hist_mode; 

	//------------------ setup fail mem ------------
	fail_mode = CONTINUE_ON_FAIL; // HALT_ON_FAIL;
	status = hw.ddp->clear_fails(pin_group.Compare_Pins);
	status = hw.ddp->set_fail_mode(fail_mode);
		
	//----------------------------------------------
	//setup HRAM Test 1 - Just preliminary - no dlog
	//----------------------------------------------
	hist_mode = HISTORY_LOG_ALL_CYCLES;
	HRAM_setup(ours->pattern_name, "ten_vec_left", 0, hist_mode,use_vector); // 0=offset vector

	p_time = 10*1e-6; //pattern run time for 32k vectors
	status = hw.ddp->run_pattern(patt_path,"ten_vec_left",exec,10e-3);

	status = hw.ddp->did_pattern_pass(p_flag);
	status = hw.ddp->get_pattern_stop_vector_number(stop_vect);
	status = hw.ddp->get_history_count(hram_count);

	//get receive memory -------
	hw.ddp->abort_waveform(recv_handle); //due to Recv mem being busy
	count = 4;
	status =hw.ddp->read_waveform(recv_handle, ms_r_data, offset, count); // Recv Mem was busy. patt missing 4 V's,
	status = hw.ddp->query_waveform(recv_handle, recv_status, read_count);// even though read_count set to 4
	ms_r_data = 0;

	//check detail failures
	msBool f_flag(pin.DummyPin);
	msUInt first_fail(pin.DummyPin);
	msChar dlog_data(pin_group.Compare_Pins);
	msUInt first_cyc_fail(pin.DummyPin),first_loop_count(pin.DummyPin), hram_index(pin.DummyPin);

	status = hw.ddp->read_pattern_result(f_flag,first_fail,dlog_data,first_cyc_fail,first_loop_count,seq_flags,hram_index);
									//	  1			 2		   3		  4				 5				6		   7
	//-----------------
	//setup HRAM Test 2 
	//-----------------
	//------------------ setup fail mem ------------
	HRAM_setup(ours->pattern_name, ours->label_name, ours->offset_vector, hist_mode,use_vector);
	count = 8;
	status = hw.ddp->arm_waveform(recv_handle,offset,count);

	p_time = 32000*1e-6; //pattern run time for 32k vectors
	status = hw.ddp->run_pattern(patt_path,ours->label_name,exec,1);//32ms
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time);

	//get fail data ------------
	status = hw.ddp->did_pattern_pass(p_flag);
	status = hw.ddp->get_pattern_stop_vector_number(stop_vect);
	status = hw.ddp->get_pin_fail_count(pin_f_count);			//msUInt WORKS

	//get receive memory -------
	status =hw.ddp->read_waveform(recv_handle, ms_r_data, offset, count);
	status = hw.ddp->query_waveform(recv_handle, recv_status, read_count);

	//get HRAM data ------------
	hram_idx		= 0;
	buff_size		= 0;
	status = hw.ddp->get_history_count(hram_count);
	status = hw.ddp->get_history_data(hram_idx,vector_idx,buff_size,"",lable_size,lable_offset,cyc_count,lp_count,seq_flags,func_dlog_info);
									//	  1			 2		  3		 4		5		   6		  7		   8		 9			  10
	//get fail data if pattern fails
	if (p_flag = false){
		status = hw.ddp->read_pattern_result(f_flag,first_fail,dlog_data,first_cyc_fail,first_loop_count,seq_flags,hram_index);
	}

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
	for (int pin_num=0; pin_num < 8; pin_num++) {
		test_num = test_num + 1;
		START_SERIALIZATION;
			pin_f_count.get_site_pin_sample_value(SiteI,(pin_num+8),0,&int_datalog_val);
			datalog_val_2.set_site_value(SiteI,int_datalog_val);
			smartDatalog(datalog_val_2,	POWER_UNIT, test_num,(pin_num+8),DATALOG_AVG);
		END_SERIALIZATION;
	}

	//dlog HRAM data 
	msInt int_hram_count(pin.DummyPin), int_vect_count, int_cycle_count;

	int_hram_count = hram_count;
	int_vect_count = vector_idx;
	int_cycle_count= cyc_count;

	START_SERIALIZATION;
		UF.Timer.Delay(0);
		UF.Site.DisableAllSites();
		UF.Site.EnableSite(SiteI);
		break; //only want 1 site active for dlog of test time
	END_SERIALIZATION;

	smartDatalog(int_hram_count,  POWER_UNIT, ++test_num, pin.DummyPin, DATALOG_AVG);
	smartDatalog(int_vect_count,  POWER_UNIT, ++test_num, pin.DummyPin, DATALOG_AVG);
	smartDatalog(int_cycle_count, POWER_UNIT, ++test_num, pin.DummyPin, DATALOG_AVG);

	// wrap it up
	UF.Site.EnableAllSites();

	hw.ddp->abort_waveform(recv_handle);
	hw.ddp->release_waveform(recv_handle);

	//==============================================================
	//takes up to 500ms to unload 32K pattern .. x series takes 20ms
	//==============================================================
	status = hw.ddp->halt_pattern();
	tm_start = UF.Timer.GetTimeMarker(0); // time 0	datalog_val_2 = 0;
	status = hw.ddp->unload_pattern(patt_path);//takes 500ms

	//clear out patt_path to reload pattern
	char *begin = patt_path;
	char *end = begin + sizeof(patt_path);
	std::fill(begin, end, 0);

	strcat(patt_path, proj_path); 
	strcat(patt_path, dir_pattern);
	strcat(patt_path, "acq_m_pat2_aslx.do");
	status = hw.ddp->load_pattern(patt_path);//takes 500ms


	tm_stop = UF.Timer.GetTimeMarker(0);
	timval  = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);// measured time

	test_num = 21;
	T_Time.set_value(timval); //elapse time
	smartDatalog(T_Time, POWER_MILLI, test_num, pin.DummyPin); //unload time

	status = hw.ddp->disable_loadboard_clocks();
	status = hw.ddp->disconnect_all(pin_group.All_Digital_Pins);

	//=========================================================
	//stop timer and calc time difference, d1
	//=========================================================
	tm2 = UF.Timer.GetTimeMarker(0);
	d1  = UF.Timer.TimeMarkerDelta(tm1, tm2);//measured time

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

	//=========================================================
}
