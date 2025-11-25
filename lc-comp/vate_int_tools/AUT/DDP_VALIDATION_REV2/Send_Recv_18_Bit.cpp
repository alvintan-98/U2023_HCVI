//==============================================================================
// Send_Recv_18_Bit.cpp (User function)
//
//	void Send_Recv_18_Bit_user_init(test_function& func)
//	void Send_Recv_18_Bit(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Send_Recv_18_Bit.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Send_Recv_18_Bit_user_init(test_function& func)
{
	Send_Recv_18_Bit_params *ours;
	ours = (Send_Recv_18_Bit_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Send_Recv_18_Bit(test_function& func)
{
	// The two lines below must be the first two in the function.
	Send_Recv_18_Bit_params *ours;
	ours = (Send_Recv_18_Bit_params *)func.params;

	//---------------------------------------------------------------------------------------
	//this function tests the Send and Receive memories in serial mode using 18 bits. Use the
	//Resource Map ddp_verify. This is using 3 DPC, i.e., 1 DPC/Site.
	//
	//this function can be used to write and read from an 18 bit device register.
	//---------------------------------------------------------------------------------------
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

	double			p_time = 27*1e-6*3;
	bool			use_vector = true;
	unsigned int	test_num = 0;
	unsigned int	int_datalog_val = 0;

	UF.FlowManagement.GetProjectDirectoryLocation(proj_path, 100);
	strcat(proj_path, dir_name); //strcat: concatenate strings
	strcat(patt_path, proj_path);
	strcat(patt_path, dir_pattern);
	strcat(patt_path, ours->pattern_name);

	PATTERN_EXECUTION_STATE_e	exec;
	HISTORY_MODE_e				hist_mode = HISTORY_LOG_ALL_CYCLES;

	bool			msb_mode	= true;
	UINT32			vectors		  = 1, 
					bits_samp	  = 18, 
					bits_samp_rec = 18, 
					offset		  = 0,
					count		  = vectors;

	msUInt			ms_send_data(pin.DD_CH1, vectors); 
	msUInt			ms_rec_data (pin.DD_CH9, vectors);

	msUInt			ms_send_count(pin.DD_CH1);
	msUInt			ms_read_count(pin.DD_CH9);

	msUShort		ms_send_status(pin.DD_CH1);
	msUShort		ms_rec_status(pin.DD_CH9);

	msDouble		datalog_val(pin.DummyPin),datalog_val_1(pin.DummyPin);
	msDouble		T_Time(pin.DummyPin);// test time

	//start timer
	tm1 = UF.Timer.GetTimeMarker(0);

	//setup levels, timing, load pattern
	set_levels_tool(ours->levels_file);

	load_patt = true;
	set_timing_tool(ours->timing_file, "Time_KJ", ours->pattern_name, ours->tset_name, load_patt);
	load_patt = false;

	hw.ddp->set_pin_control(pin.DD_CH1,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_HIGH);
	hw.ddp->set_pin_control(pin.DD_CH1,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_LOW);
	hw.ddp->set_pin_control(pin.DD_CH9,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_HIGH);
	//-----------------------------------------------------------------------------------------
	//--------------- setup Serial Send ------------------------------------------------------
	//-----------------------------------------------------------------------------------------
	DDP_WF_HANDLE		Ser_Send_handle;
	DDP_WF_HANDLE		Ser_Recv_handle;
	DDP_WF_TYPE_e		wave_type;

	unsigned int shifted_bits = 0, old_shifted_bits = 0;
	int			 samp_num;
	int			 addr, cmd, payload, parity;
	msUInt	     shift_int(pin.DummyPin);
	msUInt		 store_shift(pin.DD_CH1);

	//4e0a
	addr	= 0x1;	//4 bits = 0x01
	cmd		= 0x07;	//5 bits = 0x07
	payload	= 0x05;	//8 bits = 0x05
	parity	= 0x0;	//1 bit  = 0x00

	START_SERIALIZATION;
		for (samp_num=1; samp_num < 5; samp_num++) {
			if (samp_num == 1){					//parity
				shifted_bits = parity & 0x1;	//keep 1 bit
				shifted_bits = parity;			//lsb of 18 bits
			}else if (samp_num == 2){			//payload
				shifted_bits = payload & 0xFF;	//keep 8 bits
				shifted_bits = payload<<1;		//shift left by 1 bit
			}else if (samp_num == 3){			//cmd
				shifted_bits = cmd & 0x1F;		//keep 5 bits
				shifted_bits = cmd <<9;			//shift left by 9 bits
			}else if (samp_num == 4){			//addr
				shifted_bits = addr & 0xF;		//keep 4 bit
				shifted_bits = addr << 14;		//shift left by 14 bits
			}
			store_shift.set_site_value(SiteI,(shifted_bits | old_shifted_bits));// | = OR funtion
			old_shifted_bits = old_shifted_bits | shifted_bits;
			shifted_bits = 0;
		}
		old_shifted_bits = 0; //clear for next site
	END_SERIALIZATION;

	msb_mode = true; 
	if (msb_mode) {
		wave_type = DDP_WF_SERIAL_MSB; 
	}else{
		wave_type = DDP_WF_SERIAL_LSB; 
	}

	shift_int = 65536;

	//load Send Mem  
	status = hw.ddp->define_send_waveform("send_msb", wave_type, vectors, pin.DD_CH1, bits_samp, Ser_Send_handle);
	status = hw.ddp->load_waveform(Ser_Send_handle, store_shift, offset, count);
	status = hw.ddp->read_waveform(Ser_Send_handle, ms_send_data, offset, count);
	status = hw.ddp->arm_waveform(Ser_Send_handle);

	//---------------------------------------------------------------------
	//--------------- setup Digital Recv MSB MODE -------------------------
	//---------------------------------------------------------------------
	ms_rec_data = 0;
	status = hw.ddp->define_receive_waveform("recv_msb", wave_type, vectors, pin.DD_CH9, bits_samp_rec, Ser_Recv_handle);
	status = hw.ddp->load_waveform(Ser_Recv_handle, ms_rec_data, offset, count); //init memory
	status = hw.ddp->read_waveform(Ser_Recv_handle, ms_rec_data, offset, count); 

	hw.ddp->set_pin_control(pin.DD_CH9,PIN_STATE_CONTROL_PATTERN,DRIVE_STATE_HI_Z);
	status = hw.ddp->arm_waveform(Ser_Recv_handle);

	//---------------------------------------------------------------------
	//--------------- Run 18 bit Pattern 0x4e0a ---------------------------
	//---------------------------------------------------------------------
	//------- start pattern SEND = MSB, RECV = MSB ----------- 
	status = hw.ddp->arm_waveform(Ser_Send_handle);
	status = hw.ddp->arm_waveform(Ser_Recv_handle);
	status = hw.ddp->run_pattern(patt_path,"serial_18_bit",exec,p_time);
	UF.Timer.Delay(27*1e-6*2);
		
	status = hw.ddp->read_waveform (Ser_Recv_handle, ms_rec_data, offset, count);

	datalog_val = 0;
	for (unsigned int samp_num=0; samp_num < vectors; samp_num++) {
		test_num = test_num + 1; 
		START_SERIALIZATION;
			ms_rec_data.get_site_pin_sample_value_by_index(SiteI, 0, samp_num,&int_datalog_val);
			datalog_val.set_site_value(SiteI,int_datalog_val);//4e0a Hex = 19978 Decimal
			smartDatalog(datalog_val,   POWER_HEX, test_num, pin.DummyPin, DATALOG_AVG);
		END_SERIALIZATION;
	}
	//---------------------------------------------------------------------
	//--------------- setup Digital Send LSB MODE -------------------------
	//---------------------------------------------------------------------
	//PUT INTO LSB MODE
	wave_type = DDP_WF_SERIAL_LSB; //Send data read back incorrectly as MSB

	//load Send Mem  
	status = hw.ddp->define_send_waveform("send_lsb", wave_type, vectors, pin.DD_CH1, bits_samp, Ser_Send_handle);
	status = hw.ddp->load_waveform(Ser_Send_handle, store_shift, offset, count);

	status = hw.ddp->arm_waveform(Ser_Send_handle);
	status = hw.ddp->arm_waveform(Ser_Recv_handle);

	//------- start pattern SEND = LSB, RECV = MSB -----------
	status = hw.ddp->start_pattern(patt_path, "serial_18_bit");
	status = hw.ddp->wait_pattern_event(cleanup,exec,p_time);

	//--------------- get receive memory (LSB)-------
	status = hw.ddp->read_waveform (Ser_Recv_handle, ms_rec_data, offset, count);

	datalog_val = 0;
	for (samp_num=0; samp_num < vectors; samp_num++) {
		test_num = test_num + 1;
		START_SERIALIZATION;
			ms_rec_data.get_site_pin_sample_value_by_index(SiteI, 0, samp_num,&int_datalog_val);
			datalog_val.set_site_value(SiteI,int_datalog_val);//4e0a Hex = 19978 Decimal
			smartDatalog(datalog_val,   POWER_UNIT, test_num, pin.DummyPin, DATALOG_AVG);
		END_SERIALIZATION;
	}

	// wrap it up ------------
	UF.Site.EnableAllSites();
	hw.ddp->abort_waveform(Ser_Recv_handle);
	hw.ddp->release_waveform(Ser_Send_handle);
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
	UF.Site.EnableAllSites();
}
