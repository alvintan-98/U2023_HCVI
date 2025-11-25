//==============================================================================
// vPlot.cpp (User function)
//
//	void vPlot_user_init(test_function& func)
//	void vPlot(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "vPlot.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void vPlot_user_init(test_function& func)
{
	vPlot_params *ours;
	ours = (vPlot_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void vPlot(test_function& func)
{
	// The two lines below must be the first two in the function.
	vPlot_params *ours;
	ours = (vPlot_params *)func.params;


	msDouble vmeas(pin.OUT_S, 10);

	hw.vi->reset(); // MI reset
	hw.vi->disable_alarm_checking();

	hw.vi->connect(pin_group.all_pins);
	UF.Timer.Delay(1e-3); 
	hw.vi->set_dc(pin_group.all_pins, -0.0, 5.0, 20.0e-3, 30.0e-3);

	hw.vi->set_dc(pin_group.SHDN, 3.0, 5.0, 50.0e-6, 100.0e-6);
	hw.vi->set_dc(pin_group.INP, ours->vin, 10.0, 30e-3, 100.0e-3);
	UF.Timer.Delay(70e-3);

	// measure voltage 
	hw.vi->measure_voltage(pin.OUT_S, vmeas, 1e-3);

	smartDatalog(vmeas, POWER_UNIT, 1, pin.OUT_S, DATALOG_AVG, 5);
	hw.vi->disconnect(pin_group.all_pins);
	UF.Timer.Delay(1e-3);

}
