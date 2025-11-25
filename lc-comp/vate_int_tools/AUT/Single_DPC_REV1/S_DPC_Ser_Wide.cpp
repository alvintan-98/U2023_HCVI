//==============================================================================
// S_DPC_Ser_Wide.cpp (User function)
//
//	void S_DPC_Ser_Wide_user_init(test_function& func)
//	void S_DPC_Ser_Wide(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "S_DPC_Ser_Wide.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void S_DPC_Ser_Wide_user_init(test_function& func)
{
	S_DPC_Ser_Wide_params *ours;
	ours = (S_DPC_Ser_Wide_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void S_DPC_Ser_Wide(test_function& func)
{
	// The two lines below must be the first two in the function.
	S_DPC_Ser_Wide_params *ours;
	ours = (S_DPC_Ser_Wide_params *)func.params;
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

	UF.FlowManagement.GetProjectDirectoryLocation(proj_path, 100);
	strcat(proj_path, dir_name); //strcat: concatenate strings
	strcat(patt_path, proj_path);
	strcat(patt_path, dir_pattern);
	strcat(patt_path, "Single_DPC_MS_aslx.do");

	PATTERN_EXECUTION_STATE_e	exec;
	HISTORY_MODE_e				hist_mode = HISTORY_LOG_ALL_CYCLES;

	bool			msb_mode	= true;
	UINT32			vectors		  = 1, 
					bits_samp	  = 18, 
					bits_samp_rec = 18, 
					offset		  = 0,
					count		  = vectors;
	msUInt			ms_send_data(pin.DD_CH1, vectors), ms_rec_data_msb(pin.DD_CH4, vectors),
					ms_rec_data_lsb(pin.DD_CH4, vectors),ms_send_count(pin.DD_CH1),ms_read_count(pin.DD_CH4),
					ms_lsb_data(pin.DummyPin);
	msUShort		ms_send_status(pin.DD_CH1), ms_rec_status(pin.DD_CH4);
	msDouble		datalog_val(pin.DummyPin),datalog_val_1(pin.DummyPin),
					T_Time(pin.DummyPin);// test time
	msBool			f_flag(pin.DummyPin);
	bool			p_flag = true;

	//setup levels, timing, load pattern
	set_levels_tool(ours->levels_file);

	set_timing_tool(ours->timing_file, "Time_wide_load", "Single_DPC_MS_aslx.do", tset_name, load_patt=true);//Single_DPC_MS_aslx.do
	load_patt = false;

	//setup HRAM
	hist_mode = HISTORY_LOG_ALL_CYCLES;
	HRAM_setup("Single_DPC_MS_aslx.do", "narrow_patt", 0, hist_mode, use_vector);

	//setup fail mem
	FAIL_MODE_RESPONSE_e fail_mode; 
	fail_mode = CONTINUE_ON_FAIL; // HALT_ON_FAIL;
	setup_fail_mem(fail_mode);

	//-----------------------------------------------------------------------------------------
	//--------------- setup Serial Send ------------------------------------------------------
	//-----------------------------------------------------------------------------------------
	DDP_WF_HANDLE		Ser_Send_handle_msb, Ser_Send_handle_lsb ;
	DDP_WF_HANDLE		Ser_Recv_handle;
	DDP_WF_TYPE_e		wave_type;

	msUInt		 store_shift(pin.DD_CH1);

	ms_rec_data_msb = 0;
	status = hw.ddp->connect(pin_group.All_Digital_Pins);

	// SITE LOOP
	START_SERIALIZATION;
			UF.Site.DisableSite(SiteI);
			hw.ddp->disable(); //will apply to active ddp sites - mask fails, hiz, load state off
			UF.Site.EnableSite(SiteI);
			if (SiteI == 1){
				UF.Site.DisableSite(2);
				UF.Site.DisableSite(3);
				store_shift.set_site_pin_sample_value(SiteI,pin.DD_CH1,0,0x4e02);// | = OR funtion
			}else if (SiteI == 2){
				UF.Site.DisableSite(1);
				UF.Site.DisableSite(3);
				store_shift.set_site_pin_sample_value(SiteI,pin.DD_CH1,0,0x4e04);// | = OR funtion
			}else if (SiteI == 3){
				UF.Site.DisableSite(1); 
				UF.Site.DisableSite(2);
				store_shift.set_site_pin_sample_value(SiteI,pin.DD_CH1,0,0x4e08);// | = OR funtion
			}
			//set up for next site
			UF.Site.EnableAllSites();
			hw.ddp->enable();
	END_SERIALIZATION;

	//load Send Mem in MSB MODE (2 sites are inactive now)
	//---------------------------------------------------------------------
	//--------------- Site 1 18 bit Send/Recv 0x4e02 ----------------------
	//--------------- Site 2 18 bit Send/Recv 0x4e04 ----------------------
	//--------------- Site 3 18 bit Send/Recv 0x4e08 ----------------------
	//---------------------------------------------------------------------
	wave_type = DDP_WF_SERIAL_MSB; 
	hw.ddp->define_send_waveform("send_msb", wave_type, vectors, pin.DD_CH1, bits_samp, Ser_Send_handle_msb);
	hw.ddp->load_waveform(Ser_Send_handle_msb, store_shift, offset, count); 
	hw.ddp->read_waveform(Ser_Send_handle_msb, ms_send_data, offset, count);

	//load Send Mem in LSB MODE (2 sites are inactive)
	//---------------------------------------------------------------------
	//--------------- Site 1 18 bit Send/Recv 0x101c8 ----------------------
	//--------------- Site 2 18 bit Send/Recv 0x081c8 ----------------------
	//--------------- Site 3 18 bit Send/Recv 0x041c8 ----------------------
	//---------------------------------------------------------------------
	wave_type = DDP_WF_SERIAL_LSB;
	hw.ddp->define_send_waveform("send_lsb", wave_type, vectors, pin.DD_CH1, bits_samp, Ser_Send_handle_lsb);
	hw.ddp->load_waveform(Ser_Send_handle_lsb, store_shift, offset, count);//load w/same data in msb mode
	hw.ddp->read_waveform(Ser_Send_handle_lsb, ms_send_data, offset, count);

	//---------------------------------------------------------------------
	//--------------- setup Digital Recv MSB MODE -------------------------
	//---------------------------------------------------------------------
	wave_type = DDP_WF_SERIAL_MSB;
	ms_rec_data_msb = 0x00000;
	status = hw.ddp->define_receive_waveform("recv_msb", wave_type, vectors, pin.DD_CH4, bits_samp_rec, Ser_Recv_handle);
	status = hw.ddp->load_waveform(Ser_Recv_handle, ms_rec_data_msb, offset, count); //init memory
	status = hw.ddp->read_waveform(Ser_Recv_handle, ms_rec_data_msb, offset, count); 

	//--------------------------------
	//put in site loop and run pattern
	//--------------------------------
	START_SERIALIZATION;
			UF.Site.DisableSite(SiteI);
			hw.ddp->disable(); //will apply to active ddp sites - mask fails, hiz, load state off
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
			//------------------------------------------
			//------- SEND = MSB, RECV = MSB -----------
			//------------------------------------------
			wave_type = DDP_WF_SERIAL_MSB;
			status = hw.ddp->arm_waveform(Ser_Send_handle_msb);
			status = hw.ddp->arm_waveform(Ser_Recv_handle);
			HRAM_setup("Single_DPC_MS_aslx.do", "single_dpc_ser", 0, hist_mode, use_vector);

			hw.ddp->run_pattern(patt_path, "single_dpc_ser",exec,p_time);
			status = hw.ddp->read_waveform (Ser_Recv_handle, ms_rec_data_msb, offset, count);

			status = hw.ddp->did_pattern_pass(p_flag);
			status = hw.ddp->did_pattern_fail(f_flag); 
			
			//------------------------------------------
			//------- SEND = LSB, RECV = MSB -----------
			//------------------------------------------
			status = hw.ddp->arm_waveform(Ser_Send_handle_lsb);
			status = hw.ddp->arm_waveform(Ser_Recv_handle);
				
			hw.ddp->run_pattern(patt_path,"single_dpc_ser",exec,p_time);
			status = hw.ddp->read_waveform (Ser_Recv_handle, ms_rec_data_lsb, offset, count);

			status = hw.ddp->did_pattern_pass(p_flag);
			status = hw.ddp->did_pattern_fail(f_flag); 

			//set up for next site
			UF.Site.EnableAllSites();
			hw.ddp->enable();
	END_SERIALIZATION;

	datalog_val = 0; //log MSB 
		for (unsigned int samp_num=0; samp_num < vectors; samp_num++) {
			test_num = test_num + 1; 
			START_SERIALIZATION;
				ms_rec_data_msb.get_site_pin_sample_value_by_index(SiteI, 0, samp_num,&int_datalog_val);
				datalog_val.set_site_value(SiteI,int_datalog_val);//4e0a Hex = 19978 Decimal
				smartDatalog(datalog_val, POWER_HEX, test_num, pin.DummyPin, DATALOG_AVG);
			END_SERIALIZATION;
		}

	datalog_val = 0; //log LSB 
		for (unsigned int samp_num=0; samp_num < vectors; samp_num++) {
			test_num = test_num + 1; 
			START_SERIALIZATION;
					ms_rec_data_lsb.get_site_pin_sample_value_by_index(SiteI, 0, samp_num,&int_datalog_val);
					datalog_val.set_site_value(SiteI,int_datalog_val);
					ms_lsb_data.set_site_value(SiteI,int_datalog_val);
					smartDatalog(ms_lsb_data, POWER_HEX, test_num, pin.DummyPin, DATALOG_AVG);
			END_SERIALIZATION;
		}
	// wrap it up ------------
	UF.Site.EnableAllSites();
	hw.ddp->abort_waveform(Ser_Recv_handle);
	hw.ddp->release_waveform(Ser_Send_handle_msb);
	hw.ddp->release_waveform(Ser_Send_handle_lsb);
	hw.ddp->release_waveform(Ser_Recv_handle);

	status = hw.ddp->halt_pattern();
	status = hw.ddp->unload_pattern(patt_path);

	hw.ddp->release_patterns_and_waveforms();
	status = hw.ddp->disconnect();
	status = hw.ddp->disconnect_all(pin_group.All_Digital_Pins);
}
