//==============================================================================
// did_alarm_occur.cpp (User function)
//
//	void did_alarm_occur_user_init(test_function& func)
//	void did_alarm_occur(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "did_alarm_occur.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void did_alarm_occur_user_init(test_function& func)
{
	did_alarm_occur_params *ours;
	ours = (did_alarm_occur_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void did_alarm_occur(test_function& func)
{
	// The two lines below must be the first two in the function.
	did_alarm_occur_params *ours;
	ours = (did_alarm_occur_params *)func.params;

	printf("\n did_alarm_occur\n");
	msBool status(pin_group.ForceHi);
	char     msg[256] = {0};
	msDouble meas_v_hv_1024(pin_group.ForceHi,1);
	int test_no = 1;
	double holdoff = 2500e-3;
	stop_message = true;
	hw.vi->disable_alarm_checking();
	UF.Timer.Delay(1);

	hw.vi->clear_alarm_status();
	hw.vi->is_instrument_ready(pin_group.ForceHi,6,status);
	if ( EQUAL != Compare(status, TRUE) ) 
	{
		sprintf(msg, "did_alarm_occur.Out of energy. Instrument is not ready");
		ErrorMessage(msg);
	}
	hw.vi->did_alarm_occur(pin_group.ForceHi,status);
	smartDatalog(status, POWER_UNIT, test_no++, pin.FH_1);
	smartDatalog(status, POWER_UNIT, test_no++, pin.FH_2);

	hw.vi->measure_current(pin_group.ForceHi, meas_v_hv_1024, holdoff);
	hw.vi->did_alarm_occur(pin_group.ForceHi,status);
	smartDatalog(status, POWER_UNIT, test_no++, pin.FH_1);
	smartDatalog(status, POWER_UNIT, test_no++, pin.FH_2);

	hw.vi->disconnect(pin_group.All_pins);
	UF.Timer.Delay(5);
	hw.vi->clear_alarm_status();
	stop_message = false;
	hw.vi->enable_alarm_checking();
}
