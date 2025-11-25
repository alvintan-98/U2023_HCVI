//==============================================================================
// DTMU_X_Series.cpp (User function)
//
//	void DTMU_X_Series_user_init(test_function& func)
//	void DTMU_X_Series(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "DTMU_X_Series.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void DTMU_X_Series_user_init(test_function& func)
{
	DTMU_X_Series_params *ours;
	ours = (DTMU_X_Series_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void DTMU_X_Series(test_function& func)
{
	// The two lines below must be the first two in the function.
	DTMU_X_Series_params *ours;
	ours = (DTMU_X_Series_params *)func.params;
	char proj_path[180]	= "";
	char dir_name[20]	= {"Data_Files\\"};
	char dir_pattern[20]= {"Patterns\\"};
	char patt_path[180] = "";
	char patt_name[20]  = "";
	char tset_name[30]	= "Timing_acqm";
	char patt_list[180] = "";

	char			time_file[20]	= "DDP_TT.txt";
	char			time_path[180]	= "";			    //
	char			test_name[25]	= "DTMU             ";

	double			p_time;
	bool			p_flag = true, use_vector = true;
	unsigned int	test_num = 0;
	msBool			f_flag(pin.DummyPin);
	msUInt			pin_f_count(pin_group.Compare_Pins);
	msDouble		T_Time(pin.DummyPin);// test time
	bool			building_blocks = true;
	double			mclk = 100e6, c0=100, t0=1, drva=0, drvb=600e-9, cmpa=450e-9, cmpb=550e-9;
	double			delay_timer = 0e-3;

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
	tm_start = UF.Timer.GetTimeMarker(0); //stop timer
	
	set_levels_tool(ours->levels_file);
	timing_with_api = ours->use_api_timing; 
	if (timing_with_api){
		//load pattern
		tm_start = UF.Timer.GetTimeMarker(0); // time 0	datalog_val_2 = 0;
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
		format = RZ;
		status = hw.ddp->set_data_format(pin_group.Drive_Pins,format);
		format = OFF;
		status = hw.ddp->set_data_format(pin_group.Compare_Pins,format);

		tm_stop = UF.Timer.GetTimeMarker(0);
		timval  = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);// measured time
	}else{
		//tm_start = UF.Timer.GetTimeMarker(0); // time 0	datalog_val_2 = 0;
		load_patt = true;
		set_timing_tool(ours->timing_file, "DTMU_mode", ours->pattern_name, ours->tset_name, load_patt);
		load_patt = false;
	}
	p_time = 7*1e-6*10; //pattern run time 
	//----------------------------------------------------
	//---------- DTMU Specific Parameters ----------------
	//----------------------------------------------------
	PATTERN_EXECUTION_STATE_e exec;
	FAIL_MODE_RESPONSE_e fail_mode; 
	HISTORY_MODE_e hist_mode;
	DDP_DRIVE_DATA_FORMAT_e drv_format;

	msDouble				dtmu_results(pin.DD_CH9),
							level		(pin.DD_CH9),
							interval_immed(pin.DD_CH9), interval_chan(pin.DD_CH9), interval_patt(pin.DD_CH9),
							freq_immed(pin.DD_CH9), rise_chan(pin.DD_CH9), fall_patt(pin.DD_CH9),
							freq_pack(pin.DD_CH9), pos_pulse_pack(pin.DD_CH9), neg_pulse_pack(pin.DD_CH9),
							interval_pack(pin.DD_CH9), rise_pack(pin.DD_CH9), fall_pack(pin.DD_CH9),
							reset_chan(pin.DD_CH9);
	msInt					dtmu_status	(pin.DD_CH9);
	double					max_time, max_freq, stop_holdoff, aperture,
							max_rise  = 15e-9, blank = 0, blank_1=0;
	BOOL					meas_interval = true, pos_to_neg = true;
	msBool					cState(pin.DD_CH8); 
	BOOL					debug_spr = false;

	DTMU_ARM_HANDLE			hDTMU_Arm;
	DTMU_TRIGGER_HANDLE		hDTMU_Start;
	DTMU_TRIGGER_HANDLE		hDTMU_Stop;

	SLOPE_e					dtmu_slope_p;
	SLOPE_e					dtmu_slope_n;
	COMPARATOR_ID_e			cID; //enums available: VOH (high comparator), VOL (low comparator)

	//setup HRAM
	hist_mode = HISTORY_LOG_ALL_CYCLES;
	HRAM_setup(ours->pattern_name, "mike_exp", 0, hist_mode, use_vector); // 0=offset vector

	//setup fail mem
	fail_mode = CONTINUE_ON_FAIL; // HALT_ON_FAIL;
	setup_fail_mem(fail_mode);

	//setup Keep Alive 
	keep_alive_setup(patt_path, tset_name);

	tm_stop = UF.Timer.GetTimeMarker(0); //stop timer
	timval  = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);// 11ms setup time

	//--------------------------------------------------------------------
	//------------------- run site loop w/1 site active at a time --------
	//--------------------------------------------------------------------
	START_SERIALIZATION;
			tm_start = UF.Timer.GetTimeMarker(0); //stop timer
			UF.Site.EnableAllSites();//re-establish for each site loop
			hw.ddp->enable();		 //re-establish for each site loop
			UF.Site.DisableSite(SiteI);
			hw.ddp->disable(); //will apply to active ddp sites 
			UF.Site.EnableSite(SiteI);
			if (SiteI == 1){
				UF.Site.DisableSite(2);
				UF.Site.DisableSite(3);
			}else if (SiteI == 2){
				UF.Site.DisableSite(1);
				UF.Site.DisableSite(3);
			}else if (SiteI == 3){
				UF.Site.DisableSite(1);
				UF.Site.DisableSite(2);
			}
			hw.ddp->enable(); //will apply to active ddp sites 

			building_blocks = ours->building_blocks;
			building_blocks = true;
			if (building_blocks){
				//----------------------------------------------------
				//---------- Building Block DTMU Methods -------------
				//----------------------------------------------------
				//1. arm from the pattern (C={TMUARM}), software command or digital pin
				if (pos_to_neg){
					dtmu_slope_p	= SLOPE_POSITIVE; //SLOPE_POSITIVE;
					dtmu_slope_n	= SLOPE_NEGATIVE; //SLOPE_NEGATIVE;
					max_time		= 600e-9;
				}else{
					dtmu_slope_p	= SLOPE_NEGATIVE; //SLOPE_POSITIVE;
					dtmu_slope_n	= SLOPE_POSITIVE; //SLOPE_NEGATIVE;
					max_time		= 2e-6;
				}
				cID					= VOH; //use the high comparator to drive dtmu
				max_freq			= 1.0e6;
				stop_holdoff		= 200e-9;
				aperture			= 120e-6; //sys calcs # of pulses (120us/1us) expected over aperture (gate) time

				status = hw.ddp->reset_dtmu();
				hw.ddp->set_pin_control(pin.DD_CH1,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_LOW);
				hw.ddp->set_data_format(pin.DD_CH2,NRZ);
				hw.ddp->set_compare_levels(pin.DD_CH9,3,1);

				//1. measure interval arm immediate aka pos pulse immediate (X pgm)==================
				hw.ddp->dtmu_arm_immediate(hDTMU_Arm);//hDTMU_Arm is returned
				//cID = VOH;
				hw.ddp->dtmu_start(pin.DD_CH9, cID, dtmu_slope_p, hDTMU_Start); //use HI COMP (VOH) to start
				hw.ddp->dtmu_stop (pin.DD_CH9, cID, dtmu_slope_n, hDTMU_Stop);  //use HI COMP (VOH) to stop
				hw.ddp->dtmu_setup_interval_measurement(hDTMU_Arm, hDTMU_Start, hDTMU_Stop, max_time);

				hw.ddp->start_pattern(patt_path,"arm_chan"); //ours->label_name); 
				hw.ddp->dtmu_read(p_time,interval_immed,dtmu_status);
	
				interval_immed.get_site_pin_sample_value(SiteI,pin.DD_CH9,0,&blank);

				if (blank == 0)
					blank_1 = blank_1+1; //debugging

				hw.ddp->dtmu_arm_immediate(hDTMU_Arm);//hDTMU_Arm is returned
				hw.ddp->stop_keep_alive();
				hw.ddp->reset_dtmu();
				//2. measure interval arm on channel aka Pos Pulse Gate (X pgm)==================
				max_time	 = 1.0e-6;
				stop_holdoff = 0e-9;
				dtmu_results = 0;

				HRAM_setup(ours->pattern_name, "arm_chan", 0, hist_mode, use_vector); // 0=offset vector
				status = hw.ddp->set_compare_levels(pin.DD_CH10,2,2);
				hw.ddp->dtmu_arm_channel(pin.DD_CH10, cID, dtmu_slope_n, hDTMU_Arm);  //uses COMPHIGH
				hw.ddp->dtmu_start(pin.DD_CH9, cID, dtmu_slope_p, hDTMU_Start);  //use HI COMP (VOH) to start
				hw.ddp->dtmu_stop (pin.DD_CH9, cID, dtmu_slope_n, hDTMU_Stop);   //use HI COMP (VOH) to stop
				hw.ddp->dtmu_setup_interval_measurement(hDTMU_Arm, hDTMU_Start, hDTMU_Stop, max_time, stop_holdoff);

				hw.ddp->start_pattern(patt_path,"arm_chan"); //ours->label_name); 
				hw.ddp->dtmu_read(p_time,interval_chan,dtmu_status);
				interval_chan.get_site_pin_sample_value(SiteI,pin.DD_CH9,0,&blank);

				if (blank == 0)
					blank_1 = blank_1+1; //debugging


				//3. measure interval arm on pattern aka Pos Pulse Pattern (X pgm) ==================
				hw.ddp->set_pin_control(pin_group.All_Digital_Pins,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_LOW);
				hw.ddp->disable_keep_alive(pin_group.All_Digital_Pins);
				dtmu_results = 0;
				hw.ddp->dtmu_arm_pattern(hDTMU_Arm); 
				hw.ddp->dtmu_start(pin.DD_CH9, cID, dtmu_slope_p, hDTMU_Start);  //use HI COMP (VOH) to start
				hw.ddp->dtmu_stop (pin.DD_CH9, cID, dtmu_slope_n, hDTMU_Stop);   //use HI COMP (VOH) to stop
				hw.ddp->dtmu_setup_interval_measurement(hDTMU_Arm, hDTMU_Start, hDTMU_Stop, max_time);

				hw.ddp->start_pattern(patt_path,"arm_patt"); //ours->label_name); 
				hw.ddp->dtmu_read(p_time,interval_patt,dtmu_status);

				interval_chan.get_site_pin_sample_value(SiteI,pin.DD_CH9,0,&blank);

				if (blank == 0)
					blank_1 = blank_1+1; //debugging

				//tests 4 - 6 are not dlogged
				//4. measure frequency arm immediate =================
				hw.ddp->enable_keep_alive(pin_group.Drive_Pins);
				hw.ddp->start_keep_alive();

				hw.ddp->dtmu_arm_immediate(hDTMU_Arm);//hDTMU_Arm is returned
				hw.ddp->dtmu_setup_frequency_measurement(hDTMU_Arm,hDTMU_Start,max_freq,aperture);  //use HI COMP (VOH) to start

				hw.ddp->dtmu_read(p_time,freq_immed,dtmu_status);
				hw.ddp->stop_keep_alive();
				hw.ddp->disable_keep_alive(pin_group.All_Digital_Pins);

				//5. measure rise time arm channel =================
				dtmu_slope_p	= SLOPE_POSITIVE;
				dtmu_slope_n	= SLOPE_NEGATIVE;
				stop_holdoff	= 0;

				HRAM_setup(ours->pattern_name, "arm_chan", 0, hist_mode, use_vector); // 0=offset vector
	
				hw.ddp->get_compare_result(pin.DD_CH8,cID,cState); //just debugg'n
				hw.ddp->set_compare_levels(pin.DD_CH9, 4.0, 1.0); 

				hw.ddp->dtmu_arm_channel(pin.DD_CH10, cID, dtmu_slope_n, hDTMU_Arm); //use HI COMP (VOH) to arm
				cID = VOL;//lo comparator
				hw.ddp->dtmu_start(pin.DD_CH9, cID, dtmu_slope_p, hDTMU_Start); //use LO COMP (VOL) to start
				cID = VOH;//hi comparator
				hw.ddp->dtmu_stop (pin.DD_CH9, cID, dtmu_slope_p, hDTMU_Stop);  //use HI COMP (VOH) to stop
				stop_holdoff = 0;//100e-9;//10e-9;
				hw.ddp->dtmu_setup_interval_measurement(hDTMU_Arm,hDTMU_Start,hDTMU_Stop, max_rise,stop_holdoff);

				hw.ddp->start_pattern(patt_path,"arm_chan"); 
				hw.ddp->dtmu_read(p_time,rise_chan,dtmu_status);

				//6. measure fall time arm pattern =================
				hw.ddp->dtmu_arm_pattern(hDTMU_Arm); //use HI COMP (VOH) to start
				max_rise = 15e-9;
				stop_holdoff = 0e-9;

				cID = VOH;//hi comparator
				hw.ddp->dtmu_start(pin.DD_CH9, cID, dtmu_slope_n, hDTMU_Start);  //use HI COMP (VOH) to start
				cID = VOL;//lo comparator
				hw.ddp->dtmu_stop (pin.DD_CH9, cID, dtmu_slope_n, hDTMU_Stop);   //use LO COMP (VOL) to stop
				hw.ddp->dtmu_setup_interval_measurement(hDTMU_Arm,hDTMU_Start,hDTMU_Stop, max_rise,stop_holdoff);

				hw.ddp->start_pattern(patt_path,"arm_patt"); 
				hw.ddp->dtmu_read(p_time, fall_patt, dtmu_status);//SPR no arm at dtmu, no meas

			}else{ //package test method ///////////////////////////////////////////////
			
				//----------------------------------------------------
				//------- Packaged Stand Alone DTMU Methods ----------
				//----------------------------------------------------
				if (pos_to_neg){
					dtmu_slope_p	= SLOPE_POSITIVE; //SLOPE_POSITIVE;
					dtmu_slope_n	= SLOPE_NEGATIVE; //SLOPE_NEGATIVE;
					max_time		= 1000e-9;
				}else{
					dtmu_slope_p	= SLOPE_NEGATIVE; //SLOPE_POSITIVE;
					dtmu_slope_n	= SLOPE_POSITIVE; //SLOPE_NEGATIVE;
					max_time		= 2e-6;
				}
				hw.ddp->stop_keep_alive();
				hw.ddp->disable_keep_alive(pin_group.All_Digital_Pins);

				hw.ddp->set_data_format(pin.DD_CH2,NRZ);
				hw.ddp->set_compare_levels(pin.DD_CH9, 3.0, 1.9); 
				delay_timer = 0e-3;

				//////////////////////////////////////////////////////////////////////////////////////////////////
				//0  DTMU_NOT_AVAILABLE  Measured time values are not available.  
				//1  DTMU_MEASUREMENT_OK = DTMU_NO_ERROR_DETECTED  No timeout has occurred: the results are valid.  
				//2  DTMU_NOT_ARMED  No ARM has occurred: gets 0.0 for the results.  
				//3  DTMU_NOT_STARTED  No START has occurred: gets 0.0 for the results.  
				//4  DTMU_NOT_STOPPED  No STOP has occurred: gets 999.999 for the results.  
				//5  DTMU_OVERFLOW  Measured time values overflow.  
				//6  DTMU_UNDERFLOW  Measured time values underflow.  
				//////////////////////////////////////////////////////////////////////////////////////////////////

				//1. measure interval arm immediate aka pos pulse immediate (X pgm)==================
				HRAM_setup(ours->pattern_name, "pos_pulse", 0, hist_mode, use_vector); // 0=offset vector
				hw.ddp->dtmu_arm_immediate(hDTMU_Arm);
				UF.Timer.Delay(delay_timer);
				interval_immed.set_site_pin_sample_value(SiteI,pin.DD_CH9,0,0);

				stop_holdoff = 0; //use HI COMP (VOH) to start  + HI COMP (VOH) to stop
			
				hw.ddp->dtmu_measure_pos_pulse(pin.DD_CH9,stop_holdoff,max_time,hDTMU_Arm,patt_path,"pos_pulse","pos_pulse_end",0,1e-3,interval_immed,dtmu_status);
				interval_immed.get_site_pin_sample_value(SiteI,pin.DD_CH9,0,&blank);

				if (blank == 0)
					blank_1 = blank_1+1; //debugging

				//2. measure interval arm on channel aka Pos Pulse Gate (X pgm)==================
				HRAM_setup(ours->pattern_name, "arm_chan", 0, hist_mode, use_vector); // 0=offset vector
				cID = VOL;
				hw.ddp->dtmu_arm_channel(pin.DD_CH10, cID, dtmu_slope_n, hDTMU_Arm);  //uses COMPHIGH
				UF.Timer.Delay(delay_timer);
				interval_chan.set_site_pin_sample_value(SiteI,pin.DD_CH9,0,0);
				
				hw.ddp->dtmu_measure_pos_pulse(pin.DD_CH9,stop_holdoff,max_time,hDTMU_Arm,patt_path,"arm_chan","arm_chan_end",0,1e-3,interval_chan,dtmu_status);
				interval_chan.get_site_pin_sample_value(SiteI,pin.DD_CH9,0,&blank);

				if (blank == 0)
					blank_1 = blank_1+1; //debugging

				//3. measure interval arm on pattern aka Pos Pulse Pattern (X pgm) ==================
				HRAM_setup(ours->pattern_name, "arm_patt", 0, hist_mode, use_vector); // 0=offset vector
				hw.ddp->set_pin_control(pin_group.All_Digital_Pins,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_HIGH);
				hw.ddp->dtmu_arm_pattern(hDTMU_Arm); 
				UF.Timer.Delay(delay_timer);
				interval_patt.set_site_pin_sample_value(SiteI,pin.DD_CH9,0,0);

				hw.ddp->dtmu_measure_pos_pulse(pin.DD_CH9,stop_holdoff,max_time,hDTMU_Arm,patt_path,"arm_patt","arm_patt_end",0,1e-3,interval_patt,dtmu_status);
				interval_patt.get_site_pin_sample_value(SiteI,pin.DD_CH9,0,&blank);

				if (blank == 0)
					blank_1 = blank_1+1; //debugging
				hw.ddp->dtmu_arm_immediate(hDTMU_Arm);//hDTMU_Arm is returned
			}

			// to debug intermittent SPR
			delay_timer = 5e-3;
			if (blank_1 == 1){
				for(int i = 1; i < 10; i++){
					blank = 1;
					interval_immed.set_site_pin_sample_value(SiteI,pin.DD_CH9,0,blank);
					hw.ddp->dtmu_arm_immediate(hDTMU_Arm);
					UF.Timer.Delay(delay_timer);
					hw.ddp->dtmu_measure_pos_pulse(pin.DD_CH9,stop_holdoff,max_time,hDTMU_Arm,patt_path,"pos_pulse","pos_pulse_end",0,1e-3,interval_immed,dtmu_status);
					interval_immed.get_site_pin_sample_value(SiteI,pin.DD_CH9,0,&blank);
					if (blank == 0)
						blank = 0; //debugging
					blank=0;

					interval_chan.set_site_pin_sample_value(SiteI,pin.DD_CH9,0,blank);
					hw.ddp->dtmu_arm_channel(pin.DD_CH10, cID, dtmu_slope_n, hDTMU_Arm);//uses COMPHIGH
					UF.Timer.Delay(delay_timer);
					hw.ddp->dtmu_measure_pos_pulse(pin.DD_CH9,stop_holdoff,max_time,hDTMU_Arm,patt_path,"arm_chan","arm_chan_end",0,1e-3,interval_chan,dtmu_status);
					interval_chan.get_site_pin_sample_value(SiteI,pin.DD_CH9,0,&blank);
					if (blank == 0)
						blank = 0; //debugging
					blank=0;
				}
			}
			blank_1 = 0; 
			tm_stop = UF.Timer.GetTimeMarker(0); //stop timer
			timval  = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);// measured time
			//set up for next site
			UF.Site.EnableAllSites();
			hw.ddp->enable(); //applies to active sites
	END_SERIALIZATION;

	//dlog methods
	UF.Site.EnableAllSites();
	hw.ddp->enable();
	if (building_blocks){
		test_num = test_num + 1;//1.
		smartDatalog(interval_immed, POWER_NANO, test_num, pin.DD_CH9, DATALOG_AVG);
		test_num = test_num + 1;//2.
		smartDatalog(interval_chan, POWER_NANO, test_num, pin.DD_CH9, DATALOG_AVG);
		test_num = test_num + 1;//3.
		smartDatalog(interval_patt, POWER_NANO, test_num, pin.DD_CH9, DATALOG_AVG);
	}else{
		test_num = 4;
		smartDatalog(interval_immed, POWER_NANO, test_num, pin.DD_CH9, DATALOG_AVG);
		test_num = test_num + 1;//2.
		smartDatalog(interval_chan, POWER_NANO, test_num, pin.DD_CH9, DATALOG_AVG);
		test_num = test_num + 1;//3.
		smartDatalog(interval_patt, POWER_NANO, test_num, pin.DD_CH9, DATALOG_AVG);
	}

	//wrap it up ----------------------------------
	UF.Site.EnableAllSites();
	status = hw.ddp->stop_keep_alive();
	status = hw.ddp->wait_pattern_event(cleanup, exec, p_time);

	drv_format= NRZ;
	status = hw.ddp->set_data_format(pin_group.Drive_Pins, drv_format);

	set_levels_tool(ours->levels_file);
	t0_div = 1; 	

	status = hw.ddp->halt_pattern();
	status = hw.ddp->disconnect_all(pin_group.All_Digital_Pins); //verified with visualISE
	status = hw.ddp->unload_pattern(patt_path);

	tm_stop = UF.Timer.GetTimeMarker(0); //stop timer
	timval  = UF.Timer.TimeMarkerDelta(tm_start, tm_stop);// measured time
	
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

	test_num = 6;
	T_Time.set_value(d1); //elapse time from when tm was started above
	smartDatalog(T_Time, POWER_MILLI, ++test_num, pin.DummyPin);
	UF.Site.EnableAllSites();
	//=========================================================}
}
