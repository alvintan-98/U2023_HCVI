//==============================================================================
// set_filter_lpf.cpp (User function)
//
//	void set_filter_lpf_user_init(test_function& func)
//	void set_filter_lpf(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "set_filter_lpf.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void set_filter_lpf_user_init(test_function& func)
{
	set_filter_lpf_params *ours;
	ours = (set_filter_lpf_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void set_filter_lpf(test_function& func)
{
	// The two lines below must be the first two in the function.
	set_filter_lpf_params *ours;
	ours = (set_filter_lpf_params *)func.params;
#define dig_buffer_size 1024
	hw.vi->disable_alarm_checking();
	hw.dig->release_all_waveforms(pin_group.ForceHi);
//	BOOL success;
	msDouble result(pin.FH_1);
	msUShort wave_status(pin_group.ForceHi);
	msDouble dig_sample_rate(pin_group.ForceHi);
	msUInt not_captured(pin_group.ForceHi);
	msDouble dig_act_sample_freq(pin_group.ForceHi);
	result.set_value(1);
	dig_sample_rate.set_value(200000);
	int maxSites;
	UF.Site.GetSiteCount(maxSites);
	
	hw.dig->connect(pin.FH_1);
	fill_filter_buffer(1024);
	UF.Timer.Delay(1e-3);
	//configure DIG instrument
	hw.dig->define_waveform(pin.FH_1, "wave_1P", dig_buffer_size);
	hw.dig->define_waveform(pin.FH_1, "wave_2P", dig_buffer_size);
	hw.dig->select_waveform(pin.FH_1, "wave_1P");
	DIG_CLOCK_SRC_HANDLE_t DIG_CLOCK_HANDLE_INT1;
	hw.dig->config_clock_source_internal(DIG_CLOCK_HANDLE_INT1); 
	hw.dig->set_ref_clock(pin.FH_1, "wave_1P", DIG_CLOCK_HANDLE_INT1);
	hw.dig->set_ref_clock(pin.FH_1, "wave_2P", DIG_CLOCK_HANDLE_INT1);

	hw.dig->set_sample_rate(pin.FH_1,"wave_1P",dig_sample_rate,dig_act_sample_freq);
	hw.dig->set_sample_rate(pin.FH_1,"wave_2P",dig_sample_rate,dig_act_sample_freq);
	hw.dig->set_sample_count(pin_group.ForceHi,"wave_1P",dig_buffer_size);
	hw.dig->set_sample_count(pin_group.ForceHi,"wave_2P",dig_buffer_size);

	DIG_TRIGGER_HANDLE_t TRG_HANDLE;
	hw.dig->config_trigger_source_software(false, 0, 0, TRG_HANDLE);
	hw.dig->set_range(pin.FH_1,"wave_1P",5.0);
	hw.dig->set_range(pin.FH_1,"wave_2P",5.0);

	int max_count = 10;
	int dig_sample_count = 100;
	msDouble amp_none(pin.FH_1);
	msDouble amp_filter(pin.FH_1);
	msDouble frequency(pin.FH_1);
	double d_amp_none =0;
	double d_amp_filter =0;
	amp_none = 0;
	amp_filter = 0;
	double retFreq= 0;
	double freqN =0;
	double freqF =0;
	msUShort wf_status(pin.FH_1);
	msDouble wf_data_D(pin.FH_1,dig_sample_count);
	msWaveForm dig_wf_data_D(pin.FH_1,dig_sample_count,RRECT,"ms_dig_wf");

	double minval = 0;
	double maxval = 0;
	int minloc = 0;
	int maxloc = 0;
	
	//////////////////////////////////////////////////////////////////
	//set filter defined by double value
	//////////////////////////////////////////////////////////////////
	//at first check the set_filter_lpf() for  current waveform
	//////////////////////////////////////////////////////////////////
	// we will start AWG and digitizing 10 time to collect data
			//select and run waveform

	msBool is_ready(pin.FH_1);
	is_ready = TRUE;
	if( hw.vi->is_instrument_ready(pin.FH_1,5.0,is_ready)==FALSE)
	{
		UF.Common.ErrorMessage("Out of energy");
		return;
	}
	for (int i = 0; i<max_count; i++)
	{
		if (i<max_count/2)
			hw.dig->set_filter_lpf(pin_group.ForceHi,500e3);//,"wave_1P" - turn off filter
		else
			hw.dig->set_filter_lpf(pin_group.ForceHi,3e3);//,"wave_1P" turn on filter
		UF.Timer.Delay(0.2);

		hw.dig->capture(pin.FH_1, "wave_1P", TRG_HANDLE);
		generate_sine(dig_buffer_size);

		minval = 0;
		maxval = 0;
		minloc = 0;
		maxloc = 0;
		//act_sample_freq = 0;

		//msDOUBLE
		hw.dig->read_waveform(pin.FH_1,"wave_1P",200e-6,wf_data_D,wf_status);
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

		for(int site = 1; site <= maxSites; site++)
		{

			if(UF.Site.IsSiteActive(site))
			{
				
				dig_wf_data_D.min_max_meas(site, pin.FH_1, VALUE, &minval, &maxval, &minloc, &maxloc);
				if(i<max_count/2)
				{
					amp_none.get_site_pin_sample_value(site,pin.FH_1,0,&d_amp_none);
					d_amp_none = d_amp_none + abs(maxval)+abs(minval);
					amp_none.set_site_value(site,d_amp_none);

				}
				else
				{
					amp_filter.get_site_pin_sample_value(site,pin.FH_1,0,&d_amp_filter);
					d_amp_filter = d_amp_filter + abs(maxval)+abs(minval);
					amp_filter.set_site_value(site,d_amp_filter);

				}
			}
			
		}
	}

	result.set_value(0);

	
	for(int site = 1; site <= maxSites; site++)
		{
			if(UF.Site.IsSiteActive(site))
			{
				amp_none.get_site_pin_sample_value(site,pin.FH_1,0,&d_amp_none);
				amp_filter.get_site_pin_sample_value(site,pin.FH_1,0,&d_amp_filter);
				if(d_amp_none > d_amp_filter)
					result.set_site_value(site,1);
					else
				result.set_site_value(site,0);
				//printf("DOUBLE d_amp_none = %f\t d_amp_filter = %f\n",d_amp_none,d_amp_filter);

			}
		}

	smartDatalog(result, POWER_UNIT,1,pin.FH_1);
///////////////////////////////////////////////////////////////////////
//Now we are going test set_filter_lpf() with waveform name
///////////////////////////////////////////////////////////////////////
	hw.dig->set_filter_lpf(pin_group.ForceHi,"wave_1P",500e3);// - turn off filter
	hw.dig->set_filter_lpf(pin_group.ForceHi,"wave_2P",3e3); //turn on filter
	d_amp_none =0;
	d_amp_filter = 0;
	amp_none = 0;
	amp_filter = 0;
	//msBool is_ready(pin.FH_1);
	is_ready = TRUE;
	if( hw.vi->is_instrument_ready(pin.FH_1,5.0,is_ready)==FALSE)
	{
		UF.Common.ErrorMessage("Out of energy");
		return;
	}
	for (int i = 0; i<max_count; i++)
	{
		//UF.Timer.Delay(0.1);
		if (i<max_count/2)
			hw.dig->select_waveform(pin.FH_1, "wave_1P");
		else
			hw.dig->select_waveform(pin.FH_1, "wave_2P");
		UF.Timer.Delay(0.2);

		hw.dig->capture(pin.FH_1, TRG_HANDLE);
		generate_sine(dig_buffer_size);

		minval = 0;
		maxval = 0;
		minloc = 0;
		maxloc = 0;
		//msDOUBLE
		if (i<max_count/2)
			hw.dig->read_waveform(pin.FH_1,"wave_1P",200e-6,wf_data_D,wf_status);
		else
			hw.dig->read_waveform(pin.FH_1,"wave_2P",200e-6,wf_data_D,wf_status);
		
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

		for(int site = 1; site <= maxSites; site++)
		{

			if(UF.Site.IsSiteActive(site))
			{
				
				dig_wf_data_D.min_max_meas(site, pin.FH_1, VALUE, &minval, &maxval, &minloc, &maxloc);
				if(i<max_count/2)
				{
					amp_none.get_site_pin_sample_value(site,pin.FH_1,0,&d_amp_none);
					d_amp_none = d_amp_none + abs(maxval)+abs(minval);
					amp_none.set_site_value(site,d_amp_none);

				}
				else
				{
					amp_filter.get_site_pin_sample_value(site,pin.FH_1,0,&d_amp_filter);
					d_amp_filter = d_amp_filter + abs(maxval)+abs(minval);
					amp_filter.set_site_value(site,d_amp_filter);

				}
			}

			
		}
	}

	
	for(int site = 1; site <= maxSites; site++)
		{
			if(UF.Site.IsSiteActive(site))
			{
				amp_none.get_site_pin_sample_value(site,pin.FH_1,0,&d_amp_none);
				amp_filter.get_site_pin_sample_value(site,pin.FH_1,0,&d_amp_filter);
				if(d_amp_none > d_amp_filter)
					result.set_site_value(site,1);
					
				else
					result.set_site_value(site,0);
					
				//printf("DOUBLE WF d_amp_none = %f\t d_amp_filter = %f\n",d_amp_none,d_amp_filter);

			}
		}

	smartDatalog(result, POWER_UNIT,2,pin.FH_1);

	//////////////////////////////////////////////////////////////////
	//set filter defined by mSdouble value
	//////////////////////////////////////////////////////////////////
	//at first check the set_filter_lpf() for  current waveform
	//////////////////////////////////////////////////////////////////
	// we will start AWG and digitizing awg_loop_count time to collect data
	hw.dig->select_waveform(pin.FH_1, "wave_1P");

	msDouble FcoON(pin_group.ForceHi);
	FcoON.set_value(3e3);
	msDouble FcoOFF(pin_group.ForceHi);
	FcoOFF.set_value(500e3);
	d_amp_none =0;
	d_amp_filter = 0;
	amp_none = 0;
	amp_filter = 0;
	//	msBool is_ready(pin.FH_1);
	is_ready = TRUE;
	if( hw.vi->is_instrument_ready(pin.FH_1,5.0,is_ready)==FALSE)
	{
		UF.Common.ErrorMessage("Out of energy");
		return;
	}
	for (int i = 0; i<max_count; i++)
	{
		//UF.Timer.Delay(0.1);
		if (i<max_count/2)
			hw.dig->set_filter_lpf(pin_group.ForceHi,FcoOFF);//,"wave_1P" - turn off filter
		else
			hw.dig->set_filter_lpf(pin_group.ForceHi,FcoON);//,"wave_1P" turn on filter
		UF.Timer.Delay(0.2);
		hw.dig->capture(pin.FH_1, "wave_1P", TRG_HANDLE);
		generate_sine(dig_buffer_size);

		minval = 0;
		maxval = 0;
		minloc = 0;
		maxloc = 0;
		
		wf_data_D.set_value(0);
		//msDOUBLE
		hw.dig->read_waveform(pin.FH_1,"wave_1P",200e-6,wf_data_D,wf_status);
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

		for(int site = 1; site <= maxSites; site++)
		{

			if(UF.Site.IsSiteActive(site))
			{
				
				dig_wf_data_D.min_max_meas(site, pin.FH_1, VALUE, &minval, &maxval, &minloc, &maxloc);

				if(i<max_count/2)
				{
					amp_none.get_site_pin_sample_value(site,pin.FH_1,0,&d_amp_none);
					d_amp_none = d_amp_none + abs(maxval)+abs(minval);
					amp_none.set_site_value(site,d_amp_none);

				}
				else
				{
					amp_filter.get_site_pin_sample_value(site,pin.FH_1,0,&d_amp_filter);
					d_amp_filter = d_amp_filter + abs(maxval)+abs(minval);
					amp_filter.set_site_value(site,d_amp_filter);

				}
			}

			
		}
		
	}
	result.set_value(0);
	
	for(int site = 1; site <= maxSites; site++)
		{
			if(UF.Site.IsSiteActive(site))
			{
				amp_none.get_site_pin_sample_value(site,pin.FH_1,0,&d_amp_none);
				amp_filter.get_site_pin_sample_value(site,pin.FH_1,0,&d_amp_filter);
				if(d_amp_none > d_amp_filter) 
					result.set_site_value(site,1);
				else
					result.set_site_value(site,0);
					
				//printf("msDOUBLE Current d_amp_none = %f\t d_amp_filter = %f\n",d_amp_none,d_amp_filter);

			}
		}

	smartDatalog(result, POWER_UNIT,3,pin.FH_1);
///////////////////////////////////////////////////////////////////////
//Now we are going test set_filter_lpf() with waveform name
///////////////////////////////////////////////////////////////////////
	hw.dig->set_filter_lpf(pin_group.ForceHi,"wave_1P",FcoOFF);// - turn off filter
	hw.dig->set_filter_lpf(pin_group.ForceHi,"wave_2P",FcoON); //turn on filter
	amp_none = 0;
	amp_filter = 0;
	d_amp_none =0;
	d_amp_filter =0;
	//	msBool is_ready(pin.FH_1);
	is_ready = TRUE;
	if( hw.vi->is_instrument_ready(pin.FH_1,5.0,is_ready)==FALSE)
	{
		UF.Common.ErrorMessage("Out of energy");
		return;
	}
	for (int i = 0; i<max_count; i++)
	{
		//UF.Timer.Delay(0.1);
		if (i<max_count/2)
			hw.dig->select_waveform(pin.FH_1, "wave_1P");
		else
			hw.dig->select_waveform(pin.FH_1, "wave_2P");
		UF.Timer.Delay(0.2);

		hw.dig->capture(pin.FH_1, TRG_HANDLE);
		generate_sine(dig_buffer_size);

		minval = 0;
		maxval = 0;
		minloc = 0;
		maxloc = 0;
		//act_sample_freq = 0;

		//msDOUBLE
		if (i<max_count/2)
			hw.dig->read_waveform(pin.FH_1,"wave_1P",200e-6,wf_data_D,wf_status);
		else
			hw.dig->read_waveform(pin.FH_1,"wave_2P",200e-6,wf_data_D,wf_status);
		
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

		for(int site = 1; site <= maxSites; site++)
		{

			if(UF.Site.IsSiteActive(site))
			{
				
				dig_wf_data_D.min_max_meas(site, pin.FH_1, VALUE, &minval, &maxval, &minloc, &maxloc);
				if(i<max_count/2)
				{
					amp_none.get_site_pin_sample_value(site,pin.FH_1,0,&d_amp_none);
					d_amp_none = d_amp_none + abs(maxval)+abs(minval);
					amp_none.set_site_value(site,d_amp_none);

				}
				else
				{
					amp_filter.get_site_pin_sample_value(site,pin.FH_1,0,&d_amp_filter);
					d_amp_filter = d_amp_filter + abs(maxval)+abs(minval);
					amp_filter.set_site_value(site,d_amp_filter);

				}
			}

			
		}

	}

	result.set_value(0);

	
	for(int site = 1; site <= maxSites; site++)
		{
			if(UF.Site.IsSiteActive(site))
			{
				amp_none.get_site_pin_sample_value(site,pin.FH_1,0,&d_amp_none);
				amp_filter.get_site_pin_sample_value(site,pin.FH_1,0,&d_amp_filter);
				if(d_amp_none > d_amp_filter)
					result.set_site_value(site,1);
				else
					result.set_site_value(site,0);
				//printf("msDOUBLE WF d_amp_none = %f\t d_amp_filter = %f\n",d_amp_none,d_amp_filter);
			}
		}

	smartDatalog(result, POWER_UNIT,4,pin.FH_1);
	///////////////////////////
	//check ANTIALIAS
	error_ret = FALSE;
	suppress = TRUE;

	hw.dig->set_filter_lpf(pin_group.ForceHi,"wave_2P",FcoON,DIG_LPF_ANTIALIAS); 
	
	if(!error_ret)
		result = 0;
	else
		result = 1;
	smartDatalog(result, POWER_UNIT,5,pin.FH_1);
	suppress = FALSE;
//	hw.dig->disconnect(pin_group.ForceHi);
}
