//==============================================================================
// swing_dual.cpp (User function)
//
//	void swing_dual_user_init(test_function& func)
//	void swing_dual(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "swing_dual.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void swing_dual_user_init(test_function& func)
{
	swing_dual_params *ours;
	ours = (swing_dual_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void swing_dual(test_function& func)
{
	// The two lines below must be the first two in the function.
	swing_dual_params *ours;
	ours = (swing_dual_params *)func.params;


	msDouble TT(pin.DummyPin);
	TimeMarker_t tm1,tm2;
	TimeValue_t d1;
	tm1 = UF.Timer.GetTimeMarker(0);

	msDouble swing_negA(pin.A_OP_LOAD_S,ours->Nsamples);
	msDouble swing_posA(pin.A_OP_LOAD_S,ours->Nsamples);
	msDouble swing_negB(pin.B_OP_LOAD_S,ours->Nsamples);
	msDouble swing_posB(pin.B_OP_LOAD_S,ours->Nsamples);
	msDouble vid_v(pin_group.OUT_PINS);

	vid_v = ours->Vin;

	msDouble load(pin_group.OUT_PINS);
	load = ours->Load;

	//connect external meter(DVI) to DUT output  (through MUX)
	hw.relay->close(pin_group.CONNECT_LOAD);		
	hw.opamp->force(pin_group.INN_PINS,0.0);

	hw.vi->set_dc(pin_group.OP_LOAD,0.0,80e-3); ////kb

	vi_set_voltmeter_mode(); //kb

	opamp_close_relay(OAL_DUT_OUT_OUT); //kb
	opamp_close_relay(OAL_CH1_OUT_OUT); //kb

	hw.opamp->setup_output_drive_test(pin_group.OUT_PINS,-vid_v, load);
	//switch on DUT
	hw.vi->set_dc(pin.VPSP_F,ours->Vccp,10e-3);
	hw.vi->set_dc(pin.VPSN_F,ours->Vccn,15e-3);
	//set DUT input voltage using DOAL DAC positive
	hw.opamp->force(pin_group.INN_PINS,ours->Vin/2);
	UF.Timer.Delay(ours->MeasDelay);
	hw.vi->measure_voltage(pin.A_OP_LOAD_S, swing_negA, 200e-6);
	hw.vi->measure_voltage(pin.B_OP_LOAD_S, swing_negB, 200e-6);
	//set DUT input voltage using DOAL DAC negative
	hw.opamp->force(pin_group.INN_PINS,-ours->Vin/2);
	UF.Timer.Delay(ours->MeasDelay);
	hw.vi->measure_voltage(pin.A_OP_LOAD_S, swing_posA, 200e-6);
	hw.vi->measure_voltage(pin.B_OP_LOAD_S, swing_posB, 200e-6);
	//remove DUT input voltage using DOAL DAV
	hw.opamp->force(pin_group.INN_PINS,0.0);
	//reset DVI meter
	hw.vi->set_dc(pin_group.OP_LOAD,0.0,100.0e-9);
	//switch off DUT
	hw.vi->set_dc(pin_group.VPSP,0.0,10e-3);
	hw.vi->set_dc(pin_group.VPSN,0.0,15e-3);
	
	smartDatalog(swing_negA, POWER_UNIT, 1, pin.A_OP_LOAD_S, DATALOG_AVG);
	smartDatalog(swing_posA, POWER_UNIT, 2, pin.A_OP_LOAD_S, DATALOG_AVG);
	smartDatalog(swing_negB, POWER_UNIT, 3, pin.B_OP_LOAD_S, DATALOG_AVG);
	smartDatalog(swing_posB, POWER_UNIT, 4, pin.B_OP_LOAD_S, DATALOG_AVG);
	
	hw.vi->set_dc(pin_group.VPS,0.0,100e-6);
	hw.relay->open(pin_group.CONNECT_LOAD);		

	hw.opamp->reset();
	opamp_open_relay(OAL_DUT_OUT_OUT); //kb
	opamp_open_relay(OAL_CH1_OUT_OUT); //kb

	tm2=UF.Timer.GetTimeMarker(0);
	d1 = UF.Timer.TimeMarkerDelta(tm1,tm2);
	TT=d1;
	smartDatalog(TT, POWER_MILLI, 5, pin.DummyPin);	
}
