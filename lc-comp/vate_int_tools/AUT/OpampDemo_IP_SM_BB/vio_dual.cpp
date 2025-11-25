//==============================================================================
// vio_dual.cpp (User function)
//
//	void vio_dual_user_init(test_function& func)
//	void vio_dual(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "vio_dual.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void vio_dual_user_init(test_function& func)
{
	vio_dual_params *ours;
	ours = (vio_dual_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void vio_dual(test_function& func)
{
	// The two lines below must be the first two in the function.
	vio_dual_params *ours;
	ours = (vio_dual_params *)func.params;

	msDouble TT(pin.DummyPin);
	TimeMarker_t tm1,tm2;
	TimeValue_t d1;
	tm1 = UF.Timer.GetTimeMarker(0);

	double MeasDelay = ours->MeasDelay;

	//kb
	opamp_close_relay(OAL_EXT_RLY_DRV);
	//kb hw.relay->close(pin.RLY_SHORT_IP);

	msDouble MeasVio(pin_group.INP_PINS,ours->Nsamples);
	msDouble oal_ia_os(pin_group.INP_PINS,ours->Nsamples);
	msDouble Vccp(pin.VPSP_F),Vccn(pin.VPSN_F);
	msDouble Vout(pin_group.OUT_PINS);

	msDouble ia_range(pin_group.INP_PINS);
	msDouble MaxDiffVoltageA(pin.A_INP),MaxDiffVoltageB(pin.B_INP);
	msDouble MaxDiffVoltage(pin_group.INP_PINS);
	msDouble pole(pin_group.INP_PINS);
	msDouble zero(pin_group.INP_PINS);

////////////////////////////////////////////////////////////////////
////// Measure IA offset ///////////////////

	pole = 3000/65535;
	zero = 1000/65535;
	hw.opamp->set_compensation(pin_group.INP_PINS,pole,zero);
	ia_range = 0.01;

	UF.Timer.Delay(750e-6);
	hw.opamp->measure_vio(pin_group.INP_PINS, pole, zero, OPEN_LOOP, CLOSED_INPUT, ia_range, 0, oal_ia_os);
	hw.opamp->measure_diff_voltage(pin_group.INP_PINS, 0.01, oal_ia_os, MeasDelay);

	//kb hw.relay->open(pin.RLY_SHORT_IP);

	pole = ours->PoleStab;
	zero = ours->ZeroStab;

////// Turn Dut On /////////////////////////
	hw.vi->connect(pin_group.VPS);
	hw.vi->set_dc(pin.VPSP_F,ours->Vccp-ours->Vcm, 10e-3);
	hw.vi->set_dc(pin.VPSN_F,ours->Vccn-ours->Vcm, 15e-3);
	hw.opamp->force(pin.A_OUT,ours->Vout-ours->Vcm);
	hw.opamp->force(pin.B_OUT,ours->Vout-ours->Vcm);

	msDouble vro_v(pin_group.INP_PINS);

	vro_v = ours->Vout-ours->Vcm;
	UF.Timer.Delay(750e-6);

///// Open IA short and do measurement /////

	hw.opamp->measure_vio(pin_group.INP_PINS, pole, zero, vro_v,CLOSED_LOOP, OPEN_INPUT, ia_range, 0, MeasVio);
	hw.opamp->measure_diff_voltage(pin_group.INP_PINS, 0.01, MeasVio, MeasDelay);

//	MeasVio = MeasVio - oal_ia_os;

	/////Power Down DUT ///////
	hw.vi->set_dc(pin.VPSP_F, 0.0, 10e-3);
	hw.vi->set_dc(pin.VPSN_F, 0.0, 15e-3);

	/////reset used resources
	hw.vi->set_dc(pin_group.VPS,0.0,100e-6);
	opamp_open_mode(OAL_MEAS_V_IN_DIFF); //kb
	opamp_open_mode(OAL_SERVO_LOOP); //kb

	/////datalog result

	int pin_ID = 0;
	int testn  = 0;

	smartDatalog(MeasVio-oal_ia_os, POWER_MILLI, 1, pin.A_INP, DATALOG_AVG);
	smartDatalog(MeasVio-oal_ia_os, POWER_MILLI, 2, pin.B_INP, DATALOG_AVG);

	tm2=UF.Timer.GetTimeMarker(0);
	d1 = UF.Timer.TimeMarkerDelta(tm1,tm2);
	TT=d1;
	smartDatalog(TT, POWER_MILLI, 3, pin.DummyPin);	

}
