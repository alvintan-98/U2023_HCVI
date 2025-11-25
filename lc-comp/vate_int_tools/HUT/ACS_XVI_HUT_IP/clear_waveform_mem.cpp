//==============================================================================
// clear_waveform_mem.cpp (User function)
//
//	void clear_waveform_mem_user_init(test_function& func)
//	void clear_waveform_mem(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "clear_waveform_mem.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void clear_waveform_mem_user_init(test_function& func)
{
	clear_waveform_mem_params *ours;
	ours = (clear_waveform_mem_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void clear_waveform_mem(test_function& func)
{
	// The two lines below must be the first two in the function.
	clear_waveform_mem_params *ours;
	ours = (clear_waveform_mem_params *)func.params;

	int ACS_OUT_PIN = pin.ACS_OUT;
	msDouble awg_desired_sf(ACS_OUT_PIN), awg_actual_sf(ACS_OUT_PIN);
	hw.awg->release_all_waveforms(ACS_OUT_PIN);
	hw.vi->disable_alarm_checking();

//////////////////////////////////////////////////////////////////////
	
	if (!create_wf_manually_and_load(ACS_OUT_PIN,"pulse"))//create and load pulse waveform
	{
		UF.Common.ErrorMessage("Cannot load a waveform to HW.");
		return;
	}
	WORD data;
	double range =1.0;
	hw.awg->set_output(ACS_OUT_PIN,range,0);

	hw.ACS->read_waveform_data(alias.ACS_5,1000,data);
	double	data_v = ((double)data -(double)0x7FF)/2047.5;
		simpleDatalog(data_v,POWER_UNIT,1,1);
	hw.ACS->read_waveform_data(alias.ACS_15,1000,data);
	data_v = ((double)data -(double)0x7FF)/2047.5;
		simpleDatalog(data_v,POWER_UNIT,1,2);
	hw.awg->clear_waveform_mem(ACS_OUT_PIN);
	hw.ACS->read_waveform_data(alias.ACS_5,1000,data);
	data_v = ((double)data -(double)0x7FF)/2047.5;
		simpleDatalog(data_v,POWER_UNIT,2,1);
	hw.ACS->read_waveform_data(alias.ACS_15,1000,data);
	data_v = ((double)data -(double)0x7FF)/2047.5;
		simpleDatalog(data_v,POWER_UNIT,2,2);
////////////////////////////////////////////////////////////////////
	hw.awg->release_all_waveforms(ACS_OUT_PIN);
	if (!create_wf_manually_and_load(ACS_OUT_PIN,"pulse"))//create and load pulse waveform
	{
		UF.Common.ErrorMessage("Cannot load a waveform to HW.");
		return;
	}
	hw.awg->set_output(ACS_OUT_PIN,1,0);
	hw.ACS->read_waveform_data(alias.ACS_5,1000,data);
	data_v = ((double)data -(double)0x7FF)/2047.5;
		simpleDatalog(data_v,POWER_UNIT,3,1);
	hw.ACS->read_waveform_data(alias.ACS_15,1000,data);
	data_v = ((double)data -(double)0x7FF)/2047.5;
		simpleDatalog(data_v,POWER_UNIT,3,2);
	//
	hw.awg->clear_waveform_mem();
	hw.ACS->read_waveform_data(alias.ACS_5,1000,data);
	data_v = ((double)data -(double)0x7FF)/2047.5;
		simpleDatalog(data_v,POWER_UNIT,4,1);
	hw.ACS->read_waveform_data(alias.ACS_15,1000,data);
	data_v = ((double)data -(double)0x7FF)/2047.5;
		simpleDatalog(data_v,POWER_UNIT,4,2);
	//check SUNC bits
	waveform* wf2;
	msWaveForm ms_wf_sync(pin_group.ASC_SYNC, 1024, RRECT,"sin0");
	hw.awg->clear_waveform_mem();
	WORD dataS[10] = { 0x0000,0x0002,0x0004,0x0006,0x0008,0x000a,0x000c,0x000e,0,0};
	hw.ACS->write_pattern_data(alias.ACS_5,0,10,dataS);
	hw.ACS->write_pattern_data(alias.ACS_15,0,10,dataS);
	hw.awg->read_waveform(pin_group.ASC_SYNC,ms_wf_sync);
	BOOL is_ok = TRUE;
	unsigned short sync_mask =0;
	int site_count = 0;
	double delta_wf = 0.0003;
	UF.Site.GetSiteCount(site_count);
	for (int site = 1; site <= site_count; site++)
	{
		if (UF.Site.IsSiteActive(site))
		{
			is_ok = TRUE;
			ms_wf_sync.get_site_pin_value(site,pin.ACS_SYNC1,&wf2);
			sync_mask = 0x1;
			for(int i =0; i< 8;i++)
			{
				double v = ((double*)wf2->w_aptr)[i];
				double s = i & sync_mask;
				if(!is_double_equal(v,s,delta_wf))
					is_ok= FALSE;
			}
			for(int i =8; i< 10;i++)
			{
				double v = ((double*)wf2->w_aptr)[i];
				
				if(!is_double_equal(v,0,delta_wf))
					is_ok= FALSE;
			}
			simpleDatalog((unsigned short)is_ok,POWER_UNIT,5,site);//SYNC1
		}
	

	}
	//hw.awg->read_waveform(pin.ACS_SYNC2,ms_wf_sync);
	is_ok = TRUE;
	for (int site = 1; site <= site_count; site++)
	{
		if (UF.Site.IsSiteActive(site))
		{
			sync_mask = 0x2;
			is_ok = TRUE;
			ms_wf_sync.get_site_pin_value(site,pin.ACS_SYNC2,&wf2);
			for(int i =0; i< 8;i++)
			{
				double s =0;
				double v = ((double*)wf2->w_aptr)[i];
				if(i & sync_mask)
					s =1.0;
				else
					s = 0;
				if(!is_double_equal(v,s,delta_wf))
					is_ok= FALSE;
			}
			for(int i =8; i< 10;i++)
			{
				double v = ((double*)wf2->w_aptr)[i];
				if(!is_double_equal(v,0,delta_wf))
					is_ok= FALSE;
			}
			simpleDatalog((unsigned short)is_ok,POWER_UNIT,6,site);//SYNC2
		}
	

	}
	//hw.awg->read_waveform(pin_group.ASC_SYNC,ms_wf_sync);
		is_ok = TRUE;
	for (int site = 1; site <= site_count; site++)
	{
		if (UF.Site.IsSiteActive(site))
		{	
			double s =0;
			is_ok = TRUE;
			sync_mask = 0x4;
			ms_wf_sync.get_site_pin_value(site,pin.ACS_SYNC3,&wf2);
			for(int i =0; i< 8;i++)
			{
				double v = ((double*)wf2->w_aptr)[i];
				if(i & sync_mask)
					s =1.0;
				else
					s = 0;
				if(!is_double_equal(v,s,delta_wf))
					is_ok= FALSE;
			}
			for(int i =8; i< 10;i++)
			{
				double v = ((double*)wf2->w_aptr)[i];
				if(!is_double_equal(v,0,delta_wf))
					is_ok= FALSE;
			}
			simpleDatalog((unsigned short)is_ok,POWER_UNIT,7,site);//SYNC3
		}
	

	}
	hw.awg->clear_waveform_mem();
	//check after clear memory
	hw.awg->read_waveform(pin_group.ASC_SYNC,ms_wf_sync);
	is_ok = TRUE;
	for (int site = 1; site <= site_count; site++)
	{
		if (UF.Site.IsSiteActive(site))
		{
			is_ok = TRUE;
			ms_wf_sync.get_site_pin_value(site,pin.ACS_SYNC1,&wf2);
			for(int i =0; i< 10;i++)
			{
				double v = ((double*)wf2->w_aptr)[i];
				
				if(!is_double_equal(v,0,delta_wf))
					is_ok= FALSE;
			}
			simpleDatalog((unsigned short)is_ok,POWER_UNIT,8,site);//SYNC1
		}
	

	}
	//hw.awg->read_waveform(pin.ACS_SYNC2,ms_wf_sync);
	is_ok = TRUE;
	for (int site = 1; site <= site_count; site++)
	{
		if (UF.Site.IsSiteActive(site))
		{
			is_ok = TRUE;
			ms_wf_sync.get_site_pin_value(site,pin.ACS_SYNC2,&wf2);
			for(int i =0; i< 10;i++)
			{
				double v = ((double*)wf2->w_aptr)[i];
				if(!is_double_equal(v,0,delta_wf))
					is_ok= FALSE;
			}
			simpleDatalog((unsigned short)is_ok,POWER_UNIT,9,site);//SYNC2
		}
	

	}
	//hw.awg->read_waveform(pin_group.ASC_SYNC,ms_wf_sync);
		is_ok = TRUE;
	for (int site = 1; site <= site_count; site++)
	{
		if (UF.Site.IsSiteActive(site))
		{	
			double s =0;
			is_ok = TRUE;
			ms_wf_sync.get_site_pin_value(site,pin.ACS_SYNC3,&wf2);
			for(int i =0; i< 10;i++)
			{
				double v = ((double*)wf2->w_aptr)[i];
				if(!is_double_equal(v,0,delta_wf))
					is_ok= FALSE;
			}
			simpleDatalog((unsigned short)is_ok,POWER_UNIT,10,site);//SYNC3
		}
	

	}

}
