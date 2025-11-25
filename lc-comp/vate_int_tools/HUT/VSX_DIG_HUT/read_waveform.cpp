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
	#define dig_buffer_size  1024
	hw.dig->release_all_waveforms(pin_group.ForceAndMeas);
	//	BOOL success;
	hw.vi->force_v(pin_group.ForceHi,0,125.0);
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status();
	msDouble result(pin.FH_1);
	msUShort wave_status(pin_group.ForceAndMeas);
	msDouble dig_sample_rate(pin_group.ForceAndMeas);
	msUInt not_captured(pin_group.ForceAndMeas);
	msDouble dig_act_sample_freq(pin_group.ForceAndMeas);
	result.set_value(1);
	double des_sample_rate = 200000;
	dig_sample_rate.set_value(des_sample_rate);
	int maxSites;
	bool is_ok = true;
	UF.Site.GetSiteCount(maxSites);
	hw.dig->stop();
	hw.dig->release_all_waveforms(pin.FH_1);
	hw.dig->connect(pin_group.ForceAndMeas);

	UF.Timer.Delay(2e-3);
	msBool is_ready(pin.FH_1);
	is_ready = TRUE;
	if( hw.vi->is_instrument_ready(pin.FH_1,5.0,is_ready)==FALSE)
	{
		UF.Common.ErrorMessage("Out of energy");
		return;
	}
	hw.vi->set_bandwidth(pin.FH_1,1600);
	//configure DIG instrument
	hw.dig->define_waveform(pin.FH_1, "wave_1P", dig_buffer_size);
	hw.dig->select_waveform(pin.FH_1, "wave_1P");
	hw.dig->set_filter_lpf(pin.FH_1,"wave_1P",3e3);

	DIG_CLOCK_SRC_HANDLE_t DIG_CLOCK_HANDLE_INT1;
	hw.dig->config_clock_source_internal(DIG_CLOCK_HANDLE_INT1); 
	hw.dig->set_ref_clock(pin.FH_1, "wave_1P", DIG_CLOCK_HANDLE_INT1);
	hw.dig->set_sample_rate(pin_group.ForceAndMeas,dig_sample_rate,dig_act_sample_freq);
	hw.dig->set_sample_count(pin_group.ForceAndMeas,dig_buffer_size);
	DIG_TRIGGER_HANDLE_t TRG_HANDLE;
	hw.dig->config_trigger_source_software(false, 0, 0, TRG_HANDLE);
	hw.dig->set_range(pin.FH_1,"wave_1P",10.0);
	msUShort wf_status(pin.FH_1);
	fill_sine_buffer(dig_buffer_size);
	msWaveForm dig_wf_data(pin.FH_1,dig_buffer_size,RRECT,"wave_1P");
	msWaveForm fft_dig_wf_data(pin.FH_1, dig_buffer_size / 2 + 1, CRECT, "fft_qfvi_input");
	//select and run waveform

	hw.dig->capture(pin.FH_1, "wave_1P", TRG_HANDLE);
	generate_sine(dig_buffer_size);
UF.Timer.Delay(0.05);
	hw.dig->read_waveform(pin.FH_1,"wave_1P",0.0025,dig_wf_data,wf_status);
	unsigned short stst = 0;
	//wf_status.get_site_pin_sample_value(4,pin.FH_1,0,&stst);
	//printf("\nstatus - %d",stst);
	hw.vi->force_v(pin_group.ForceHi,0,125.0);
	/////////////////////////////////////////////////////////////////////////////
	double d_wfd[dig_buffer_size];
	for(int i =0; i<dig_buffer_size;i++)
		dig_wf_data.get_site_pin_sample_value(4,pin.FH_1,i,&d_wfd[i]);
	// analyze results
	//********************************************************************//
	// Ensure that captured waveform is a sine wave.					  //
	//********************************************************************//
	msDouble freq(pin.FH_1);
	msDouble ms_retAmp (pin.FH_1);
	msDouble ms_retOffset(pin.FH_1);
	msDouble ms_retFreq(pin.FH_1);
	msDouble ms_retPhase(pin.FH_1);
	msDouble resultMin(pin.FH_1);
	msDouble resultMax(pin.FH_1);
	msDouble resultFreq(pin.FH_1);
	msDouble resultOffset(pin.FH_1);
	msInt resultMinLoc(pin.FH_1);
	msInt resultMaxLoc(pin.FH_1);

	double act_sample_freq = 0;
	freq = 0;
	resultMin = 0;
	resultMax = 0;
	pls_freq(dig_wf_data,VALUE,0,dig_buffer_size/des_sample_rate - 30e-6,20,&freq);
	min_max_meas(dig_wf_data, VALUE, &resultMin, &resultMax, &resultMinLoc, &resultMaxLoc);
	//scf_meas(dig_wf_data,0,0,0,&ms_retAmp,&ms_retOffset,&ms_retFreq,&ms_retPhase);
	double ffreq=0;
	resultOffset = (resultMax - resultMin)/2;
////	freq.get_site_pin_sample_value(4,pin.FH_1,0,&ffreq);
////if(ffreq<400 ||ffreq >900)
////{
////	freq = ms_retFreq;
////	printf("\nSBOJ");
////}
	smartDatalog(freq, POWER_UNIT, 1, pin.FH_1);
	smartDatalog(resultMax, POWER_UNIT, 2, pin.FH_1);
	smartDatalog(resultMin, POWER_UNIT, 3, pin.FH_1);
	smartDatalog(resultOffset, POWER_UNIT, 4, pin.FH_1);
	UF.Timer.Delay(0.05);
	if( hw.vi->is_instrument_ready(pin.FH_1,5.0,is_ready)==FALSE)
	{
		UF.Common.ErrorMessage("Out of energy");
		return;
	}
	//msDouble data
	msDouble wf_data_D(pin.FH_1,dig_buffer_size);

	hw.dig->capture(pin.FH_1, "wave_1P", TRG_HANDLE);
	generate_sine(dig_buffer_size);
	hw.dig->read_waveform(pin.FH_1,"wave_1P",0.0025,wf_data_D,wf_status);
hw.vi->force_v(pin_group.ForceHi,0,125.0);
	////for(int i =0; i<dig_buffer_size;i++)
	////	dig_wf_data.get_site_pin_sample_value(1,pin.FH_1,i,&d_wfd[i]);
	////////////////////////////////////////////////////////////////////////
	msWaveForm dig_wf_data_D(pin.FH_1,dig_buffer_size,RRECT,"wave_1P");
	double d_value =0;
	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			int max_sample_count = wf_data_D.get_sample_count();
			for(int samples = 0; samples < max_sample_count; samples++)
			{
				d_value =0;
				wf_data_D.get_site_pin_sample_value(site,pin.FH_1,samples,&d_value);
				dig_wf_data_D.set_site_pin_sample_value(site,pin.FH_1,samples,d_value);
			}
		}
	}
	double act_freq_value;
	dig_act_sample_freq.get_site_pin_sample_value(1,pin.FH_1,0,&act_freq_value);
	dig_wf_data_D.set_x_scale(1/act_freq_value);
	freq = 0;
	resultMin = 0;
	resultMax = 0;
	pls_freq(dig_wf_data_D,VALUE,0,dig_buffer_size/des_sample_rate - 30e-6,20,&freq);
	min_max_meas(dig_wf_data_D, VALUE, &resultMin, &resultMax, &resultMinLoc, &resultMaxLoc);
	//scf_meas(dig_wf_data_D,0,0,0,&ms_retAmp,&ms_retOffset,&ms_retFreq,&ms_retPhase);
resultOffset = (resultMax - resultMin)/2;
	smartDatalog(freq, POWER_UNIT, 5, pin.FH_1);
	smartDatalog(resultMax, POWER_UNIT, 6, pin.FH_1);
	smartDatalog(resultMin, POWER_UNIT, 7, pin.FH_1);
	smartDatalog(resultOffset, POWER_UNIT, 8, pin.FH_1);
	//UIntdata
	if( hw.vi->is_instrument_ready(pin.FH_1,5.0,is_ready)==FALSE)
	{
		UF.Common.ErrorMessage("Out of energy");
		return;
	}
	hw.dig->capture(pin.FH_1, "wave_1P", TRG_HANDLE);
	generate_sine(dig_buffer_size);
	UF.Timer.Delay(0.05);
	msUInt wf_data_UInt(pin.FH_1,dig_buffer_size);
	hw.dig->read_waveform(pin.FH_1,"wave_1P",0,wf_data_UInt,wf_status);

hw.vi->force_v(pin_group.ForceHi,0,125.0);
	msWaveForm dig_wf_data_Int(pin.FH_1,dig_buffer_size,RRECT,"wave_1P");
	dig_wf_data_Int.set_x_scale(1/act_freq_value);


	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			int max_sample_count = wf_data_D.get_sample_count();
			for(int samples = 0; samples < max_sample_count; samples++)
			{
				unsigned int i_value =0;
				wf_data_UInt.get_site_pin_sample_value(site,pin.FH_1,samples,&i_value);
				double raw_result=(125 *1.05/32767)*signed short(i_value);
				//double fullScale = 5;
				//double unitsPerBit = ( fullScale *2/ (double)0xFFFF);
				//double raw_result = (i_value * unitsPerBit);// - fullScale;//
				dig_wf_data_Int.set_site_pin_sample_value(site,pin.FH_1,samples,raw_result);
			}
		}
	}
	freq = 0;
	resultMin = 0;
	resultMax = 0;
	pls_freq(dig_wf_data_Int,VALUE,0,dig_buffer_size/des_sample_rate - 30e-6,20,&freq);
	min_max_meas(dig_wf_data_Int, VALUE, &resultMin, &resultMax, &resultMinLoc, &resultMaxLoc);
	//scf_meas(dig_wf_data_Int,0,0,0,&ms_retAmp,&ms_retOffset,&ms_retFreq,&ms_retPhase);
resultOffset = (resultMax - resultMin)/2;
	smartDatalog(freq, POWER_UNIT, 9, pin.FH_1);
	smartDatalog(resultMax, POWER_UNIT, 10, pin.FH_1);
	smartDatalog(resultMin, POWER_UNIT, 11, pin.FH_1);
	smartDatalog(resultOffset, POWER_UNIT, 12, pin.FH_1);
	///////////////////////////////////
	///CRECT
	if( hw.vi->is_instrument_ready(pin.FH_1,5.0,is_ready)==FALSE)
	{
		UF.Common.ErrorMessage("Out of energy");
		return;
	}
	msWaveForm msWV_CRECT(pin.FH_1, dig_buffer_size / 2 + 1, CRECT, "WF_CRECT");
	msWV_CRECT.set_x_scale(1/act_freq_value);

	hw.dig->define_waveform("WF_CRECT", msWV_CRECT);
	hw.dig->select_waveform(pin.FH_1, "WF_CRECT");
	hw.dig->set_filter_lpf(pin.FH_1,"WF_CRECT",30e3);
	hw.dig->set_ref_clock(pin.FH_1, "WF_CRECT", DIG_CLOCK_HANDLE_INT1);
	hw.dig->capture(pin.FH_1, "WF_CRECT", TRG_HANDLE);
	generate_sine(dig_buffer_size);
	UF.Timer.Delay(0.05);
	hw.dig->read_waveform(pin.FH_1,"WF_CRECT",0.0025,msWV_CRECT,wf_status);
	hw.vi->force_v(pin_group.ForceHi,0,125.0);
	// analyze results
	//********************************************************************//
	// Ensure that captured waveform is a sine wave.					  //
	//********************************************************************//
	freq =0;
	resultMin =0;
	resultMax =0;
	ifft(msWV_CRECT,&dig_wf_data);
	pls_freq(dig_wf_data,VALUE,0,dig_buffer_size/des_sample_rate - 30e-6,2,&freq);
	min_max_meas(dig_wf_data, VALUE, &resultMin, &resultMax, &resultMinLoc, &resultMaxLoc);

	//scf_meas(dig_wf_data_Int,0,0,0,&ms_retAmp,&ms_retOffset,&ms_retFreq,&ms_retPhase);
resultOffset = (resultMax - resultMin)/2;
	smartDatalog(freq, POWER_UNIT, 13, pin.FH_1);

	// POLAR
	if( hw.vi->is_instrument_ready(pin.FH_1,5.0,is_ready)==FALSE)
	{
		UF.Common.ErrorMessage("Out of energy");
		return;
	}
	msWaveForm msWV_POLAR(pin.FH_1, dig_buffer_size / 2 + 1, POLAR, "WF_POLAR");
	msWV_POLAR.set_x_scale(1/act_freq_value);

	hw.dig->define_waveform("WF_POLAR", msWV_POLAR);
	hw.dig->select_waveform(pin.FH_1, "WF_POLAR");
	hw.dig->set_filter_lpf(pin.FH_1,"WF_POLAR",30e3);
	hw.dig->set_ref_clock(pin.FH_1, "WF_POLAR", DIG_CLOCK_HANDLE_INT1);

	hw.dig->capture(pin.FH_1, "WF_POLAR", TRG_HANDLE);
	generate_sine(dig_buffer_size);
	UF.Timer.Delay(0.05);
	hw.dig->read_waveform(pin.FH_1,"WF_POLAR",0.0025,msWV_POLAR,wf_status);
	hw.vi->force_v(pin_group.ForceHi,0,125.0);
	// analyze results
	//********************************************************************//
	// Ensure that captured waveform is a sine wave.					  //
	//********************************************************************//
	freq = 0;
	resultMin = 0;
	resultMax = 0;
	rectang(msWV_POLAR,&msWV_CRECT);
	ifft(msWV_CRECT,&dig_wf_data);
	pls_freq(dig_wf_data,VALUE,0,dig_buffer_size/des_sample_rate - 30e-6,2,&freq);
//scf_meas(dig_wf_data_Int,0,0,0,&ms_retAmp,&ms_retOffset,&ms_retFreq,&ms_retPhase);

	smartDatalog(freq, POWER_UNIT, 14, pin.FH_1);

	//RLONG
	if( hw.vi->is_instrument_ready(pin.FH_1,5.0,is_ready)==FALSE)
	{
		UF.Common.ErrorMessage("Out of energy");
		return;
	}
	msWaveForm msWV_RLONG(pin.FH_1, dig_buffer_size , RLONG, "WF_RLONG");
	msWV_RLONG.set_x_scale(1/act_freq_value);

	hw.dig->define_waveform("WF_RLONG", msWV_RLONG);
	hw.dig->select_waveform(pin.FH_1, "WF_RLONG");
	hw.dig->set_filter_lpf(pin.FH_1,"WF_RLONG",30e3);
	hw.dig->set_ref_clock(pin.FH_1, "WF_RLONG", DIG_CLOCK_HANDLE_INT1);

	hw.dig->capture(pin.FH_1, "WF_RLONG", TRG_HANDLE);
	generate_sine(dig_buffer_size);
	UF.Timer.Delay(0.05);
	wf_status =0;
	hw.dig->read_waveform(pin.FH_1,"WF_RLONG",0.0025,msWV_RLONG,wf_status);
	hw.vi->force_v(pin_group.ForceHi,0,125.0);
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
	//			msWV_RLONG.get_site_pin_sample_value(site,pin.FH_1,samples,&i_value );
	//			i_value= i_value/ (double)0xFFFF;
	//			double fullScale = 10;
	//			double unitsPerBit = ((10 * 2.0) / (double)0xFFFF);
	//			 double raw_result = (i_value * unitsPerBit) - fullScale;
	//			dig_wf_data.set_site_pin_sample_value(site,pin.FH_1,samples,raw_result);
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

			wf_status.get_site_pin_sample_value(site,pin.FH_1,0,&stat);
			stat_s = (DIG_WAVEFORM_STATUS_e)stat;
			if(stat_s != DIG_WF_IDLE)
				result.set_site_value(site,0);
			else
				result.set_site_value(site,1);
			//printf ("selected site %d ,status %d\n",site,stat);
		}
	}
	smartDatalog(result, POWER_UNIT, 15, pin.FH_1);

	////////////////////////////////////////
	//read diff capturing
	hw.dig->stop();
	if( hw.vi->is_instrument_ready(pin.FH_1,5.0,is_ready)==FALSE)
	{
		UF.Common.ErrorMessage("Out of energy");
		return;
	}
	hw.dig->define_waveform(pin.FH_1, "wave_1P", dig_buffer_size);

	hw.dig->select_capture_type(pin.FH_1, pin.MH_1,"wave_1P", DIG_CT_VOLTAGE_DIFF);
	hw.dig->set_ref_clock(pin.FH_1, "wave_1P", DIG_CLOCK_HANDLE_INT1);
	hw.dig->capture(pin.FH_1, "wave_1P", TRG_HANDLE);
	generate_sine(dig_buffer_size);
	UF.Timer.Delay(0.05);
	hw.dig->read_waveform(pin.FH_1,"wave_1P",0.0025,dig_wf_data,wf_status);
	hw.vi->force_v(pin_group.ForceHi,0,125.0);

	freq = 0;
	resultMin = 0;
	resultMax = 0;
	pls_freq(dig_wf_data,VALUE,0,dig_buffer_size/des_sample_rate - 30e-6,20,&freq);
	min_max_meas(dig_wf_data, VALUE, &resultMin, &resultMax, &resultMinLoc, &resultMaxLoc);
	//scf_meas(dig_wf_data,0,0,0,&ms_retAmp,&ms_retOffset,&ms_retFreq,&ms_retPhase);

resultOffset = (resultMax - resultMin)/2;
	smartDatalog(freq, POWER_UNIT, 16, pin.FH_1);
	smartDatalog(resultMax, POWER_UNIT, 17, pin.FH_1);
	smartDatalog(resultMin, POWER_UNIT, 18, pin.FH_1);
	smartDatalog(resultOffset, POWER_UNIT, 19, pin.FH_1);
	hw.dig->stop();
	if( hw.vi->is_instrument_ready(pin.FH_1,5.0,is_ready)==FALSE)
	{
		UF.Common.ErrorMessage("Out of energy");
		return;
	}
	//MH
	msDouble freqMH_1(pin.MH_1);
	msDouble ms_retAmpMH_1 (pin.MH_1);
	msDouble ms_retOffsetMH_1(pin.MH_1);
	msDouble ms_retFreqMH_1(pin.MH_1);
	msDouble ms_retPhaseMH_1(pin.MH_1);
	msDouble resultMinMH_1(pin.MH_1);
	msDouble resultMaxMH_1(pin.MH_1);
	msDouble resultFreqMH_1(pin.MH_1);
	msDouble resultOffsetMH_1(pin.MH_1);
	msInt resultMinLocMH_1(pin.MH_1);
	msInt resultMaxLocMH_1(pin.MH_1);
	msUShort wf_status_MH_1(pin.MH_1);
	msWaveForm dig_wf_data_MH_1(pin.MH_1,dig_buffer_size,RRECT,"wave_1P");
	dig_wf_data_MH_1.set_x_scale(1/act_freq_value);
	hw.dig->define_waveform(pin.MH_1, "wave_1P", dig_buffer_size);
	hw.dig->select_capture_type(pin.MH_1,"wave_1P", DIG_CT_VOLTAGE);
	hw.dig->set_ref_clock(pin.MH_1, "wave_1P", DIG_CLOCK_HANDLE_INT1);
	hw.dig->capture(pin.MH_1, "wave_1P", TRG_HANDLE);
	generate_sine(dig_buffer_size);
	UF.Timer.Delay(0.05);
	hw.dig->read_waveform(pin.MH_1,"wave_1P",0.0025,dig_wf_data_MH_1,wf_status_MH_1);
hw.vi->force_v(pin_group.ForceHi,0,125.0);
	freqMH_1 = 0;
	resultMinMH_1 = 0;
	resultMaxMH_1 = 0;
	pls_freq(dig_wf_data_MH_1,VALUE,0,dig_buffer_size/des_sample_rate - 30e-6,20,&freqMH_1);
	min_max_meas(dig_wf_data_MH_1, VALUE, &resultMinMH_1, &resultMaxMH_1, &resultMinLocMH_1, &resultMaxLocMH_1);
	//scf_meas(dig_wf_data_MH_1,0,0,0,&ms_retAmpMH_1,&ms_retOffsetMH_1,&ms_retFreqMH_1,&ms_retPhaseMH_1);

resultOffsetMH_1 = (resultMaxMH_1 - resultMinMH_1)/2;
	smartDatalog(freqMH_1, POWER_UNIT, 20, pin.MH_1);
	smartDatalog(resultMaxMH_1, POWER_UNIT, 21, pin.MH_1);
	smartDatalog(resultMinMH_1, POWER_UNIT, 22, pin.MH_1);
	smartDatalog(resultOffsetMH_1, POWER_UNIT, 23, pin.MH_1);

	//ML

	hw.dig->stop();
	if( hw.vi->is_instrument_ready(pin.FH_1,5.0,is_ready)==FALSE)
	{
		UF.Common.ErrorMessage("Out of energy");
		return;
	}
	msDouble freqML_1(pin.ML_1);
	msDouble ms_retAmpML_1 (pin.ML_1);
	msDouble ms_retOffsetML_1(pin.ML_1);
	msDouble ms_retFreqML_1(pin.ML_1);
	msDouble ms_retPhaseML_1(pin.ML_1);
	msDouble resultMinML_1(pin.ML_1);
	msDouble resultMaxML_1(pin.ML_1);
	msDouble resultFreqML_1(pin.ML_1);
	msDouble resultOffsetML_1(pin.ML_1);
	msInt resultMinLocML_1(pin.ML_1);
	msInt resultMaxLocML_1(pin.ML_1);
	msUShort wf_status_ML_1(pin.ML_1);
	msWaveForm dig_wf_data_ML_1(pin.ML_1,dig_buffer_size,RRECT,"wave_1P");
	dig_wf_data_ML_1.set_x_scale(1/act_freq_value);
	hw.dig->define_waveform(pin.ML_1, "wave_1P", dig_buffer_size);
	hw.dig->select_capture_type(pin.ML_1,"wave_1P", DIG_CT_VOLTAGE);
	hw.dig->set_ref_clock(pin.ML_1, "wave_1P", DIG_CLOCK_HANDLE_INT1);
	hw.dig->capture(pin.ML_1, "wave_1P", TRG_HANDLE);
	generate_sine(dig_buffer_size);
	UF.Timer.Delay(0.05);
	hw.dig->read_waveform(pin.ML_1,"wave_1P",0.0025,dig_wf_data_ML_1,wf_status_ML_1);
hw.vi->force_v(pin_group.ForceHi,0,125.0);
	freqML_1 = 0;
	resultMinML_1 = 0;
	resultMaxML_1= 0;
	pls_freq(dig_wf_data_ML_1,VALUE,0,dig_buffer_size/des_sample_rate - 30e-6,20,&freqML_1);
	min_max_meas(dig_wf_data_ML_1, VALUE, &resultMinML_1, &resultMaxML_1, &resultMinLocML_1, &resultMaxLocML_1);
	//scf_meas(dig_wf_data_ML_1,0,0,0,&ms_retAmpML_1,&ms_retOffsetML_1,&ms_retFreqML_1,&ms_retPhaseML_1);
resultOffsetML_1 = (resultMaxML_1 - resultMinML_1)/2;


	smartDatalog(freqML_1, POWER_UNIT, 24, pin.ML_1);
	smartDatalog(resultMaxML_1, POWER_UNIT, 25, pin.ML_1);
	smartDatalog(resultMinML_1, POWER_UNIT, 26, pin.ML_1);
	smartDatalog(resultOffsetML_1, POWER_UNIT, 27, pin.ML_1);

hw.dig->stop();
	hw.dig->disconnect(pin_group.ForceAndMeas);
}
