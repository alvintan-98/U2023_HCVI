//==============================================================================
// gate_on_off.cpp (User function)
//
//	void gate_on_off_user_init(test_function& func)
//	void gate_on_off(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "gate_on_off.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void gate_on_off_user_init(test_function& func)
{
	gate_on_off_params *ours;
	ours = (gate_on_off_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void gate_on_off(test_function& func)
{
	// The two lines below must be the first two in the function.
	gate_on_off_params *ours;
	ours = (gate_on_off_params *)func.params;
///////////////////////////////////////////////////////////////////////
//	Use setup_gate() to setup pulse mode.
//	Use gate_on() to force voltage and start pulse.
//	Measure voltage on the channel in the middle of the pulse. 
//	Compare with forced value.
//	Use gate_off() to control pulse duration.
//	Measure voltage on the channel
//	Compare with 0V.
///////////////////////////////////////////////////////////////////////
	printf("\n gate_on_off\n");
	int test_no = 1;
	msDouble meas_v_hv(pin_group.ForceHi, 10);
	msDouble force_v(pin_group.ForceHi, 10);
	msBool   status(pin_group.ForceHi);
	char     msg[256] = {0};
	double settlingTime = 4e-3;
	double holdoff = 1000e-6;
	double voltage = 100.0;
	double v_range = 125.0;
	double current = 4e-3;
	double i_range = 10e-3;
	double pulse_width = 5e-3;
	stop_message = true;
	hw.vi->disable_alarm_checking();
	hw.vi->set_bandwidth(pin_group.ForceHi, 1600);
	hw.vi->connect(pin_group.ForceAndMeas);
	hw.vi->is_instrument_ready(pin_group.ForceHi, 6, status);	
	if ( EQUAL == Compare(status, TRUE) ) 
	{
		//Set_up pin state before pulse
		force_v = 0.0; 
		hw.vi->force_v(pin_group.ForceHi,force_v);
		UF.Timer.Delay(settlingTime);
		//setup gate
		hw.vi->setup_gate(pin_group.ForceHi,voltage,v_range,current,i_range,pulse_width);
		//1-2 Measure voltage before gate_on
		hw.vi->measure_voltage(pin_group.ForceHi, meas_v_hv, holdoff,v_range);
		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_1);
		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_2);

		//gate on
		hw.vi->gate_on(pin_group.ForceHi);

		//3-4 Measure in the middle of the pulse
		hw.vi->measure_voltage(pin_group.ForceHi, meas_v_hv, pulse_width/2,v_range);
		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_1);
		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_2);
		//gate off
		hw.vi->gate_off(pin_group.ForceHi);
		UF.Timer.Delay(settlingTime);
		//5-6 Pulse should be finished
		hw.vi->measure_voltage(pin_group.ForceHi, meas_v_hv, holdoff,v_range);
		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_1);
		smartDatalog(meas_v_hv, POWER_UNIT, test_no++, pin.FH_2);
		//
		hw.vi->force_v(pin_group.ForceHi,0);
		hw.vi->disconnect(pin_group.All_pins);
	}
	else
	{
		{
			sprintf(msg, "Gate_on_off. Instrument is not ready");
			ErrorMessage(msg);
		}
		hw.vi->disconnect(pin_group.All_pins);
	}
	hw.vi->enable_alarm_checking();
	stop_message = false;
}
