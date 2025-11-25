//==============================================================================
// M0_M1_Check.cpp (User function)
//
//	void M0_M1_Check_user_init(test_function& func)
//	void M0_M1_Check(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "M0_M1_Check.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void M0_M1_Check_user_init(test_function& func)
{
	M0_M1_Check_params *ours;
	ours = (M0_M1_Check_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void M0_M1_Check(test_function& func)
{
	// The two lines below must be the first two in the function.
	M0_M1_Check_params *ours;
	ours = (M0_M1_Check_params *)func.params;

	msDouble TT(pin.DummyPin);
	TimeMarker_t tm1,tm2;
	TimeValue_t d1;
	tm1 = UF.Timer.GetTimeMarker(0);

	//connect cap
	hw.relay->close(pin.MUX_CAP);
	hw.MUX->close_relay(alias.MUX_14, MUX_2_GND);
	hw.MUX->close_relay(alias.MUX_16, MUX_2_GND);

	//connect 10uF at VCC 
	hw.relay->close(pin.MUX_CAP_VCC);

	//dc set up
	hw.vi->connect(pin_group.Vin);
	hw.vi->connect(pin_group.Dvcc);
	hw.vi->connect(pin_group.m0);
	hw.vi->connect(pin_group.m1);
	hw.vi->connect(pin_group.ss);
	hw.vi->connect(pin_group.Vcc);
	UF.Timer.Delay(1e-3);
	hw.vi->set_dc(pin.VIN, 3.0, 0.2);
	hw.vi->set_dc(pin.DVCC, 3.0, 0.02);
	hw.vi->set_dc(pin.M0, 2.07, 0.02);
	hw.vi->set_dc(pin.M1, 0.63, 0.02);
	hw.vi->set_dc(pin.SS, 3.0, 0.02);
	hw.vi->set_dc(pin.VCC, 2.5, 5e-3);
	UF.Timer.Delay(1e-3);

	hw.vi->measure_voltage(pin.VCC, vcc_v, 0);//vcc_v global var declared in user.cpp

	smartDatalog(vcc_v, POWER_UNIT, 1, pin.VCC, DATALOG_AVG);

	//dc set up
	hw.vi->set_dc(pin.VIN, 4.0, 0.2);
	hw.vi->set_dc(pin.M0, 0.63, 0.02);
	hw.vi->set_dc(pin.M1, 2.07, 0.02);
	UF.Timer.Delay(1e-3);

	hw.vi->measure_voltage(pin.VCC, vcc_v, 0);

	smartDatalog(vcc_v, POWER_UNIT, 2, pin.VCC, DATALOG_AVG);

	power_down();
	hw.vi->set_dc(pin.VCC, 0.0, 0.2);//dsicharge 10uF Cap
	UF.Timer.Delay(1e-3);

	//disconnect cap
	hw.relay->open(pin.MUX_CAP);
	hw.MUX->open_relay(alias.MUX_14, MUX_2_GND);
	hw.MUX->open_relay(alias.MUX_16, MUX_2_GND);
	//disconnect 10uF at VCC 
	hw.relay->open(pin.MUX_CAP_VCC);
	
	tm2=UF.Timer.GetTimeMarker(0);
	d1 = UF.Timer.TimeMarkerDelta(tm1,tm2);
	TT=d1;
	smartDatalog(TT, POWER_MILLI, 3, pin.DummyPin);	

}
