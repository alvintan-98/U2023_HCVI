//==============================================================================
// did_fault_occur.cpp (User function)
//
//	void did_fault_occur_user_init(test_function& func)
//	void did_fault_occur(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "did_fault_occur.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void did_fault_occur_user_init(test_function& func)
{
	did_fault_occur_params *ours;
	ours = (did_fault_occur_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************
// *************************************************************************
void did_fault_occur(test_function& func)
{
	// The two lines below must be the first two in the function.
	did_fault_occur_params *ours;
	ours = (did_fault_occur_params *)func.params;
	msBool status(pin_group.ForceHi);
	msDouble meas_v_hv_1024(pin_group.ForceHi,1);
	printf("\n did_fault_occur\n");
	char     msg[256] = {0};
	int test_no = 1;
	double holdoff = 2500e-3;
	stop_message = true;
	hw.vi->disable_alarm_checking();
	//provide no fault status
	hw.vi->force_v(pin_group.ForceHi,0,125);

	hw.vi->disconnect(pin_group.All_pins);
	//hw.vi->gate_off(pin_group.ForceHi);
	UF.Timer.Delay(3);
	hw.vi->clear_alarm_status(pin_group.ForceHi);
	UF.Timer.Delay(0.5);
	//get fault status
	hw.vi->did_fault_occur(pin_group.ForceHi,status);
	smartDatalog(status, POWER_UNIT, test_no++, pin.FH_1);
	smartDatalog(status, POWER_UNIT, test_no++, pin.FH_2);

	hw.vi->measure_current(pin_group.ForceHi, meas_v_hv_1024, holdoff);
	hw.vi->did_fault_occur(pin_group.ForceHi,status);
	smartDatalog(status, POWER_UNIT, test_no++, pin.FH_1);
	smartDatalog(status, POWER_UNIT, test_no++, pin.FH_2);
	// reset alarms 
	UF.Timer.Delay(3);
	hw.vi->clear_alarm_status(pin_group.ForceHi);
	UF.Timer.Delay(0.5);
	hw.vi->did_fault_occur(pin_group.ForceHi,status);
	smartDatalog(status, POWER_UNIT, test_no++, pin.FH_1);
	smartDatalog(status, POWER_UNIT, test_no++, pin.FH_2);

	//check interlocks faults
	//open interlocks' relays on the Board
	if(pEnable_Disable_HV_Cable_Relay)
	{
		pEnable_Disable_HV_Cable_Relay(4, BOARD_CONNECTOR_B, false);
		pEnable_Disable_HV_Cable_Relay(4, BOARD_CONNECTOR_A, false);
		pEnable_Disable_HV_Cable_Relay(17, BOARD_CONNECTOR_A, false);
		pEnable_Disable_HV_Cable_Relay(17, BOARD_CONNECTOR_B, false);
		pEnable_Disable_HV_Cable_Relay(10, BOARD_CONNECTOR_A, false);
		pEnable_Disable_HV_Cable_Relay(10, BOARD_CONNECTOR_B, false);
	}
	UF.Timer.Delay(1);
	//check faults
	hw.vi->clear_alarm_status(pin_group.ForceHi);
	UF.Timer.Delay(1);
	hw.vi->did_fault_occur(pin_group.ForceHi,status);
	////hw.VSX->get_fault_status(alias.VSX_1,fault_1,chan_mask_1);
	////hw.VSX->get_fault_status(alias.VSX_2,fault_2,chan_mask_2);
	smartDatalog(status, POWER_UNIT, test_no++, pin.FH_1);
	smartDatalog(status, POWER_UNIT, test_no++, pin.FH_2);
	//restore interlocks
	if(pEnable_Disable_HV_Cable_Relay)
	{
		pEnable_Disable_HV_Cable_Relay(4, BOARD_CONNECTOR_A, true);
		pEnable_Disable_HV_Cable_Relay(4, BOARD_CONNECTOR_B, true);
		pEnable_Disable_HV_Cable_Relay(17, BOARD_CONNECTOR_A, true);
		pEnable_Disable_HV_Cable_Relay(17, BOARD_CONNECTOR_B, true);
		pEnable_Disable_HV_Cable_Relay(10, BOARD_CONNECTOR_A, true);
		pEnable_Disable_HV_Cable_Relay(10, BOARD_CONNECTOR_B, true);
	}
	//run is_instrument ready to restore 
	UF.Timer.Delay(1);
	hw.vi->is_instrument_ready(pin_group.ForceHi,6,status);
	if ( EQUAL != Compare(status, TRUE) ) 
	{
		sprintf(msg, "did_fault_occur.Interlocks. Instrument is not ready");
		ErrorMessage(msg);
	}

	hw.vi->disconnect(pin_group.All_pins);
	UF.Timer.Delay(1);
	hw.vi->clear_alarm_status();
	hw.vi->enable_alarm_checking();
	stop_message = false;
}
