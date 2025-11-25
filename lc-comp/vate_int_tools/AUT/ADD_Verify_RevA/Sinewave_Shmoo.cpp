//==============================================================================
// Sinewave_Shmoo.cpp (User function)
//
//	void Sinewave_Shmoo_user_init(test_function& func)
//	void Sinewave_Shmoo(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Sinewave_Shmoo.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Sinewave_Shmoo_user_init(test_function& func)
{
	Sinewave_Shmoo_params *ours;
	ours = (Sinewave_Shmoo_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Sinewave_Shmoo(test_function& func)
{
	// The two lines below must be the first two in the function.
	Sinewave_Shmoo_params *ours;
	ours = (Sinewave_Shmoo_params *)func.params;

#define    NUM_SRC_SAMPLES 102400
#define    NUM_MSR_SAMPLES 65536

	int config; // 1:2:3
				// 1 - SE+ 
				// 2 - SE-
				// 3 - Config_Balanced
	int	awg_chan = pin.AWGHR_CH1_P,
		dig_chan = pin.DIGHR_CH1_P,
		awg_chans = pin_group.AWGHR_CH1_GROUP,
		dig_chans = pin_group.DIGHR_CH1_GROUP;

	char src_wave_name[80];
	strcpy(src_wave_name, "SineWave_Shmoo"); //ours->Source_Waveform);

	double ampl_Vp  = ours->Source_Amp;
	double ampl_Vpp = ampl_Vp * 2.0;

	int src_filter = 4; // 4 Bypass
						// 1 = Reconstruction, 2 = Noise Reduction, 3 = 1Khz BandPass, 4 = Bypass

	double common_offset = 0.0; // 0V
	double maxv_m = 6.0; // 6V
 
	int msr_filter = 2; // Bypass
						// 1 = AntiAlias, 2 = Noise Reduction, 3 = Bypass

	bool ana_bus_loop = false; // ours->Connection_ABUS;


	if(!ana_bus_loop) // DUT connection
	{
		hw.CBITS->initialize(alias.CBITS);
		hw.relay->close(pin_group.CBITS1_4);
		//hw.relay->close(pin.CBIT2);
	}


	if (Initialize_DSP)
	{
		Initialize_DSP_Brds();
	}
	hw.dig->release_all_waveforms(dig_chans);

	// Load waveform

    UINT32	N_s = NUM_SRC_SAMPLES;	// Number of Samples (N) for AWGHR
	msWaveForm source_data(awg_chan, N_s, RRECT, src_wave_name);
/*
	char wave_path[30];
//	strcpy(wave_path, ours->Source_WF);

	strcpy(wave_path, src_wave_name);
	strcat(wave_path, ".awav");

	int activeSites = 0;
	for(int site = 1; site <= maxSites; site++)
	{
		if(UF.Site.IsSiteActive(site))
		{
			source_data.LoadFromFile(site, awg_chan, wave_path);
			activeSites ++ ;
		}
	}
*/
double src_offset = 0;
double src_phase = 0;
double temp;
	for (int i = 0; i < int(N_s); i++)
	{
		temp = src_offset + ampl_Vp * sin(2 * PI * i * ours->MBin / N_s + src_phase);
		START_SERIALIZATION
			source_data.set_site_pin_sample_value(SiteI, awg_chan, i, temp);
		END_SERIALIZATION
	}

	hw.awg->load_waveform(awg_chan, source_data);

	hw.awg->set_loop_mode(awg_chan, AWG_LOOP_CONTINUOUS);

	char cap_wave_name[20] = "dighr_wf_name"; //shmoo_cap_name";

    UINT32	N_m = NUM_MSR_SAMPLES;	// Number of Samples (N) for DIGHR
	hw.dig->define_waveform(dig_chans, cap_wave_name, N_m);

	// Single ended positive

	config = 1; // SE+
	awg_chans = pin.AWGHR_CH1_P;
	dig_chans = pin.DIGHR_CH1_P;

//	config = 3; // Balanced
//	awg_chans = pin_group.AWGHR_CH1_GROUP;
//	dig_chans = pin_group.DIGHR_CH1_GROUP;
//	awg_chan = awg_chans;
//	dig_chan = dig_chans;
	awg_chan = pin.AWGHR_CH1_P;
	dig_chan = pin.DIGHR_CH1_P;

	msDouble freq_Shmoo(dig_chan);
	msDouble gain_Shmoo(dig_chan);
	msDouble thd_Shmoo(dig_chan);
	msDouble sinad_Shmoo(dig_chan);
	msDouble snr_Shmoo(dig_chan);
	msDouble sfdr_Shmoo(dig_chan);
	msDouble offset_Shmoo(dig_chan);

	HR_loopback_eval_J(config, awg_chans, ampl_Vp, common_offset, src_filter, src_wave_name,
							config, dig_chans, ours->MBin, maxv_m, common_offset, 2, msr_filter, // No Notch
							ana_bus_loop,
							freq_Shmoo, gain_Shmoo, thd_Shmoo, sinad_Shmoo, snr_Shmoo, sfdr_Shmoo, offset_Shmoo);

	// Datalog

	smartDatalog(freq_Shmoo, POWER_UNIT, 1, dig_chan, DATALOG_AVG, 1);
	smartDatalog(gain_Shmoo, POWER_UNIT, 2, dig_chan, DATALOG_AVG, 1);
	smartDatalog(thd_Shmoo, POWER_UNIT, 3, dig_chan, DATALOG_AVG, 1);
	smartDatalog(sinad_Shmoo, POWER_UNIT, 4, dig_chan, DATALOG_AVG, 1);
	smartDatalog(snr_Shmoo, POWER_UNIT, 5, dig_chan, DATALOG_AVG, 1);
	smartDatalog(sfdr_Shmoo, POWER_UNIT, 6, dig_chan, DATALOG_AVG, 1);





}
