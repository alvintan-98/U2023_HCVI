//==============================================================================
// gbw_dual.cpp (User function)
//
//	void gbw_dual_user_init(test_function& func)
//	void gbw_dual(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "gbw_dual.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void gbw_dual_user_init(test_function& func)
{
	gbw_dual_params *ours;
	ours = (gbw_dual_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void gbw_dual(test_function& func)
{
	// The two lines below must be the first two in the function.
	gbw_dual_params *ours;
	ours = (gbw_dual_params *)func.params;

	int total_tested;
	UF.DataLog.GetTotalTested(total_tested);
	msDouble TT(pin.DummyPin);
	TimeMarker_t tm1,tm2;
	TimeValue_t d1;
	tm1 = UF.Timer.GetTimeMarker(0);

	//kb
	opamp_close_relay(OAL_EXT_RLY_DRV);

	hw.rms_meter->reset();

	msDouble GBWA(pin.A_OP_AC_CON);
	msDouble GBWB(pin.B_OP_AC_CON);
	msDouble rms_outA(pin.A_OP_AC_CON,ours->Nsamples);
	msDouble rms_outB(pin.B_OP_AC_CON,ours->Nsamples);
	msDouble rms_outAavg(pin.A_OP_AC_CON);
	msDouble rms_outBavg(pin.B_OP_AC_CON);

	msDouble poleA(pin.A_INP);
	msDouble zeroA(pin.A_INP);
	msDouble poleB(pin.B_INP);
	msDouble zeroB(pin.B_INP);
	msDouble vforceA(pin.A_INP);
	msDouble vforceB(pin.B_INP);
	
	vforceA = vforceB = ours->Vout_dc;
	poleA = poleB = ours->PoleStab;
	zeroA = zeroB = ours->ZeroStab;

	msDouble load(pin_group.OUT_PINS);
	double act_load;
	double des_load = ours->Load;
	act_load = des_load;

	msDouble amplitude(pin.AC_SIGNAL);
	amplitude = ours->Vin_ac;
	double Fin = ours->Fin;

	opamp_close_mode(OAL_SERVO_LOOP); //kb
	opamp_close_mode(OAL_GND_POS_IN); //kb

	//kb hw.relay->close(pin.RLY_CONNECT_AC);
	UF.Timer.Delay(1e-3);

	//connect load
	hw.opamp->connect_load(pin.A_OUT,act_load,des_load);
	hw.opamp->connect_load(pin.B_OUT,act_load,des_load);
	//set DUT output voltage
	//switch on DUT

	hw.vi->set_dc(pin.VPSP_F,ours->Vccp,10e-3);
	hw.vi->set_dc(pin.VPSN_F,ours->Vccn,15e-3);

	hw.opamp->setup_gain_bandwidth_test(pin.A_INP,poleA,zeroA,vforceA);
	hw.opamp->setup_gain_bandwidth_test(pin.B_INP,poleB,zeroB,vforceB);

	opamp_open_mode(OAL_GND_POS_IN); //kb
	START_SERIALIZATION
		//if(SiteI == LAST_SITE) GEO


		hw.rms_meter->connect_meter(pin.A_OP_AC_CON);					//ACS RMS meter in
		//prepare to measure the rms of DUT output - section A
		hw.rms_meter->setup_ac_coupled_measurement(pin.A_OP_AC_CON,1.0);
		UF.Timer.Delay(ours->MeasDelay);
		//measure the rms of DUT output-section A
		hw.rms_meter->measure_rms(pin.A_OP_AC_CON,rms_outA);
		hw.rms_meter->disconnect_meter(pin.A_OP_AC_CON);					//ACS RMS meter in

		//// Channel B
		hw.rms_meter->connect_meter(pin.B_OP_AC_CON);					//ACS RMS meter in
		hw.rms_meter->setup_ac_coupled_measurement(pin.B_OP_AC_CON,1.0);	//prepare to measure the rms of DUT output - section B
		UF.Timer.Delay(ours->MeasDelay);

		//measure the rms of DUT output-section B
		hw.rms_meter->measure_rms(pin.B_OP_AC_CON,rms_outB);
		hw.rms_meter->disconnect_meter(pin.B_OP_AC_CON);				//ACS RMS meter in

		//if(SiteI == LAST_SITE) GEO

	END_SERIALIZATION
	opamp_close_mode(OAL_GND_POS_IN); //kb
	double temp_value;
	for(int ISite = FIRST_SITE;ISite <= LAST_SITE;ISite++)
	{
		rms_outA.get_avg(ISite,pin.A_OP_AC_CON,&temp_value);
		rms_outAavg.set_site_pin_value(ISite,pin.A_OP_AC_CON,temp_value);
		rms_outB.get_avg(ISite,pin.B_OP_AC_CON,&temp_value);
		rms_outBavg.set_site_pin_value(ISite,pin.B_OP_AC_CON,temp_value);
	}

	GBWA = Fin * rms_outAavg /(amplitude/pow(2,0.5));
	GBWB = Fin * rms_outBavg /(amplitude/pow(2,0.5));

	opamp_open_relay(OAL_LOAD_SHORT); //kb
	opamp_open_relay(OAL_DUT_OUT_OUT); //kb
	opamp_open_relay(OAL_CH1_OUT_OUT); //kb

	opamp_open_relay(OAL_OUT_TO_RMS); //kb
	opamp_open_relay(OAL_CH1_RMS_METER); //kb

	opamp_open_relay(OAL_DUT_POS_OUT); //kb disconnect ACS signal
	opamp_open_relay(OAL_CH1_POS_OUT); //kb disconnect ACS signal

	hw.opamp->reset();
	//Power down DUT
	hw.vi->set_dc(pin.VPSP_F,0.0,10e-3);
	hw.vi->set_dc(pin.VPSN_F,0.0,15e-3);
	UF.Timer.Delay(1e-3);
	//reset used resources
	hw.vi->set_dc(pin.VPSP_F,0.0,100e-6);
	hw.vi->set_dc(pin.VPSN_F,0.0,100e-6);

	if(ours->Load>0.0)
		hw.opamp->disconnect_load(pin_group.OUT_PINS);

	//kb hw.relay->open(pin.RLY_CONNECT_AC);

	smartDatalog(GBWA, POWER_MEGA, 1, pin.A_OP_AC_CON, DATALOG_AVG);
	smartDatalog(GBWB, POWER_MEGA, 2, pin.B_OP_AC_CON, DATALOG_AVG);

	tm2=UF.Timer.GetTimeMarker(0);
	d1 = UF.Timer.TimeMarkerDelta(tm1,tm2);
	TT=d1;
	smartDatalog(TT, POWER_MILLI, 3, pin.DummyPin);	
}
