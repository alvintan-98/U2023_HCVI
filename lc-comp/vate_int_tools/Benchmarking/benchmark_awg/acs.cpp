//==============================================================================
// acs.cpp (User function)
//
//	void acs_user_init(test_function& func)
//	void acs(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "acs.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************


#define NUMBER_OF_TESTS 100


void acs_user_init(test_function& func)
{
	acs_params *ours;
	ours = (acs_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************


/*
// ------------------ SEQUENCE of tests --------------------
// connect_awg() when the relay was in disconnect state
// connect_awg() when the relay was in connect state
// disconnect_awg() when the relay was in connect state
// disconnect_awg() when the relay was in connect state
// set_output() with msvar amplitude_vpp change
// set_output() with msvar offset change
// get_sample_rate()
// set_sample_rate()
// load_waveform() with waveform format
// load_waveform() msWaveForm format
// read_waveform()
// start_awg()
// stop_awg()
// clear_waveform_mem() with no parameter
// clear_waveform_mem() mapped to ACS_OUT
// clear_waveform_mem() mapped to SYNC
*/



void acs(test_function& func)
{
	// The two lines below must be the first two in the function.
	acs_params *ours;
	ours = (acs_params *)func.params;


	TimeMarker_t tm;
	int sites_count = 0;											// number of sites
	int active_sites_count = 0;
	bool site1_status, site2_status, site3_status, site4_status;
	site1_status = false,
	site2_status = false,
	site3_status = false,
	site4_status = false;

	char s[1024];
	char file_path[256];
	int num_of_runs = ours->num_of_runs;
	char func_name[4096];
	double time_acs[NUMBER_OF_TESTS];								// performance time of function

	UF.Site.GetSiteCount(sites_count);

	for(int i_site = 1; i_site <= sites_count; i_site++)
	{
		if(UF.Site.IsSiteActive(i_site))
			active_sites_count++;
	}

	site1_status = UF.Site.IsSiteActive(1);
	site2_status = UF.Site.IsSiteActive(2);
	site3_status = UF.Site.IsSiteActive(3);
	site4_status = UF.Site.IsSiteActive(4);


for(int i = 0; i < num_of_runs; i++)
{
	int TestNum = 0;
	memset(time_acs, 0, sizeof(unsigned short)*NUMBER_OF_TESTS);

	hw.ACS->initialize(alias.ACS_5);

	hw.awg->clear_waveform_mem();
	hw.awg->clear_waveform_mem(pin.acs_out);


// connect_awg()-------------------------------------
	// call connect_awg() when the relay was in disconnect state
	sprintf(func_name, "%s\t", "<connect_awg(), was in disconnect state>");

	hw.awg->disconnect_awg(pin.acs_out);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.awg->connect_awg(pin.acs_out);	// 
	time_acs[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// connect_awg()-------------------------------------
	// call connect_awg() when the relay was in connect state
	sprintf(func_name, "%s%s\t", func_name, "<connect_awg(), was in connect state>");

	hw.awg->connect_awg(pin.acs_out);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.awg->connect_awg(pin.acs_out);	// 
	time_acs[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// disconnect_awg()-------------------------------------
	// call disconnect_awg() when the relay was in connect state
	sprintf(func_name, "%s%s\t", func_name, "<disconnect_awg(), was in connect state>");

	hw.awg->connect_awg(pin.acs_out);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.awg->disconnect_awg(pin.acs_out);	// 
	time_acs[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// disconnect_awg()-------------------------------------
	// call disconnect_awg() when the relay was in connect state
	sprintf(func_name, "%s%s\t", func_name, "<disconnect_awg(), was in connect state>");

	hw.awg->disconnect_awg(pin.acs_out);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.awg->disconnect_awg(pin.acs_out);	// 
	time_acs[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// set_output()-------------------------------------
	// call set_output() with msvar amplitude_vpp change
	sprintf(func_name, "%s%s\t", func_name, "<set_output() with msvar amplitude_vpp change>");

	msDouble amplitude_vpp1_1(pin.acs_out);
	msDouble amplitude_vpp2_1(pin.acs_out);
	msDouble offset1_1(pin.acs_out);
	msDouble offset2_1(pin.acs_out);

	hw.ACS->initialize(alias.ACS_5);
	hw.ACS->initialize(alias.ACS_8);
	hw.ACS->initialize(alias.ACS_12);
	hw.ACS->initialize(alias.ACS_15);
	UF.Timer.Delay(0.001);

	hw.ACS->set_filter_off(alias.ACS_5);
	hw.ACS->set_filter_off(alias.ACS_8);
	hw.ACS->set_filter_off(alias.ACS_12);
	hw.ACS->set_filter_off(alias.ACS_15);
	UF.Timer.Delay(0.001);

	amplitude_vpp1_1.set_value(0);
	amplitude_vpp2_1.set_value(9.8);
	offset1_1.set_value(0);
	offset2_1.set_value(9.8);

	hw.awg->set_output(pin.acs_out, amplitude_vpp1_1, offset1_1);
	UF.Timer.Delay(0.001);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.awg->set_output(pin.acs_out, amplitude_vpp2_1, offset1_1);	// 
	time_acs[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
////-------------------------------------
	UF.Timer.Delay(0.0001);


// set_output()-------------------------------------
	// call set_output() with msvar offset change
	sprintf(func_name, "%s%s\t", func_name, "<set_output() with msvar offset change>");

	hw.ACS->initialize(alias.ACS_5);
	hw.ACS->initialize(alias.ACS_8);
	hw.ACS->initialize(alias.ACS_12);
	hw.ACS->initialize(alias.ACS_15);
	UF.Timer.Delay(0.001);

	hw.ACS->set_filter_off(alias.ACS_5);
	hw.ACS->set_filter_off(alias.ACS_8);
	hw.ACS->set_filter_off(alias.ACS_12);
	hw.ACS->set_filter_off(alias.ACS_15);
	UF.Timer.Delay(0.001);

	hw.awg->set_output(pin.acs_out, amplitude_vpp1_1, offset1_1);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.awg->set_output(pin.acs_out, amplitude_vpp1_1, offset2_1);	// 
	time_acs[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
////-------------------------------------
	UF.Timer.Delay(0.0001);


// get_sample_rate()-------------------------------------
	// call get_sample_rate()
	sprintf(func_name, "%s%s\t", func_name, "<get_sample_rate()>");

	msDouble act_samp_freq1(pin.acs_out);

	hw.ACS->initialize(alias.ACS_5);
	hw.ACS->initialize(alias.ACS_8);
	hw.ACS->initialize(alias.ACS_12);
	hw.ACS->initialize(alias.ACS_15);
	UF.Timer.Delay(0.001);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.awg->get_sample_rate(pin.acs_out, act_samp_freq1);	// 
	time_acs[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// set_sample_rate()-------------------------------------
	// call set_sample_rate()
	sprintf(func_name, "%s%s\t", func_name, "<set_sample_rate()>");

	msDouble req_samp_freq1(pin.acs_out);

	hw.ACS->initialize(alias.ACS_5);
	hw.ACS->initialize(alias.ACS_8);
	hw.ACS->initialize(alias.ACS_12);
	hw.ACS->initialize(alias.ACS_15);
	UF.Timer.Delay(0.001);

	req_samp_freq1.set_value(3e6);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.awg->set_sample_rate(pin.acs_out, req_samp_freq1, act_samp_freq1);	// 
	time_acs[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// load_waveform()-------------------------------------
	// call load_waveform() with waveform format
	sprintf(func_name, "%s%s\t", func_name, "<load_waveform(), waveform format>");

	hw.ACS->initialize(alias.ACS_5);
	hw.ACS->initialize(alias.ACS_8);
	hw.ACS->initialize(alias.ACS_12);
	hw.ACS->initialize(alias.ACS_15);
	UF.Timer.Delay(0.001);

	waveform wf;
	wf.w_asize = 1;
	wf.w_aptr = new double[1];

	memset(wf.w_aptr, (double)1.0, sizeof(wf.w_aptr));
	for ( int i=0; i<1; i++) ((double*)wf.w_aptr)[i] = 0.0;

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.awg->load_waveform(pin.acs_out, wf);	// 
	time_acs[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// load_waveform()-------------------------------------
	// call load_waveform() with msWaveForm format
	sprintf(func_name, "%s%s\t", func_name, "<load_waveform(), msWaveForm format>");

	msWaveForm sig1(pin.acs_out, 2, RRECT, "sig");

	hw.ACS->initialize(alias.ACS_5);
	hw.ACS->initialize(alias.ACS_8);
	hw.ACS->initialize(alias.ACS_12);
	hw.ACS->initialize(alias.ACS_15);
	UF.Timer.Delay(0.001);

	sprintf(file_path, "%s%s", base_path(), "\\Users\\Lists\\benchmark_awg\\sig.awav");
	sig1.LoadFromFile(1, pin.acs_out, file_path);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.awg->load_waveform(pin.acs_out, sig1);	// 
	time_acs[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// read_waveform()-------------------------------------
	// call read_waveform()
	sprintf(func_name, "%s%s\t", func_name, "<read_waveform()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.awg->read_waveform(pin.acs_out, sig1);	// 
	time_acs[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// start_awg()-------------------------------------
	// call start_awg()
	sprintf(func_name, "%s%s\t", func_name, "<start_awg()>");

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.awg->start_awg(pin.acs_out);	// 
	time_acs[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;

	hw.awg->stop_awg(pin.acs_out);
//-------------------------------------
	UF.Timer.Delay(0.0001);


// stop_awg()-------------------------------------
	// call stop_awg()
	sprintf(func_name, "%s%s\t", func_name, "<stop_awg()>");
	
	hw.awg->start_awg(pin.acs_out);

	tm = UF.Timer.GetTimeMarker(0.0);
	hw.awg->stop_awg(pin.acs_out);	// 
	time_acs[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


// clear_waveform_mem()-------------------------------------
	// call clear_waveform_mem() with no parameters
	sprintf(func_name, "%s%s\t", func_name, "<clear_waveform_mem()>");
	
	tm = UF.Timer.GetTimeMarker(0.0);
	hw.awg->clear_waveform_mem();	// one site call
	time_acs[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
//-------------------------------------
	UF.Timer.Delay(0.0001);


//// clear_waveform_mem()-------------------------------------
//	// call clear_waveform_mem() mapped to ACS_OUT
//	sprintf(func_name, "%s%s\t", func_name, "<clear_waveform_mem() mapped to ACS_OUT>");
//	
//	tm = UF.Timer.GetTimeMarker(0.0);
//	hw.awg->clear_waveform_mem(pin.acs_out);	// 
//	time_acs[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
////-------------------------------------
//	UF.Timer.Delay(0.0001);
//
//
//// clear_waveform_mem()-------------------------------------
//	// call clear_waveform_mem() mapped to SYNC
//	sprintf(func_name, "%s%s\t", func_name, "<clear_waveform_mem()  mapped to SYNC>");
//	
//	tm = UF.Timer.GetTimeMarker(0.0);
//	hw.awg->clear_waveform_mem(pin.acs_sync_bit1);	// 
//	time_acs[TestNum++] = UF.Timer.ElapsedTime(tm) * 1000000;
////-------------------------------------


	memset(s, 0, sizeof(s));

	sprintf(s, "acs_%dsite_case", active_sites_count);

	dump_data_to_file(s, func_name, time_acs, TestNum);


	for (int api_count = 0; api_count < TestNum; api_count++)
	{
			simpleDatalog(time_acs[api_count], POWER_UNIT, api_count + 1, 1);
	}

}

}
