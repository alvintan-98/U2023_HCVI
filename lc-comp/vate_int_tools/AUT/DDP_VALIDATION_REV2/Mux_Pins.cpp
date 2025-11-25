//==============================================================================
// Mux_Pins.cpp (User function)
//
//	void Mux_Pins_user_init(test_function& func)
//	void Mux_Pins(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Mux_Pins.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Mux_Pins_user_init(test_function& func)
{
	Mux_Pins_params *ours;
	ours = (Mux_Pins_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Mux_Pins(test_function& func)
{
	// The two lines below must be the first two in the function.
	Mux_Pins_params *ours;
	ours = (Mux_Pins_params *)func.params;

	msDouble datalog_val(pin.DummyPin);
	char			proj_path[180]	= "";
	char			dir_name[20]	= {"Data_Files\\"};
	char			dir_pattern[20]= {"Patterns\\"};
	char			patt_path[180] = "";
	char			patt_name[20]  = "";
	char			tset_name[30]	= "Mux_time";
	char			patt_list[180] = "";

	char			time_file[20]	= "DDP_TT.txt";
	char			time_path[180]	= "";			    //
	char			test_name[25]	= "Mux_Pins         ";

	UINT32			failure_count;
	double			p_time;
	bool			p_flag, use_vector = true;
	msBool			f_flag(pin.DummyPin);
	unsigned int	test_num = 0;
	msUInt			pin_f_count(pin_group.Compare_Pins);
	msDouble		T_Time(pin.DummyPin);// test time
	bool			mux_mode = true;

	UF.FlowManagement.GetProjectDirectoryLocation(proj_path, 100);
	strcat(proj_path, dir_name); //strcat: concatenate strings
	strcat(patt_path, proj_path);
	strcat(patt_path, dir_pattern);
	strcat(patt_path, ours->pattern_name);

	//===========
	//start timer
	//===========
	tm1 = UF.Timer.GetTimeMarker(0);


	//-----------------------------------------------------------------------------------------
	//--------------- setup Digital Recv ------------------------------------------------------
	//-----------------------------------------------------------------------------------------
	DDP_WF_TYPE_e wave_type;
	DDP_WF_HANDLE recv_handle;
	UINT32		samp = 8, bits_samp	= 8, offset = 0, count = 8;

	msWaveForm	blank_data(pin.DummyPin,8,RRECT,"acq_memory"); //only DummyPin & RRECT supported in WaveForms arrays
	msUInt		ms_blank_data(pin.DummyPin,8);
	msUShort	recv_status(pin.DummyPin);
	msUInt		ms_r_data(pin.DummyPin,8);
	wave_type	= DDP_WF_PARALLEL;

	execute_this = true; 
	if (execute_this) 
		{
		blank_data		= 0; //msWaveForm
		ms_blank_data	= 0; //msUInt
		samp			= 8;
		bits_samp		= 8;
		offset			= 0;
		count			= 8;

		status = hw.ddp->define_receive_waveform("muxed_mem" , wave_type, samp, pin_group.muxPins_C, bits_samp, recv_handle);
		status = hw.ddp->load_waveform(recv_handle, ms_blank_data, offset, count); 
		status = hw.ddp->read_waveform(recv_handle, ms_r_data, offset, count);
		status = hw.ddp->arm_waveform(recv_handle,offset,count);
		}
	//setup levels, timing, load pattern
	set_levels_tool(ours->levels_file);
	load_patt = true;
	set_timing_tool(ours->timing_file, "Mux_mode", ours->pattern_name, tset_name, load_patt);
	load_patt = false;
	p_time = 50*1e-6; //pattern run time 

	PATTERN_EXECUTION_STATE_e exec;
	FAIL_MODE_RESPONSE_e fail_mode; 
	HISTORY_MODE_e hist_mode;

	//setup HRAM 
	hist_mode = HISTORY_LOG_ALL_CYCLES;
	HRAM_setup(ours->pattern_name, ours->label_name, 0, hist_mode, use_vector); // 0=offset vector

	//setup fail mem
	fail_mode = CONTINUE_ON_FAIL; // HALT_ON_FAIL;
	setup_fail_mem(fail_mode);

	//------------------------------------------- 
	//check out mux (NRZ) mode
	//-------------------------------------------
	//BOOL mux_mode = true;
	status = hw.ddp->start_pattern(patt_path,ours->label_name); //X-Series ... pattern tells pins they're in mux mode
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time);

	//------------------ get fail data  ------------
	status = hw.ddp->did_pattern_pass(p_flag);
	status = hw.ddp->get_pattern_fail_count(failure_count);
	status = hw.ddp->did_pattern_fail(f_flag);
	status = hw.ddp->get_pin_fail_count(pin_f_count);

	//DLOG msDouble "msDouble datalog_val(pin.DummyPin)"
	if(p_flag) 
		datalog_val = 0; //pattern pass
	else
		datalog_val = 1; //pattern fail

	test_num = test_num + 1;
	smartDatalog(datalog_val,   POWER_UNIT, test_num, pin.DummyPin, DATALOG_AVG);

	//------------------ get receive memory ------------------ 
	//Prealpha2 9-8-10: additional extended micro code W<site#> A<site#> works against SPR131246 & 131268
	//Alpha1.3  9-8-10: additional extened u-code fails to work. only site 1 data is valid 

if (!eval_cx_aslx){
	//-------------------------------------
	//check out mux mode (RZ) in keep alive
	//-------------------------------------
	const char* ka_pin_format;
	//setup timing
	set_timing_tool(ours->timing_file, "Mux_mode_ka", ours->pattern_name, tset_name, load_patt);
	status = hw.ddp->set_keep_alive_timeset(patt_path, "Mux_time");
	ka_pin_format = "11111111"; //ka data for Drive_Pins
	status = hw.ddp->set_keep_alive_pindata(pin_group.Drive_Pins, ka_pin_format);
	status = hw.ddp->enable_keep_alive(pin_group.Drive_Pins);

	HRAM_setup(ours->pattern_name, "mux_rz", 0, hist_mode, use_vector); // 0=offset vector
	status = hw.ddp->start_pattern(patt_path,"mux_rz"); //X-Series ... pattern tells pins they're in mux mode
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time);

	//------------------ get fail data  ------------
	status = hw.ddp->did_pattern_pass(p_flag);

	//DLOG msDouble "msDouble datalog_val(pin.DummyPin)"
	if(p_flag) {
		datalog_val = 0; //pattern pass
		if(exec != 2){
			datalog_val=1;
		}
	}else{
		datalog_val = 1; //pattern fail
	}
	test_num = test_num + 1;
	smartDatalog(datalog_val,   POWER_UNIT, test_num, pin.DummyPin, DATALOG_AVG);

	execute_this = true;
	if (execute_this)
	status = hw.ddp->read_waveform (recv_handle, ms_r_data, offset, count); //ms_r_data = 192,64,0,0,128,64,0,0
	status = hw.ddp->stop_keep_alive();
}
	// wrap it up
	UF.Site.EnableAllSites();

	//stays in mux mode unless in preAlpha Sept 30 build w/the next 2 api's. however, they goes back into mux mode when 
	//fetching and setting the timing again. this happens even when the Timing Setup Editor's "T-set independent info" 
	//tab has the Mux Mode column as "No".
	mux_mode = false; 
	status = hw.ddp->set_multiplex_mode(pin_group.mux_drv_odd, mux_mode); //remove mux mode
	status = hw.ddp->set_multiplex_mode(pin_group.mux_cmp_odd, mux_mode); //remove mux mode

	status = hw.ddp->halt_pattern();
	status = hw.ddp->unload_pattern(patt_path);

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