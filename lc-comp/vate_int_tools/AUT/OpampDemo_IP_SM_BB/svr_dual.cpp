//==============================================================================
// svr_dual.cpp (User function)
//
//	void svr_dual_user_init(test_function& func)
//	void svr_dual(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "svr_dual.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void svr_dual_user_init(test_function& func)
{
	svr_dual_params *ours;
	ours = (svr_dual_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void svr_dual(test_function& func)
{
	// The two lines below must be the first two in the function.
	svr_dual_params *ours;
	ours = (svr_dual_params *)func.params;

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
	msDouble Vin_meas3(pin_group.INN_PINS, ours->Nsamples);

	msDouble vforce(pin_group.INP_PINS);

	pole = ours->PoleStab;
	zero = ours->ZeroStab;
	load = ours->Load;
	irange = 10e-3;
	//variables use for calculation
	msDouble Vin_diff(pin_group.INP_PINS,ours->Nsamples);
	msDouble Vin_diffavg(pin_group.INP_PINS);

	//kb
	opamp_close_relay(OAL_EXT_RLY_DRV);

	//recall calibrating data
	//set servo loop path
	//connect differential meter
	//initialize DUT output voltage
	hw.opamp->force(pin_group.OUT_PINS,0.0);
	//switch on DUT
	hw.vi->set_dc(pin.VPSP_F,ours->Vccp,10e-3);
	hw.vi->set_dc(pin.VPSN_F,ours->Vccn,15e-3);
	hw.opamp->set_compensation(pin_group.INP_PINS,pole,zero);
	UF.Timer.Delay(2e-3);

	double temp_value;

	//===
	//SVR
	//===
	//set DUT output voltage
	hw.opamp->force(pin_group.OUT_PINS,0.0);
	vforce = 0.0;
//	UF.Timer.Delay(ours->MeasDelay);	
	UF.Timer.Delay(1e-3);	

	//Measure Vin
	hw.opamp->measure_svr(pin_group.INP_PINS,pole,zero,vforce,irange,100e-6,Vin_meas1,load);
	hw.opamp->measure_diff_voltage(pin_group.INP_PINS,0.01,Vin_meas1,3e-3);

	//cancel IA offset
	//notsure how this is done
	//Move Vps
	hw.vi->set_dc(pin.VPSP_F,ours->Vccp-ours->SVR_Vps_swing/2,10e-3);
	hw.vi->set_dc(pin.VPSN_F,ours->Vccn+ours->SVR_Vps_swing/2,15e-3);
//	UF.Timer.Delay(ours->MeasDelay);

	UF.Timer.Delay(1e-3);
	//Measure Vin
	hw.opamp->measure_svr(pin_group.INP_PINS,pole,zero,vforce,irange,100e-6,Vin_meas2,load);
	hw.opamp->measure_diff_voltage(pin_group.INP_PINS,0.01,Vin_meas2,3e-3);
	Vin_diff = Vin_meas2 - Vin_meas1;

	for(int ISite = FIRST_SITE;ISite<=LAST_SITE;ISite++)
	{
		Vin_diff.get_avg(ISite,pin.A_INP,&temp_value);
		if(temp_value ==0)
			Vin_diffavg.set_site_pin_value(ISite,pin.A_INP,1e-6);
		else
			Vin_diffavg.set_site_pin_value(ISite,pin.A_INP,temp_value);

		Vin_diff.get_avg(ISite,pin.B_INP,&temp_value);
		if(temp_value <=0)
			Vin_diffavg.set_site_pin_value(ISite,pin.B_INP,1e-6);
		else
			Vin_diffavg.set_site_pin_value(ISite,pin.B_INP,temp_value);
	}
	SVR_res = fabs(ours->SVR_Vps_swing/Vin_diffavg);
	log(SVR_res,10,&SVR_res);
	SVR_res = 20* SVR_res;

	// end SVR

	//remove DUT input voltage using DOAL DAC
	hw.opamp->force(pin_group.OUT_PINS,0.0);
	//switch off DUT
	hw.vi->set_dc(pin_group.VPSP,0.0,10e-3);
	hw.vi->set_dc(pin_group.VPSN,0.0,15e-3);
	hw.vi->set_dc(pin_group.VPS,0.0,100e-6);
	//disconnect load
	hw.opamp->disconnect_load(pin_group.OUT_PINS);
	//reset DOAL internal path
	hw.opamp->reset();

	smartDatalog(SVR_res, POWER_UNIT, 1, pin.A_INP, DATALOG_AVG);
	smartDatalog(SVR_res, POWER_UNIT, 2, pin.B_INP, DATALOG_AVG);

	tm2=UF.Timer.GetTimeMarker(0);
	d1 = UF.Timer.TimeMarkerDelta(tm1,tm2);
	TT=d1;
	smartDatalog(TT, POWER_MILLI, 3, pin.DummyPin);	
}
