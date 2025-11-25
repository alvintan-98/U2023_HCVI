//==============================================================================
// set_bandwidth.cpp (User function)
//
//	void set_bandwidth_user_init(test_function& func)
//	void set_bandwidth(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "set_bandwidth.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void set_bandwidth_user_init(test_function& func)
{
	set_bandwidth_params *ours;
	ours = (set_bandwidth_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void set_bandwidth(test_function& func)
{
	// The two lines below must be the first two in the function.
	set_bandwidth_params *ours;
	ours = (set_bandwidth_params *)func.params;
////////////////////////////////////////////////////////////////////////////////////////
//	Set a small bandwith
//	Provide a voltage pulse
//	Provide any delay for voltage settling
//	Measure voltage 
//	Assure that measured value is less than forced value.
//	Set a biggest bandwidth.
//	Provide the same delay
//	Measure voltage.
//	Assure that measured value is the same as forced.
/////////////////////////////////////////////////////////////////////////////////////////
	printf("\n set_bandwidth\n");
	int test_no = 1;
	msDouble meas_v_hv_200(pin_group.ForceHi,1);
	msDouble meas_v_hv_1600(pin_group.ForceHi,1);
	msDouble force_v(pin_group.ForceHi, 1);
	msInt result(pin_group.ForceHi, 1);
	double v_range;
	msBool   status(pin_group.ForceHi);
	char     msg[256] = {0};
	double settlingTime = 1e-3;
	double holdoff = 500e-6;
	double meas_200;
	double meas_1600;

	stop_message = true;
	hw.vi->disable_alarm_checking();
	
	hw.vi->disconnect(pin_group.ForceAndMeas);

	hw.vi->is_instrument_ready(pin_group.ForceHi, 6, status);	
	if ( EQUAL == Compare(status, TRUE) ) 
	{
		hw.vi->force_v(pin_group.ForceHi,0);
		UF.Timer.Delay(settlingTime);
		
		hw.vi->set_bandwidth(pin_group.ForceHi, 200);
		UF.Timer.Delay(settlingTime);
		force_v = 100.0; 
		v_range = 125.0;
		hw.vi->force_v(pin_group.ForceHi,force_v, v_range);
		UF.Timer.Delay(settlingTime);

		hw.vi->measure_voltage(pin_group.ForceHi, meas_v_hv_200, holdoff,v_range);
		//smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_1);
		//smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_2);

		hw.vi->force_v(pin_group.ForceHi,0);
		UF.Timer.Delay(settlingTime);
		hw.vi->set_bandwidth(pin_group.ForceHi,1600);
		UF.Timer.Delay(settlingTime);
		force_v = 100.0; 
		v_range = 125.0;
		hw.vi->force_v(pin_group.ForceHi,force_v);
		UF.Timer.Delay(settlingTime);
		hw.vi->measure_voltage(pin_group.ForceHi, meas_v_hv_1600, holdoff,v_range);
		int pin_count;
		UF.Common.GetGroupPinCount(pin_group.ForceHi,pin_count);
		START_SERIALIZATION
			for(int i = 0; i<pin_count;i++)
			{
				meas_v_hv_1600.get_site_pin_sample_value_by_index(SiteI,i,0,&meas_1600);
				meas_v_hv_200.get_site_pin_sample_value_by_index(SiteI,i,0,&meas_200);
				if(meas_200 < meas_1600) 
					result.set_site_pin_sample_value_by_index(SiteI,i,0,TRUE);
				else
					result.set_site_pin_sample_value_by_index(SiteI,i,0,FALSE);
			}
		END_SERIALIZATION
		smartDatalog(result, POWER_UNIT, test_no++, pin.FH_1);
		smartDatalog(result, POWER_UNIT, test_no++, pin.FH_2);
		hw.vi->force_v(pin_group.ForceHi,0);
		UF.Timer.Delay(settlingTime);

	}
	else
	{
		{
			sprintf(msg, "Set_bandwidth.Instrument is not ready");
			ErrorMessage(msg);
		}
		hw.vi->disconnect(pin_group.All_pins);
	}
	stop_message = false;
	hw.vi->enable_alarm_checking();
}
