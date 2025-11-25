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
	hw.awg->release_all_waveforms(pin_group.SRC_ABP);
	hw.dig->release_all_waveforms(pin_group.MSR_ABP);
//	BOOL success;
	msDouble result(pin_group.MSR_ABP_S);
	msUShort wave_status(pin_group.MSR_ABP_S);
	msDouble dig_sample_rate(pin_group.MSR_ABP);
	msUInt not_captured(pin_group.MSR_ABP);
	msDouble dig_act_sample_freq(pin_group.MSR_ABP);
	msDouble awg_desired_sample_rate(pin_group.SRC_ABP);
	msDouble awg_actual_sample_rate(pin_group.SRC_ABP);
	result.set_value(1);
	dig_sample_rate.set_value(200000.0);
	awg_desired_sample_rate.set_value(768000.0); // it is the max sample rate
	int maxSites;
	UF.Site.GetSiteCount(maxSites);
	//connect channels AWG(AWGHR)-DIG(XVI)
	hw.awg->connect_awg(pin_group.SRC_ABP);
	//hw.dig->connect(pin_group.MSR_AP);
	hw.dig->connect(pin_group.MSR_ABP_S);
	//hw.vi->set_dc(pin.MSR_AP_F,0,10,0.100,0.1100);
	hw.relay->close(pin.CTRL_AP); //connect AWG and XVI
	hw.relay->close(pin.CTRL_BP); //connect AWG and XVI
	UF.Timer.Delay(1e-3);
	//setup MI AWG (set some of magic handels, configs...
	AWG_CLOCK_SRC_HANDLE_t awg_ClkSource;
	hw.awg->config_clock_source_internal(awg_ClkSource);
//MM	hw.awg->set_ref_clock(pin_group.SRC_A, awg_ClkSource);
	//hw.awg->set_sample_rate(pin_group.SRC_A, awg_desired_sample_rate, awg_actual_sample_rate);
	
	AWG_TRIGGER_HANDLE_t awg_TriggerSource;
	hw.awg->config_trigger_source_software(true, awg_TriggerSource);	//trigger_sw
	//load waveform from .awav file
	char wf_path[1024]={"\0"};
	char project_path[1024]={"\0"};
	char wf_name[128] = "sin0";
	UF.FlowManagement.GetProjectDirectoryLocation(project_path,1024);
	sprintf(wf_path,"%s\\Data_Files\\%s.awav",project_path,wf_name);
	//strcat(wf_path, "\\Data_Files\\sin0.awav");
	msWaveForm wf_data(pin_group.SRC_ABP, 1024, RRECT, wf_name);
	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			wf_data.LoadFromFile(site, pin.SRC_AP, wf_path);
			wf_data.LoadFromFile(site, pin.SRC_BP, wf_path);
		}
	}
	hw.awg->load_waveform(pin_group.SRC_ABP, wf_data);
	hw.awg->set_ref_clock(pin_group.SRC_ABP, awg_ClkSource);		// MM
	hw.awg->set_sample_rate(pin_group.SRC_ABP, awg_desired_sample_rate, awg_actual_sample_rate);
	//setup AWG HW 
	hw.awg->set_filter_none(pin_group.SRC_ABP);
	//hw.awg->set_output(pin.SRC_AP, 5.0, 0);
	//configure DIG instrument
	hw.dig->define_waveform(pin_group.MSR_ABP_S, "wave_1P", 1024);
	hw.dig->select_waveform(pin_group.MSR_ABP_S, "wave_1P");
	hw.dig->set_filter_lpf(pin_group.MSR_ABP_S, "wave_1P", 30e3);

	DIG_CLOCK_SRC_HANDLE_t DIG_CLOCK_HANDLE_INT1;
	hw.dig->config_clock_source_internal(DIG_CLOCK_HANDLE_INT1); 
	hw.dig->set_ref_clock(pin_group.MSR_ABP_S, "wave_1P", DIG_CLOCK_HANDLE_INT1);
	hw.dig->set_sample_rate(pin_group.MSR_ABP_S, dig_sample_rate, dig_act_sample_freq);
	hw.dig->set_sample_count(pin_group.MSR_ABP_S, 1024);
	DIG_TRIGGER_HANDLE_t TRG_HANDLE;
	hw.dig->config_trigger_source_software(false, 0, 0, TRG_HANDLE);
	hw.dig->set_range(pin_group.MSR_ABP_S, "wave_1P", 10.0);

		//select and run waveform
	hw.awg->select_waveform(pin_group.SRC_ABP, wf_name);
	hw.awg->set_loop_mode(pin_group.SRC_ABP, 10);
	hw.awg->start_awg(pin_group.SRC_ABP, awg_TriggerSource);
	hw.awg->trigger(pin_group.SRC_ABP);
	hw.dig->capture(pin_group.MSR_ABP_S, "wave_1P", TRG_HANDLE);
	msUShort wf_status(pin_group.MSR_ABP_S);
	msWaveForm dig_wf_data(pin_group.MSR_ABP_S, 1024, RRECT, wf_name);
	hw.dig->read_waveform(pin_group.MSR_ABP_S, "wave_1P", 0.006, dig_wf_data, wf_status);
	double retAmp = 0;
	double retOffset= 0;
	double retFreq= 0;
	double retPhase= 0;
	msDouble resultMin(pin_group.MSR_ABP_S);
	msDouble resultMax(pin_group.MSR_ABP_S);
	msDouble resultFreq(pin_group.MSR_ABP_S);
	msDouble resultOffset(pin_group.MSR_ABP_S);
	//double beg = 1;
	//double end= 4;
	double minval = 0;
	double maxval = 0;
	int minloc = 0;
	int maxloc = 0;
	double act_sample_freq = 0;
	double rate_period = 0;
	int get_samples = 0;
	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			//dig_wf_data.scf_meas(site,pin.MSR_AP_S,50,50,500.0,&retAmp,&retOffset,&retFreq,&retPhase);
			//dig_wf_data.pls_freq(site, pin.MSR_AP_S, VALUE, beg, end, 1, &retFreq);

			dig_wf_data.min_max_meas(site, pin.MSR_AP_S, VALUE, &minval, &maxval, &minloc, &maxloc);
			dig_act_sample_freq.get_site_pin_sample_value(site, pin.MSR_AP_S, 0, &act_sample_freq);
			rate_period = 1/act_sample_freq;
			get_samples = abs(maxloc - minloc);
			retFreq = 1/(get_samples * rate_period);
			resultFreq.set_site_pin_value(site, pin.MSR_AP_S, retFreq/2);
			resultMin.set_site_pin_value(site, pin.MSR_AP_S, minval);
			resultMax.set_site_pin_value(site, pin.MSR_AP_S, maxval);
			retOffset = (abs(maxval) - abs(minval))/2;
			resultOffset.set_site_pin_value(site, pin.MSR_AP_S, retOffset);
//
			minval = 0;
			maxval = 0;
			minloc = 0;
			maxloc = 0;
			act_sample_freq = 0;
			dig_wf_data.min_max_meas(site, pin.MSR_BP_S, VALUE, &minval, &maxval, &minloc, &maxloc);
			dig_act_sample_freq.get_site_pin_sample_value(site, pin.MSR_BP_S, 0, &act_sample_freq);
			rate_period = 1/act_sample_freq;
			get_samples = abs(maxloc - minloc);
			retFreq = 1/(get_samples * rate_period);
			resultFreq.set_site_pin_value(site, pin.MSR_BP_S, retFreq/2);
			resultMin.set_site_pin_value(site, pin.MSR_BP_S, minval);
			resultMax.set_site_pin_value(site, pin.MSR_BP_S, maxval);
			retOffset = (abs(maxval) - abs(minval))/2;
			resultOffset.set_site_pin_value(site, pin.MSR_BP_S, retOffset);

		}
	}

	smartDatalog(resultFreq, POWER_UNIT, 1, pin.MSR_AP_S);
	smartDatalog(resultMin, POWER_UNIT, 3, pin.MSR_AP_S);
	smartDatalog(resultMax, POWER_UNIT, 2, pin.MSR_AP_S);
	smartDatalog(resultOffset, POWER_UNIT, 4, pin.MSR_AP_S);
	//
	smartDatalog(resultFreq, POWER_UNIT, 12, pin.MSR_BP_S);
	smartDatalog(resultMin, POWER_UNIT, 14, pin.MSR_BP_S);
	smartDatalog(resultMax, POWER_UNIT, 13, pin.MSR_BP_S);
	smartDatalog(resultOffset, POWER_UNIT, 15, pin.MSR_BP_S);

	//UF.Timer.Delay(0.5);
	//msDouble data
	msDouble wf_data_D(pin_group.MSR_ABP_S,1024);
	hw.dig->read_waveform(pin_group.MSR_ABP_S, "wave_1P", 0.006, wf_data_D, wf_status);
	msWaveForm dig_wf_data_D(pin_group.MSR_ABP_S, 1024, RRECT, wf_name);
	double d_value = 0;
	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			int max_sample_count = wf_data_D.get_sample_count();
			for(int samples = 0; samples < max_sample_count; samples++)
			{
				d_value = 0;
				wf_data_D.get_site_pin_sample_value(site, pin.MSR_AP_S, samples, &d_value);
				dig_wf_data_D.set_site_pin_sample_value(site, pin.MSR_AP_S, samples, d_value);
				d_value = 0;
				wf_data_D.get_site_pin_sample_value(site, pin.MSR_BP_S, samples, &d_value);
				dig_wf_data_D.set_site_pin_sample_value(site, pin.MSR_BP_S, samples, d_value);
			}
		}
	}

	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			minval = 0;
			maxval = 0;
			minloc = 0;
			maxloc = 0;
			act_sample_freq = 0;
			dig_wf_data_D.min_max_meas(site, pin.MSR_AP_S, VALUE, &minval, &maxval, &minloc, &maxloc);
			dig_act_sample_freq.get_site_pin_sample_value(site,pin.MSR_AP_S,0,&act_sample_freq);
			rate_period = 1/act_sample_freq;
			get_samples = abs(maxloc - minloc);
			retFreq = 1/(get_samples * rate_period);
			resultFreq.set_site_pin_value(site,pin.MSR_AP_S,retFreq/2);
			resultMin.set_site_pin_value(site,pin.MSR_AP_S,minval);
			resultMax.set_site_pin_value(site,pin.MSR_AP_S,maxval);
			retOffset = (abs(maxval) - abs(minval))/2;
			resultOffset.set_site_pin_value(site,pin.MSR_AP_S,retOffset);
			minval = 0;
			maxval = 0;
			minloc = 0;
			maxloc = 0;
			act_sample_freq = 0;
			dig_wf_data_D.min_max_meas(site, pin.MSR_BP_S, VALUE, &minval, &maxval, &minloc, &maxloc);
			dig_act_sample_freq.get_site_pin_sample_value(site,pin.MSR_BP_S,0,&act_sample_freq);
			rate_period = 1/act_sample_freq;
			get_samples = abs(maxloc - minloc);
			retFreq = 1/(get_samples * rate_period);
			resultFreq.set_site_pin_value(site,pin.MSR_BP_S,retFreq/2);
			resultMin.set_site_pin_value(site,pin.MSR_BP_S,minval);
			resultMax.set_site_pin_value(site,pin.MSR_BP_S,maxval);
			retOffset = (abs(maxval) - abs(minval))/2;
			resultOffset.set_site_pin_value(site,pin.MSR_BP_S,retOffset);

		}
	}
	smartDatalog(resultFreq, POWER_UNIT, 5, pin.MSR_AP_S);
	smartDatalog(resultMin, POWER_UNIT, 7, pin.MSR_AP_S);
	smartDatalog(resultMax, POWER_UNIT, 6, pin.MSR_AP_S);
	smartDatalog(resultOffset, POWER_UNIT, 8, pin.MSR_AP_S);
	//	
	smartDatalog(resultFreq, POWER_UNIT, 16, pin.MSR_BP_S);
	smartDatalog(resultMin, POWER_UNIT, 18, pin.MSR_BP_S);
	smartDatalog(resultMax, POWER_UNIT, 17, pin.MSR_BP_S);
	smartDatalog(resultOffset, POWER_UNIT, 19, pin.MSR_BP_S);
	//UIntdata
	msUInt wf_data_UInt(pin_group.MSR_ABP_S,1024);
	hw.dig->read_waveform(pin_group.MSR_ABP_S,"wave_1P",0.006,wf_data_UInt,wf_status);
	UINT32 uint_value = 0;
	UINT32 i_maxval =0;
	UINT32 i_minval =0;

	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{

			wf_data_UInt.get_avg(site,pin.MSR_AP_S,&retOffset);
			wf_data_UInt.get_max(site,pin.MSR_AP_S,&i_maxval);
			wf_data_UInt.get_min(site,pin.MSR_AP_S,&i_minval);

			resultMin.set_site_pin_value(site,pin.MSR_AP_S,i_minval);
			resultMax.set_site_pin_value(site,pin.MSR_AP_S,i_maxval);
			resultOffset.set_site_pin_value(site,pin.MSR_AP_S,retOffset);

			wf_data_UInt.get_avg(site,pin.MSR_BP_S,&retOffset);
			wf_data_UInt.get_max(site,pin.MSR_BP_S,&i_maxval);
			wf_data_UInt.get_min(site,pin.MSR_BP_S,&i_minval);

			resultMin.set_site_pin_value(site,pin.MSR_BP_S,i_minval);
			resultMax.set_site_pin_value(site,pin.MSR_BP_S,i_maxval);
			resultOffset.set_site_pin_value(site,pin.MSR_BP_S,retOffset);

		}
	}

	smartDatalog(resultMin, POWER_UNIT, 10, pin.MSR_AP_S);
	smartDatalog(resultMax, POWER_UNIT, 9, pin.MSR_AP_S);
	smartDatalog(resultOffset, POWER_UNIT, 11, pin.MSR_AP_S);
	//
	smartDatalog(resultMin, POWER_UNIT, 21, pin.MSR_BP_S);
	smartDatalog(resultMax, POWER_UNIT, 20, pin.MSR_BP_S);
	smartDatalog(resultOffset, POWER_UNIT, 22, pin.MSR_BP_S);

	hw.awg->stop_awg();
	hw.awg->disconnect_awg(pin.SRC_AP);
	hw.dig->disconnect(pin_group.MSR_AP);
}
