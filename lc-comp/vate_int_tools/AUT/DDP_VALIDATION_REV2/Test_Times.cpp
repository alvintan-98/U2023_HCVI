//==============================================================================
// Test_Times.cpp (User function)
//
//	void Test_Times_user_init(test_function& func)
//	void Test_Times(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Test_Times.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Test_Times_user_init(test_function& func)
{
	Test_Times_params *ours;
	ours = (Test_Times_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Test_Times(test_function& func)
{
	// The two lines below must be the first two in the function.
	Test_Times_params *ours;
	ours = (Test_Times_params *)func.params;

	//==================================================================================//
	// Variables declaration
	//==================================================================================//
	msDouble		T_Time(pin.DummyPin);
	msDouble		clear_this(pin_group.All_Digital_Pins);
	msDouble		meas(pin.DD_CH1);
	int				test_num	= 0;
	char			proj_path  [180]	= "",
					patt_path  [180]	= "",
					dir_name   [30]		= {"Data_Files\\"},
					dir_pattern[20]		= {"Patterns\\"},
					patt_name  [30]		= {"hram_32k_aslx.do"};
	UINT32			failure_count, cycles, stop_vect;
	bool			p_flag;
	msBool			f_flag(pin.DummyPin); 
	msUInt			pin_f_count(pin_group.Compare_Pins);
	double			temp1, temp2;
	msInt			ch13_ex_t1_2(pin.DummyPin);
	msInt			ch13_ex_t1_1(pin.DummyPin);
	bool			use_vector = true;
	FAIL_MODE_RESPONSE_e	fail_mode; 
	HISTORY_MODE_e			hist_mode;

	tm_start = UF.Timer.GetTimeMarker(0.0);	// Start marker (corresponds to 0)
	//==================================================================================//
	// 1. hw.ddp->connect
	//==================================================================================//
	tm_start = UF.Timer.GetTimeMarker(0.0);	// Start marker (corresponds to 0)
	hw.ddp->connect(pin_group.All_Digital_Pins);
	tm_stop = UF.Timer.GetTimeMarker(0);
	timval  = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);
	T_Time.set_value(timval); //elapse time from when tm was started above
	smartDatalog(T_Time, POWER_MICRO, ++test_num, pin.DummyPin); //++test_num preincrements before its used

	//==================================================================================//
	// 2. hw.ddp->disconnect
	//==================================================================================//
	tm_start = UF.Timer.GetTimeMarker(0.0);	// Start marker (corresponds to 0)
	hw.ddp->disconnect(pin_group.All_Digital_Pins);
	tm_stop = UF.Timer.GetTimeMarker(0);
	timval  = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);
	T_Time.set_value(timval); //elapse time from when tm was started above
	smartDatalog(T_Time, POWER_MICRO, ++test_num, pin.DummyPin);//test_num++ would increment after its used

	//==================================================================================//
	// 3. hw.ddp->disconnect_all
	//==================================================================================//
	tm_start = UF.Timer.GetTimeMarker(0.0);	// Start marker (corresponds to 0)
	hw.ddp->disconnect_all(pin_group.All_Digital_Pins);
	tm_stop = UF.Timer.GetTimeMarker(0);
	timval  = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);
	T_Time.set_value(timval); //elapse time from when tm was started above
	smartDatalog(T_Time, POWER_MICRO, ++test_num, pin.DummyPin);

	//==================================================================================//
	// 4. pmu_measure
	//==================================================================================//
	tm_start = UF.Timer.GetTimeMarker(0.0);	// Start marker (corresponds to 0)
	status = hw.ddp->measure_pmu(pin.DD_CH1, meas, 0);
	tm_stop = UF.Timer.GetTimeMarker(0);
	timval  = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);
	T_Time.set_value(timval); //elapse time from when tm was started above
	smartDatalog(T_Time, POWER_MICRO, ++test_num, pin.DummyPin);

	//==================================================================================//
	// 5. load a 32K pattern
	//==================================================================================//
	//set project path
	UF.FlowManagement.GetProjectDirectoryLocation(proj_path, 100);
	strcat(proj_path, dir_name);
	//set pattern path
	strcat(patt_path, proj_path); 
	strcat(patt_path, dir_pattern); 
	strcat(patt_path, patt_name);//"hram_32k_aslx.do"

	tm_start = UF.Timer.GetTimeMarker(0.0);	// Start marker (corresponds to 0)
	status = hw.ddp->load_pattern(patt_path);
	tm_stop = UF.Timer.GetTimeMarker(0);
	timval  = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);
	T_Time.set_value(timval); //elapse time from when tm was started above
	smartDatalog(T_Time, POWER_MILLI, ++test_num, pin.DummyPin);

	//==================================================================================//
	// 7. clear multisite variables
	//==================================================================================//
	tm_start = UF.Timer.GetTimeMarker(0.0);	// Start marker (corresponds to 0)
	clear_this = 0;
	clear_this = 1;
	tm_stop = UF.Timer.GetTimeMarker(0);
	timval  = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);
	T_Time.set_value(timval); //elapse time from when tm was started above
	smartDatalog(T_Time, POWER_MICRO, ++test_num, pin.DummyPin);	

	//==================================================================================//
	// 8. pattern api - hw.ddp->start_pattern(patt_path,"ten_vec_left"); 
	//==================================================================================//
	//------------------ setup fail mem ------------
	fail_mode = CONTINUE_ON_FAIL; // HALT_ON_FAIL;
	status = hw.ddp->clear_fails(pin_group.Compare_Pins);
	status = hw.ddp->set_fail_mode(fail_mode);
	//------------------ setup HRAM ------------
	hist_mode = HISTORY_LOG_ALL_CYCLES;
	HRAM_setup(patt_name, "ten_vec_left", 0, hist_mode, use_vector); // 0=offset vector
	hw.ddp->connect();
	tm_start = UF.Timer.GetTimeMarker(0);

	//status = hw.ddp->start_pattern(patt_path,"ten_vec_left"); 
	hw.ddp->run_pattern(patt_path,"ten_vec_left", 100e-6);
	tm_stop = UF.Timer.GetTimeMarker(0);
	timval  = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);// measured time
	T_Time.set_value(timval); //elapse time from when tm was started above
	smartDatalog(T_Time, POWER_MICRO, ++test_num, pin.DummyPin);	

	//------------------ get fail data  ------------
	tm_start = UF.Timer.GetTimeMarker(0);
	status = hw.ddp->did_pattern_pass(p_flag);
	tm_stop = UF.Timer.GetTimeMarker(0);
	timval  = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);// measured time

	tm_start = UF.Timer.GetTimeMarker(0);
	status = hw.ddp->get_pattern_fail_count(failure_count);		//max fail count on any pin
	tm_stop = UF.Timer.GetTimeMarker(0);
	timval  = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);// measured time

	//==================================================================================//
	// 8. pattern api - hw.ddp->did_pattern_fail(f_flag);
	//==================================================================================//
	tm_start = UF.Timer.GetTimeMarker(0);
	status = hw.ddp->did_pattern_fail(f_flag);					//msBool 
	tm_stop = UF.Timer.GetTimeMarker(0);
	timval  = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);// measured time
	T_Time.set_value(timval); //elapse time from when tm was started above
	smartDatalog(T_Time, POWER_MICRO, ++test_num, pin.DummyPin);	

	//==================================================================================//
	// 9. pattern api - hw.ddp->get_pin_fail_count(pin_f_count);
	//==================================================================================//
	tm_start = UF.Timer.GetTimeMarker(0);
	status = hw.ddp->get_pin_fail_count(pin_f_count);			//msUInt 
	tm_stop = UF.Timer.GetTimeMarker(0);
	timval  = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);// measured time
	T_Time.set_value(timval); //elapse time from when tm was started above
	smartDatalog(T_Time, POWER_MICRO, ++test_num, pin.DummyPin);	

	tm_start = UF.Timer.GetTimeMarker(0);
	status = hw.ddp->get_pattern_stop_vector_number(stop_vect);	//UINT32 
	tm_stop = UF.Timer.GetTimeMarker(0);
	timval  = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);// measured time

	tm_start = UF.Timer.GetTimeMarker(0);
	status = hw.ddp->get_pattern_cycle_count(cycles);			//UINT32  
	tm_stop = UF.Timer.GetTimeMarker(0);
	timval  = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);// measured time


	//==================================================================================//
	// 10. Spirox typical test
	//==================================================================================//
	tm_start = UF.Timer.GetTimeMarker(0);
	int loop_num = 1;
	msDouble result_0(pin.DD_CH1,5);
	msDouble result_1(pin.DD_CH1,5);
	msDouble result_2(pin.DD_CH1,5);
	msDouble result_3(pin.DD_CH1,5);
	msDouble result_4(pin.DD_CH1,5);
	msDouble result_5(pin.DD_CH1,5);
	msDouble result_6(pin.DD_CH1,5);
	msDouble result_7(pin.DD_CH1,5);
	msDouble result_8(pin.DD_CH1,5);
	msDouble result_9(pin.DD_CH1,5);
	msDouble result_10(pin.DD_CH1,5);
	msDouble result_11(pin.DD_CH1,5);
	msDouble result_12(pin.DD_CH1,5);
	msDouble result_13(pin.DD_CH1,5);
	msDouble result_14(pin.DD_CH1,5);
	msDouble result_15(pin.DD_CH1,5);
	msDouble result_16(pin.DD_CH1,5);
	msDouble result_17(pin.DD_CH1,5);
	msDouble result_18(pin.DD_CH1,5);
	msDouble result_19(pin.DD_CH1,5);
	bool	 bob;

	tm_stop = UF.Timer.GetTimeMarker(0);
	timval  = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);// measured time
	UF.Timer.Delay(0);
	timval=timval*18;//extrapolate to 350 msDoubles being set by in Spirox pgm

	//ms_s_data.set_site_pin_sample_value(s,pin.DummyPin,0,0x0001); //1
	result_0.set_site_pin_sample_value(1,pin.DD_CH1,0,12);
	result_0.set_site_pin_sample_value(1,pin.DD_CH1,1,12);

	T_Time.set_value(timval); //elapse time from when tm was started above
	smartDatalog(T_Time, POWER_MILLI, ++test_num, pin.DummyPin);

	//levels, timing, load pattern
	set_levels_tool("DDP_Levels_KJ.ldx");
	set_timing_tool("Time_Setup.tdx", "Time_hram_32k", patt_name, "T3", false);
	//hw.ddp->connect(pin_group.Drive_Pins);
	//hw.ddp->connect(pin_group.Compare_Pins);
	hw.ddp->enable_loadboard_clocks();
	HRAM_setup(patt_name, "ten_vec_left", 0, hist_mode, use_vector); // 0=offset vector

	tm_start = UF.Timer.GetTimeMarker(0);
	for (loop_num=1; loop_num < 2; loop_num++) {
		hw.ddp->run_pattern(patt_path,"ten_vec_left", 100e-6);	//500us * loop_num
		hw.ddp->did_pattern_fail(f_flag);						//200us * loop_num
		hw.ddp->get_pin_fail_count(pin_f_count);				//260us * loop_num
		START_SERIALIZATION //12.9us * loop_num
			f_flag.set_site_pin_sample_value(SiteI,pin.DummyPin,0,bob);
			if(!bob) // if did_pattern_fail returned false exec next line
				ch13_ex_t1_2 += 1;
			pin_f_count.get_avg(1, pin.DD_CH9, &temp1);
			pin_f_count.get_avg(1, pin.DD_CH9, &temp1);
			if(temp1 == 0)	ch13_ex_t1_1 += 1;
			if(temp2 == 0)	ch13_ex_t1_1 += 2;
		END_SERIALIZATION
	}
	//hw.ddp->did_pattern_fail(f_flag);
	//hw.ddp->get_pin_fail_count(pin_f_count);

	tm_stop = UF.Timer.GetTimeMarker(0);
	timval  = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);// measured time
	T_Time.set_value(timval); //elapse time from when tm was started above
	smartDatalog(T_Time, POWER_MILLI, ++test_num, pin.DummyPin);

	//==================================================================================//
	// 10. unload a 32K pattern
	//==================================================================================//
	tm_start = UF.Timer.GetTimeMarker(0.0);	// Start marker (corresponds to 0)
	status = hw.ddp->unload_pattern(patt_path); 
	tm_stop = UF.Timer.GetTimeMarker(0);
	timval  = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);
	T_Time.set_value(timval); //elapse time from when tm was started above
	smartDatalog(T_Time, POWER_MILLI, ++test_num, pin.DummyPin);
}
