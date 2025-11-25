//==============================================================================
// Functional.cpp (User function)
//
//	void Functional_user_init(test_function& func)
//	void Functional(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Functional.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Functional_user_init(test_function& func)
{
	Functional_params *ours;
	ours = (Functional_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Functional(test_function& func)
{
	// The two lines below must be the first two in the function.
	Functional_params *ours;
	ours = (Functional_params *)func.params;

	msDouble TT(pin.DummyPin);
	TimeMarker_t tm1,tm2;
	TimeValue_t d1;
	tm1 = UF.Timer.GetTimeMarker(0);

	//disconnect cap and connect dc
	hw.relay->open(pin.MUX_CAP);
	hw.MUX->close_relay(alias.MUX_14, MUX_2_GND);
	hw.MUX->close_relay(alias.MUX_16, MUX_2_GND);
	hw.vi->connect(pin.M0);
	hw.vi->connect(pin.M1);
	hw.vi->connect(pin.SS);

	//connect 10uF at VCC 
	hw.relay->close(pin.MUX_CAP_VCC);
	UF.Timer.Delay(3e-3);

	//dc set up
	hw.vi->set_dc(pin.VIN, 3.0, 0.2);
	hw.vi->set_dc(pin.DVCC, 3.0, 0.02);
	hw.vi->set_dc(pin.M0, 3.0, 0.02);
	hw.vi->set_dc(pin.M1, 3.0, 0.02);
	hw.vi->set_dc(pin.SS, 3.0, 0.02);
	hw.vi->set_dc(pin.VCC, 4.0, ours->I_load);
	UF.Timer.Delay(9e-3);
	hw.vi->measure_voltage(pin.VCC, vcc_v, 1e-3);//vcc_v global var declared in user.cpp

	smartDatalog(vcc_v, POWER_UNIT, 1, pin.VCC);

	power_down();

	//discharge 10uF Cap and disconnect cap
	hw.vi->set_dc(pin.VCC, 0.0, 0.2);
	hw.relay->open(pin.MUX_CAP_VCC);

	tm2=UF.Timer.GetTimeMarker(0);
	d1 = UF.Timer.TimeMarkerDelta(tm1,tm2);
	TT=d1;
	smartDatalog(TT, POWER_MILLI, 2, pin.DummyPin);

}
