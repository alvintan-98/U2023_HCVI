//==============================================================================
// query_waveform.cpp (User function)
//
//	void query_waveform_user_init(test_function& func)
//	void query_waveform(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "query_waveform.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void query_waveform_user_init(test_function& func)
{
	query_waveform_params *ours;
	ours = (query_waveform_params *)func.params;

	// !!!! User initialization code below this comment (do not remove comment)

	// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void query_waveform(test_function& func)
{
	// The two lines below must be the first two in the function.
	query_waveform_params *ours;
	ours = (query_waveform_params *)func.params;
hw.vi->disable_alarm_checking();
	BOOL success;
	double rate;
	msUShort status(pin_group.MSR_AP) ;
	msDouble result(pin.DummyPin);
	msDouble sample_rate(pin_group.MSR_AP);
	msDouble act_sample_freq(pin_group.MSR_AP);
	msUShort wave_status(pin_group.MSR_AP);
	msUInt not_captured(pin_group.MSR_AP);
	result.set_value(1);
	DIG_TRIGGER_HANDLE_t TRG_HANDLE;

	hw.dig->config_trigger_source_software(false, 0, 0, TRG_HANDLE);

	int maxSites;
	UF.Site.GetSiteCount(maxSites);
	sample_rate.set_value(7000);
	hw.dig->release_all_waveforms(pin_group.MSR_AP);	
	hw.dig->define_waveform(pin_group.MSR_AP, "wave_1P", 1024);
	hw.dig->select_waveform(pin_group.MSR_AP, "wave_1P");
	DIG_CLOCK_SRC_HANDLE_t DIG_CLOCK_HANDLE_INT1;
	hw.dig->config_clock_source_internal(DIG_CLOCK_HANDLE_INT1); 
	hw.dig->set_ref_clock(pin_group.MSR_AP, "wave_1P", DIG_CLOCK_HANDLE_INT1);
	hw.dig->set_sample_rate(pin_group.MSR_AP,sample_rate,act_sample_freq);
	hw.dig->set_sample_count(pin_group.MSR_AP,1024);
	hw.dig->query_waveform(pin_group.MSR_AP, "wave_1P", wave_status, &not_captured);
	unsigned short stat = 0;
	unsigned int n_captured =0;
	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			
			wave_status.get_site_pin_sample_value(site,pin.MSR_AP_S,0,&stat);
			if(stat != DIG_WF_WAITING_FOR_ARM) 
				result.set_site_value(site,0);
			printf ("selected site %d ,status %d\n",site,stat);
		}
	}
	suppress = TRUE;
	hw.dig->capture(pin_group.MSR_AP, "wave_1P", TRG_HANDLE); 
	//UF.Timer.Delay(0.20);
	hw.dig->query_waveform(pin_group.MSR_AP, "wave_1P", wave_status, &not_captured);
	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			stat = 0;
			n_captured =0;
			wave_status.get_site_pin_sample_value(site,pin.MSR_AP_S,0,&stat);
			not_captured.get_site_pin_sample_value(site,pin.MSR_AP_S,0,&n_captured);
			if(stat != DIG_WF_CAPTURING) 
				result.set_site_value(site,0);
			printf ("after capture start site %d ,status %d, not_captured %d\n",site,stat,n_captured);
		}
	}
	//if ( EQUAL != Compare(wave_status, DIG_WF_CAPTURING))
	//{
	//	result.set_value(0);
	//	printf("\nStatus is not DIG_CAPTURING\n");
	//}


	hw.dig->get_sample_rate(pin_group.MSR_AP, sample_rate);
	sample_rate.get_site_pin_sample_value(1, pin.MSR_AP_S, 0, &rate);

	//rate = 0;
	for(int site = 1; site <= maxSites; site++)
	{
		double t_rate = 0;
		if(UF.Site.IsSiteActive(site))
		{
			act_sample_freq.get_max(site,pin.MSR_AP_S,&t_rate);
			if(rate < t_rate)
				rate = t_rate;
		}
	}

	if(rate != 0)
		UF.Timer.Delay(1/rate * 1024);
	//hw.dig->stop(pin_group.MSR_AP);
	hw.dig->query_waveform(pin_group.MSR_AP, "wave_1P", wave_status, &not_captured);
	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			stat = 0;
			wave_status.get_site_pin_sample_value(site,pin.MSR_AP_S,0,&stat);
			not_captured.get_site_pin_sample_value(site,pin.MSR_AP_S,0,&n_captured);
			if(stat != DIG_WF_IDLE) //capture should be finished
				result.set_site_value(site,0);
			printf ("after delay %f site %d ,status %d, not_captured %d\n",1/rate * 1024,site,stat,n_captured);
		}
	}
	//if (EQUAL != Compare(wave_status, DIG_WF_ABORTED))
	//{
	//	result.set_value(0);
	//	printf("\nStatus is not DIG_WF_ABORTED\n");
	//}
	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			unsigned int n_captured = 0;
			not_captured.get_site_pin_sample_value(site,pin.MSR_AP_S,0,&n_captured);
			if(n_captured != 0) //capture should be finished
				result.set_site_value(site,0);
			printf ("after capture not_captured %d site %d ,status %d\n",n_captured,site,stat);
		}
	}
	////if(EQUAL != Compare(not_captured, 0))
	////{
	////	result.set_value(0);
	////	printf("\nNumber of not captured is not 0\n");
	////}
	//release waveform
	hw.dig->release_waveform(pin_group.MSR_AP,"wave_1P");
	status = 0;
	hw.dig->query_waveform(pin_group.MSR_AP,"wave_1P",status);
	if ( EQUAL != Compare(status,DIG_WF_DEFINED))
		result.set_value(0);
	printf ("after release site %d ,status %d\n",site,stat);
	//NULL pointer of the waveform
	suppress = TRUE;
	hw.dig->select_waveform(pin_group.MSR_AP, "wave_1P");
	success = hw.dig->query_waveform(pin_group.MSR_AP,NULL,status);
	if(!success)
		result.set_value(0);
	printf ("after select site %d ,status %d\n",site,stat);
	suppress = FALSE;
	smartDatalog(result, POWER_UNIT, 1, pin.DummyPin);
	hw.QFVI->initialize(alias.QFVI);
}
