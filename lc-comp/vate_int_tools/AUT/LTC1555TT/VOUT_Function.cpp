//==============================================================================
// VOUT_Function.cpp (User function)
//
//	void VOUT_Function_user_init(test_function& func)
//	void VOUT_Function(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "VOUT_Function.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void VOUT_Function_user_init(test_function& func)
{
	VOUT_Function_params *ours;
	ours = (VOUT_Function_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void VOUT_Function(test_function& func)
{
	// The two lines below must be the first two in the function.
	VOUT_Function_params *ours;
	ours = (VOUT_Function_params *)func.params;

	msDouble TT(pin.DummyPin);
	TimeMarker_t tm1,tm2;
	TimeValue_t d1;
	tm1 = UF.Timer.GetTimeMarker(0);

	msDouble vcc_v(pin.VCC, 20);

	//connect cap
	hw.relay->close(pin.MUX_CAP);
	hw.MUX->close_relay(alias.MUX_14, MUX_2_GND);
	hw.MUX->close_relay(alias.MUX_16, MUX_2_GND);
	//connect 10uF Cap to VCC
	hw.relay->close(pin.MUX_CAP_VCC);
//hw.relay->open(pin.MUX_CAP_VCC);
	//dc set up
	hw.vi->connect(pin_group.Vin);
	hw.vi->connect(pin_group.Dvcc);
	hw.vi->connect(pin_group.Vcc);
	hw.vi->connect(pin_group.m0);
	hw.vi->connect(pin_group.m1);
	hw.vi->connect(pin_group.ss);
	UF.Timer.Delay(1e-3);

	hw.vi->set_dc(pin.VIN, 3.6, 0.2);
	hw.vi->set_dc(pin.DVCC, 3.6, 0.02);
	hw.vi->set_dc(pin.SS, 0.0, 0.02);
	hw.vi->set_dc(pin.M0, 3.6, 0.02);
	hw.vi->set_dc(pin.M1, 3.6, 0.02);

	hw.vi->set_dc(pin.VCC, 6.0, 10e-6);

	hw.vi->measure_voltage(pin.VCC, vcc_v, 600e-6);

	//power down
	hw.vi->set_dc(pin.VCC, 0.0, 0.2);//discharge 10uF cap
	hw.vi->set_dc(pin.M0, 0.0, 0.02);
	hw.vi->set_dc(pin.M1, 0.0, 0.02);
	hw.vi->set_dc(pin.VIN, 0.0, 0.2);
	hw.vi->set_dc(pin.DVCC, 0.0, 0.02);
	UF.Timer.Delay(1e-3);
	hw.vi->set_dc(pin.VIN, 3.6, 0.2);
	hw.vi->set_dc(pin.DVCC, 3.6, 0.02);
	hw.vi->set_dc(pin.SS, 3.6, 0.02);
	hw.vi->set_dc(pin.M0, 3.6, 0.02);
	hw.vi->set_dc(pin.M1, 3.6, 0.02);
	hw.vi->set_dc(pin.VCC, 6.0, 100e-9);

	UF.Timer.Delay(1.8e-3);
//UF.Timer.Delay(20e-3);				//KY need this for site 2 for the handwire board
	hw.vi->measure_voltage(pin.VCC, vcc_v, 100e-6);

	smartDatalog(vcc_v, POWER_UNIT, 2, pin.VCC, DATALOG_AVG);

	power_down();
	hw.vi->set_dc(pin.VCC, 0.0, 0.2);//discharge 10uF cap
	UF.Timer.Delay(1e-3);
	
	//disconnect cap
	hw.relay->open(pin.MUX_CAP);
	hw.MUX->open_relay(alias.MUX_14, MUX_2_GND);
	hw.MUX->open_relay(alias.MUX_16, MUX_2_GND);
	//connect 10uF Cap to VCC
	hw.relay->open(pin.MUX_CAP_VCC);

	tm2=UF.Timer.GetTimeMarker(0);
	d1 = UF.Timer.TimeMarkerDelta(tm1,tm2);
	TT=d1;
	smartDatalog(TT, POWER_MILLI, 3, pin.DummyPin);	
}
