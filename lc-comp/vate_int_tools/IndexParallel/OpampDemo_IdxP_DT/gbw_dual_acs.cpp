//==============================================================================
// gbw_dual_acs.cpp (User function)
//
//	void gbw_dual_acs_user_init(test_function& func)
//	void gbw_dual_acs(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "gbw_dual_acs.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void gbw_dual_acs_user_init(test_function& func)
{
	gbw_dual_acs_params *ours;
	ours = (gbw_dual_acs_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void gbw_dual_acs(test_function& func)
{
	// The two lines below must be the first two in the function.
	gbw_dual_acs_params *ours;
	ours = (gbw_dual_acs_params *)func.params;

	msDouble		TT(pin.DummyPin);
	TimeMarker_t	tm1,tm2;
	TimeValue_t		d1;
	tm1 = UF.Timer.GetTimeMarker(0);

	msDouble	GBWA(pin.A_OP_AC_CON);
	msDouble	GBWB(pin.B_OP_AC_CON);
	//msDouble	rms_out(pin_group.OP_AC_CON, ours->Nsamples);
	msDouble	rms_outA(pin.A_OP_AC_CON,ours->Nsamples);
	msDouble	rms_outB(pin.B_OP_AC_CON,ours->Nsamples);
	msDouble	rms_outAavg(pin.A_OP_AC_CON);
	msDouble	rms_outBavg(pin.B_OP_AC_CON);

	msDouble	poleAB(pin_group.INP_PINS);
	msDouble	zeroAB(pin_group.INP_PINS);
	msDouble	vforceAB(pin_group.INP_PINS);
	
	msDouble	amplitude(pin.AC_SIGNAL);
	msDouble	offset(pin.AC_SIGNAL);

	double		act_load;
	double		des_load = ours->Load;
	double		Fin = ours->Fin;

	msDouble	wanted_FS(pin.AC_SIGNAL);
	msDouble	actual_FS(pin.AC_SIGNAL);
	double		real_FS;
	int			site_idx = 0;

	//create or load sinewave from file 
	msBool		awgstatus(pin.AC_SIGNAL);
	msBool		isawgclipping(pin.AC_SIGNAL);
	char		Clock_Select  [20]	= {"INTERNAL"};
	char		Trigger_Select[20]	= {"IMMEDIATE"};

	double		temp_value;
	double		Fbp = 500e3, Fbp_3dB = 1.0;
	double		Fco_Base_lpf = 500e3;

	AWG_CLOCK_SRC_HANDLE_t	hClkSource;	
	AWG_TRIGGER_HANDLE_t	hTriggerSource;
	AWG_LPF_USAGE_e			lpf_usage = AWG_LPF_NOISE_REDUCTION; //AWG_LPF_RECONSTRUCTION;

	vforceAB	= ours->Vout_dc;
	poleAB		= ours->PoleStab;
	zeroAB		= ours->ZeroStab;
	act_load	= des_load;
	amplitude	= ours->Vin_ac;
	offset		= 0.0;

	//switch on DUT
	hw.vi->connect(pin_group.VPS_PINS);
	hw.vi->set_dc(pin.VPSP_F,ours->Vccp,VPSP_RNG);
	hw.vi->set_dc(pin.VPSN_F,ours->Vccn,VPSN_RNG);
	UF.Timer.Delay(2e-3);

	START_SITE_LOOP
		if (SiteI == 1){
			hw.OAL->close_mode(alias.OAL1,OAL_SERVO_LOOP);//DUT_NEG_ISO
			hw.OAL->close_mode(alias.OAL1,OAL_GND_POS_IN);//DUT_POS_ISO + IA_POS_IN
		} else {
			hw.OAL->close_mode(alias.OAL2,OAL_SERVO_LOOP);//DUT_NEG_ISO
			hw.OAL->close_mode(alias.OAL2,OAL_GND_POS_IN);//DUT_POS_ISO + IA_POS_IN
		}
	END_SITE_LOOP

	//set up ACS sampling rate and waveform number of samples
	wanted_FS = ours->sampling_frequency;
	hw.awg->set_sample_rate(pin.AC_SIGNAL,wanted_FS,actual_FS);//returns actual_FS

	START_SITE_LOOP
		actual_FS.get_site_pin_sample_value(SiteI,pin.AC_SIGNAL, 0, &real_FS);
	END_SITE_LOOP

	//select acs waveform
	hw.awg->select_waveform(pin.AC_SIGNAL, g_src_wave_name);
	hw.awg->set_output(pin.AC_SIGNAL, 0.0, 0.0);
	hw.awg->get_waveform_status(pin.AC_SIGNAL, awgstatus, isawgclipping);

	//setup acs internal clock source & ref clock
	if (0 == strcmp(Clock_Select, "INTERNAL")){	// Check Clock source
		hw.awg->config_clock_source_internal(hClkSource);
		hw.awg->set_ref_clock(pin.AC_SIGNAL, hClkSource);
	}else{
		hw.awg->config_clock_source_external(pin.AC_SIGNAL_CLK, real_FS, hClkSource);
		hw.awg->set_ref_clock(pin.AC_SIGNAL, hClkSource);
	}
	
	//re-pgm acs sampling rate
	hw.awg->set_sample_rate(pin.AC_SIGNAL,wanted_FS,actual_FS);//returns actual_FS

	//setup acs trigger source
	if (0 == strcmp(Trigger_Select, "SOFTWARE")){						// Check trigger source
		hw.awg->config_trigger_source_software(true, hTriggerSource);	//returns Software Trigger
	}else{
		hw.awg->config_trigger_source_software(false, hTriggerSource);	//returns CPU (Immediate) Trigger
	}

	//setup acs 500khz Low Pass Filter
	lpf_usage = AWG_LPF_NOISE_REDUCTION;//lpf_usage = AWG_LPF_RECONSTRUCTION;
	hw.awg->set_filter_lpf(pin.AC_SIGNAL, Fco_Base_lpf, lpf_usage);// Sets Fixed LPF

	//setup acs pattern loop and filter
	hw.awg->set_loop_mode(pin.AC_SIGNAL, AWG_LOOP_CONTINUOUS);

	//connect the acs to loadboard and set level
	hw.awg->connect_awg(pin.AC_SIGNAL);
	hw.awg->set_output(pin.AC_SIGNAL, 0.2, 0.0);//just looking
	hw.awg->start_awg(pin.AC_SIGNAL);			//workaround

	amplitude =  amplitude*2;						//new acs model pgm'd in ptp
	hw.awg->set_output(pin.AC_SIGNAL,amplitude,offset);
	UF.Timer.Delay(5e-3);
	hw.relay->close(pin.RLY_CONNECT_AC);			//conn acs to dut via k12, 22 on loadboard
	UF.Timer.Delay(1e-3);

	//connect load
	hw.opamp->connect_load(pin_group.OUT_PINS,act_load,des_load);//DUT_OUT + CH1_DUT_OUT

	//set DUT output voltage
	//switch on DUT
	//hw.vi->connect(pin_group.VPS_PINS);
	//hw.vi->set_dc(pin.VPSP_F,ours->Vccp,VPSP_RNG);
	//hw.vi->set_dc(pin.VPSN_F,ours->Vccn,VPSN_RNG);
	//UF.Timer.Delay(2e-3);

	hw.opamp->setup_gain_bandwidth_test(pin_group.INP_PINS,poleAB,zeroAB,vforceAB);

	// Channel A
		START_SITE_LOOP
			if(SiteI == FIRST_SITE){
				hw.OAL->open_mode(alias.OAL1,OAL_GND_POS_IN);		//IA_POS_IN + DUT_POS_ISO
			}else if(SiteI == LAST_SITE){
				hw.OAL->open_mode(alias.OAL2,OAL_GND_POS_IN);		//IA_POS_IN + DUT_POS_ISO
			}
		END_SITE_LOOP
		//prepare to measure the rms of DUT output - section A
		hw.rms_meter->connect_meter(pin.A_OP_AC_CON);					//ACS RMS meter in
		hw.rms_meter->setup_ac_coupled_measurement(pin.A_OP_AC_CON,1.0);
		UF.Timer.Delay(ours->MeasDelay*3);

		//measure the rms of DUT output-section A
		hw.rms_meter->measure_rms(pin.A_OP_AC_CON,rms_outA);			//Vpk = 70mv ... Vrms = 49mv
		hw.rms_meter->disconnect_meter(pin.A_OP_AC_CON);				//ACS RMS meter in

		// Channel B
		hw.rms_meter->connect_meter(pin.B_OP_AC_CON);					 //ACS RMS meter in
		hw.rms_meter->setup_ac_coupled_measurement(pin.B_OP_AC_CON,1.0);//prepare to measure the rms of DUT output - section B
		UF.Timer.Delay(ours->MeasDelay*3);

		//measure the rms of DUT output-section B
		hw.rms_meter->measure_rms(pin.B_OP_AC_CON,rms_outB);			//Vpk = 70mv ... Vrms = 49mv
		hw.rms_meter->disconnect_meter(pin.B_OP_AC_CON);				//ACS RMS meter in

		START_SITE_LOOP
			//calc ave rms value for chan a & b 
			rms_outA.get_avg(SiteI,pin.A_OP_AC_CON,&temp_value);
			rms_outAavg.set_site_pin_value(SiteI,pin.A_OP_AC_CON,temp_value);

			rms_outB.get_avg(SiteI,pin.B_OP_AC_CON,&temp_value);
			rms_outBavg.set_site_pin_value(SiteI,pin.B_OP_AC_CON,temp_value);
		END_SITE_LOOP

	amplitude = amplitude/2.0;//pgm'd ptp in new acs model, used to be pgm'd in peak
	GBWA = Fin * rms_outAavg /(amplitude/pow(2,0.5));
	GBWB = Fin * rms_outBavg /(amplitude/pow(2,0.5));

	smartDatalog(GBWA, POWER_MEGA, 1, pin.A_OP_AC_CON, DATALOG_AVG);
	smartDatalog(GBWB, POWER_MEGA, 2, pin.B_OP_AC_CON, DATALOG_AVG);

	//***************************************
	InstrumentSetup(); 
	//***************************************
	hw.awg->set_filter_none(pin.AC_SIGNAL);
	hw.awg->set_output(pin.AC_SIGNAL,0,0);
	hw.awg->stop_awg(pin.AC_SIGNAL);
	hw.awg->disconnect_awg(pin.AC_SIGNAL);

	// reset OAL
	START_SITE_LOOP
		if (SiteI ==1){
			hw.OAL->open_relay(alias.OAL1,OAL_LOAD_SHORT);
			hw.OAL->open_relay(alias.OAL1,OAL_DUT_OUT_OUT);
			hw.OAL->open_relay(alias.OAL1,OAL_CH1_OUT_OUT);
			hw.OAL->open_relay(alias.OAL1,OAL_OUT_TO_RMS);
			hw.OAL->open_relay(alias.OAL1,OAL_CH1_RMS_METER);
		}else{
			hw.OAL->open_relay(alias.OAL2,OAL_LOAD_SHORT);
			hw.OAL->open_relay(alias.OAL2,OAL_DUT_OUT_OUT);
			hw.OAL->open_relay(alias.OAL2,OAL_CH1_OUT_OUT);
			hw.OAL->open_relay(alias.OAL2,OAL_OUT_TO_RMS);
			hw.OAL->open_relay(alias.OAL2,OAL_CH1_RMS_METER);
		}
	END_SITE_LOOP

	if(ours->Load>0.0)
		hw.opamp->disconnect_load(pin_group.OUT_PINS);

	hw.relay->open(pin.RLY_CONNECT_AC);

	tm2=UF.Timer.GetTimeMarker(0);
	d1 = UF.Timer.TimeMarkerDelta(tm1,tm2);
	TT=d1;
	smartDatalog(TT, POWER_MILLI, 3, pin.DummyPin);	
}
