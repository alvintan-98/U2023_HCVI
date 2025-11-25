//==============================================================================
// reset.cpp (User function)
//
//	void reset_user_init(test_function& func)
//	void reset(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "reset.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void reset_user_init(test_function& func)
{
	reset_params *ours;
	ours = (reset_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void reset(test_function& func)
{
	// The two lines below must be the first two in the function.
	reset_params *ours;
	ours = (reset_params *)func.params;
	printf("\n reset\n");
	int i =0;
	//stop generate error messages
	
	msDouble alarms_flag(pin_group.ForceHi);
	msBool status(pin_group.ForceHi);
	msDouble meas_v_hv_1024(pin_group.ForceHi,1);
	int test_no = 1;
	char     msg[256] = {0};
	double holdoff = 2500e-3;
	//1.make certain that we don't have alarm 
	hw.vi->is_instrument_ready(pin_group.ForceHi, 6, status);	
	if ( EQUAL == Compare(status, TRUE) ) 
	{
		stop_message = true;
		hw.vi->clear_alarm_status();
		hw.vi->disable_alarm_checking();
		g_alarms = 0;
		hw.vi->did_alarm_occur(pin_group.ForceHi,status);
		smartDatalog(status, POWER_UNIT, test_no++, pin.FH_1);
		smartDatalog(status, POWER_UNIT, test_no++, pin.FH_2);
		//2.generate alarm
		hw.vi->measure_current(pin_group.ForceHi, meas_v_hv_1024, holdoff);
		// make certain that alarm is happened
		hw.vi->did_alarm_occur(pin_group.ForceHi,status);
		smartDatalog(status, POWER_UNIT, test_no++, pin.FH_1);
		smartDatalog(status, POWER_UNIT, test_no++, pin.FH_2);
		//3.check CErrorStructure to make certaine that the alarm is not fixed.
		if(g_alarms == 0)
			alarms_flag = 0;
		else
			alarms_flag = 1;
		smartDatalog(alarms_flag, POWER_UNIT, test_no++, pin.FH_1);
		smartDatalog(alarms_flag, POWER_UNIT, test_no++, pin.FH_2);


		//4. clear alarm status
		UF.Timer.Delay(4);
		hw.vi->clear_alarm_status();

		// make certain that alarm is cleared
		hw.vi->did_alarm_occur(pin_group.ForceHi,status);
		smartDatalog(status, POWER_UNIT, test_no++, pin.FH_1);
		smartDatalog(status, POWER_UNIT, test_no++, pin.FH_2);
		//enable alarm checking by reset () and provide alarm state
		//hw.vi->enable_alarm_checking();
		hw.vi->reset();
		g_alarms=0;
		hw.vi->measure_current(pin_group.ForceHi, meas_v_hv_1024, holdoff);
		//5. make certain that alarm is happened
		hw.vi->did_alarm_occur(pin_group.ForceHi,status);
		smartDatalog(status, POWER_UNIT, test_no++, pin.FH_1);
		smartDatalog(status, POWER_UNIT, test_no++, pin.FH_2);
		//6.check CErrorStructure to make certaine that the alarm is fixed in the structure.
		if(g_alarms == 0)
			alarms_flag = 0;
		else
			alarms_flag = 1;
		smartDatalog(alarms_flag, POWER_UNIT, test_no++, pin.FH_1);
		smartDatalog(alarms_flag, POWER_UNIT, test_no++, pin.FH_2);

		UF.Timer.Delay(2);
		hw.vi->clear_alarm_status();
		}
	else
	{
		{
			sprintf(msg, "Reset. Instrument is not ready");
			ErrorMessage(msg);
		}
		hw.vi->disconnect(pin_group.All_pins);
	}
	hw.vi->enable_alarm_checking();
	stop_message = false;
}
