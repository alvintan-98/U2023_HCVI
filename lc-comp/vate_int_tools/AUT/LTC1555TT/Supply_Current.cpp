//==============================================================================
// Supply_Current.cpp (User function)
//
//	void Supply_Current_user_init(test_function& func)
//	void Supply_Current(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Supply_Current.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Supply_Current_user_init(test_function& func)
{
	Supply_Current_params *ours;
	ours = (Supply_Current_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Supply_Current(test_function& func)
{
	// The two lines below must be the first two in the function.
	Supply_Current_params *ours;
	ours = (Supply_Current_params *)func.params;

	msDouble TT(pin.DummyPin);
	TimeMarker_t tm1,tm2;
	TimeValue_t d1;
	tm1 = UF.Timer.GetTimeMarker(0);

	//variable declarations. Must have same sample number for math operators
	msDouble a1(pin.VIN, 50), a2(pin.VCC, 50), iin(pin.VCC, 50);
	msDouble a1_2(pin.VIN, 30), a2_2(pin.VCC, 30), iin_2(pin.VCC, 30);;
	
	//connect cap dc set up
	hw.vi->connect(pin_group.Vin);
	hw.vi->connect(pin_group.Vcc);
	hw.vi->connect(pin_group.io);
	hw.vi->connect(pin_group.Dvcc);
	hw.vi->connect(pin_group.m0);
	hw.vi->connect(pin_group.m1);
	hw.vi->connect(pin_group.ss);
	hw.vi->connect(pin_group.data);
	hw.vi->connect(pin_group.ddrv);
	hw.vi->connect(pin_group.rin);
	hw.vi->connect(pin_group.cin);
	hw.relay->close(pin.MUX_CAP);
	hw.MUX->close_relay(alias.MUX_14, MUX_2_GND);
	hw.MUX->close_relay(alias.MUX_16, MUX_2_GND);
	UF.Timer.Delay(1e-3);
	hw.vi->set_dc(pin.VIN, ours->Vin, 0.002);
	hw.vi->set_dc(pin.VCC, ours->Vin, 0.02);
	hw.vi->set_dc(pin.IO, 0.0, 1e-6);
	hw.vi->set_dc(pin.DVCC, 3.0, 0.02);
	hw.vi->set_dc(pin.M0, 3.0, 0.02);
	hw.vi->set_dc(pin.M1, 0.0, 0.02);
	hw.vi->set_dc(pin.SS, 3.0, 0.02);
	hw.vi->set_dc(pin.DATA, 3.0, 0.02);
	hw.vi->set_dc(pin.DDRV, 3.0, 0.02);
	hw.vi->set_dc(pin.RIN, 3.0, 0.02);
	hw.vi->set_dc(pin.CIN, 3.0, 0.02);
	UF.Timer.Delay(6e-3);

	hw.vi->measure_current(pin.VIN, a1, 900e-6);
	hw.vi->measure_current(pin.VCC, a2, 100e-6);

	iin = a1 + (a2 * 2);

	smartDatalog(iin, POWER_MICRO, 1, pin.VCC);

	hw.vi->set_dc(pin.VIN, ours->Vin2, 0.02);
	UF.Timer.Delay(1e-3);
	hw.vi->set_dc(pin.VIN, ours->Vin2, 200e-6);
	UF.Timer.Delay(9e-3);

	hw.vi->measure_current(pin.VIN, a1_2, 900e-6);
	
	hw.vi->measure_current(pin.VCC, a2_2, 100e-6);

	iin_2 = a1_2 + (a2_2 * 2);

	smartDatalog(iin_2, POWER_MICRO, 2, pin.VCC);

	hw.vi->set_dc(pin.VIN, 0.0, 0.2);
	hw.vi->set_dc(pin.VCC, 0.0, 0.2);
	hw.vi->set_dc(pin.DVCC, 0.0, 0.2);

	power_down();

	//disconnect cap
	hw.relay->open(pin.MUX_CAP);
	hw.MUX->open_relay(alias.MUX_14, MUX_2_GND);
	hw.MUX->open_relay(alias.MUX_16, MUX_2_GND);
	
	tm2=UF.Timer.GetTimeMarker(0);
	d1 = UF.Timer.TimeMarkerDelta(tm1,tm2);
	TT=d1;
	smartDatalog(TT, POWER_MILLI, 3, pin.DummyPin);
}
