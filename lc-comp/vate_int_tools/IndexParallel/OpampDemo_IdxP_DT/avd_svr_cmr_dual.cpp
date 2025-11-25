//==============================================================================
// avd_svr_cmr_dual.cpp (User function)
//
//	void avd_svr_cmr_dual_user_init(test_function& func)
//	void avd_svr_cmr_dual(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "avd_svr_cmr_dual.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void avd_svr_cmr_dual_user_init(test_function& func)
{
	avd_svr_cmr_dual_params *ours;
	ours = (avd_svr_cmr_dual_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void avd_svr_cmr_dual(test_function& func)
{
	// The two lines below must be the first two in the function.
	avd_svr_cmr_dual_params *ours;
	ours = (avd_svr_cmr_dual_params *)func.params;

	msDouble TT(pin.DummyPin);
	TimeMarker_t tm1,tm2;
	TimeValue_t d1;
	tm1 = UF.Timer.GetTimeMarker(0);

	//result variables
	msDouble AVD_res(pin_group.INP_PINS);
	msDouble SVR_res(pin_group.INP_PINS);
	msDouble CMR_res(pin_group.INP_PINS);

	//setup variables
	msDouble pole(pin_group.INP_PINS);
	msDouble zero(pin_group.INP_PINS);
	msDouble load(pin_group.INP_PINS);
	msDouble irange(pin_group.INP_PINS);
	msDouble Vin_meas1(pin_group.INP_PINS, ours->Nsamples);
	msDouble Vin_meas2(pin_group.INP_PINS, ours->Nsamples);
	msDouble vforce(pin_group.INP_PINS);

	//variables use for calculation
	msDouble Vin_diff(pin_group.INP_PINS,ours->Nsamples);
	msDouble Vin_diffavg(pin_group.INP_PINS);
	double	 temp_value;

	pole	= ours->PoleStab;
	zero	= ours->ZeroStab;
	load	= ours->Load;
	irange	= 10e-3;

	//initialize DUT output voltage
	hw.opamp->force(pin_group.OUT_PINS,0.0);

	//switch on DUT
	hw.vi->connect(pin_group.VPS_PINS);
	hw.vi->set_dc(pin.VPSP_F,ours->Vccp,VPSP_RNG);
	hw.vi->set_dc(pin.VPSN_F,ours->Vccn,VPSN_RNG);
	hw.opamp->set_compensation(pin_group.INP_PINS,pole,zero);
	UF.Timer.Delay(2e-3);
	//===
	//AVD
	//===
	//set DUT output voltage
	vforce = -ours->AVD_Vout_swing/2;
	//Measure Vin
	hw.opamp->measure_avd(pin_group.INP_PINS, pole, zero, vforce, irange, ours->MeasDelay, Vin_meas1, load);//Vin_meas1(pins INP_A, INP_B);

	//set DUT output voltage
	vforce = ours->AVD_Vout_swing/2;
	//Measure Vin
	hw.opamp->measure_avd(pin_group.INP_PINS, pole, zero, vforce, irange, ours->MeasDelay, Vin_meas2, load);
	//Calculate AVD
	//Vin_diff = Vin_meas2 - Vin_meas1;

	Vin_diff = Vin_meas2 - Vin_meas1;
	START_SITE_LOOP
		Vin_diff.get_avg(SiteI,pin.A_INP,&temp_value);
		if ( 0 == temp_value )
			temp_value = 1e-9;

		temp_value = (ours->AVD_Vout_swing / temp_value) * 1e-3;
		AVD_res.set_site_pin_value(SiteI, pin.A_INP, temp_value);

		Vin_diff.get_avg(SiteI, pin.B_INP, &temp_value);
		if ( 0 == temp_value )
			temp_value = 1e-6;
		temp_value = (ours->AVD_Vout_swing / temp_value) * 1e-3;
		AVD_res.set_site_pin_value(SiteI, pin.B_INP, temp_value);

	END_SITE_LOOP

	//End AVD

	//===
	//SVR
	//===
	//set DUT output voltage
	hw.opamp->force(pin_group.OUT_PINS,0.0);
	vforce = 0.0;
	UF.Timer.Delay(1e-3);	

	//Measure Vin
	hw.opamp->measure_svr(pin_group.INP_PINS,pole,zero,vforce,irange,100e-6,Vin_meas1,load);
	hw.opamp->measure_diff_voltage(pin_group.INP_PINS,0.01,Vin_meas1,3e-3);

	//cancel IA offset
	//notsure how this is done
	//Move Vps
	hw.vi->set_dc(pin.VPSP_F,ours->Vccp-ours->SVR_Vps_swing/2,VPSP_RNG);//+4v
	hw.vi->set_dc(pin.VPSN_F,ours->Vccn+ours->SVR_Vps_swing/2,VPSN_RNG);//-4v

	UF.Timer.Delay(1e-3);
	//Measure Vin
	hw.opamp->measure_svr(pin_group.INP_PINS,pole,zero,vforce,irange,100e-6,Vin_meas2,load);
	hw.opamp->measure_diff_voltage(pin_group.INP_PINS,0.01,Vin_meas2,3e-3);

	Vin_diff = Vin_meas2 - Vin_meas1;

	START_SITE_LOOP
		Vin_diff.get_avg(SiteI, pin.A_INP, &temp_value);
		if ( 0 == temp_value )
			temp_value = 1e-6;
		temp_value = fabs(ours->SVR_Vps_swing / temp_value);
		temp_value = 20 * log(temp_value);
		SVR_res.set_site_pin_value(SiteI, pin.A_INP, temp_value);

		Vin_diff.get_avg(SiteI, pin.B_INP, &temp_value);
		if ( 0 == temp_value )
			temp_value = 1e-6;
		temp_value = fabs(ours->SVR_Vps_swing / temp_value);
		temp_value = 20 * log(temp_value);
		SVR_res.set_site_pin_value(SiteI, pin.B_INP, temp_value);
	END_SITE_LOOP

	//===
	//CMR
	//===
	//	polen = ours->PoleStab;
	//	zeron = ours->ZeroStab;
	//	loadn = ours->Load;
	//	irangen = 10e-3;

	//Apply positive CM
	hw.vi->set_dc(pin.VPSP_F,ours->Vccp-ours->CMR_Vin_swing/2,VPSP_RNG);
	hw.vi->set_dc(pin.VPSN_F,ours->Vccn-ours->CMR_Vin_swing/2,VPSN_RNG);
	temp_value = -ours->CMR_Vin_swing/2;
	vforce = temp_value;
	hw.opamp->force(pin_group.OUT_PINS,temp_value);

	//Measure Vin
	hw.opamp->measure_cmr(pin_group.INP_PINS, pole, zero, vforce, irange, ours->MeasDelay,Vin_meas1, load);

	//cancel the IA offset
	//	Vin_meas1A = Vin_meas1A; //-oal_ia_osA
	//	Vin_meas1B = Vin_meas1B; //-oal_ia_osB
	//Apply negative CM
	hw.vi->set_dc(pin.VPSP_F,ours->Vccp+ours->CMR_Vin_swing/2,VPSP_RNG);
	hw.vi->set_dc(pin.VPSN_F,ours->Vccn+ours->CMR_Vin_swing/2,VPSN_RNG);
	temp_value = -temp_value;
	vforce = temp_value;
	hw.opamp->force(pin_group.OUT_PINS,temp_value);

	//Measure Vin
	hw.opamp->measure_cmr(pin_group.INP_PINS, pole, zero, vforce, irange, ours->MeasDelay,Vin_meas2, load);

	//cancel the IA offset
	//Calculate CMR
	//	Vin_diff = Vin_meas2 - Vin_meas1;
	Vin_diff = Vin_meas2 - Vin_meas1;

	START_SITE_LOOP
		Vin_diff.get_avg(SiteI, pin.A_INP, &temp_value);
		if ( 0 == temp_value )
			temp_value = 1e-6;
		temp_value = fabs(ours->CMR_Vin_swing / temp_value);
		temp_value = 20 * log(temp_value);
		CMR_res.set_site_pin_value(SiteI, pin.A_INP, temp_value);

		Vin_diff.get_avg(SiteI, pin.B_INP, &temp_value);
		if ( 0 == temp_value )
			temp_value = 1e-6;
		temp_value = fabs(ours->CMR_Vin_swing / temp_value);
		temp_value = 20 * log(temp_value);
		CMR_res.set_site_pin_value(SiteI, pin.B_INP, temp_value);
	END_SITE_LOOP

	// end CMR

	//***************************************
	InstrumentSetup(); 
	//***************************************

	smartDatalog(AVD_res, POWER_UNIT, 1, pin.A_INP, DATALOG_AVG);
	smartDatalog(SVR_res, POWER_UNIT, 2, pin.A_INP, DATALOG_AVG);
	smartDatalog(CMR_res, POWER_UNIT, 3, pin.A_INP, DATALOG_AVG);
	smartDatalog(AVD_res, POWER_UNIT, 4, pin.B_INP, DATALOG_AVG);
	smartDatalog(SVR_res, POWER_UNIT, 5, pin.B_INP, DATALOG_AVG);
	smartDatalog(CMR_res, POWER_UNIT, 6, pin.B_INP, DATALOG_AVG);

	tm2=UF.Timer.GetTimeMarker(0);
	d1 = UF.Timer.TimeMarkerDelta(tm1,tm2);
	TT=d1;
	smartDatalog(TT, POWER_MILLI, 7, pin.DummyPin);	
}
