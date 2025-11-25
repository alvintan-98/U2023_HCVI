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
////1. Load waveforms "sin0",
////2. Declare RRECT waveform wf,
////3. Read waveform wf,
////4. Ensure that it the same as the loaded "sin0" waveform

	int ACS_OUT_PIN = pin.ACS_OUT;
	hw.awg->release_all_waveforms(ACS_OUT_PIN);
	hw.vi->disable_alarm_checking();

//////////////////////////////////////////////////////////////////////
//1.
	 
	char path[MAX_PATH] = {0}, full_path[MAX_PATH] = {0};
	UF.FlowManagement.GetProjectDirectoryLocation(path, sizeof(path));
	sprintf(full_path, "%s\\Data_Files\\%s.awav", path, "sin0");
	msWaveForm ms_wf(ACS_OUT_PIN, 1024, RRECT, "sin0");
	bool loaded_ok = true;
	int site_count = 0;
	bool is_ok = TRUE; 
	UF.Site.GetSiteCount(site_count);
	for (int site = 1; site <= site_count; site++)
	{
		if (UF.Site.IsSiteActive(site))
		{
			if (!ms_wf.LoadFromFile(site, ACS_OUT_PIN,  full_path))
				{
					UF.Common.ErrorMessage("Cannot load a waveform to HW.");
					return;
				}
		}
	}
	if (!hw.awg->load_waveform(ACS_OUT_PIN, ms_wf))
	{
		UF.Common.ErrorMessage("Cannot load a waveform to HW.");
		return;
	}
	
//2.
	msWaveForm ms_wf_read(ACS_OUT_PIN, 1024, RRECT,"sin0");
//3.
	hw.awg->read_waveform(ACS_OUT_PIN,ms_wf_read);

//4. compare 2 msWaveforms

	double delta_wf = 0.0003;
	////if(eq(ms_wf_read,  ms_wf, delta_wf))
	////	is_ok= true;
	////else
	////	is_ok= false;
	//smart_datalog_bool(is_ok, 1, ACS_OUT_PIN);
	waveform* wf1;
	waveform* wf2;
	UF.Site.GetSiteCount(site_count);
	is_ok = TRUE;
	for (int site = 1; site <= site_count; site++)
	{
		if (UF.Site.IsSiteActive(site))
		{
			is_ok = TRUE;
			ms_wf_read.get_site_pin_value(site,ACS_OUT_PIN,&wf2);
			ms_wf.get_site_pin_value(site,ACS_OUT_PIN,&wf1);
			if (wf1->w_asize != wf2->w_asize)
				is_ok= FALSE;
			for(int i =0; i< wf1->w_asize;i++)
			{
				double v1 = ((double*)wf1->w_aptr)[i];
				double v2 = ((double*)wf2->w_aptr)[i];

				if(!is_double_equal(v1,v2,delta_wf))
					is_ok= FALSE;
			}
			simpleDatalog((unsigned short)is_ok,POWER_UNIT,1,site);
		}
	

	}
	//check sync data
	msWaveForm ms_wf_sync(pin_group.ASC_SYNC, 1024, RRECT,"sin0");
	hw.awg->clear_waveform_mem();
	WORD data[10] = { 0x0000,0x0002,0x0004,0x0006,0x0008,0x000a,0x000c,0x000e,0,0};
	hw.ACS->write_pattern_data(alias.ACS_5,0,10,data);
	hw.ACS->write_pattern_data(alias.ACS_15,0,10,data);
	hw.awg->read_waveform(pin_group.ASC_SYNC,ms_wf_sync);
	is_ok = TRUE;
	
	unsigned short sync_mask =0;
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
			simpleDatalog((unsigned short)is_ok,POWER_UNIT,2,site);//SYNC1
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
			simpleDatalog((unsigned short)is_ok,POWER_UNIT,3,site);//SYNC2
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
			simpleDatalog((unsigned short)is_ok,POWER_UNIT,4,site);//SYNC3
		}
	

	}
}
