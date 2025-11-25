//==============================================================================
// Continuity.cpp (User function)
//
//	void Continuity_user_init(test_function& func)
//	void Continuity(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Continuity.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Continuity_user_init(test_function& func)
{
	Continuity_params *ours;
	ours = (Continuity_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Continuity(test_function& func)
{
	// The two lines below must be the first two in the function.
	Continuity_params *ours;
	ours = (Continuity_params *)func.params;


	TimeMarker_t tmz = UF.Timer.GetTimeMarker(0);// Time Marker tmz reference
	msDouble TT_Store(pin.DummyPin);

	// Meas Voltage smart variable
	msDouble vmeas(pin_group.all_pins_meas, ours->count);
	hw.vi->connect(pin_group.all_pins); // Force and Sense
	UF.Timer.Delay(1e-3);// ensure IO connected to discharge caps
	hw.vi->set_dc(pin_group.all_pins, 0.0, 20.0e-3); // I Range is within all VIs
	UF.Timer.Delay(1e-3);// enough time to discharge caps
	hw.vi->set_dc(pin_group.all_pins, -2.0, 50.0e-6);
	UF.Timer.Delay(1e-3);

	// measure voltage 
	hw.vi->measure_voltage(pin_group.all_pins_meas, vmeas, 250e-6);

	hw.vi->set_dc(pin_group.all_pins, 0.0, 20.0e-3);

	// datalog 
	int pin_ID = 0;
	int testn  = 0;
	for (unsigned int i = 0; i < vmeas.get_pin_count(); i++)
	{
		vmeas.GetPinIDByPinIndex(i, pin_ID);
		smartDatalog(vmeas, POWER_UNIT, i+1, pin_ID, DATALOG_AVG, 5);
	}

	UF.Timer.Delay(1e-3); // discharge;
	hw.vi->disconnect(pin_group.all_pins);
	UF.Timer.Delay(0.5e-3);

	TT_Store  = UF.Timer.ElapsedTime(tmz); // Read elapsed time from tmz
	smartDatalog(TT_Store, POWER_MILLI, 4, pin.DummyPin, DATALOG_AVG);

}

