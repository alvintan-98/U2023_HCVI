//==============================================================================
// Contact.cpp (User function)
//
//	void Contact_user_init(test_function& func)
//	void Contact(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Contact.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Contact_user_init(test_function& func)
{
	Contact_params *ours;
	ours = (Contact_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Contact(test_function& func)
{
	// The two lines below must be the first two in the function.
	Contact_params *ours;
	ours = (Contact_params *)func.params;

	//variable declaration
	msDouble cont(pin.VIN);
	msDouble TT(pin.DummyPin);
	TimeMarker_t tm1,tm2;
	TimeValue_t d1;
	tm1 = UF.Timer.GetTimeMarker(0);
	//connect dc and cap
	hw.vi->connect(pin_group.All_dc);
	hw.relay->close(pin.MUX_CAP);
	hw.MUX->close_relay(alias.MUX_14, MUX_2_GND);
	hw.MUX->close_relay(alias.MUX_16, MUX_2_GND);

	

	 //DC set up
	hw.vi->set_dc(pin.VIN,-1.0, ours->I_force);
	hw.vi->set_dc(pin.DVCC, 0.0, 1e-6);
	hw.vi->set_dc(pin.M0, 0.0, 1e-6);
	hw.vi->set_dc(pin.M1, 0.0, 1e-6);
	hw.vi->set_dc(pin.SS, 0.0, 1e-6);
	hw.vi->set_dc(pin.VCC, 0.0, 1e-6);
	
	hw.vi->measure_voltage(pin.VIN, cont, 1e-3);

	smartDatalog(cont, POWER_UNIT, 1, pin.VIN);
	
	power_down();

	//Disconnect Cap
	hw.relay->open(pin.MUX_CAP);
	tm2=UF.Timer.GetTimeMarker(0);
	d1 = UF.Timer.TimeMarkerDelta(tm1,tm2);
	TT=d1;
	smartDatalog(TT, POWER_MILLI, 2, pin.DummyPin);

}
