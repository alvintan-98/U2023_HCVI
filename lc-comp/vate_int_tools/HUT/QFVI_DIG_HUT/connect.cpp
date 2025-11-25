//==============================================================================
// connect.cpp (User function)
//
//	void connect_user_init(test_function& func)
//	void connect(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "connect.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void connect_user_init(test_function& func)
{
	connect_params *ours;
	ours = (connect_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void connect(test_function& func)
{
	// The two lines below must be the first two in the function.
	connect_params *ours;
	ours = (connect_params *)func.params;
	
	msDouble dc_out(pin_group.MSR_AP, 10);
	hw.vi->disable_alarm_checking();
	hw.relay->close(pin.CTRL_AP);//connect AWG and QFVI 
	//hw.relay->close(pin.CTRL_BP);//connect AWG and QFVI
	hw.awg->connect_awg(pin_group.SRC_A);
	hw.dig->connect(pin_group.MSR_A);
	//hw.vi->configure(pin_group.MSR_A,60,5);
	hw.vi->disable_alarm_checking();
	UF.Timer.Delay(1e-3);
	hw.awg->set_dc_output(pin_group.SRC_A, 5.0, 0);
	UF.Timer.Delay(1e-3);
	hw.vi->measure_voltage(pin_group.MSR_AP, dc_out, 1e-3, 10);

	hw.awg->set_dc_output(pin_group.SRC_A, 0, 0);
	hw.awg->disconnect_awg(pin_group.SRC_A);
	hw.dig->disconnect(pin_group.MSR_AP);

	smartDatalog(dc_out, POWER_UNIT, 1, pin.MSR_AP_S);

}
