//==============================================================================
// Initialize.cpp (User function)
//
//	void Initialize_user_init(test_function& func)
//	void Initialize(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Initialize.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Initialize_user_init(test_function& func)
{
	Initialize_params *ours;
	ours = (Initialize_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************
extern bool offline_mode; // Offline mode use for code correction for passing in offline
extern bool debug_mode; // Debug mode use for calculation log spectrum and other parameters
extern int subtest; // Subtest number use for plot log spectrum and other graphics

void Initialize(test_function& func)
{
	// The two lines below must be the first two in the function.
	Initialize_params *ours;
	ours = (Initialize_params *)func.params;

	int maxSites;
	UF.Site.GetSiteCount(maxSites);

	hw.CBITS->initialize(alias.CBITS);

	hw.DSQ->initialize(alias.DSQ);
	hw.DPC->initialize(alias.DPC16);
	if( maxSites > 1 ) hw.DPC->initialize(alias.DPC16 + 1);

	int awg_chan = pin.AWGHR_CH1_P, awg_chan2 = pin.AWGHR_CH2_P, awg_chans = pin_group.AWGHR_POS_GROUP;
	UINT32 awg_relay_mask, temp_mask;
	msUInt awg_relay_states(awg_chan);
	msUInt awg_relay_states2(awg_chan2);

	int maxBoards = (maxSites == 1) ? 1: 2;
	for(int board = 1; board <= maxBoards; board++)
	{
		hw.AWGHR->initialize(2*(board-1)+100001, FALSE); // board 1: alias.AWGHR_1, board 2: alias.AWGHR_5
	}

	//for(int site = 1; site <= maxSites; site++)
	//{
	//	hw.AWGHR->get_relay_state(2*(site-1)+100001, awg_relay_mask); // site 1,3: alias.AWGHR_1, site 2,4: alias.AWGHR_5
	//	awg_relay_states.set_site_pin_value(site, awg_chan, awg_relay_mask);
	//}

	int dig_chan = pin.DIGHR_CH1_P, dig_chans = pin_group.DIGHR_POS_GROUP;
	UINT32 dig_relay_mask;
	msUInt dig_relay_states(dig_chan);

	for(int board = 1; board <= maxBoards; board++)
	{
		hw.DIGHR->initialize(2*(board-1)+100002, FALSE); // board 1: alias.DIGHR_11, board 2: alias.DIGHR_19
	}
	//for(int site = 1; site <= maxSites; site++)
	//{
	//	hw.DIGHR->get_relay_state(2*(site-1)+100002, dig_relay_mask); // site 1,3: alias.DIGHR_11, site 2,4: alias.DIGHR_19
	//	dig_relay_states.set_site_pin_value(site, dig_chan, dig_relay_mask);
	//}

	subtest=0;
	char szNote[32] = {0};

	for(int site = 1; site <= maxSites; site++)
	{
		hw.AWGHR->get_relay_state(2*(site-1)+100001, awg_relay_mask); // site 1,3: alias.AWGHR_1, site 2,4: alias.AWGHR_5
		temp_mask = awg_relay_mask & 0xfff;
		awg_relay_states.set_site_pin_value(site, awg_chan, temp_mask);
		temp_mask = awg_relay_mask >> 12;
		awg_relay_states2.set_site_pin_value(site, awg_chan2, temp_mask);
		hw.DIGHR->get_relay_state(2*(site-1)+100002, dig_relay_mask); // site 1,3: alias.DIGHR_11, site 2,4: alias.DIGHR_19
		dig_relay_states.set_site_pin_value(site, dig_chan, dig_relay_mask);
	}

	subtest++;

	for(int site = 1; site <= maxSites; site++)
	{
		sprintf(szNote, "awgCH1 relay mask" );
		UF.DataLog.SetSubtestName( subtest, site, szNote);
	}

	smartDatalog(awg_relay_states, POWER_HEX, subtest, awg_chan, DATALOG_AVG, 1);

	subtest++;

	for(int site = 1; site <= maxSites; site++)
	{
		sprintf(szNote, "awgCH2 relay mask" );
		UF.DataLog.SetSubtestName( subtest, site, szNote);
	}

	smartDatalog(awg_relay_states2, POWER_HEX, subtest, awg_chan2, DATALOG_AVG, 1);

	subtest++;

	for(int site = 1; site <= maxSites; site++)
	{
		sprintf(szNote, "digCH1/2 relay mask" );
		UF.DataLog.SetSubtestName( subtest, site, szNote);
	}

	smartDatalog(dig_relay_states, POWER_HEX, subtest, dig_chan, DATALOG_AVG, 1);

	// Base parameters of generator

	char sine_source_name[80];
	strcpy(sine_source_name, "Sine_45kHz");

	double ampl_s = 5.0;
	double offset_s = -2.0;

	int filter_s = 1; // 1:2:3:4

    double	Fs_s = 768000;		// Converter Sample Rate (Fs) for AWGHR
    UINT32	N_s = 102400;		// Number of Samples (N) for AWGHR

	char source_name[80];
	strcpy(source_name, sine_source_name);

	char wave_path[80];
	strcpy(wave_path, source_name);
	strcat(wave_path, ".awav");

	msDouble freq_AWGHR(pin.DummyPin);

	int awg_close, awg_open;
	int dig_close, dig_open;

	for(int chan = 0; chan < 2; chan++)
	{
		if(chan)
		{
			awg_chan = pin.AWGHR_CH2_P;
			awg_close = AWGHR_ANALOG_BUS_3;
			awg_open = AWGHR_CH2_DUT_P_B;
		}
		else	 
		{
			awg_chan = pin.AWGHR_CH1_P;
			awg_close = AWGHR_ANALOG_BUS_1;
			awg_open = AWGHR_CH1_DUT_P_B;
		}

		msWaveForm source_data(awg_chan, N_s, RRECT, sine_source_name);
		//int activeSites = 0;
		for(int site = 1; site <= maxSites; site++)
		{
			if(UF.Site.IsSiteActive(site))
			{
				source_data.LoadFromFile(site, awg_chan, wave_path);
				//activeSites ++ ;
			}
		}
		hw.awg->load_waveform(awg_chan, source_data);
		hw.awg->set_loop_mode(awg_chan, AWG_LOOP_CONTINUOUS);

		Setup_awg(1, awg_chan, Fs_s, filter_s, ampl_s, offset_s, source_name, "INT", "CPU", false);

		hw.awg->stop_awg();
	}

	// Base parameters of digitizer

	double maxv_m = 5.0;		// Sets the range on the source based on the maximum voltage
	double offset_m = -3.0;		// DIGHR offset
	int brf_m = 2;			// Short description of measure band reject 1 = Notch, 2 = Not Notch
	int lpf_m = 1;			// Short description of measure low pass filter (ANTIALIAS, NOISE, OFF)
    
	double	Fs_m = 491520;			// Converter Sample Rate (Fs) for DIGHR
    UINT32	N_m = 65536;	// Number of Samples (N) for DIGHR

	char capture_name[80] = "capture_name";

	hw.dig->define_waveform(dig_chans, capture_name, N_m);

	hw.dig->set_sample_count(dig_chans, capture_name, N_m);

	Setup_dig(1, dig_chans, Fs_m, brf_m, lpf_m, offset_m, maxv_m, capture_name, "INT", "CPU", false);

	hw.dig->stop();

/*

	DIG_CLOCK_SRC_HANDLE_t digClkSource;
	DIG_TRIGGER_HANDLE_t digTriggerSource;
	double Fo_1kHz = 1000, F_3db_bw = 3;
	DIG_LPF_USAGE_e lpf_usage;
	double Fco = 50000.0;

	hw.dig->config_clock_source_internal(digClkSource);
	msDouble desired_sample_rate(pin_group.DIGHR_ALL_GROUP), actual_sample_rate(pin_group.DIGHR_ALL_GROUP);

	hw.dig->config_clock_source_none(digClkSource);

	hw.dig->config_trigger_source_none(digTriggerSource);

	//activeSites = 0;
	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			desired_sample_rate.set_site_pin_value(site, pin.DIGHR_CH1_P, 40000.);
			desired_sample_rate.set_site_pin_value(site, pin.DIGHR_CH2_P, 30000.);
			//activeSites ++ ;
		}
	}

	hw.dig->config_clock_source_internal(digClkSource);

	hw.dig->config_trigger_source_software(true, 0, 0, digTriggerSource); // start SW
	hw.dig->config_trigger_source_software(false, 0, 0, digTriggerSource); // start CPU (immediate)

	hw.dig->set_ref_clock(pin_group.DIGHR_ALL_GROUP, capture_name, digClkSource);

	hw.dig->set_sample_rate(pin_group.DIGHR_POS_GROUP, capture_name, desired_sample_rate, actual_sample_rate);

	hw.dig->set_filter_none(pin_group.DIGHR_ALL_GROUP, capture_name);

	hw.dig->set_filter_band_reject(pin_group.DIGHR_ALL_GROUP, capture_name, Fo_1kHz, F_3db_bw);

	lpf_usage = DIG_LPF_ANTIALIAS;
	hw.dig->set_filter_lpf(pin_group.DIGHR_ALL_GROUP, capture_name, Fco, lpf_usage);

	lpf_usage = DIG_LPF_NOISE_REDUCTION;
	hw.dig->set_filter_lpf(pin_group.DIGHR_ALL_GROUP, capture_name, Fco, lpf_usage);

	hw.dig->set_range(pin_group.DIGHR_ALL_GROUP, capture_name, maxv_m);

	hw.dig->set_offset(pin_group.DIGHR_ALL_GROUP, capture_name, offset_m);

	hw.dig->select_waveform(pin_group.DIGHR_ALL_GROUP, capture_name);
*/

	// Realay states

	awg_chan = awg_chan = pin.AWGHR_CH1_P;

	for(int site = 1; site <= maxSites; site++)
	{
		hw.AWGHR->get_relay_state(2*(site-1)+100001, awg_relay_mask); // site 1,3: alias.AWGHR_1, site 2,4: alias.AWGHR_5
		temp_mask = awg_relay_mask & 0xfff;
		awg_relay_states.set_site_pin_value(site, awg_chan, temp_mask);
		temp_mask = awg_relay_mask >> 12;
		awg_relay_states2.set_site_pin_value(site, awg_chan2, temp_mask);
		hw.DIGHR->get_relay_state(2*(site-1)+100002, dig_relay_mask); // site 1,3: alias.DIGHR_11, site 2,4: alias.DIGHR_19
		dig_relay_states.set_site_pin_value(site, dig_chan, dig_relay_mask);
	}

	subtest++;

	for(int site = 1; site <= maxSites; site++)
	{
		sprintf(szNote, "awgCH1 relay mask" );
		UF.DataLog.SetSubtestName( subtest, site, szNote);
	}

	smartDatalog(awg_relay_states, POWER_HEX, subtest, awg_chan, DATALOG_AVG, 1);

	subtest++;

	for(int site = 1; site <= maxSites; site++)
	{
		sprintf(szNote, "awgCH2 relay mask" );
		UF.DataLog.SetSubtestName( subtest, site, szNote);
	}

	smartDatalog(awg_relay_states2, POWER_HEX, subtest, awg_chan2, DATALOG_AVG, 1);

	subtest++;

	for(int site = 1; site <= maxSites; site++)
	{
		sprintf(szNote, "digCH1/2 relay mask" );
		UF.DataLog.SetSubtestName( subtest, site, szNote);
	}

	smartDatalog(dig_relay_states, POWER_HEX, subtest, dig_chan, DATALOG_AVG, 1);

	// DUT and Abus

	int awg_connection;
	int dig_connection;

	//	DUT connections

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

				hw.AWGHR->set_relay_state(2*(SiteI-1)+100001, awg_close, 0x0);
				hw.DIGHR->set_relay_state(2*(SiteI-1)+100002, dig_close, 0x0);

				hw.AWGHR->get_relay_state(2*(SiteI-1)+100001, awg_relay_mask); // site 1,3: alias.AWGHR_1, site 2,4: alias.AWGHR_5
				temp_mask = awg_relay_mask & 0xfff;
				awg_relay_states.set_site_pin_value(SiteI, awg_chan, temp_mask);
				temp_mask = awg_relay_mask >> 12;
				awg_relay_states2.set_site_pin_value(SiteI, awg_chan2, temp_mask);
				hw.DIGHR->get_relay_state(2*(SiteI-1)+100002, dig_relay_mask); // site 1,3: alias.DIGHR_11, site 2,4: alias.DIGHR_19
				dig_relay_states.set_site_pin_value(SiteI, dig_chan, dig_relay_mask);

				END_SERIALIZATION
			}
			else
			{
				for(int site = 1; site <= maxSites; site++)
				{
					hw.AWGHR->get_relay_state(2*(site-1)+100001, awg_relay_mask); // site 1,3: alias.AWGHR_1, site 2,4: alias.AWGHR_5
					temp_mask = awg_relay_mask & 0xfff;
					awg_relay_states.set_site_pin_value(site, awg_chan, temp_mask);
					temp_mask = awg_relay_mask >> 12;
					awg_relay_states2.set_site_pin_value(site, awg_chan2, temp_mask);
					hw.DIGHR->get_relay_state(2*(site-1)+100002, dig_relay_mask); // site 1,3: alias.DIGHR_11, site 2,4: alias.DIGHR_19
					dig_relay_states.set_site_pin_value(site, dig_chan, dig_relay_mask);
				}
			}

			subtest++;

			for(int site = 1; site <= maxSites; site++)
			{
				sprintf(szNote, "awgCH1,%d ABus %d", chan, abus );
				UF.DataLog.SetSubtestName( subtest, site, szNote);
			}

			smartDatalog(awg_relay_states, POWER_HEX, subtest, awg_chan, DATALOG_AVG, 1);

			subtest++;

			for(int site = 1; site <= maxSites; site++)
			{
				sprintf(szNote, "awgCH2,%d ABus %d", chan, abus );
				UF.DataLog.SetSubtestName( subtest, site, szNote);
			}

			smartDatalog(awg_relay_states2, POWER_HEX, subtest, awg_chan2, DATALOG_AVG, 1);

			subtest++;

			for(int site = 1; site <= maxSites; site++)
			{
				sprintf(szNote, "digCH1,2,%d ABus %d", chan, abus );
				UF.DataLog.SetSubtestName( subtest, site, szNote);
			}

			smartDatalog(dig_relay_states, POWER_HEX, subtest, dig_chan, DATALOG_AVG, 1);
		}

		hw.awg->disconnect_awg(awg_connection);
		hw.dig->disconnect(dig_connection);
	}


	// Set defaults

	hw.awg->set_defaults();
	hw.dig->set_defaults();

	for(int site = 1; site <= maxSites; site++)
	{
		hw.AWGHR->get_relay_state(2*(site-1)+100001, awg_relay_mask); // site 1,3: alias.AWGHR_1, site 2,4: alias.AWGHR_5
		temp_mask = awg_relay_mask & 0xfff;
		awg_relay_states.set_site_pin_value(site, awg_chan, temp_mask);
		temp_mask = awg_relay_mask >> 12;
		awg_relay_states2.set_site_pin_value(site, awg_chan2, temp_mask);
		hw.DIGHR->get_relay_state(2*(site-1)+100002, dig_relay_mask); // site 1,3: alias.DIGHR_11, site 2,4: alias.DIGHR_19
		dig_relay_states.set_site_pin_value(site, dig_chan, dig_relay_mask);
	}

	subtest++;

	for(int site = 1; site <= maxSites; site++)
	{
		sprintf(szNote, "awgCH1,defaults()");
		UF.DataLog.SetSubtestName( subtest, site, szNote);
	}

	smartDatalog(awg_relay_states, POWER_HEX, subtest, awg_chan, DATALOG_AVG, 1);

	subtest++;

	for(int site = 1; site <= maxSites; site++)
	{
		sprintf(szNote, "awgCH2,defaults()");
		UF.DataLog.SetSubtestName( subtest, site, szNote);
	}

	smartDatalog(awg_relay_states2, POWER_HEX, subtest, awg_chan2, DATALOG_AVG, 1);

	subtest++;

	for(int site = 1; site <= maxSites; site++)
	{
		sprintf(szNote, "digCH1,2,defaults()");
		UF.DataLog.SetSubtestName( subtest, site, szNote);
	}

	smartDatalog(dig_relay_states, POWER_HEX, subtest, dig_chan, DATALOG_AVG, 1);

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

		for(int site = 1; site <= maxSites; site++)
		{
			hw.AWGHR->get_relay_state(2*(site-1)+100001, awg_relay_mask); // site 1,3: alias.AWGHR_1, site 2,4: alias.AWGHR_5
			temp_mask = awg_relay_mask & 0xfff;
			awg_relay_states.set_site_pin_value(site, awg_chan, temp_mask);
			temp_mask = awg_relay_mask >> 12;
			awg_relay_states2.set_site_pin_value(site, awg_chan2, temp_mask);
			hw.DIGHR->get_relay_state(2*(site-1)+100002, dig_relay_mask); // site 1,3: alias.DIGHR_11, site 2,4: alias.DIGHR_19
			dig_relay_states.set_site_pin_value(site, dig_chan, dig_relay_mask);
		}

		subtest++;

		for(int site = 1; site <= maxSites; site++)
		{
			sprintf(szNote, "awgCH1,%d Aux", chan);
			UF.DataLog.SetSubtestName( subtest, site, szNote);
		}

		smartDatalog(awg_relay_states, POWER_HEX, subtest, awg_chan, DATALOG_AVG, 1);

		subtest++;

		for(int site = 1; site <= maxSites; site++)
		{
			sprintf(szNote, "awgCH2,%d Aux", chan);
			UF.DataLog.SetSubtestName( subtest, site, szNote);
		}

		smartDatalog(awg_relay_states2, POWER_HEX, subtest, awg_chan2, DATALOG_AVG, 1);

		subtest++;

		for(int site = 1; site <= maxSites; site++)
		{
			sprintf(szNote, "digCH1,2,%d Aux", chan);
			UF.DataLog.SetSubtestName( subtest, site, szNote);
		}

		smartDatalog(dig_relay_states, POWER_HEX, subtest, dig_chan, DATALOG_AVG, 1);
	}

	// Set defaults

	hw.awg->select_waveform( awg_chans, source_name);
	hw.dig->select_waveform(pin_group.DIGHR_ALL_GROUP, capture_name);

	hw.awg->set_defaults(pin.AWGHR_CH1_P);
	hw.dig->set_defaults(pin.DIGHR_CH1_P);

	for(int site = 1; site <= maxSites; site++)
	{
		hw.AWGHR->get_relay_state(2*(site-1)+100001, awg_relay_mask); // site 1,3: alias.AWGHR_1, site 2,4: alias.AWGHR_5
		temp_mask = awg_relay_mask & 0xfff;
		awg_relay_states.set_site_pin_value(site, awg_chan, temp_mask);
		temp_mask = awg_relay_mask >> 12;
		awg_relay_states2.set_site_pin_value(site, awg_chan2, temp_mask);
		hw.DIGHR->get_relay_state(2*(site-1)+100002, dig_relay_mask); // site 1,3: alias.DIGHR_11, site 2,4: alias.DIGHR_19
		dig_relay_states.set_site_pin_value(site, dig_chan, dig_relay_mask);
	}

	subtest++;

	for(int site = 1; site <= maxSites; site++)
	{
		sprintf(szNote, "awgCH1,defaults(CH1)");
		UF.DataLog.SetSubtestName( subtest, site, szNote);
	}

	smartDatalog(awg_relay_states, POWER_HEX, subtest, awg_chan, DATALOG_AVG, 1);

	subtest++;

	for(int site = 1; site <= maxSites; site++)
	{
		sprintf(szNote, "awgCH2,defaults(CH1)");
		UF.DataLog.SetSubtestName( subtest, site, szNote);
	}

	smartDatalog(awg_relay_states2, POWER_HEX, subtest, awg_chan2, DATALOG_AVG, 1);

	subtest++;

	for(int site = 1; site <= maxSites; site++)
	{
		sprintf(szNote, "digCH1,2,defaults(CH1)");
		UF.DataLog.SetSubtestName( subtest, site, szNote);
	}

	smartDatalog(dig_relay_states, POWER_HEX, subtest, dig_chan, DATALOG_AVG, 1);

	// remote sense abus

	int awg_remote_con, awg_remote_close, awg_remote_open;

	int activeSites = 0;
	for(int site = 1; site <= maxSites; site++)
	{if(UF.Site.IsSiteActive(site)) activeSites++;}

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

			hw.AWGHR->set_relay_state(2*(rem_site-1)+100001, AWGHR_CH1_LS_GND | AWGHR_CH2_LS_GND, 0);
			hw.AWGHR->set_relay_state(2*(site-1)+100001, AWGHR_CH1_LS_GND | AWGHR_CH2_LS_GND, 0);
			UF.Site.DisableAllSites();
			UF.Site.EnableSite(rem_site);
			hw.awg->connect_awg(awg_remote_con);
			hw.AWGHR->set_relay_state(2*(rem_site-1)+100001, awg_remote_close, awg_remote_open);
			UF.Site.DisableSite(rem_site);
			UF.Site.EnableSite(site);
			hw.awg->connect_awg_remote_sense(awg_remote_con);
			hw.awg->connect_awg(awg_connection);
			hw.dig->connect(dig_connection);
			hw.AWGHR->set_relay_state(2*(site-1)+100001, awg_close | awg_remote_close, awg_open | awg_remote_open);
			hw.DIGHR->set_relay_state(2*(site-1)+100002, dig_close, dig_open);

			for(int site = 1; site <= maxSites; site++)
			{
				hw.AWGHR->get_relay_state(2*(site-1)+100001, awg_relay_mask); // site 1,3: alias.AWGHR_1, site 2,4: alias.AWGHR_5
				temp_mask = awg_relay_mask & 0xfff;
				awg_relay_states.set_site_pin_value(site, awg_chan, temp_mask);
				temp_mask = awg_relay_mask >> 12;
				awg_relay_states2.set_site_pin_value(site, awg_chan2, temp_mask);
				hw.DIGHR->get_relay_state(2*(site-1)+100002, dig_relay_mask); // site 1,3: alias.DIGHR_11, site 2,4: alias.DIGHR_19
				dig_relay_states.set_site_pin_value(site, dig_chan, dig_relay_mask);
			}
		}

		UF.Site.EnableAllSites();

		subtest++;

		for(int site = 1; site <= maxSites; site++)
		{
			sprintf(szNote, "awgCH1,Remote ABus");
			UF.DataLog.SetSubtestName( subtest, site, szNote);
		}

		smartDatalog(awg_relay_states, POWER_HEX, subtest, awg_chan, DATALOG_AVG, 1);

		subtest++;

		for(int site = 1; site <= maxSites; site++)
		{
			sprintf(szNote, "awgCH2,Remote ABus");
			UF.DataLog.SetSubtestName( subtest, site, szNote);
		}

		smartDatalog(awg_relay_states2, POWER_HEX, subtest, awg_chan2, DATALOG_AVG, 1);

		subtest++;

		for(int site = 1; site <= maxSites; site++)
		{
			sprintf(szNote, "digCH1,2,Remote ABus");
			UF.DataLog.SetSubtestName( subtest, site, szNote);
		}

		smartDatalog(dig_relay_states, POWER_HEX, subtest, dig_chan, DATALOG_AVG, 1);
	}

	// set defaults with true

	hw.awg->select_waveform( awg_chans, source_name);
	hw.dig->define_waveform(pin_group.DIGHR_ALL_GROUP, capture_name, 0x2000);
	hw.dig->select_waveform(pin_group.DIGHR_ALL_GROUP, capture_name);

	hw.awg->set_defaults(pin_group.AWGHR_CH1_GROUP, true);
	hw.dig->set_defaults(pin_group.DIGHR_CH1_GROUP, true);

		for(int site = 1; site <= maxSites; site++)
	{
		hw.AWGHR->get_relay_state(2*(site-1)+100001, awg_relay_mask); // site 1,3: alias.AWGHR_1, site 2,4: alias.AWGHR_5
		temp_mask = awg_relay_mask & 0xfff;
		awg_relay_states.set_site_pin_value(site, awg_chan, temp_mask);
		temp_mask = awg_relay_mask >> 12;
		awg_relay_states2.set_site_pin_value(site, awg_chan2, temp_mask);
		hw.DIGHR->get_relay_state(2*(site-1)+100002, dig_relay_mask); // site 1,3: alias.DIGHR_11, site 2,4: alias.DIGHR_19
		dig_relay_states.set_site_pin_value(site, dig_chan, dig_relay_mask);
	}

	subtest++;

	for(int site = 1; site <= maxSites; site++)
	{
		sprintf(szNote, "awgCH1,defaults(CH2)");
		UF.DataLog.SetSubtestName( subtest, site, szNote);
	}

	smartDatalog(awg_relay_states, POWER_HEX, subtest, awg_chan, DATALOG_AVG, 1);

	subtest++;

	for(int site = 1; site <= maxSites; site++)
	{
		sprintf(szNote, "awgCH2,defaults(CH2)");
		UF.DataLog.SetSubtestName( subtest, site, szNote);
	}

	smartDatalog(awg_relay_states2, POWER_HEX, subtest, awg_chan2, DATALOG_AVG, 1);

	subtest++;

	for(int site = 1; site <= maxSites; site++)
	{
		sprintf(szNote, "digCH1,2,defaults(CH2)");
		UF.DataLog.SetSubtestName( subtest, site, szNote);
	}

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

			hw.AWGHR->set_relay_state(2*(rem_site-1)+100001, AWGHR_CH1_LS_GND | AWGHR_CH2_LS_GND, 0);
			hw.AWGHR->set_relay_state(2*(site-1)+100001, AWGHR_CH1_LS_GND | AWGHR_CH2_LS_GND, 0);

			UF.Site.DisableAllSites();
			UF.Site.EnableSite(rem_site);
			hw.awg->connect_awg(awg_remote_con);
			hw.AWGHR->set_relay_state(2*(rem_site-1)+100001, awg_remote_close, awg_remote_open);
			UF.Site.DisableSite(rem_site);
			UF.Site.EnableSite(site);
			hw.AWGHR->set_relay_state(2*(site-1)+100001, AWGHR_CH1_AUX_N_LS | AWGHR_CH2_AUX_N_LS, AWGHR_CH1_LS_GND | AWGHR_CH2_LS_GND);
			hw.awg->connect_awg(awg_connection);
			hw.dig->connect(dig_connection);
			hw.AWGHR->set_relay_state(2*(site-1)+100001, awg_close , awg_open );
			hw.DIGHR->set_relay_state(2*(site-1)+100002, dig_close, dig_open);

			for(int site = 1; site <= maxSites; site++)
			{
				hw.AWGHR->get_relay_state(2*(site-1)+100001, awg_relay_mask); // site 1,3: alias.AWGHR_1, site 2,4: alias.AWGHR_5
				temp_mask = awg_relay_mask & 0xfff;
				awg_relay_states.set_site_pin_value(site, awg_chan, temp_mask);
				temp_mask = awg_relay_mask >> 12;
				awg_relay_states2.set_site_pin_value(site, awg_chan2, temp_mask);
				hw.DIGHR->get_relay_state(2*(site-1)+100002, dig_relay_mask); // site 1,3: alias.DIGHR_11, site 2,4: alias.DIGHR_19
				dig_relay_states.set_site_pin_value(site, dig_chan, dig_relay_mask);
			}
		}

		UF.Site.EnableAllSites();

		subtest++;

		for(int site = 1; site <= maxSites; site++)
		{
			sprintf(szNote, "awgCH1,Remote Aux");
			UF.DataLog.SetSubtestName( subtest, site, szNote);
		}

		smartDatalog(awg_relay_states, POWER_HEX, subtest, awg_chan, DATALOG_AVG, 1);

		subtest++;

		for(int site = 1; site <= maxSites; site++)
		{
			sprintf(szNote, "awgCH2,Remote Aux");
			UF.DataLog.SetSubtestName( subtest, site, szNote);
		}

		smartDatalog(awg_relay_states2, POWER_HEX, subtest, awg_chan2, DATALOG_AVG, 1);

		subtest++;

		for(int site = 1; site <= maxSites; site++)
		{
			sprintf(szNote, "digCH1,2,Remote Aux");
			UF.DataLog.SetSubtestName( subtest, site, szNote);
		}

		smartDatalog(dig_relay_states, POWER_HEX, subtest, dig_chan, DATALOG_AVG, 1);
	}

	smartDatalog(dig_relay_states, POWER_HEX, subtest, dig_chan, DATALOG_AVG, 1);

	// Set defaults CH1 pin group

	hw.awg->select_waveform( awg_chans, source_name);
	hw.dig->define_waveform(pin_group.DIGHR_ALL_GROUP, capture_name, 0x2000);
	hw.dig->select_waveform(pin_group.DIGHR_ALL_GROUP, capture_name);

	hw.awg->set_defaults(pin_group.AWGHR_CH1_GROUP);
	hw.dig->set_defaults(pin_group.DIGHR_CH1_GROUP);




	hw.dig->define_waveform(pin_group.DIGHR_ALL_GROUP, capture_name, 0x2000);

	// Set defaults CH2 pins group true

	hw.awg->set_defaults(pin.AWGHR_CH2_P);
	hw.dig->set_defaults(pin.DIGHR_CH2_P);

	// Set defaults CH1 pin group true

	hw.awg->set_defaults(pin_group.AWGHR_CH2_GROUP, true);
	hw.dig->set_defaults(pin_group.DIGHR_CH2_GROUP, true);

	// Set defaults CH1 pin group false

	hw.awg->set_defaults(pin_group.AWGHR_CH2_GROUP);
	hw.dig->set_defaults(pin_group.DIGHR_CH2_GROUP);

}
