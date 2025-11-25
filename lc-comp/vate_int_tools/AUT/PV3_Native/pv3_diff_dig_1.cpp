//==============================================================================
// pv3_diff_dig_1.cpp (User function)
//
//	void pv3_diff_dig_1_user_init(test_function& func)
//	void pv3_diff_dig_1(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "pv3_diff_dig_1.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void pv3_diff_dig_1_user_init(test_function& func)
{
	pv3_diff_dig_1_params *ours;
	ours = (pv3_diff_dig_1_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void pv3_diff_dig_1(test_function& func)
{
	// The two lines below must be the first two in the function.
	pv3_diff_dig_1_params *ours;
	ours = (pv3_diff_dig_1_params *)func.params;

	TimeMarker_t tmz = UF.Timer.GetTimeMarker(0);// Time Marker tmz reference
	msDouble TT(pin.DummyPin);

//***disconnect XVI from resistor****
	hw.vi->disconnect(pin_group.allpins);
//***********************************
	BOOL api_OK = false;
	msBool status(pin.RH_s);

//---initiate cap bank charging
	hw.vi->gate_off(pin_group.R);

	//hw.PV3->curr_compensation(alias.IPULSE_1, PV3_CURR_FAST); 
	hw.PV3->curr_compensation(alias.IPULSE_2, PV3_CURR_FAST); 
	hw.PV3->curr_compensation(alias.IPULSE_3, PV3_CURR_FAST); 
	//hw.PV3->curr_compensation(alias.IPULSE_4, PV3_CURR_FAST); 

	hw.vi->connect_high(pin_group.RH);
	hw.vi->connect_low (pin_group.RL);
	UF.Timer.Delay(1e-3);

	api_OK = hw.vi->setup_gate(pin.RH_f, ours->dut_v, 40, ours->dut_i, 100, 300e-6, 0.2);
	if (!api_OK) printf("API not OK \n");


	/////////////////////////////////////////////////////////////////////////////
	//                              Setup XVI here                             //
	/////////////////////////////////////////////////////////////////////////////
	hw.XVI->initialize(alias.DIG);
	hw.XVI->set_sample_frequency(alias.DIG, 200e3);
	hw.vi->connect(pin_group.R_DIG);// XVI is connecting
	hw.vi->disable_alarm_checking();

	//***turn PV3 on and measure differential with XVI*******************************
	msDouble RH_rslt(pin.RH_DIG_s, 1024);

	api_OK = hw.vi->is_instrument_ready(pin.RH_s, 200e-3, status);
	if (!api_OK) printf("API not OK \n");

	hw.vi->set_dc(pin_group.RH_DIG,  6, 10, 0.3e-6, 30e-6);// XVI
//	hw.vi->set_dc(pin_group.RH_DIG,  6, 10, 0.3e-6, 30e-6);// XVI
	hw.vi->measure_diff_voltage(pin.RH_DIG_s, pin.RL_DIG_s, RH_rslt, 10, ours->delay_10us/10e6);// dummy XVI meas
	
	api_OK = hw.vi->gate_on(pin.RH_f);// turn on PV3
	hw.vi->measure_diff_voltage(pin.RH_DIG_s, pin.RL_DIG_s, RH_rslt, 10, ours->delay_10us/10e6);// XVI meas
	hw.vi->gate_off(pin.RH_f);

	//****determine max amplitude 
	// by 1_ RH_rslt.get_max(), or 2_ directly by smartDatalog, or 3_ by DSP:

	msWaveForm pulse(pin.RH_DIG_s, 1024, RRECT, "pulse");
	msDouble_to_msWF(RH_rslt, &pulse);
	pulse.set_x_scale(1/ours->sample_rate);

	msDouble minval(pin.RH_DIG_s), maxval(pin.RH_DIG_s);
	msInt minloc(pin.RH_DIG_s), maxloc(pin.RH_DIG_s);
	
	min_max_meas(pulse, RRECT, &minval, &maxval, &minloc, &maxloc); 

	//--- Vmax datalog the results
	//smartDatalog(msRSLT,     POWER_UNIT,  1, pin.RH_DIG_s, DATALOG_MAX, 5);// shortest way

	smartDatalog(maxval,     POWER_UNIT,  1, pin.RH_DIG_s, DATALOG_AVG, 5);

		
//****measure Settling time usingg DSP @ sample rate resolution**********
	msDouble msRSLT(pin.DummyPin, 11);// was 11. work around till spr fix
	double tlevel[3] = {0.1, 0.5, 0.9};// slew 10% to 90%, pw 50% to 50%

	pulse_meas(pulse, RRECT, 0, (ours->count-1)/ours->sample_rate, DSP_MEAN, 2, tlevel, &msRSLT);
	// msRSLT array to wfRSLT
	msWaveForm wfRSLT(pin.DummyPin, 11, RRECT, "wfRSLT");// was 11. work around till spr fix
	msDouble_to_msWF(msRSLT, &wfRSLT);
	pulse.set_x_scale(1);
	
	// Extract element 2 of msRSLT: Rise
	msDouble Rise(pin.DummyPin);
	read_value(wfRSLT, 1, &Rise);
/*
	double value;
	// Extract element 2 of msRSLT
	START_SERIALIZATION
	msRSLT.get_site_pin_sample_value(SiteI, pin.DummyPin, 1, &value);
	Rise.set_site_pin_value(SiteI, pin.DummyPin, value );
	END_SERIALIZATION
*/
	smartDatalog(Rise,  POWER_MICRO, 2, pin.DummyPin, DATALOG_AVG, 5);
	
//****measure Pulse width************

	// Extract element 11 of msRSLT: 
	msDouble PW(pin.DummyPin);
//	read_value(wfRSLT,  8, &PW);
//	read_value(wfRSLT,  9, &PW);
	read_value(wfRSLT, 10, &PW);
/*
	double value;
	START_SERIALIZATION
	msRSLT.get_site_pin_sample_value(SiteI, pin.DummyPin, 10, &value);
	PW.set_site_pin_value(SiteI, pin.DummyPin, value );
	END_SERIALIZATION
*/
	smartDatalog(PW,  POWER_MICRO, 3, pin.DummyPin, DATALOG_AVG, 5);

	
//***turn PV3 off******************************************
	hw.vi->disconnect(pin_group.R);

//***disconnect XVI*****************************************
	hw.vi->disconnect(pin_group.R_DIG);
	UF.Timer.Delay(0.5e-3);
	TT  = UF.Timer.ElapsedTime(tmz); // Read elapsed time from tmz
	smartDatalog(TT, POWER_MILLI, 4, pin.DummyPin, DATALOG_AVG);

}
