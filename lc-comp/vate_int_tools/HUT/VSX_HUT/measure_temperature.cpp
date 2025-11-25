//==============================================================================
// measure_temperature.cpp (User function)
//
//	void measure_temperature_user_init(test_function& func)
//	void measure_temperature(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "measure_temperature.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void measure_temperature_user_init(test_function& func)
{
	measure_temperature_params *ours;
	ours = (measure_temperature_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void measure_temperature(test_function& func)
{
	// The two lines below must be the first two in the function.
	measure_temperature_params *ours;
	ours = (measure_temperature_params *)func.params;
	printf("\n measure_temperature\n");
		msBool status(pin_group.ForceHi);
	msDouble meas_v_hv_1024(pin_group.ForceHi,10);
	int test_no = 1;
	double holdoff = 2500e-3;
	msDouble state(pin.DummyPin);
	double board1_temp;
	double board2_temp;
	double temp_1_1=0,temp_1_2=0,temp_1_3=0,temp_1_4=0;
	double temp_2_1=0,temp_2_2=0,temp_2_3=0,temp_2_4=0;

	char     msg[256] = {0};
	hw.vi->disable_alarm_checking();
	stop_message = true;
	hw.vi->force_v(pin_group.ForceHi,0,125);
	//UF.Timer.Delay(5);
	hw.vi->clear_alarm_status();
	hw.vi->is_instrument_ready(pin_group.ForceHi, 6, status);	
	if ( EQUAL == Compare(status, TRUE) ) 
	{
		if(disableSites == false)
		{
			hw.vi->measure_current(pin.FH_1, meas_v_hv_1024, holdoff);
			if(UF.Site.IsSiteActive(3) || UF.Site.IsSiteActive(4))
			{
				hw.VSX->measure_temperature(alias.VSX_1,VSX_TS_BASE_BOARD,board1_temp);
				hw.VSX->measure_temperature(alias.VSX_1,VSX_TS_CHAN_1,temp_1_1);
				hw.VSX->measure_temperature(alias.VSX_1,VSX_TS_CHAN_2,temp_1_2);
				hw.VSX->measure_temperature(alias.VSX_1,VSX_TS_CHAN_3,temp_1_3);
				hw.VSX->measure_temperature(alias.VSX_1,VSX_TS_CHAN_4,temp_1_4);
				UF.DataLog.simpleDatalog(temp_1_1,POWER_UNIT,test_no++,3);
				UF.DataLog.simpleDatalog(temp_1_2,POWER_UNIT,test_no++,3);
				UF.DataLog.simpleDatalog(temp_1_3,POWER_UNIT,test_no++,4);
				UF.DataLog.simpleDatalog(temp_1_4,POWER_UNIT,test_no++,4);
				UF.DataLog.simpleDatalog(board1_temp,POWER_UNIT,test_no,3);
				UF.DataLog.simpleDatalog(board1_temp,POWER_UNIT,test_no,4);
			}
			if(UF.Site.IsSiteActive(1) || UF.Site.IsSiteActive(2))
			{
				hw.VSX->measure_temperature(alias.VSX_2,VSX_TS_BASE_BOARD,board2_temp);
				hw.VSX->measure_temperature(alias.VSX_2,VSX_TS_CHAN_1,temp_2_1);
				hw.VSX->measure_temperature(alias.VSX_2,VSX_TS_CHAN_2,temp_2_2);
				hw.VSX->measure_temperature(alias.VSX_2,VSX_TS_CHAN_3,temp_2_3);
				hw.VSX->measure_temperature(alias.VSX_2,VSX_TS_CHAN_4,temp_2_4);
				test_no = 6;
				UF.DataLog.simpleDatalog(temp_2_1,POWER_UNIT,test_no++,1);
				UF.DataLog.simpleDatalog(temp_2_2,POWER_UNIT,test_no++,1);
				UF.DataLog.simpleDatalog(temp_2_3,POWER_UNIT,test_no++,2);
				UF.DataLog.simpleDatalog(temp_2_4,POWER_UNIT,test_no++,2);
				UF.DataLog.simpleDatalog(board2_temp,POWER_UNIT,test_no,1);
				UF.DataLog.simpleDatalog(board2_temp,POWER_UNIT,test_no,2);

			}
			hw.vi->force_v(pin_group.ForceHi,0);
			hw.vi->disconnect(pin_group.All_pins);
			UF.Timer.Delay(1);
			hw.vi->clear_alarm_status();
		}
	}
	else
	{
		{
			sprintf(msg, "measure_temperature. Instrument is not ready");
			ErrorMessage(msg);
		}
		hw.vi->disconnect(pin_group.All_pins);
	}
	stop_message = false;
	hw.vi->enable_alarm_checking();
}
