//==============================================================================
// setup_gate.cpp (User function)
//
//	void setup_gate_user_init(test_function& func)
//	void setup_gate(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "setup_gate.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void setup_gate_user_init(test_function& func)
{
	setup_gate_params *ours;
	ours = (setup_gate_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void setup_gate(test_function& func)
{
	// The two lines below must be the first two in the function.
	setup_gate_params *ours;
	ours = (setup_gate_params *)func.params;
	printf("\n setup_gate\n");
	int test_no = 1;
	BOOL status;
	double voltage = 100.0;
	double v_range = 125.0;
	double current = 1e-3;
	double i_range = 10e-3;
	double pulse_width = 1e-3;
	msBool   status_ready(pin_group.ForceHi);
	int temp_test_no ;
	stop_message = true;
	status = hw.vi->setup_gate(pin_group.ForceHi,voltage,v_range,current,i_range,pulse_width);
	temp_test_no = test_no;
	START_SERIALIZATION
	if(status ==TRUE)
	{
		UF.DataLog.simpleDatalog(voltage,POWER_UNIT,test_no++,SiteI);
		UF.DataLog.simpleDatalog(v_range,POWER_UNIT,test_no++,SiteI);
		UF.DataLog.simpleDatalog(pulse_width,POWER_UNIT,test_no++,SiteI);
	}
	else
	{
		UF.DataLog.simpleDatalog(0.0,POWER_UNIT,test_no++,SiteI);
		UF.DataLog.simpleDatalog(0.0,POWER_UNIT,test_no++,SiteI);
		UF.DataLog.simpleDatalog(0.0,POWER_UNIT,test_no++,SiteI);
	}
	test_no = temp_test_no;
	END_SERIALIZATION
		double load = 1e6;
	status = hw.vi->setup_gate(pin_group.ForceHi,voltage,v_range,current,i_range,pulse_width,load);
	test_no = 4;
	START_SERIALIZATION
	if(status ==TRUE)
	{
		UF.DataLog.simpleDatalog(load,POWER_UNIT,test_no,SiteI);
	}
	else
	{
		UF.DataLog.simpleDatalog(0.0,POWER_UNIT,test_no,SiteI);
	}
	END_SERIALIZATION
	hw.vi->gate_on(pin_group.ForceHi);
	hw.vi->gate_off(pin_group.ForceHi);
	hw.vi->force_v(pin_group.ForceHi,0);
	hw.vi->disconnect(pin_group.All_pins);
	stop_message = false;
}
