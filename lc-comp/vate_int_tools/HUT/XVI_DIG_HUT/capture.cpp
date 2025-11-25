//==============================================================================
// capture.cpp (User function)
//
//	void capture_user_init(test_function& func)
//	void capture(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "capture.h"

// !!!! User #inc00des and externs can be placed between the comments
// !!!!

// *************************************************************************

void capture_user_init(test_function& func)
{
	capture_params *ours;
	ours = (capture_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void capture(test_function& func)
{
	// The two lines below must be the first two in the function.
	capture_params *ours;
	ours = (capture_params *)func.params;


//temp
	int path = 0;
	const char		*patt_path		= "Data_Files\\Patterns\\xvi_test_patterns.do";
	char label_name[128];
	sprintf(label_name, "ddp_100kHz_start");  
	
	//sprintf(label_name, "ddp_100kHz_50kHz");  
	//sprintf(label_name, "ddp_100kHz_10kHz");  
		//sprintf(label_name, "ddp_100kHz_5555Hz"); 
		//sprintf(label_name, "ddp_100kHz_6250Hz"); 
	//sprintf(label_name, "ddp_100kHz_ONE");  
	
	hw.ddp->reset();
	hw.ddp->set_defaults();
	hw.ddp->release_patterns_and_waveforms();
	load_DDP_pattern_and_timings();
	hw.ddp->set_data_format(pin_group.DDP_GROUP,RZ);
	setup_DDP(CLOCK_100KHZ);
	hw.ddp->connect(pin_group.DDP_GROUP);

	BOOL success;
	msDouble result(pin.DummyPin);
	msUShort wave_status(pin_group.MSR_AP);
	msDouble sample_rate(pin_group.MSR_AP);
	msUInt not_captured(pin_group.MSR_AP);
	msDouble act_sample_freq(pin_group.MSR_AP);
	result.set_value(1);
	sample_rate =7000;
	hw.dig->release_all_waveforms(pin_group.MSR_AP);	
	hw.dig->define_waveform(pin_group.MSR_AP, "wave_1P", 1024);
	hw.dig->define_waveform(pin_group.MSR_AP, "wave_2P", 1024);

	hw.dig->select_waveform(pin_group.MSR_AP, "wave_1P");
	DIG_CLOCK_SRC_HANDLE_t DIG_CLOCK_HANDLE_INT1;
	hw.dig->config_clock_source_internal(DIG_CLOCK_HANDLE_INT1); 
	hw.dig->set_ref_clock(pin_group.MSR_AP, "wave_1P", DIG_CLOCK_HANDLE_INT1);
	hw.dig->set_sample_rate(pin_group.MSR_AP,sample_rate,act_sample_freq);
	hw.dig->set_sample_count(pin_group.MSR_AP,1024);
	DIG_TRIGGER_HANDLE_t TRG_HANDLE;
	DIG_TRIGGER_HANDLE_t TRG_HANDLE_false;

	hw.dig->config_trigger_source_software(true, 0, 0, TRG_HANDLE);
	hw.dig->config_trigger_source_software(false, 0, 0, TRG_HANDLE_false);
	hw.dig->query_waveform(pin_group.MSR_AP, "wave_1P", wave_status, &not_captured);
	if ( EQUAL != Compare(wave_status, DIG_WF_WAITING_FOR_ARM))
		result.set_value(0);
	else
	{
		suppress = TRUE;
		hw.dig->capture(pin_group.MSR_AP, "wave_1P", TRG_HANDLE); 
		hw.dig->query_waveform(pin_group.MSR_AP, "wave_1P", wave_status, &not_captured);
		if ( EQUAL != Compare(wave_status, DIG_WF_WAITING_FOR_TRIGGER))
			result.set_value(0);
		success = hw.dig->capture(pin_group.MSR_AP, "wave_1P", TRG_HANDLE);//false rearming
		if(success)//false rearming
			result.set_value(0);
		hw.dig->stop();
		hw.dig->capture(pin_group.MSR_AP, "wave_1P", TRG_HANDLE_false); 
		hw.dig->query_waveform(pin_group.MSR_AP, "wave_1P", wave_status, &not_captured);
		if ( EQUAL != Compare(wave_status, DIG_WF_CAPTURING))
			result.set_value(0);

	}
	hw.dig->stop();
	// deal with current waveform
	hw.dig->select_waveform(pin.MSR_AP_S, "wave_1P");
	hw.dig->query_waveform(pin_group.MSR_AP, "wave_1P", wave_status, &not_captured);
	if ( EQUAL != Compare(wave_status, DIG_WF_WAITING_FOR_ARM))
		result.set_value(0);
	else
	{
		hw.dig->capture(pin_group.MSR_AP, TRG_HANDLE_false); 
		hw.dig->query_waveform(pin_group.MSR_AP, "wave_1P", wave_status, &not_captured);
		if ( EQUAL != Compare(wave_status, DIG_WF_CAPTURING))
			result.set_value(0);
		else
			hw.dig->stop();
	}
		//check external triggering
		DIG_CLOCK_SRC_HANDLE_t DIG_CLOCK_HANDLE_EXT;
		hw.dig->config_clock_source_external(pin.XVI_EXT_TRG,100e3, DIG_CLOCK_HANDLE_EXT); 
		hw.dig->select_waveform(pin_group.MSR_AP, "wave_2P");
		hw.dig->set_ref_clock(pin_group.MSR_AP, "wave_2P", DIG_CLOCK_HANDLE_EXT);

		hw.dig->set_sample_count(pin_group.MSR_AP, 1024 );
		DIG_TRIGGER_HANDLE_t TRG_HANDLE_EXT;
		hw.dig->config_trigger_source_external(pin.XVI_EXT_TRG, DIG_TRIGGER_EDGE_RISING, 2.5, TRG_HANDLE_EXT);
		hw.dig->query_waveform(pin_group.MSR_AP, "wave_2P", wave_status, &not_captured);
		
		if ( EQUAL != Compare(wave_status, DIG_WF_WAITING_FOR_ARM))
				result.set_value(0);
			else
			{
				suppress = TRUE;
				hw.ddp->start_pattern(patt_path, label_name);
				hw.dig->capture(pin_group.MSR_AP, "wave_2P", TRG_HANDLE_EXT);
				set_CPU_flag();
	
				hw.dig->query_waveform(pin_group.MSR_AP, "wave_2P", wave_status, &not_captured);
				if ( EQUAL != Compare(wave_status, DIG_WF_CAPTURING))
					result.set_value(0);
				else
				{
					UF.Timer.Delay(0.03);
					hw.dig->query_waveform(pin_group.MSR_AP, "wave_2P", wave_status, &not_captured);
				
					if ( EQUAL != Compare(wave_status, DIG_WF_IDLE))
						result.set_value(0);
					
				}
			}
		set_CPU_flag();
	hw.ddp->unload_pattern(patt_path);
	hw.ddp->disconnect(pin_group.DDP_GROUP);
	hw.DPC->initialize(alias.DPC_16);
	hw.DPC->initialize(alias.DPC_18);
	hw.DSQ->initialize(alias.DSQ_21);
	hw.dig->stop();

	suppress = FALSE;
	smartDatalog(result, POWER_UNIT, 1, pin.DummyPin);
}
