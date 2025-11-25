//==============================================================================
// Channel_US_Alarm.cpp (User function)
//
//	void Channel_US_Alarm_user_init(test_function& func)
//	void Channel_US_Alarm(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Channel_US_Alarm.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Channel_US_Alarm_user_init(test_function& func)
{
	Channel_US_Alarm_params *ours;
	ours = (Channel_US_Alarm_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Channel_US_Alarm(test_function& func)
{
	// The two lines below must be the first two in the function.
	Channel_US_Alarm_params *ours;
	ours = (Channel_US_Alarm_params *)func.params;

	UINT16 fault_status, ch_mask;
	int site;
	msDouble US_Alarm_off(pin.VSX1_F_A, 10);
	msDouble US_Alarm_on(pin.VSX1_F_A, 10);
	msDouble US_Alarm_back_off(pin.VSX1_F_A, 10);
	msDouble MeasVoltage(pin.VSX1_F_A, 10);
	msBool timeout_status(pin.VSX1_F_A, 1);
	//msBool	 vsx_status_a (pin.VSX1_F_A,1);
    //vsx_status_a =  VSX_Initialize(pin.VSX1_F_A, pin_group.ALL_FA,pin_group.ALL_MA); //single pin for board init, pins to connect 

	hw.vi->clear_alarm_status(pin.VSX1_F_A);
	hw.vi->is_instrument_ready(pin.VSX1_F_A, 5e-3, timeout_status);
	//hw.vi->set_under_voltage_alarm(pin.VSX1_F_A, 100);
	hw.VSX->get_fault_status(alias.Slot_17_VSX, fault_status, ch_mask);  

	hw.vi->force_v(pin.VSX1_F_A, 110, 125, -10e-3, 10e-3);
	UF.Timer.Delay(ours->delay);
	//hw.vi->measure_voltage(pin.VSX1_F_A, MeasVoltage, 200e-6, 125);
	hw.VSX->get_fault_status(alias.Slot_17_VSX, fault_status, ch_mask);  

	for (site = FIRST_SITE; site <= LAST_SITE; site++)
	{
		if (fault_status == 0)
			US_Alarm_off = 1;
		else
			US_Alarm_off = 0;
	}

	hw.vi->force_v(pin.VSX1_F_A, 90, 125, -10e-3, 10e-3);
	UF.Timer.Delay(ours->delay);
	hw.VSX->get_fault_status(alias.Slot_17_VSX, fault_status, ch_mask);  

	for (site = FIRST_SITE; site <= LAST_SITE; site++)
	{
		if (fault_status != 0)
			US_Alarm_on = 1;
		else
			US_Alarm_on = 0;
	}

	hw.vi->force_v(pin.VSX1_F_A, 110, 125, -10e-3, 10e-3);
	UF.Timer.Delay(ours->delay);
	hw.VSX->get_fault_status(alias.Slot_17_VSX, fault_status, ch_mask);  

	for (site = FIRST_SITE; site <= LAST_SITE; site++)
	{
		if (fault_status == 0)
			US_Alarm_back_off = 1;
		else
			US_Alarm_back_off = 0;
	}

	//HVSX_EOT(pin_group.ALL_FB,pin_group.ALL_MB,pin_group.ALL_CBITS);

	hw.vi->force_v(pin.VSX1_F_A, 0, 125, -10e-3, 10e-3);
	hw.vi->gate_off(pin.VSX1_F_A);

	smartDatalog(US_Alarm_off,      POWER_UNIT, 1, pin.VSX1_F_A, DATALOG_AVG, 7); 
	smartDatalog(US_Alarm_on,       POWER_UNIT, 2, pin.VSX1_F_A, DATALOG_AVG, 7); 
	smartDatalog(US_Alarm_back_off, POWER_UNIT, 3, pin.VSX1_F_A, DATALOG_AVG, 7); 

}
