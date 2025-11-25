//==============================================================================
// CPU_Patt_Flags.cpp (User function)
//
//	void CPU_Patt_Flags_user_init(test_function& func)
//	void CPU_Patt_Flags(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "CPU_Patt_Flags.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void CPU_Patt_Flags_user_init(test_function& func)
{
	CPU_Patt_Flags_params *ours;
	ours = (CPU_Patt_Flags_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void CPU_Patt_Flags(test_function& func)
{
	// The two lines below must be the first two in the function.
	CPU_Patt_Flags_params *ours;
	ours = (CPU_Patt_Flags_params *)func.params;

	msDouble datalog_val(pin.DummyPin),datalog_val_1(pin.DummyPin);
	msDouble datalog_val_2(pin_group.Compare_Pins);

	char proj_path[180]	= "";
	char dir_name[20]	= {"Data_Files\\"};
	char dir_pattern[20]= {"Patterns\\"};
	char patt_path[180] = "";
	char patt_name[20]  = "";
	char tset_name[30]	= "Timing_acqm";
	char patt_list[180] = "";

	char			time_file[20]	= "DDP_TT.txt";
	char			time_path[180]	= "";			    //
	char			test_name[25]	= "CPU_Patt_Flags   ";

	bool			use_vector = true;
	msBool			f_flag(pin.DummyPin);
	unsigned int	test_num = 0;
	msUInt			pin_f_count(pin_group.Compare_Pins);
	double			p_time;
	msDouble		T_Time(pin.DummyPin);// test time

	hw.ddp->unmask_fails(pin_group.Compare_Pins);

	UF.FlowManagement.GetProjectDirectoryLocation(proj_path, 100);
	strcat(proj_path, dir_name); //strcat: concatenate strings
	strcat(patt_path, proj_path);
	strcat(patt_path, dir_pattern);
	strcat(patt_path, ours->pattern_name);

	//===========
	//start timer
	//===========
	tm1 = UF.Timer.GetTimeMarker(0);
	UF.Timer.Delay(2e-3);

	PATTERN_EXECUTION_STATE_e exec;
	FAIL_MODE_RESPONSE_e fail_mode; 
	HISTORY_MODE_e hist_mode;

	//Sequencer is a single site thing
	
	START_SERIALIZATION;
		UF.Timer.Delay(0);
		UF.Site.DisableAllSites();
		UF.Site.EnableSite(SiteI);
		break; //only want 1 site active for dlog of test time
	END_SERIALIZATION;

	//setup levels, timing, load pattern
	set_levels_tool(ours->levels_file);
	load_patt = true;
	set_timing_tool(ours->timing_file, "Time_KJ", ours->pattern_name, tset_name, load_patt);

	p_time = 4*5000/1e6; //see pattern ... this is 25ms longer than pattern

	//------------------ setup fail mem ------------
	fail_mode = CONTINUE_ON_FAIL; // HALT_ON_FAIL;
	status = hw.ddp->clear_fails(pin_group.Compare_Pins);
	status = hw.ddp->set_fail_mode(fail_mode);
	UF.Timer.Delay(0.01);

	//------------------ setup HRAM ------------
	hist_mode = HISTORY_LOG_FAILING_CYCLES;//HISTORY_LOG_ALL_CYCLES;//HISTORY_LOG_FAILING_CYCLES
	HRAM_setup(ours->pattern_name, ours->label_name, 0, hist_mode, use_vector); // 0=offset vector

	//------------------- setup format
	msDouble drv_start(pin_group.Drive_Pins)  , drv_stop(pin_group.Drive_Pins);
	DDP_DRIVE_DATA_FORMAT_e format;

	format = RZ;
	status =  hw.ddp->set_data_format(pin_group.Drive_Pins, format);
	
	drv_start = 0e-9;
	drv_stop  = 0.6*1e-6;
	status	  = hw.ddp->set_drive_timing(pin_group.Drive_Pins,patt_path,tset_name,drv_start,drv_stop);

	//----------------------------------------------------------------------
	//-- Control program from the pattern with Halt and CPU Flags C1, C2 ---
	//----------------------------------------------------------------------
	UINT16 rcode, patt_halt, pattern_run_c1, pattern_stop_c1;

	bool cpu_c1=false, cpu_c2 = false;

	status = hw.ddp->set_cpu_flag(cpu_c1,cpu_c1);

	//check out halt_pattern api ------------
	status = hw.ddp->start_pattern(patt_path,ours->label_name); //"cpu_flag_ck"
	status = hw.ddp->get_pattern_execution_state(exec);

	status = hw.ddp->halt_pattern();
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time); //gives patt time to finish
	status = hw.ddp->get_pattern_execution_state(exec);

	patt_halt = exec;

	//dlog halt_pattern results
	msInt int_halt(pin.DummyPin);

	int_halt = patt_halt;
	test_num = test_num + 1; 
	smartDatalog(int_halt,  POWER_UNIT, test_num, pin.DummyPin, DATALOG_AVG);

	//check out C1 & C2 flags ------------
	UF.Timer.Delay(100e-3);
	status = hw.ddp->start_pattern(patt_path,ours->label_name);
	status = hw.ddp->get_pattern_execution_state(exec);

	pattern_run_c1 = exec;

	//set CPU C1 flag
	cpu_c1 = true;
	exec = PATTERN_EXECUTION_STATE_IDLE;//clear is to see c1 and c2 work

	status = hw.ddp->set_cpu_flag(cpu_c1, cpu_c2); //pattern looping until C1 is true
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time);

	status = hw.ddp->get_pattern_execution_state(exec);

	pattern_stop_c1 = exec;

	//dlog C1 and C2 Flags
	msInt int_c1_flag(pin.DummyPin);

	int_c1_flag = pattern_run_c1;
	test_num = test_num + 1; 
	smartDatalog(int_c1_flag,  POWER_UNIT, test_num,   pin.DummyPin, DATALOG_AVG);

	int_c1_flag = pattern_stop_c1;
	test_num = test_num + 1; 
	smartDatalog(int_c1_flag,  POWER_UNIT, test_num,   pin.DummyPin, DATALOG_AVG);

	//------------------------------------------------------------------------
	//-- Control program from the pattern with Sequencer (S1, S2) HW Flags ---
	//------------------------------------------------------------------------
	UINT16 pattern_run_s1, pattern_stop_s1;
	bool seq1 = true, seq2 = true;
	msBool s1flag, s2flag;

	status = hw.ddp->clear_seq_flag(true, true);//setting true will clear S1 & S2 (meaning they'll be set false)
	status = hw.ddp->get_seq_flag(seq1, seq2);  //want false false. pattern will set S1 true
	status = hw.ddp->get_pattern_execution_state(exec); 

	////////////////////////////////////////////////////
	//				check "timeout" here			  //
	////////////////////////////////////////////////////
	p_time = 5000*5/1e6; //patt take 20ms to get to halt, p_time > patt_time to reach the halt vector
	tm1 = UF.Timer.GetTimeMarker(0);
	hw.ddp->start_pattern(patt_path,"patt_flag_ck");//takes 300us to execute api
	tm2 = UF.Timer.GetTimeMarker(0);
	d1  = UF.Timer.TimeMarkerDelta(tm1, tm2);
	hw.ddp->get_pattern_execution_state(exec); //should be running this early in patt, no timeout passed in
	UF.Timer.Delay(p_time);//timeout not working - spr137636 - set debug_spr = true when fixed
	pattern_run_s1 = exec;

	status = hw.ddp->get_seq_flag(seq1, seq2);			// seq1 = true means pattern set it true
	status = hw.ddp->get_pattern_execution_state(exec); //should be idle now
	pattern_stop_s1 = exec;

	if(pattern_stop_s1 >1){
		status = hw.ddp->get_pattern_execution_state(exec); //for debug
	}

	status = hw.ddp->get_seq_flag(seq1, seq2); // seq1 = true means pattern set it true
	//dlog S1 and S2 Flags
	msInt int_s1_flag(pin.DummyPin);

	int_s1_flag = pattern_run_s1;//patt running, s1, s2 false
	test_num = test_num + 1; 
	smartDatalog(int_s1_flag,  POWER_UNIT, test_num,   pin.DummyPin, DATALOG_AVG);

	int_s1_flag = pattern_stop_s1;//patt set s1, s2 true
	test_num = test_num + 1; 
	smartDatalog(int_s1_flag,  POWER_UNIT, test_num,   pin.DummyPin, DATALOG_AVG);

	//------------------------------------------------------------------
	//----- Read Codes -------------------------------------------------
	//------------------------------------------------------------------
	seq1	= false;
	seq2	= true;
	status = hw.ddp->clear_seq_flag(seq1, seq2); //setting true will clear S1 and S2 (meaning they'll be set false)
	status = hw.ddp->get_seq_flag(seq1, seq2);	 //want false false. pattern will set S1 true
	status = hw.ddp->get_pattern_to_cpu_message(rcode);

	//dlog rcode
	msInt int_rcode(pin.DummyPin);

	int_rcode = rcode;
	test_num = test_num + 1; 
	smartDatalog(int_rcode,  POWER_UNIT, test_num,   pin.DummyPin, DATALOG_AVG);

	//------------------------------------------------------------------
	//----- Reset Sequencer --------------------------------------------
	//------------------------------------------------------------------
	status = hw.ddp->clear_seq_flag(true,true);//setting true will clear S1 & S2 (meaning they'll be set false)
	status = hw.ddp->get_seq_flag(seq1, seq2); //want false false. pattern will set S1 true

	status = hw.ddp->start_pattern(patt_path,"patt_flag_ck");
	status = hw.ddp->get_pattern_execution_state(exec); //should be running this early in patt
	status = hw.ddp->get_seq_flag(seq1, seq2);			//want false false. pattern hasn't reached S1, S2
	pattern_run_s1 = exec;								//running before reset_sequencer

	status = hw.ddp->reset_sequencer(); //stops pattern, s1 s2 NOT set (false false)

	status = hw.ddp->get_pattern_execution_state(exec); //should be idle. reset_sequencer did it
	pattern_stop_s1 = exec;
	int_halt = pattern_stop_s1;

	smartDatalog(int_halt,  POWER_UNIT, ++test_num, pin.DummyPin, DATALOG_AVG);

	status = hw.ddp->get_seq_flag(seq1, seq2);//want false false. reset_sequencer did it not patt
	s1flag = seq1;//single site anyway 
	s2flag = seq2;

	smartDatalog(s1flag,  POWER_UNIT, ++test_num,   pin.DummyPin, DATALOG_AVG);
	smartDatalog(s2flag,  POWER_UNIT, ++test_num,   pin.DummyPin, DATALOG_AVG);

	// wrap it up ------------
	UF.Site.EnableAllSites();

	format = NRZ;
	status = hw.ddp->set_data_format(pin_group.Drive_Pins, format);
	
	drv_start = 0e-9;
	drv_stop  = 1*1e-6;
	status = hw.ddp->set_drive_timing(pin_group.Drive_Pins,patt_path,tset_name,drv_start,drv_stop);		//remove

	status = hw.ddp->halt_pattern();

	status = hw.ddp->disconnect();
	status = hw.ddp->disconnect_all(pin_group.All_Digital_Pins);

	status = hw.ddp->halt_pattern();
	status = hw.ddp->unload_pattern(patt_path); //have to unload to reload pattern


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
