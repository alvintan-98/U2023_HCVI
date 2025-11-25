//==============================================================================
// read_waveform.cpp (User function)
//
//	void read_waveform_user_init(test_function& func)
//	void read_waveform(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "read_waveform.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void read_waveform_user_init(test_function& func)
{
	read_waveform_params *ours;
	ours = (read_waveform_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void read_waveform(test_function& func)
{
	// The two lines below must be the first two in the function.
	read_waveform_params *ours;
	ours = (read_waveform_params *)func.params;
	hw.awg->release_all_waveforms(pin_group.SRC_A);
	hw.dig->release_all_waveforms(pin_group.MSR_AP);
//	BOOL success;
	hw.vi->disable_alarm_checking();
	msDouble result(pin.MSR_AP_S);
	msUShort wave_status(pin_group.MSR_AP);
	msDouble dig_sample_rate(pin_group.MSR_AP);
	msUInt not_captured(pin_group.MSR_AP);
	msDouble dig_act_sample_freq(pin_group.MSR_AP);
	msDouble awg_desired_sample_rate(pin_group.SRC_A);
	msDouble awg_actual_sample_rate(pin_group.SRC_A);
	result.set_value(1);
	double des_sample_rate = 300000;
	dig_sample_rate.set_value(des_sample_rate);
	awg_desired_sample_rate.set_value(768000.0); // it is the max sample rate
	int maxSites;
	bool is_ok = true;
	UF.Site.GetSiteCount(maxSites);
	hw.relay->close(pin.CTRL_AP);//connect AWG and QFVI 
	hw.awg->connect_awg(pin_group.SRC_A);
	hw.dig->connect(pin_group.MSR_A);

	UF.Timer.Delay(1e-3);
	//setup MI AWG (set some of magic handels, configs...
	AWG_CLOCK_SRC_HANDLE_t awg_ClkSource;
	hw.awg->config_clock_source_internal(awg_ClkSource);

	AWG_TRIGGER_HANDLE_t awg_TriggerSource;
	hw.awg->config_trigger_source_software(true, awg_TriggerSource);	//trigger_sw

	//load waveform from .awav file
	char wf_path[1024]={"\0"};
	char project_path[1024]={"\0"};
	char wf_name[128] = "sin0";
	UF.FlowManagement.GetProjectDirectoryLocation(project_path,1024);
	sprintf(wf_path,"%s\\Data_Files\\%s.awav",project_path,wf_name);
	//strcat(wf_path, "\\Data_Files\\sin0.awav");
	msWaveForm wf_data(pin.SRC_AP, 1024, RRECT, wf_name);
	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			wf_data.LoadFromFile(site, pin.SRC_AP, wf_path);
		}
	}
	hw.awg->load_waveform(pin.SRC_AP, wf_data);
	hw.awg->set_ref_clock(pin_group.SRC_A, awg_ClkSource);
	hw.awg->set_sample_rate(pin_group.SRC_A, awg_desired_sample_rate, awg_actual_sample_rate);
	
	//setup AWG HW 
	hw.awg->set_filter_none(pin.SRC_AP);
	//hw.awg->set_output(pin.SRC_AP, 5.0, 0);
	//configure DIG instrument
	hw.dig->define_waveform(pin.MSR_AP_S, "wave_1P", 4096);
	hw.dig->select_waveform(pin.MSR_AP_S, "wave_1P");
	hw.dig->set_filter_lpf(pin.MSR_AP_S,"wave_1P",30e3);

	DIG_CLOCK_SRC_HANDLE_t DIG_CLOCK_HANDLE_INT1;
	hw.dig->config_clock_source_internal(DIG_CLOCK_HANDLE_INT1); 
	hw.dig->set_ref_clock(pin.MSR_AP_S, "wave_1P", DIG_CLOCK_HANDLE_INT1);
	hw.dig->set_sample_rate(pin_group.MSR_AP,dig_sample_rate,dig_act_sample_freq);
	hw.dig->set_sample_count(pin_group.MSR_AP,4096);
	DIG_TRIGGER_HANDLE_t TRG_HANDLE;
	hw.dig->config_trigger_source_software(false, 0, 0, TRG_HANDLE);
	hw.dig->set_range(pin.MSR_AP_S,"wave_1P",10.0);
	msUShort wf_status(pin.MSR_AP_S);
#define dig_buffer_size  4096
	msWaveForm dig_wf_data(pin.MSR_AP_S,dig_buffer_size,RRECT,wf_name);
	msWaveForm fft_dig_wf_data(pin.MSR_AP_S, dig_buffer_size / 2 + 1, CRECT, "fft_qfvi_input");
		//select and run waveform
	hw.awg->select_waveform(pin.SRC_AP, wf_name);
	hw.awg->set_loop_mode(pin.SRC_AP);
	hw.awg->start_awg(pin.SRC_AP, awg_TriggerSource);
	hw.awg->trigger(pin.SRC_AP);
	hw.dig->capture(pin.MSR_AP_S, "wave_1P", TRG_HANDLE);

	hw.dig->read_waveform(pin.MSR_AP_S,"wave_1P",0.025,dig_wf_data,wf_status);
/////////////////////////////////////////////////////////////////////////////
	double d_wfd[dig_buffer_size];
	for(int i =0; i<dig_buffer_size;i++)
		dig_wf_data.get_site_pin_sample_value(1,pin.MSR_AP_S,i,&d_wfd[i]);
	// analyze results
	//********************************************************************//
	// Ensure that captured waveform is a sine wave.					  //
	//********************************************************************//
	msDouble freq(pin.MSR_AP_S);
	msDouble ms_retAmp (pin.MSR_AP_S);
	msDouble ms_retOffset(pin.MSR_AP_S);
	msDouble ms_retFreq(pin.MSR_AP_S);
	msDouble ms_retPhase(pin.MSR_AP_S);
	msDouble resultMin(pin.MSR_AP_S);
	msDouble resultMax(pin.MSR_AP_S);
	msDouble resultFreq(pin.MSR_AP_S);
	msDouble resultOffset(pin.MSR_AP_S);
	msInt resultMinLoc(pin.MSR_AP_S);
	msInt resultMaxLoc(pin.MSR_AP_S);
	
	double act_sample_freq = 0;
freq = 0;
resultMin = 0;
resultMax = 0;
	pls_freq(dig_wf_data,VALUE,0,dig_buffer_size/des_sample_rate - 30e-6,20,&freq);
	min_max_meas(dig_wf_data, VALUE, &resultMin, &resultMax, &resultMinLoc, &resultMaxLoc);
	scf_meas(dig_wf_data,0,0,0,&ms_retAmp,&ms_retOffset,&ms_retFreq,&ms_retPhase);


	smartDatalog(ms_retFreq, POWER_UNIT, 1, pin.MSR_AP_S);
	smartDatalog(resultMin, POWER_UNIT, 3, pin.MSR_AP_S);
	smartDatalog(resultMax, POWER_UNIT, 2, pin.MSR_AP_S);
	smartDatalog(ms_retOffset, POWER_UNIT, 4, pin.MSR_AP_S);
	hw.awg->stop_awg(pin.SRC_AP);
	UF.Timer.Delay(0.05);
	//msDouble data
	msDouble wf_data_D(pin.MSR_AP_S,dig_buffer_size);
	hw.awg->set_loop_mode(pin.SRC_AP);
	hw.awg->start_awg(pin.SRC_AP, awg_TriggerSource);
	hw.awg->trigger(pin.SRC_AP);
	hw.dig->capture(pin.MSR_AP_S, "wave_1P", TRG_HANDLE);
	//UF.Timer.Delay(0.05);
	hw.dig->read_waveform(pin.MSR_AP_S,"wave_1P",0.025,wf_data_D,wf_status);

	////for(int i =0; i<dig_buffer_size;i++)
	////	dig_wf_data.get_site_pin_sample_value(1,pin.MSR_AP_S,i,&d_wfd[i]);
	////////////////////////////////////////////////////////////////////////
	msWaveForm dig_wf_data_D(pin.MSR_AP_S,dig_buffer_size,RRECT,wf_name);
	double d_value =0;
	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			int max_sample_count = wf_data_D.get_sample_count();
			for(int samples = 0; samples < max_sample_count; samples++)
			{
				d_value =0;
				wf_data_D.get_site_pin_sample_value(site,pin.MSR_AP_S,samples,&d_value);
				dig_wf_data_D.set_site_pin_sample_value(site,pin.MSR_AP_S,samples,d_value);
			}
		}
	}
	double act_freq_value;
	dig_act_sample_freq.get_site_pin_sample_value(1,pin.MSR_AP_S,0,&act_freq_value);
	dig_wf_data_D.set_x_scale(1/act_freq_value);
freq = 0;
resultMin = 0;
resultMax = 0;
	pls_freq(dig_wf_data_D,VALUE,0,dig_buffer_size/des_sample_rate - 30e-6,20,&freq);
	min_max_meas(dig_wf_data_D, VALUE, &resultMin, &resultMax, &resultMinLoc, &resultMaxLoc);
	scf_meas(dig_wf_data_D,0,0,0,&ms_retAmp,&ms_retOffset,&ms_retFreq,&ms_retPhase);

	smartDatalog(ms_retFreq, POWER_UNIT, 5, pin.MSR_AP_S);
	smartDatalog(resultMin, POWER_UNIT, 7, pin.MSR_AP_S);
	smartDatalog(resultMax, POWER_UNIT, 6, pin.MSR_AP_S);
	smartDatalog(ms_retOffset, POWER_UNIT, 8, pin.MSR_AP_S);
	//UIntdata
	hw.dig->capture(pin.MSR_AP_S, "wave_1P", TRG_HANDLE);
	UF.Timer.Delay(0.05);
	msUInt wf_data_UInt(pin.MSR_AP_S,dig_buffer_size);
	hw.dig->read_waveform(pin.MSR_AP_S,"wave_1P",0,wf_data_UInt,wf_status);


	msWaveForm dig_wf_data_Int(pin.MSR_AP_S,dig_buffer_size,RRECT,wf_name);
	dig_wf_data_Int.set_x_scale(1/act_freq_value);
	

	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			int max_sample_count = wf_data_D.get_sample_count();
			for(int samples = 0; samples < max_sample_count; samples++)
			{
				unsigned int i_value =0;
				wf_data_UInt.get_site_pin_sample_value(site,pin.MSR_AP_S,samples,&i_value);
				double fullScale = 10;
				double unitsPerBit = ((10 * 2.0) / (double)0xFFFF);
				 double raw_result = (i_value * unitsPerBit) - fullScale;
				dig_wf_data_Int.set_site_pin_sample_value(site,pin.MSR_AP_S,samples,raw_result);
			}
		}
	}
	freq = 0;
resultMin = 0;
resultMax = 0;
	pls_freq(dig_wf_data_Int,VALUE,0,dig_buffer_size/des_sample_rate - 30e-6,20,&freq);
	min_max_meas(dig_wf_data_Int, VALUE, &resultMin, &resultMax, &resultMinLoc, &resultMaxLoc);
	scf_meas(dig_wf_data_Int,0,0,0,&ms_retAmp,&ms_retOffset,&ms_retFreq,&ms_retPhase);

	smartDatalog(ms_retFreq, POWER_UNIT, 9, pin.MSR_AP_S);
	smartDatalog(resultMax, POWER_UNIT, 10, pin.MSR_AP_S);
	smartDatalog(resultMin, POWER_UNIT, 11, pin.MSR_AP_S);
	smartDatalog(ms_retOffset, POWER_UNIT, 12, pin.MSR_AP_S);
///////////////////////////////////
	///CRECT
	msWaveForm msWV_CRECT(pin.MSR_AP_S, dig_buffer_size / 2 + 1, CRECT, "WF_CRECT");
	msWV_CRECT.set_x_scale(1/act_freq_value);

	hw.dig->define_waveform("WF_CRECT", msWV_CRECT);
	hw.dig->select_waveform(pin.MSR_AP_S, "WF_CRECT");
	hw.dig->set_filter_lpf(pin.MSR_AP_S,"WF_CRECT",30e3);
	hw.dig->capture(pin.MSR_AP_S, "WF_CRECT", TRG_HANDLE);
	hw.dig->read_waveform(pin.MSR_AP_S,"WF_CRECT",0.02,msWV_CRECT,wf_status);
	// analyze results
	//********************************************************************//
	// Ensure that captured waveform is a sine wave.					  //
	//********************************************************************//
	freq =0;
	resultMin =0;
	resultMax =0;
	ifft(msWV_CRECT,&dig_wf_data);
	pls_freq(dig_wf_data,VALUE,0,dig_buffer_size/des_sample_rate - 30e-6,20,&freq);
	min_max_meas(dig_wf_data, VALUE, &resultMin, &resultMax, &resultMinLoc, &resultMaxLoc);
	
	smartDatalog(freq, POWER_UNIT, 13, pin.MSR_AP_S);

// POLAR
	msWaveForm msWV_POLAR(pin.MSR_AP_S, dig_buffer_size / 2 + 1, POLAR, "WF_POLAR");
	msWV_POLAR.set_x_scale(1/act_freq_value);

	hw.dig->define_waveform("WF_POLAR", msWV_POLAR);
	hw.dig->select_waveform(pin.MSR_AP_S, "WF_POLAR");
	hw.dig->set_filter_lpf(pin.MSR_AP_S,"WF_POLAR",30e3);
	hw.dig->capture(pin.MSR_AP_S, "WF_POLAR", TRG_HANDLE);
	hw.dig->read_waveform(pin.MSR_AP_S,"WF_POLAR",0.025,msWV_POLAR,wf_status);
	// analyze results
	//********************************************************************//
	// Ensure that captured waveform is a sine wave.					  //
	//********************************************************************//
	freq = 0;
resultMin = 0;
resultMax = 0;
	rectang(msWV_POLAR,&msWV_CRECT);
	ifft(msWV_CRECT,&dig_wf_data);
	pls_freq(dig_wf_data,VALUE,0,dig_buffer_size/des_sample_rate - 30e-6,20,&freq);

	smartDatalog(freq, POWER_UNIT, 14, pin.MSR_AP_S);

//RLONG
	msWaveForm msWV_RLONG(pin.MSR_AP_S, dig_buffer_size , RLONG, "WF_RLONG");
	msWV_RLONG.set_x_scale(1/act_freq_value);

	hw.dig->define_waveform("WF_RLONG", msWV_RLONG);
	hw.dig->select_waveform(pin.MSR_AP_S, "WF_RLONG");
	hw.dig->set_filter_lpf(pin.MSR_AP_S,"WF_RLONG",30e3);
	hw.dig->capture(pin.MSR_AP_S, "WF_RLONG", TRG_HANDLE);
wf_status =0;
	hw.dig->read_waveform(pin.MSR_AP_S,"WF_RLONG",0.025,msWV_RLONG,wf_status);
	// analyze results
	//********************************************************************//
	// Ensure that captured waveform is a sine wave.					  //
	//********************************************************************//
	freq =0;
	//for(int site = 1; site <= maxSites; site++)
	//{
	//	if(UF.Site.IsSiteActive(site))
	//	{
	//		int max_sample_count = msWV_RLONG.get_sample_count();
	//		for(int samples = 0; samples < max_sample_count; samples++)
	//		{
	//			double i_value =0;
	//			msWV_RLONG.get_site_pin_sample_value(site,pin.MSR_AP_S,samples,&i_value );
	//			i_value= i_value/ (double)0xFFFF;
	//			double fullScale = 10;
	//			double unitsPerBit = ((10 * 2.0) / (double)0xFFFF);
	//			 double raw_result = (i_value * unitsPerBit) - fullScale;
	//			dig_wf_data.set_site_pin_sample_value(site,pin.MSR_AP_S,samples,raw_result);
	//		}
	//	}
	//}
	//pls_freq(dig_wf_data,VALUE,0,dig_buffer_size/des_sample_rate - 30e-6,20,&freq);
	unsigned short stat = 0;
DIG_WAVEFORM_STATUS_e stat_s = DIG_WF_NOT_DEFINED;
	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			
			wf_status.get_site_pin_sample_value(site,pin.MSR_AP_S,0,&stat);
			stat_s = (DIG_WAVEFORM_STATUS_e)stat;
			if(stat_s != DIG_WF_IDLE)
				result.set_site_value(site,0);
			else
				result.set_site_value(site,1);
			//printf ("selected site %d ,status %d\n",site,stat);
		}
	}
	smartDatalog(result, POWER_UNIT, 15, pin.MSR_AP_S);


	hw.awg->stop_awg(pin.SRC_AP);

////////////////////////////////////////
	hw.QFVI->initialize(alias.QFVI);
	hw.awg->stop_awg();
	hw.awg->disconnect_awg(pin.SRC_AP);
	hw.dig->disconnect(pin_group.MSR_AP);
}
