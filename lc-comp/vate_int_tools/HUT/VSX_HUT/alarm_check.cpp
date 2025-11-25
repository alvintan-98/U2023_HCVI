//==============================================================================
// alarm_check.cpp (User function)
//
//	void alarm_check_user_init(test_function& func)
//	void alarm_check(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "alarm_check.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void alarm_check_user_init(test_function& func)
{
	alarm_check_params *ours;
	ours = (alarm_check_params *)func.params;

	// !!!! User initialization code below this comment (do not remove comment)

	// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void alarm_check(test_function& func)
{
	// The two lines below must be the first two in the function.
	alarm_check_params *ours;
	ours = (alarm_check_params *)func.params;
	printf("\n alarm_check\n");
	int i =0;
	//stop generate error messages
	char     msg[256] = {0};
	msBool status(pin_group.ForceHi);
	msDouble meas_v_hv_1024(pin_group.ForceHi,1);
	int test_no = 1;

	double holdoff = 2500e-3;
	hw.vi->is_instrument_ready(pin_group.ForceHi, 6, status);	
	if ( EQUAL == Compare(status, TRUE) ) 
	{
		stop_message = true;

		//1.make certain that we don't have alarm 
		hw.vi->clear_alarm_status();
		hw.vi->did_alarm_occur(pin_group.ForceHi,status);
		smartDatalog(status, POWER_UNIT, test_no++, pin.FH_1);
		smartDatalog(status, POWER_UNIT, test_no++, pin.FH_2);
		//2.enable alarm checking and provide alarm state
		hw.vi->enable_alarm_checking();
		g_alarms = 0;
		hw.vi->measure_current(pin_group.ForceHi, meas_v_hv_1024, holdoff);
		//3. make certain that alarm is happened
		hw.vi->did_alarm_occur(pin_group.ForceHi,status);
		smartDatalog(status, POWER_UNIT, test_no++, pin.FH_1);
		smartDatalog(status, POWER_UNIT, test_no++, pin.FH_2);
		//4.check CErrorStructure to make certaine that the alarm is fixed in the structure.
		msDouble alarms_flag(pin_group.ForceHi);
		if(g_alarms == 0)
			alarms_flag = 0;
		else
			alarms_flag = 1;
		smartDatalog(alarms_flag, POWER_UNIT, test_no++, pin.FH_1);
		smartDatalog(alarms_flag, POWER_UNIT, test_no++, pin.FH_2);
		//5. clear alarm status
		UF.Timer.Delay(4);
		hw.vi->clear_alarm_status();
		g_alarms = 0;
		// make certain that alarm is cleared
		hw.vi->did_alarm_occur(pin_group.ForceHi,status);
		smartDatalog(status, POWER_UNIT, test_no++, pin.FH_1);
		smartDatalog(status, POWER_UNIT, test_no++, pin.FH_2);
		//6.disable alarm checking and generate alarm again
		hw.vi->disable_alarm_checking();
		hw.vi->measure_current(pin_group.ForceHi, meas_v_hv_1024, holdoff);
		// make certain that alarm is happened
		hw.vi->did_alarm_occur(pin_group.ForceHi,status);
		smartDatalog(status, POWER_UNIT, test_no++, pin.FH_1);
		smartDatalog(status, POWER_UNIT, test_no++, pin.FH_2);
		//7.check CErrorStructure to make certaine that the alarm is not fixed.
		if(g_alarms == 0)
			alarms_flag = 0;
		else
			alarms_flag = 1;
		smartDatalog(alarms_flag, POWER_UNIT, test_no++, pin.FH_1);
		smartDatalog(alarms_flag, POWER_UNIT, test_no++, pin.FH_2);
		hw.vi->disconnect(pin_group.All_pins);
		UF.Timer.Delay(1);
		hw.vi->clear_alarm_status();

		stop_message = false;
	}
	else
	{
		{
			sprintf(msg, "alarm_check. Instrument is not ready");
			ErrorMessage(msg);
		}
		hw.vi->disconnect(pin_group.All_pins);
	}
	hw.vi->enable_alarm_checking();

}
