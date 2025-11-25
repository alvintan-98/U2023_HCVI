//==============================================================================
// DC_Commutation.cpp (User function)
//
//	void DC_Commutation_user_init(test_function& func)
//	void DC_Commutation(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "DC_Commutation.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void DC_Commutation_user_init(test_function& func)
{
	DC_Commutation_params *ours;
	ours = (DC_Commutation_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void DC_Commutation(test_function& func)
{
	// The two lines below must be the first two in the function.
	DC_Commutation_params *ours;
	ours = (DC_Commutation_params *)func.params;

	bool aux_mode = ours->Aux_Mode; // With AUX cables

	int maxSites;
	UF.Site.GetSiteCount(maxSites);
	int activeSites = 0;
	for(int site = 1; site <= maxSites; site++)
	{if(UF.Site.IsSiteActive(site)) activeSites++;}
	double dc_levels[6] = {ours->DC_Level_1,
						ours->DC_Level_2,
						ours->DC_Level_3,
						ours->DC_Level_4,
						ours->DC_Level_5,
						ours->DC_Level_6};

	int lp_filter = ours->Measure_Filter;
	if( lp_filter < 1 || lp_filter > 3 ) lp_filter = 3;
	DIG_LPF_USAGE_e lpf_usage[3] = {
					DIG_LPF_ANTIALIAS,			// antialise (50KHz eliptical LPF) 
					DIG_LPF_NOISE_REDUCTION,	// noise reduction (50KHz 2 pole bessel LPF) 
					DIG_LPF_DEFAULT};			// off
	double Fco = 50000.0;

    UINT32	N_m = ours->Measure_Samples;	// Number of Samples (N) for DIGHR
	double dig_delay = 0.001 + N_m/1000;

	//	DC traice

	hw.relay->close(pin_group.CBITS1_4);

	int maxBoards = (maxSites == 1) ? 1: 2;
	for(int board = 1; board <= maxBoards; board++)
	{
		hw.AWGHR->initialize(2*(board-1)+100001, 0); // board 1: alias.AWGHR_1, board 2: alias.AWGHR_5
		hw.DIGHR->initialize(2*(board-1)+100002, 0); // board 1: alias.DIGHR_11, board 2: alias.DIGHR_19
	}

	// setup AWGHR

	int awg_chans = pin_group.AWGHR_POS_GROUP;
	msDouble dc_level(awg_chans), common_offset(awg_chans);
	for(int site = 1; site <= maxSites; site++)
	{
		dc_level.set_site_pin_value(site, pin.AWGHR_CH1_P, dc_levels[2*site-2]);
		dc_level.set_site_pin_value(site, pin.AWGHR_CH2_P, dc_levels[2*site-1]);
	}

	common_offset = 0;
	hw.awg->set_dc_output(pin_group.AWGHR_POS_GROUP, dc_level, common_offset); // set DC level and common offset

	// setup DIGHR single sample per trigger mode

	char capture_name[80] = "dighr_dc_name";

	int dig_chans = pin_group.DIGHR_POS_GROUP;
	double timeout = 1.9*N_m/491520;

	hw.dig->release_all_waveforms(dig_chans);
	hw.dig->define_waveform(dig_chans, capture_name, N_m);

	msDouble ms_wf_double(dig_chans, N_m);
	msUShort ms_wf_status(dig_chans);
	msBool ms_wf_valid(dig_chans);

	DIG_CLOCK_SRC_HANDLE_t hClkSource;
	hw.dig->config_clock_source_internal(hClkSource);
	hw.dig->set_ref_clock(dig_chans, capture_name, hClkSource);
	//hw.dig->config_clock_source_external(pin.DIGHR_CH2_P, 0, hClkSource);
	hw.dig->set_ref_clock(pin.DIGHR_CH2_P, capture_name, hClkSource);

	DIG_TRIGGER_HANDLE_t hTriggerSource;
	bool					delayed = true;		// Delayed
	double					holdoff = ours->capture_holoff;		// Holdoff
	double					delay = ours->capture_delay;		// Delay

	hw.dig->config_trigger_source_software(delayed, holdoff, delay, hTriggerSource);

	hw.dig->set_filter_none(dig_chans, capture_name);

	hw.dig->set_filter_lpf(dig_chans, capture_name, Fco, lpf_usage[lp_filter-1]);
	msDouble desired_sample_rate(dig_chans), actual_sample_rate(dig_chans);
	
	desired_sample_rate = 491520;

	hw.dig->set_sample_rate(dig_chans, capture_name, desired_sample_rate, actual_sample_rate);

	double range, offset;
	range = 5;
	offset = 0;

	hw.dig->set_range(dig_chans, capture_name, range);

	hw.dig->set_offset(dig_chans, capture_name, offset);

	//	Set limits

	for(int sub_test = 1; sub_test < 7; sub_test++)
	{
		UF.DataLog.SetSubtestLimitMinDouble(sub_test, 1, 1, 0.9);
		UF.DataLog.SetSubtestLimitMinDouble(sub_test, 2, 1, 1.4);
		UF.DataLog.SetSubtestLimitMinDouble(sub_test, 3, 1, 1.9);
		UF.DataLog.SetSubtestLimitMaxDouble(sub_test, 1, 1, 1.1);
		UF.DataLog.SetSubtestLimitMaxDouble(sub_test, 2, 1, 1.6);
		UF.DataLog.SetSubtestLimitMaxDouble(sub_test, 3, 1, 2.1);
	}

	for(int sub_test = 7; sub_test < 13; sub_test++)
	{
		UF.DataLog.SetSubtestLimitMinDouble(sub_test, 1, 1, 2.9);
		UF.DataLog.SetSubtestLimitMinDouble(sub_test, 2, 1, 3.4);
		UF.DataLog.SetSubtestLimitMinDouble(sub_test, 3, 1, 3.9);
		UF.DataLog.SetSubtestLimitMaxDouble(sub_test, 1, 1, 3.1);
		UF.DataLog.SetSubtestLimitMaxDouble(sub_test, 2, 1, 3.6);
		UF.DataLog.SetSubtestLimitMaxDouble(sub_test, 3, 1, 4.1);
	}

	for(int sub_test = 13; sub_test < 17; sub_test++)
	{
		UF.DataLog.SetSubtestLimitMinDouble(sub_test, 1, 1, -0.6);
		UF.DataLog.SetSubtestLimitMinDouble(sub_test, 2, 1, 0.4);
		UF.DataLog.SetSubtestLimitMinDouble(sub_test, 3, 1, 0.9);
		UF.DataLog.SetSubtestLimitMaxDouble(sub_test, 1, 1, -0.4);
		UF.DataLog.SetSubtestLimitMaxDouble(sub_test, 2, 1, 0.6);
		UF.DataLog.SetSubtestLimitMaxDouble(sub_test, 3, 1, 1.1);
	}

	UINT32 awg_mask, dig_mask;

	// DUT and Abus

	int awg_connection, awg_close, awg_open;
	int dig_connection, dig_close, dig_open;

	//	DUT connections

	hw.relay->close(pin_group.CBITS1_4);

	for(int chan = 0; chan < 2; chan++)
	{
		if(chan) // negative channels test
		{
			awg_connection = pin_group.AWGHR_NEG_GROUP;
			dig_connection = pin_group.DIGHR_NEG_GROUP;
			awg_close = AWGHR_ANALOG_BUS_2 | AWGHR_ANALOG_BUS_4;
			dig_close = DIGHR_ANALOG_BUS_2 | DIGHR_ANALOG_BUS_4;
			awg_open = AWGHR_CH1_DUT_N_B | AWGHR_CH2_DUT_N_B;
			dig_open = DIGHR_CH1_DUT_N_B | DIGHR_CH2_DUT_N_B;
		}
		else // positive channels test
		{
			awg_connection = pin_group.AWGHR_POS_GROUP;
			dig_connection = pin_group.DIGHR_POS_GROUP;
			awg_close = AWGHR_ANALOG_BUS_1 | AWGHR_ANALOG_BUS_3;
			dig_close = DIGHR_ANALOG_BUS_1 | DIGHR_ANALOG_BUS_3;
			awg_open = AWGHR_CH1_DUT_P_B | AWGHR_CH2_DUT_P_B;
			dig_open = DIGHR_CH1_DUT_P_B | DIGHR_CH2_DUT_P_B;
		}

		hw.awg->connect_awg(awg_connection);
		hw.dig->connect(dig_connection);

		for(int abus = 0; abus < 2; abus++)
		{

			if(abus) // communications thrue analog bus
			{
				START_SERIALIZATION
				hw.AWGHR->set_relay_state(2*(SiteI-1)+100001, 0x0, awg_open);
				hw.DIGHR->set_relay_state(2*(SiteI-1)+100002, 0x0, dig_open);
				END_SERIALIZATION

				START_SERIALIZATION
				hw.AWGHR->set_relay_state(2*(SiteI-1)+100001, awg_close, 0x0);
				hw.DIGHR->set_relay_state(2*(SiteI-1)+100002, dig_close, 0x0);
				if(site==1) // Get relay mask
				{
					hw.AWGHR->get_relay_state(100001, awg_mask);
					hw.DIGHR->get_relay_state(100002, dig_mask);
				}
				else if( maxSites > 1 )
				{
					hw.AWGHR->get_relay_state(100003, awg_mask);
					hw.DIGHR->get_relay_state(100004, dig_mask);
				}
				hw.dig->select_waveform(dig_chans, capture_name);
				hw.dig->capture(dig_chans, hTriggerSource);
				UF.Timer.Delay(0.01);
				hw.dig->trigger(dig_chans);
				UF.Timer.Delay(dig_delay);
				hw.AWGHR->set_relay_state(2*(SiteI-1)+100001, 0x0, awg_close);
				hw.DIGHR->set_relay_state(2*(SiteI-1)+100002, 0x0, dig_close);
				END_SERIALIZATION
			}
			else
			{
				if(site==1) // Get relay mask
				{
					hw.AWGHR->get_relay_state(100001, awg_mask);
					hw.DIGHR->get_relay_state(100002, dig_mask);
				}
				else if( maxSites > 1 )
				{
					hw.AWGHR->get_relay_state(100003, awg_mask);
					hw.DIGHR->get_relay_state(100004, dig_mask);
				}
				hw.dig->select_waveform(dig_chans, capture_name);
				hw.dig->capture(dig_chans, hTriggerSource);
				UF.Timer.Delay(0.01);
				hw.dig->trigger(dig_chans);
				UF.Timer.Delay(dig_delay);
			}
			hw.dig->read_waveform(dig_chans, capture_name, timeout, ms_wf_double, ms_wf_status, &ms_wf_valid);
			smartDatalog(ms_wf_double, POWER_UNIT, 3*chan + abus + 1, pin.DIGHR_CH1_P, DATALOG_AVG, 1);
			smartDatalog(ms_wf_double, POWER_UNIT, 3*chan + abus + 7, pin.DIGHR_CH2_P, DATALOG_AVG, 1);

		}

		hw.awg->disconnect_awg(awg_connection);
		hw.dig->disconnect(dig_connection);
	}

	hw.relay->open(pin_group.CBITS1_4); // disconnect DUT

	// aux

	int awg_aux_con, dig_aux_con;

	for(int chan = 0; chan < 2; chan++)
	{
		if(chan) // negative channels test
		{
			awg_aux_con = AWGHR_CH1_AUX_N | AWGHR_CH2_AUX_N;
			dig_aux_con = DIGHR_CH1_AUX_N | DIGHR_CH2_AUX_N;
		}
		else // positive channels test
		{
			awg_aux_con = AWGHR_CH1_AUX_P | AWGHR_CH2_AUX_P;
			dig_aux_con = DIGHR_CH1_AUX_P | DIGHR_CH2_AUX_P;
		}

		for(int site = 1; site <= maxSites; site++)
		{
			hw.AWGHR->set_relay_state(2*(site-1)+100001, awg_aux_con, 0x0);
			hw.DIGHR->set_relay_state(2*(site-1)+100002, dig_aux_con, 0x0);
		}

		if(site==1) // Get relay mask
		{
			hw.AWGHR->get_relay_state(100001, awg_mask);
			hw.DIGHR->get_relay_state(100002, dig_mask);
		}
		else if( maxSites > 1 )
		{
			hw.AWGHR->get_relay_state(100003, awg_mask);
			hw.DIGHR->get_relay_state(100004, dig_mask);
		}
		hw.dig->select_waveform(dig_chans, capture_name);
		hw.dig->capture(dig_chans, hTriggerSource);
		UF.Timer.Delay(0.01);
		hw.dig->trigger(dig_chans);
		UF.Timer.Delay(dig_delay);

		for(int site = 1; site <= maxSites; site++)
		{
			hw.AWGHR->set_relay_state(2*(site-1)+100001, 0x0, awg_aux_con);
			hw.DIGHR->set_relay_state(2*(site-1)+100002, 0x0, dig_aux_con);
		}

		hw.dig->read_waveform(dig_chans, capture_name, timeout, ms_wf_double, ms_wf_status, &ms_wf_valid);
		if(!aux_mode)
		{
			for(int site = 1; site <= maxSites; site++)
			{
				for(unsigned int n = 0; n < N_m; n++)
				{
					double v = 1.0 + (site-1.)/2.;
					ms_wf_double.set_site_pin_sample_value(site, pin.DIGHR_CH1_P, n, v);
					v = v + 2;
					ms_wf_double.set_site_pin_sample_value(site, pin.DIGHR_CH2_P, n, v);
				}
			}
		}
		smartDatalog(ms_wf_double, POWER_UNIT, 3*chan + 3, pin.DIGHR_CH1_P, DATALOG_AVG, 1);
		smartDatalog(ms_wf_double, POWER_UNIT, 3*chan + 9, pin.DIGHR_CH2_P, DATALOG_AVG, 1);

	}


	//for(int board = 1; board <= maxBoards; board++)
	//{
	//	hw.AWGHR->initialize(2*(board-1)+100001, 0); // board 1: alias.AWGHR_1, board 2: alias.AWGHR_5
	//	hw.DIGHR->initialize(2*(board-1)+100002, 0); // board 1: alias.DIGHR_11, board 2: alias.DIGHR_19
	//}

	// remote sense abus

	int awg_remote_con, awg_remote_close, awg_remote_open;

	if(activeSites==2)
	{
		awg_remote_con = pin_group.AWGHR_NEG_GROUP;
		awg_connection = pin_group.AWGHR_POS_GROUP;
		dig_connection = pin_group.DIGHR_POS_GROUP;
		awg_remote_close = AWGHR_ANALOG_BUS_2 | AWGHR_ANALOG_BUS_4;
		awg_close = AWGHR_ANALOG_BUS_1 | AWGHR_ANALOG_BUS_3;
		dig_close = DIGHR_ANALOG_BUS_1 | DIGHR_ANALOG_BUS_3;
		awg_remote_open = AWGHR_CH1_DUT_N_B | AWGHR_CH2_DUT_N_B;
		awg_open = AWGHR_CH1_DUT_P_B | AWGHR_CH2_DUT_P_B;
		dig_open = DIGHR_CH1_DUT_P_B | DIGHR_CH2_DUT_P_B;
		int rem_site;
		for(int site = 1; site <= maxSites; site++)
		{
			rem_site = 3 - site;
			hw.AWGHR->set_relay_state(2*(rem_site-1)+100001, 0, 0xFFFFFF);
			hw.AWGHR->set_relay_state(2*(site-1)+100001, 0, 0xFFFFFF);
			hw.DIGHR->set_relay_state(2*(site-1)+100002, 0, 0xFFFF);
			//hw.AWGHR->initialize(2*(site-1)+100001, 0); // site 1: alias.AWGHR_11, ...
			//hw.DIGHR->initialize(2*(site-1)+100002, 0); // site 1: alias.DIGHR_11, ...
			//hw.AWGHR->initialize(2*(rem_site-1)+100001, 0); // site 1: alias.AWGHR_11, ...
			//hw.DIGHR->initialize(2*(rem_site-1)+100002, 0); // site 1: alias.DIGHR_11, ...
			hw.AWGHR->set_relay_state(2*(rem_site-1)+100001, AWGHR_CH1_LS_GND | AWGHR_CH2_LS_GND, 0);
			hw.AWGHR->set_relay_state(2*(site-1)+100001, AWGHR_CH1_LS_GND | AWGHR_CH2_LS_GND, 0);

			UF.Site.DisableAllSites();
			UF.Site.EnableSite(rem_site);
			//UF.Site.DisableAllSites();
			//rem_site = 3 - site;
			//UF.Site.EnableSite(rem_site);
			hw.awg->connect_awg(awg_remote_con);
			hw.AWGHR->set_relay_state(2*(rem_site-1)+100001, awg_remote_close, awg_remote_open);
			UF.Site.DisableSite(rem_site);
			UF.Site.EnableSite(site);
			hw.awg->connect_awg_remote_sense(awg_remote_con);
			hw.awg->connect_awg(awg_connection);
			hw.dig->connect(dig_connection);
			hw.AWGHR->set_relay_state(2*(site-1)+100001, awg_close | awg_remote_close, awg_open | awg_remote_open);
			hw.DIGHR->set_relay_state(2*(site-1)+100002, dig_close, dig_open);
			if(site==1) // Get relay mask
			{
				hw.AWGHR->get_relay_state(100001, awg_mask);
				hw.DIGHR->get_relay_state(100002, dig_mask);
			}
			else if( maxSites > 1 )
			{
				hw.AWGHR->get_relay_state(100003, awg_mask);
				hw.DIGHR->get_relay_state(100004, dig_mask);
			}
			hw.dig->select_waveform(dig_chans, capture_name);
			hw.dig->capture(dig_chans, hTriggerSource);
			UF.Timer.Delay(0.01);
			hw.dig->trigger(dig_chans);
			UF.Timer.Delay(dig_delay);
			//hw.AWGHR->set_relay_state(2*(rem_site-1)+100001, 0x007007, 0xF78F78);
			//hw.AWGHR->set_relay_state(2*(site-1)+100001, 0x007007, 0xF78F78);
			//hw.AWGHR->set_relay_state(2*(rem_site-1)+100001, 0, 0xFFFF);
			//hw.AWGHR->set_relay_state(2*(site-1)+100001, 0, 0xFFFF);
			//hw.DIGHR->set_relay_state(2*(site-1)+100002, 0, 0xFFFF);
		}

		UF.Site.EnableAllSites();
		hw.dig->read_waveform(dig_chans, capture_name, timeout, ms_wf_double, ms_wf_status, &ms_wf_valid);
		smartDatalog(ms_wf_double, POWER_UNIT, 13, pin.DIGHR_CH1_P, DATALOG_AVG, 1);
		smartDatalog(ms_wf_double, POWER_UNIT, 15, pin.DIGHR_CH2_P, DATALOG_AVG, 1);

	}

	//for(int board = 1; board <= maxBoards; board++)
	//{
	//	hw.AWGHR->initialize(2*(board-1)+100001, 0); // board 1: alias.AWGHR_1, board 2: alias.AWGHR_5
	//	hw.DIGHR->initialize(2*(board-1)+100002, 0); // board 1: alias.DIGHR_11, board 2: alias.DIGHR_19
	//}

	// remote sense aux

	if(activeSites==2)
	{
		awg_remote_con = pin_group.AWGHR_NEG_GROUP;
		awg_connection = pin_group.AWGHR_POS_GROUP;
		dig_connection = pin_group.DIGHR_POS_GROUP;
		awg_remote_close = AWGHR_CH1_AUX_N | AWGHR_CH2_AUX_N;
		awg_close = AWGHR_CH1_AUX_P | AWGHR_CH2_AUX_P;
		dig_close = DIGHR_CH1_AUX_P | DIGHR_CH2_AUX_P;
		awg_remote_open = AWGHR_CH1_DUT_N_B | AWGHR_CH2_DUT_N_B;
		awg_open = AWGHR_CH1_DUT_P_B | AWGHR_CH2_DUT_P_B;
		dig_open = DIGHR_CH1_DUT_P_B | DIGHR_CH2_DUT_P_B;
		int rem_site;
		for(int site = 1; site <= maxSites; site++)
		{
			rem_site = 3 - site;
			hw.AWGHR->set_relay_state(2*(rem_site-1)+100001, 0, 0xFFFFFF);
			hw.AWGHR->set_relay_state(2*(site-1)+100001, 0, 0xFFFFFF);
			hw.DIGHR->set_relay_state(2*(site-1)+100002, 0, 0xFFFF);
			//hw.AWGHR->initialize(2*(site-1)+100001, 0); // site 1: alias.AWGHR_11, ...
			//hw.DIGHR->initialize(2*(site-1)+100002, 0); // site 1: alias.DIGHR_11, ...
			//hw.AWGHR->initialize(2*(rem_site-1)+100001, 0); // site 1: alias.AWGHR_11, ...
			//hw.DIGHR->initialize(2*(rem_site-1)+100002, 0); // site 1: alias.DIGHR_11, ...
			hw.AWGHR->set_relay_state(2*(rem_site-1)+100001, AWGHR_CH1_LS_GND | AWGHR_CH2_LS_GND, 0);
			hw.AWGHR->set_relay_state(2*(site-1)+100001, AWGHR_CH1_LS_GND | AWGHR_CH2_LS_GND, 0);

			UF.Site.DisableAllSites();
			UF.Site.EnableSite(rem_site);
			hw.awg->connect_awg(awg_remote_con);
			hw.AWGHR->set_relay_state(2*(rem_site-1)+100001, awg_remote_close, awg_remote_open);
			UF.Site.DisableSite(rem_site);
			UF.Site.EnableSite(site);
			hw.AWGHR->set_relay_state(2*(site-1)+100001, AWGHR_CH1_AUX_N_LS | AWGHR_CH2_AUX_N_LS, AWGHR_CH1_LS_GND | AWGHR_CH2_LS_GND);
			//hw.awg->connect_awg_remote_sense(awg_remote_con);
			hw.awg->connect_awg(awg_connection);
			hw.dig->connect(dig_connection);
			//hw.AWGHR->set_relay_state(2*(site-1)+100001, awg_close | awg_remote_close, awg_open | awg_remote_open);
			hw.AWGHR->set_relay_state(2*(site-1)+100001, awg_close , awg_open );
			hw.DIGHR->set_relay_state(2*(site-1)+100002, dig_close, dig_open);
			if(site==1) // Get relay mask
			{
				hw.AWGHR->get_relay_state(100001, awg_mask);
				hw.DIGHR->get_relay_state(100002, dig_mask);
			}
			else if( maxSites > 1 )
			{
				hw.AWGHR->get_relay_state(100003, awg_mask);
				hw.DIGHR->get_relay_state(100004, dig_mask);
			}
			hw.dig->select_waveform(dig_chans, capture_name);
			hw.dig->capture(dig_chans, hTriggerSource);
			UF.Timer.Delay(0.01);
			hw.dig->trigger(dig_chans);
			UF.Timer.Delay(dig_delay);
			//hw.AWGHR->set_relay_state(2*(rem_site-1)+100001, 0x007007, 0xF78F78);
			//hw.AWGHR->set_relay_state(2*(site-1)+100001, 0x007007, 0xF78F78);
		}

		UF.Site.EnableAllSites();
		hw.dig->read_waveform(dig_chans, capture_name, timeout, ms_wf_double, ms_wf_status, &ms_wf_valid);
		if(!aux_mode)
		{
			for(int site = 1; site <= maxSites; site++)
			{
				for(unsigned int n = 0; n < N_m; n++)
				{
					double v = site - 1.5;
					ms_wf_double.set_site_pin_sample_value(site, pin.DIGHR_CH1_P, n, v);
					ms_wf_double.set_site_pin_sample_value(site, pin.DIGHR_CH2_P, n, v);
				}
			}
		}
		smartDatalog(ms_wf_double, POWER_UNIT, 14, pin.DIGHR_CH1_P, DATALOG_AVG, 1);
		smartDatalog(ms_wf_double, POWER_UNIT, 16, pin.DIGHR_CH2_P, DATALOG_AVG, 1);

	}
}
