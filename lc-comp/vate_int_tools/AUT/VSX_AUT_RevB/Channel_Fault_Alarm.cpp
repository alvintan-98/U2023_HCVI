//==============================================================================
// Channel_Fault_Alarm.cpp (User function)
//
//	void Channel_Fault_Alarm_user_init(test_function& func)
//	void Channel_Fault_Alarm(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Channel_Fault_Alarm.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Channel_Fault_Alarm_user_init(test_function& func)
{
	Channel_Fault_Alarm_params *ours;
	ours = (Channel_Fault_Alarm_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Channel_Fault_Alarm(test_function& func)
{
	// The two lines below must be the first two in the function.
	Channel_Fault_Alarm_params *ours;
	ours = (Channel_Fault_Alarm_params *)func.params;

	UINT16 fault_status, ch_mask;
	msDouble MeasV_on(pin.VSX1_F_A, 10);
	msDouble MeasV_off(pin.VSX1_F_A, 10);
	msDouble MeasV_back_on(pin.VSX1_F_A, 10);
	msDouble MeasCurrent(pin.VSX1_F_A, 300); //max samples you can take 1024
	msBool timeout_status(pin.VSX1_F_A, 1);
	msBool	 vsx_status_a (pin.VSX1_F_A,1);
	double VmeasAvg, ImeasAvg;
	int site;

	//vsx_status_a =  VSX_Initialize(pin.VSX1_F_A, pin_group.ALL_FA,pin_group.ALL_MA); //single pin for board init, pins to connect 

	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status(pin.VSX1_F_A);
	//hw.vi->is_instrument_ready(pin.VSX1_F_A, 5e-3, timeout_status); 
	hw.vi->set_bandwidth(pin.VSX1_F_A, 800);
	hw.vi->connect(pin.VSX1_F_A);

	hw.relay->close(pin.k105_205);
	hw.relay->close(pin.k102_202);
	UF.Timer.Delay(5e-3);

	hw.vi->force_v(pin.VSX1_F_A, ours->Vforce, ours->Vforce, -10e-3, 10e-3);
	UF.Timer.Delay(ours->delay);
	hw.vi->measure_voltage(pin.VSX1_F_A, MeasV_on, 200e-6, ours->Vforce);
	
	hw.VSX->set_sample_period(alias.Slot_17_VSX, 0x0F, 1e-3, VSX_MEASURE_I);
	hw.vi->measure_current(pin.VSX1_F_A, MeasCurrent, 200e-6, 10e-3);
	UF.Timer.Delay(ours->delay);
	UF.Timer.Delay(200e-3);
	hw.vi->measure_voltage(pin.VSX1_F_A, MeasV_off, 200e-6, ours->Vforce);

	hw.vi->force_v(pin.VSX1_F_A, 0, 125, -10e-3, 10e-3);
	UF.Timer.Delay(3e-3);
	hw.vi->is_instrument_ready(pin.VSX1_F_A, 4, timeout_status);
	UF.Timer.Delay(20e-3);

	hw.vi->force_v(pin.VSX1_F_A, ours->Vforce, ours->Vforce, -10e-3, 10e-3);
	UF.Timer.Delay(ours->delay);
	hw.vi->measure_voltage(pin.VSX1_F_A, MeasV_back_on, 200e-6, ours->Vforce);

	hw.vi->force_v(pin.VSX1_F_A, 0, 125, -10e-3, 10e-3);
	hw.vi->enable_alarm_checking();
	//hw.vi->is_instrument_ready(pin.VSX1_F_A, 3, timeout_status);
	hw.vi->disconnect(pin.VSX1_F_A);

	hw.relay->open(pin.k105_205);
	hw.relay->open(pin.k102_202);

	smartDatalog(MeasV_on,      POWER_UNIT, 1, pin.VSX1_F_A, DATALOG_AVG, 7); 
	smartDatalog(MeasV_off,     POWER_UNIT, 2, pin.VSX1_F_A, DATALOG_AVG, 7); 
	smartDatalog(MeasV_back_on, POWER_UNIT, 3, pin.VSX1_F_A, DATALOG_AVG, 7); 
}
