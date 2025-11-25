//==============================================================================
// clear_alarm_status.cpp (User function)
//
//	void clear_alarm_status_user_init(test_function& func)
//	void clear_alarm_status(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "clear_alarm_status.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void clear_alarm_status_user_init(test_function& func)
{
	clear_alarm_status_params *ours;
	ours = (clear_alarm_status_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void clear_alarm_status(test_function& func)
{
	// The two lines below must be the first two in the function.
	clear_alarm_status_params *ours;
	ours = (clear_alarm_status_params *)func.params;
		printf("\n clear_alarm_status\n");
//////////////////////////////////////////////////////////////////////
//	Provide low of energy status (3.13)
//	Change force voltage to 0V and delay to give the channel time to recover energy credit.
//	Use clear_alarm_status() to clear alarm.
//	Use did_alarm_occur() again to be sure that alarm is cleared.
////////////////////////////////////////////////////////////////////////////////
	msBool status(pin_group.ForceHi);
	msDouble meas_v_hv_1024(pin_group.ForceHi,1);
	int test_no = 1;
	double holdoff = 2500e-3;
	stop_message = true;
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status();
	hw.vi->did_fault_occur(pin_group.ForceHi,status);
	smartDatalog(status, POWER_UNIT, test_no++, pin.FH_1);
	smartDatalog(status, POWER_UNIT, test_no++, pin.FH_2);

	hw.vi->measure_current(pin_group.ForceHi, meas_v_hv_1024, holdoff);
	hw.vi->did_fault_occur(pin_group.ForceHi,status);
	smartDatalog(status, POWER_UNIT, test_no++, pin.FH_1);
	smartDatalog(status, POWER_UNIT, test_no++, pin.FH_2);

	hw.vi->disconnect(pin_group.All_pins);
	UF.Timer.Delay(4);
	hw.vi->clear_alarm_status();
	hw.vi->did_fault_occur(pin_group.ForceHi,status);
	smartDatalog(status, POWER_UNIT, test_no++, pin.FH_1);
	smartDatalog(status, POWER_UNIT, test_no++, pin.FH_2);
	hw.vi->enable_alarm_checking();

	stop_message = false;
}
