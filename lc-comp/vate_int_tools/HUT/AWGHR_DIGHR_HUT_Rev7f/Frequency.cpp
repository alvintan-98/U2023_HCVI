//==============================================================================
// Frequency.cpp (User function)
//
//	void Frequency_user_init(test_function& func)
//	void Frequency(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Frequency.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Frequency_user_init(test_function& func)
{
	Frequency_params *ours;
	ours = (Frequency_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Frequency(test_function& func)
{
	// The two lines below must be the first two in the function.
	Frequency_params *ours;
	ours = (Frequency_params *)func.params;
///* // no_ddp
	int test_frequency = ours->P_Clock_Frequency; // 1000000 Hz
	int output_mode;
	msDouble freq_AWGHR_P_clock(pin.AWGHR_PCLK);
	msDouble freq_DIGHR_P_clock(pin.DIGHR_PCLK);

	// Sinewave
	output_mode = 0;

	DUT_Clock_Test(pin.AWGHR_PCLK,
					output_mode, // 0 - Sinewave, 1 - Squarewave, 
					test_frequency,
					freq_AWGHR_P_clock);

	DUT_Clock_Test(pin.DIGHR_PCLK,
					output_mode, // 0 - Sinewave, 1 - Squarewave, 
					test_frequency,
					freq_DIGHR_P_clock);

	// Datalog

	smartDatalog(freq_AWGHR_P_clock, POWER_UNIT, 1, pin.AWGHR_PCLK, DATALOG_AVG, 1);
	smartDatalog(freq_DIGHR_P_clock, POWER_UNIT, 3, pin.DIGHR_PCLK, DATALOG_AVG, 1);

	// Squarewave
	output_mode = 1;

	DUT_Clock_Test(pin.AWGHR_PCLK,
					output_mode, // 0 - Sinewave, 1 - Squarewave, 
					test_frequency,
					freq_AWGHR_P_clock);

	DUT_Clock_Test(pin.DIGHR_PCLK,
					output_mode, // 0 - Sinewave, 1 - Squarewave, 
					test_frequency,
					freq_DIGHR_P_clock);

	// Datalog

	smartDatalog(freq_AWGHR_P_clock, POWER_UNIT, 2, pin.AWGHR_PCLK, DATALOG_AVG, 1);
	smartDatalog(freq_DIGHR_P_clock, POWER_UNIT, 4, pin.DIGHR_PCLK, DATALOG_AVG, 1);

	int ddp_chan = pin.DDP_AWG_PCLK;

	char sine_source_name[80];
	strcpy(sine_source_name, ours->Source_Waveform);

	double ampl_s = ours->Source_Amp;
	double offset_s = ours->Soursce_Offset;

	int filter_s = ours->Source_Filter; // 1:2:3:4

	int maxSites;
	UF.Site.GetSiteCount(maxSites);
	for(int site = 1; site <= maxSites; site++)
	{
		hw.AWGHR->initialize(2*(site-1)+100001, 0); // site 1: alias.AWGHR_11, ...
	}

	// Base parameters of generator

	int awg_chan;
    double	Fs_s = 768000;		// Converter Sample Rate (Fs) for AWGHR
    UINT32	N_s = 102400;		// Number of Samples (N) for AWGHR

	char source_name[80];
	strcpy(source_name, ours->Source_Waveform);

	char wave_path[80];
	strcpy(wave_path, source_name);
	strcat(wave_path, ".awav");

	msDouble freq_AWGHR(pin.DummyPin);
	int awg_close, awg_open;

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
		int activeSites = 0;
		for(int site = 1; site <= maxSites; site++)
		{
			if(UF.Site.IsSiteActive(site))
			{
				source_data.LoadFromFile(site, awg_chan, wave_path);
				activeSites ++ ;
			}
		}
		hw.awg->load_waveform(awg_chan, source_data);
		hw.awg->set_loop_mode(awg_chan, AWG_LOOP_CONTINUOUS);

		Setup_awg(1, awg_chan, Fs_s, filter_s, ampl_s, offset_s, source_name, "INT", "CPU", false);

		DTMU_ARM_HANDLE hDTMU_Arm;
		DTMU_TRIGGER_HANDLE hDTMU_Start;
		COMPARATOR_ID_e cID = VOH;
		SLOPE_e slope = SLOPE_POSITIVE;
		double maxExpectedFrequency = ours->Expected_frequency;
		double apertureTime = ours->Aperture_time;
		double timeout = ours->Timeout;
		msDouble freq_immed(ddp_chan);

		msInt dtmu_status(ddp_chan);
		int i_max = 10;
		double frequency, freq_aver;

		hw.ddp->set_pin_control(ddp_chan, PIN_STATE_CONTROL_PROGRAM, DRIVE_STATE_HI_Z);
		hw.ddp->set_compare_levels(ddp_chan, 0.5, 0.1);
		//hw.ddp->set_load_levels(ddp_chan, 0.02, 0.02, 1.0); 

		hw.ddp->dtmu_arm_immediate(hDTMU_Arm);
		hw.ddp->dtmu_start(ddp_chan, cID, slope, hDTMU_Start);

		START_SERIALIZATION

		//hw.ddp->connect(ddp_chan);
		//hw.DPC->open_relay(alias.DPC16, 0x000000000000);

		// blank 	ABUS3 	ABUS1 	PMU 	BUS<16..1> 	DUT<16..1> 	DRIVER<16..1> 
		if(SiteI==1)
		{
			if(chan) hw.DPC->close_relay(alias.DPC16, 0x4000100000001);  // ABUS1, BUS<1>, DRIVER<1> 
			else	 hw.DPC->close_relay(alias.DPC16, 0x2000100000001);  // ABUS1, BUS<1>, DRIVER<1> 
		}
		if(SiteI==2)
		{
			if(chan) hw.DPC->close_relay(alias.DPC18, 0x4000100000001);  // ABUS1, BUS<1>, DRIVER<1> 
			else	 hw.DPC->close_relay(alias.DPC18, 0x2000100000001);  // ABUS1, BUS<1>, DRIVER<1> 
		}
		if(SiteI==3)
		{
			if(chan) hw.DPC->close_relay(alias.DPC18, 0x4020000000200);  // ABUS1, BUS<1>, DRIVER<1> 
			else	 hw.DPC->close_relay(alias.DPC18, 0x2020000000200);  // ABUS1, BUS<1>, DRIVER<1> 
		}
		
		hw.AWGHR->set_relay_state(2*(SiteI-1)+100001, awg_close, awg_open);

		freq_aver = 0;
		for(int i = 1; i <= i_max; i++)
		{
			hw.ddp->reset_dtmu();
			hw.ddp->dtmu_setup_frequency_measurement(hDTMU_Arm, hDTMU_Start, maxExpectedFrequency, apertureTime);
			hw.ddp->dtmu_read(timeout, freq_immed, dtmu_status);
			freq_immed.get_site_pin_sample_value(SiteI, ddp_chan, 0, &frequency);
			freq_aver += frequency;
		}

		freq_AWGHR.set_site_pin_value(SiteI, pin.DummyPin, freq_aver/i_max);
		//hw.ddp->disconnect(ddp_chan);
		if(SiteI==1)
		{
			if(chan) hw.DPC->open_relay(alias.DPC16, 0x4000100000001);  // ABUS1, BUS<1>, DRIVER<1> 
			else	 hw.DPC->open_relay(alias.DPC16, 0x2000100000001);  // ABUS1, BUS<1>, DRIVER<1> 
		}
		if(SiteI==2)
		{
			if(chan) hw.DPC->open_relay(alias.DPC18, 0x4000100000001);  // ABUS1, BUS<1>, DRIVER<1> 
			else	 hw.DPC->open_relay(alias.DPC18, 0x2000100000001);  // ABUS1, BUS<1>, DRIVER<1> 
		}
		if(SiteI==3)
		{
			if(chan) hw.DPC->open_relay(alias.DPC18, 0x4020000000200);  // ABUS1, BUS<1>, DRIVER<1> 
			else	 hw.DPC->open_relay(alias.DPC18, 0x2020000000200);  // ABUS1, BUS<1>, DRIVER<1> 
		}

		hw.AWGHR->set_relay_state(2*(SiteI-1)+100001, awg_open, awg_close);

		//disconnect();
		END_SERIALIZATION

		// Datalog

		smartDatalog(freq_AWGHR, POWER_UNIT, 5 + chan, pin.DummyPin, DATALOG_AVG, 1);
	}
}
