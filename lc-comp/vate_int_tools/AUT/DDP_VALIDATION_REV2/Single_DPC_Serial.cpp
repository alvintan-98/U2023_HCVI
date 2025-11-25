//==============================================================================
// Single_DPC_Serial.cpp (User function)
//
//	void Single_DPC_Serial_user_init(test_function& func)
//	void Single_DPC_Serial(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Single_DPC_Serial.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Single_DPC_Serial_user_init(test_function& func)
{
	Single_DPC_Serial_params *ours;
	ours = (Single_DPC_Serial_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Single_DPC_Serial(test_function& func)
{
	// The two lines below must be the first two in the function.
	Single_DPC_Serial_params *ours;
	ours = (Single_DPC_Serial_params *)func.params;

	//---------------------------------------------------------------------------------------
	//this function tests the Send and Receive memories in serial mode using 18 bits, but uses
	//a Single DPC for multiple sites. Use the Resource Map ddp_verify. This is using 3 DPC,
	//i.e., 1 DPC/Site.
	//
	//this function can be used to write and read from an 18 bit device register on one or more
	//DPC boards.
	//---------------------------------------------------------------------------------------
	char			proj_path[180]	= "";
	char			dir_name[20]	= {"Data_Files\\"};
	char			dir_pattern[20]	= {"Patterns\\"};
	char			patt_path[180]	= "";
	char			patt_name[20]	= "";
	char			tset_name[30]	= "T1"; //"Timing_acqm";
	char			patt_list[180]	= "";
	char			vcd_file[20]	= "Waveforms";

	char			time_file[20]	= "DDP_TT.txt"; 
	char			time_path[180]	= "";
	char			test_name[25]	= "Serial_Send_Recv";

	double			p_time = 27*1e-6*3;
	bool			use_vector = true;
	unsigned int	test_num = 0;
	unsigned int	int_datalog_val = 0;
	bool			wide_mode = false;

	UF.FlowManagement.GetProjectDirectoryLocation(proj_path, 100);
	strcat(proj_path, dir_name); //strcat: concatenate strings
	strcat(patt_path, proj_path);
	strcat(patt_path, dir_pattern);
	if (wide_mode){
		strcat(patt_path, ours->pattern_name);
	}else{
		strcat(patt_path, "Single_DPC_narrow.do");
	}

	PATTERN_EXECUTION_STATE_e	exec;
	HISTORY_MODE_e				hist_mode = HISTORY_LOG_ALL_CYCLES;

	bool			msb_mode	= true;
	UINT32			vectors		  = 1, 
					bits_samp	  = 18, 
					bits_samp_rec = 18, 
					offset		  = 0,
					count		  = vectors;
	msUInt			ms_send_data(pin.DD_CH1, vectors), ms_rec_data_msb(pin.DD_CH9, vectors),
					ms_rec_data_lsb(pin.DD_CH9, vectors),ms_send_count(pin.DD_CH1),ms_read_count(pin.DD_CH9),
					ms_lsb_data(pin.DummyPin);
	msUShort		ms_send_status(pin.DD_CH1), ms_rec_status(pin.DD_CH9);
	msDouble		datalog_val(pin.DummyPin),datalog_val_1(pin.DummyPin),
					T_Time(pin.DummyPin);// test time
	msBool			f_flag(pin.DummyPin);
	bool			p_flag = true;

	//start timer
	tm1 = UF.Timer.GetTimeMarker(0);

	//setup levels, timing, load pattern
	set_levels_tool(ours->levels_file);

	if (wide_mode){
		set_timing_tool(ours->timing_file, "Time_wide_load", ours->pattern_name, tset_name, load_patt=true);
	}else{
		set_timing_tool(ours->timing_file, "Time_wide_load", "Single_DPC_narrow.do", tset_name, load_patt=true);
	}
	load_patt = false;
	status = hw.ddp->disconnect_all(pin_group.All_Digital_Pins);

	//setup HRAM
	hist_mode = HISTORY_LOG_ALL_CYCLES;
	if (wide_mode){
		HRAM_setup(ours->pattern_name, ours->label_name, 0, hist_mode, use_vector);
	}else{
		HRAM_setup("Single_DPC_narrow.do", "narrow_ser", 0, hist_mode, use_vector);
	}

	//setup fail mem
	FAIL_MODE_RESPONSE_e fail_mode; 
	fail_mode = CONTINUE_ON_FAIL; // HALT_ON_FAIL;
	setup_fail_mem(fail_mode);

	//-----------------------------------------------------------------------------------------
	//--------------- setup Serial Send ------------------------------------------------------
	//-----------------------------------------------------------------------------------------
	DDP_WF_HANDLE		Ser_Send_hand_msb;
	DDP_WF_HANDLE		Ser_Send_hand_lsb;

	DDP_WF_HANDLE		Ser_Recv_handle;
	DDP_WF_TYPE_e		wave_type;

	unsigned int shifted_bits = 0, old_shifted_bits = 0;
	int			 samp_num;
	int			 addr, cmd, payload, parity;
	msUInt		 store_shift(pin.DD_CH1);

	addr	= 0x1;	//4 bits = 0x1 
	cmd		= 0x07;	//5 bits = 0x07
	payload	= 0x01;	//8 bits = 0x01(s1) 0x02(s2) 0x04(s3)
	parity	= 0x0;	//1 bit  = 0x1
	//				  -----
	//				  18 bits Register
	//site 1 = [0 4e02]  site 2 = [0 4e04]  site 3 = [0 4e08] (18 bits)
	// -----    -----------    -----------    -----------    -----------
	//|18|17|  |16|15|14|13|  |12|11|10|09|  |08|07|06|05|  |04|03|02|01|
	// -----    -----------    -----------    -----------    -----------
	// <----addr---->|<------cmd------>|<---------payload----------->|<-parity|

	ms_rec_data_msb = 0;
	status = hw.ddp->connect(pin_group.All_Digital_Pins);

	// SITE LOOP
	if(UF.Site.GetSiteCount(max_sites) && max_sites > 0 ){ 
		for(s=1; s < max_sites+1; s++){
			if(IsSiteActive(s) != 1)
				continue; //if site active, then continue site loop. else exit site loop
				for (samp_num=1; samp_num < 5; samp_num++) {
					if (samp_num == 1){					//parity
						shifted_bits = parity & 0x1;	//keep 1 bit
						shifted_bits = parity;			//lsb of 18 bits
					}else if (samp_num == 2){			//payload
						if (s == 1){
							payload	= payload;			//8 bits = 0x01 payload for site 1
						}else if (s == 2){
							payload	= 0x02;				//8 bits = 0x02 diff payload for site 2
						}else{
							payload = 0x04;				//8 bits = 0x04 diff payload for site 3
						}
					shifted_bits = payload & 0xFF;		//keep 8 bits
					shifted_bits = payload<<1;			//shift left by 1 bit
					}else if (samp_num == 3){			//cmd
						shifted_bits = cmd & 0x1F;		//keep 5 bits
						shifted_bits = cmd <<9;			//shift left by 9 bits
					}else if (samp_num == 4){			//addr
						shifted_bits = addr & 0xF;		//keep 4 bit
						shifted_bits = addr << 14;		//shift left by 14 bits
					}
					store_shift.set_site_pin_sample_value(s,pin.DD_CH1,0,(shifted_bits | old_shifted_bits));// | = OR funtion

					//store_shift.set_site_value(s,(shifted_bits | old_shifted_bits));// | = OR funtion
					old_shifted_bits = old_shifted_bits | shifted_bits;
					shifted_bits = 0;
				}
			old_shifted_bits = 0; //clear for next site
		}
	}
	//-----------------------------------------------------------------------------------------
	//loading send mem should be outside of a site loop and when all sites are active.
	//supposed to only have to write to send mem 1 time. 
	//-----------------------------------------------------------------------------------------

	//---------------------------------------------------------------------
	//----------------------- setup Send MSB MODE -------------------------
	//---------------------------------------------------------------------
	wave_type = DDP_WF_SERIAL_MSB; 
	hw.ddp->define_send_waveform("send_msb", wave_type, vectors, pin.DD_CH1, bits_samp, Ser_Send_hand_msb);
	hw.ddp->load_waveform(Ser_Send_hand_msb, store_shift, offset, count); 
	hw.ddp->read_waveform(Ser_Send_hand_msb, ms_send_data, offset, count);
	//---------------------------------------------------------------------
	//----------------------- setup Send LSB MODE -------------------------
	//---------------------------------------------------------------------
	wave_type = DDP_WF_SERIAL_LSB; 
	hw.ddp->define_send_waveform("send_lsb", wave_type, vectors, pin.DD_CH1, bits_samp, Ser_Send_hand_lsb);
	hw.ddp->load_waveform(Ser_Send_hand_lsb, store_shift, offset, count);//load w/same data in msb mode
	//---------------------------------------------------------------------
	//----------------------- setup Recv MSB MODE -------------------------
	//---------------------------------------------------------------------
	ms_rec_data_msb = 0x00000;
	wave_type = DDP_WF_SERIAL_MSB; 
	status = hw.ddp->define_receive_waveform("recv_msb", wave_type, vectors, pin.DD_CH9, bits_samp_rec, Ser_Recv_handle);
	status = hw.ddp->load_waveform(Ser_Recv_handle, ms_rec_data_msb, offset, count); //init memory
	status = hw.ddp->read_waveform(Ser_Recv_handle, ms_rec_data_msb, offset, count); 

	//hw.ddp->set_pin_control(pin.DD_CH1,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_HIGH);//all pins go hi
	//hw.ddp->set_pin_control(pin.DD_CH1,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_LOW); //all pins go lo
	//hw.ddp->set_pin_control(pin.DD_CH3,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_LOW);
	//hw.ddp->set_pin_control(pin.DD_CH5,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_HIGH);
	//--------------------------------------------------------------------
	//------------------- run site loop w/1 site active at a time --------
	//--------------------------------------------------------------------
	if(UF.Site.GetSiteCount(max_sites) && max_sites > 0 ) { 
		for(s=1; s < max_sites+1; s++){
			UF.Site.EnableAllSites();//re-establish for each site loop
			hw.ddp->enable();		 //re-establish for each site loop
			UF.Site.DisableSite(s);
			hw.ddp->disable(); //will apply to active ddp sites - mask fails, hiz, load state off
			UF.Site.EnableSite(s);
			if (s == 1){
				UF.Site.DisableSite(2);
				UF.Site.DisableSite(3);
			}else if (s == 2){
				UF.Site.DisableSite(1);
				UF.Site.DisableSite(3);
			}else if (s == 3){
				UF.Site.DisableSite(1); 
				UF.Site.DisableSite(2);
			}
			if(IsSiteActive(s) != 1)										
				continue; //if site active, then continue site loop. else exit site loop
			hw.ddp->enable(); //will apply to active ddp sites 
			//---------------------------------------------------------------------
			//--------------- Site 1 18 bit Send/Recv 0x4e02 ----------------------
			//--------------- Site 2 18 bit Send/Recv 0x4e04 ----------------------
			//--------------- Site 3 18 bit Send/Recv 0x4e08 ----------------------
			//---------------------------------------------------------------------
			//------- start pattern SEND = MSB, RECV = MSB ----------- 
			status = hw.ddp->arm_waveform(Ser_Send_hand_msb);
			status = hw.ddp->arm_waveform(Ser_Recv_handle);
				
			if (wide_mode){
				hw.ddp->run_pattern(patt_path,ours->label_name,exec,p_time);
			}else{
				hw.ddp->run_pattern(patt_path, "narrow_ser",exec,p_time);
			}
			status = hw.ddp->read_waveform (Ser_Recv_handle, ms_rec_data_msb, offset, count);
			status = hw.ddp->did_pattern_pass(p_flag);
			status = hw.ddp->did_pattern_fail(f_flag); 

			//---------------------------------------------------------------------
			//--------------------------- Send LSB MODE ---------------------------
			//---------------------------------------------------------------------
			//---------------------------------------------------------------------
			//--------------- Site 1 18 bit Send/Recv 0x101c8 ----------------------
			//--------------- Site 2 18 bit Send/Recv 0x081c8 ----------------------
			//--------------- Site 3 18 bit Send/Recv 0x041c8 ----------------------
			//---------------------------------------------------------------------
			hw.ddp->arm_waveform(Ser_Send_hand_lsb);
			hw.ddp->arm_waveform(Ser_Recv_handle);

			//------- start pattern SEND = LSB, RECV = MSB -----------
			if (wide_mode){
				hw.ddp->run_pattern(patt_path,ours->label_name,exec,p_time);
			}else{
				hw.ddp->run_pattern(patt_path, "narrow_ser",exec,p_time);
			}
			hw.ddp->read_waveform (Ser_Recv_handle, ms_rec_data_lsb, offset, count);
		} //end site loop
	} //end_if

	//set up for next site
	UF.Site.EnableAllSites();
	hw.ddp->enable();
	datalog_val = 0; //log MSB 
	if(UF.Site.GetSiteCount(max_sites) && max_sites > 0 ) {
		for (unsigned int samp_num=0; samp_num < vectors; samp_num++) {
			test_num = test_num + 1; 
			for(int s=1; s < max_sites+1; s++) {
				if(IsSiteActive(s) != 1)										
					continue; //if site active, then continue site loop. else exit site loop
					ms_rec_data_msb.get_site_pin_sample_value_by_index(s, 0, samp_num,&int_datalog_val);
					datalog_val.set_site_value(s,int_datalog_val);//4e0a Hex = 19978 Decimal
					smartDatalog(datalog_val, POWER_HEX, test_num, pin.DummyPin, DATALOG_AVG);
			}
		}
	}
	datalog_val = 0; //log LSB 
	if(UF.Site.GetSiteCount(max_sites) && max_sites > 0 ) {
		for (unsigned int samp_num=0; samp_num < vectors; samp_num++) {
			test_num = test_num + 1; 
			for(int s=1; s < max_sites+1; s++) {
				if(IsSiteActive(s) != 1)										
					continue; //if site active, then continue site loop. else exit site loop
					ms_rec_data_lsb.get_site_pin_sample_value_by_index(s, 0, samp_num,&int_datalog_val);
					datalog_val.set_site_value(s,int_datalog_val);
					ms_lsb_data.set_site_value(s,int_datalog_val);
					smartDatalog(ms_lsb_data, POWER_HEX, test_num, pin.DummyPin, DATALOG_AVG);
			}
		}
	}

	// wrap it up ------------
	UF.Site.EnableAllSites();
	hw.ddp->abort_waveform(Ser_Recv_handle);
	hw.ddp->release_waveform(Ser_Send_hand_msb);
	hw.ddp->release_waveform(Ser_Send_hand_lsb);
	hw.ddp->release_waveform(Ser_Recv_handle);

	status = hw.ddp->halt_pattern();
	status = hw.ddp->unload_pattern(patt_path);

	hw.ddp->release_patterns_and_waveforms();
	status = hw.ddp->disconnect();
	status = hw.ddp->disconnect_all(pin_group.All_Digital_Pins);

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

	T_Time.set_value(d1); //elapse time from when tm was started above
	smartDatalog(T_Time, POWER_MILLI, ++test_num, pin.DummyPin);
	UF.Timer.Delay(0e-3);
}
