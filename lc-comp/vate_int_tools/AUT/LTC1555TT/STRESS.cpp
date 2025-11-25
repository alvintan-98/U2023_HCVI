//==============================================================================
// STRESS.cpp (User function)
//
//	void STRESS_user_init(test_function& func)
//	void STRESS(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "STRESS.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void STRESS_user_init(test_function& func)
{
	STRESS_params *ours;
	ours = (STRESS_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void STRESS(test_function& func)
{
	// The two lines below must be the first two in the function.
	STRESS_params *ours;
	ours = (STRESS_params *)func.params;

	msDouble TT(pin.DummyPin);
	TimeMarker_t tm1,tm2;
	TimeValue_t d1;
	tm1 = UF.Timer.GetTimeMarker(0);

	//variable declarations
	msDouble vstress(pin.VCC);
	float Stress_Voltage;
	
	

	Stress_Voltage = ours->Stress_Voltage;

	//connect cap and dc set up
	hw.vi->connect(pin_group.Vin);
	hw.vi->connect(pin_group.Vcc);
	hw.vi->connect(pin_group.Dvcc);
	hw.vi->connect(pin_group.m0);
	hw.vi->connect(pin_group.m1);
	hw.vi->connect(pin_group.ss);
	hw.vi->connect(pin_group.data);
	hw.vi->connect(pin_group.io);
	hw.relay->close(pin.MUX_CAP);
	hw.MUX->close_relay(alias.MUX_14, MUX_2_GND);
	hw.MUX->close_relay(alias.MUX_16, MUX_2_GND);
	UF.Timer.Delay(1e-3);
	hw.vi->set_dc(pin.DVCC, Stress_Voltage, 0.02);
	hw.vi->set_dc(pin.VCC, Stress_Voltage, 0.02);
	hw.vi->set_dc(pin.VIN, Stress_Voltage, 0.02);
	hw.vi->set_dc(pin.M0, 0.0, 0.02);
	hw.vi->set_dc(pin.M1, Stress_Voltage, 0.02);
	hw.vi->set_dc(pin.SS, Stress_Voltage, 0.02);
	hw.vi->set_dc(pin.IO, 0.0, 1e-6);
	hw.vi->set_dc(pin.DATA, 0.0, 1e-6);

	hw.vi->measure_voltage(pin.VCC, vstress, 1e-3);
	smartDatalog(vstress, POWER_UNIT, 1, pin.VCC);

	power_down();
	//disconnect cap
	hw.relay->open(pin.MUX_CAP);
	hw.MUX->open_relay(alias.MUX_14, MUX_2_GND);
	hw.MUX->open_relay(alias.MUX_16, MUX_2_GND);

	tm2=UF.Timer.GetTimeMarker(0);
	d1 = UF.Timer.TimeMarkerDelta(tm1,tm2);
	TT=d1;
	smartDatalog(TT, POWER_MILLI, 2, pin.DummyPin);
}
