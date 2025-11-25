//==============================================================================
// Gas_Guage.cpp (User function)
//
//	void Gas_Guage_user_init(test_function& func)
//	void Gas_Guage(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Gas_Guage.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Gas_Guage_user_init(test_function& func)
{
	Gas_Guage_params *ours;
	ours = (Gas_Guage_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Gas_Guage(test_function& func)
{
	// The two lines below must be the first two in the function.
	Gas_Guage_params *ours;
	ours = (Gas_Guage_params *)func.params;

	UINT16 fault_status, ch_mask, fault_status_before, ch_mask_before;
	UINT16 Energy_fault_start, ch_mask_start, Energy_fault_draw_down, ch_mask_draw_down;
	UINT16 Energy_fault_exausted, ch_mask_exausted, Energy_fault_recharged, ch_mask_recharged;
	msDouble Fault_start(pin.VSX1_F_A, 1);
	msDouble Fault_draw_down(pin.VSX1_F_A, 1);
	msDouble Fault_exausted(pin.VSX1_F_A, 1);
	msDouble Fault_recharged(pin.VSX1_F_A, 1);
	msDouble Curr_start(pin.VSX1_F_A, 10);
	msDouble Curr_draw_down(pin.VSX1_F_A, 1024); //max samples you can take 1024
//	msDouble Curr_exausted(pin.VSX1_F_A, 1024); // was 1024, slower algorithum
	msDouble Curr_exausted(pin.VSX1_F_A, 100); // 
	msDouble Curr_recharged(pin.VSX1_F_A, 10);
	msDouble GG_start(pin.VSX1_F_A, 1);
	msDouble GG_draw_down(pin.VSX1_F_A, 1);
	msDouble GG_exausted(pin.VSX1_F_A, 1);
	msDouble GG_recharged(pin.VSX1_F_A, 1);	
	double credit_s1;
	double credit_s2;
	msBool	 vsx_status_a (pin.VSX1_F_A,1);
	
	//vsx_status_a =  VSX_Initialize(pin.VSX1_F_A, pin_group.ALL_FA,pin_group.ALL_MA); //single pin for board init, pins to connect 
	//hw.VSX->initialize(alias.Slot_17_VSX); // debug
	//hw.vi->is_instrument_ready(pin.VSX1_F_A,3,vsx_status_a);  //debug

	hw.vi->disable_alarm_checking();	
	hw.vi->clear_alarm_status(pin.VSX1_F_A);

	hw.relay->open(pin_group.ALL_CBITS);
	hw.relay->open(pin.k101_201);
	hw.relay->open(pin.k105_205);
	UF.Timer.Delay(1e-3);	//wait time

	//Setup first channel for gas gauge
	hw.vi->connect(pin.VSX1_F_A);
	hw.vi->set_bandwidth(pin.VSX1_F_A, 800.0);
	hw.VSX->set_sample_period(alias.Slot_17_VSX, 15, 1e-3, VSX_MEASURE_I);
	UF.Timer.Delay(250e-3);	//wait time, work around for spr "is_instrument_ready"

	hw.vi->set_dc(pin.VSX1_F_A, 1250, 1e-3 );
	UF.Timer.Delay(3e-3);	//wait time

	// set number of samples to 10
	hw.vi->measure_current(pin.VSX1_F_A, Curr_start, 1e-3 );
	UF.Timer.Delay(50e-3);
	hw.VSX->get_gate_credit(alias.Slot_17_VSX, VSX_CS_CHAN_0, credit_s1);
	hw.VSX->get_gate_credit(alias.Slot_17_VSX, VSX_CS_CHAN_2, credit_s2);
	GG_start.set_site_value(1, credit_s1);
	GG_start.set_site_value(2, credit_s2);
	hw.VSX->get_fault_status(alias.Slot_17_VSX, Energy_fault_start, ch_mask_start);  
	Fault_start.set_site_value(1, Energy_fault_start);
	Fault_start.set_site_value(2, Energy_fault_start);

	// set number of samples to 1024
	hw.vi->measure_current(pin.VSX1_F_A, Curr_draw_down, 1e-3 );
	UF.Timer.Delay(50e-3);
	hw.VSX->get_gate_credit(alias.Slot_17_VSX, VSX_CS_CHAN_0, credit_s1);
	hw.VSX->get_gate_credit(alias.Slot_17_VSX, VSX_CS_CHAN_2, credit_s2);
	GG_draw_down.set_site_value(1, credit_s1);
	GG_draw_down.set_site_value(2, credit_s2);
	hw.VSX->get_fault_status(alias.Slot_17_VSX, Energy_fault_draw_down, ch_mask_draw_down);  
	Fault_draw_down.set_site_value(1, Energy_fault_draw_down);
	Fault_draw_down.set_site_value(2, Energy_fault_draw_down);

//----------- old algorithum w/1024 samples per measure 
/*	for (int i = 0; i<3;i++)
	{
		hw.vi->measure_current(pin.VSX1_F_A, Curr_exausted, 1e-3 );
	    UF.Timer.Delay(50e-3);	
		hw.VSX->get_gate_credit(alias.Slot_17_VSX, VSX_CS_CHAN_0, credit_s1);
		hw.VSX->get_gate_credit(alias.Slot_17_VSX, VSX_CS_CHAN_2, credit_s2);
	}
*/
//----------- new algorithum w/100 samples per measure, faster
	for (int i=0; i<6; i++)// need to be below 20% threshold of credit to throw fault
	{
		hw.vi->measure_current(pin.VSX1_F_A, Curr_exausted, 100e-3 );
		UF.Timer.Delay(3e-3);	
		hw.VSX->get_gate_credit(alias.Slot_17_VSX, VSX_CS_CHAN_0, credit_s1);
		hw.VSX->get_gate_credit(alias.Slot_17_VSX, VSX_CS_CHAN_2, credit_s2);
	}
	GG_exausted.set_site_value(1, credit_s1);
	GG_exausted.set_site_value(2, credit_s2);
	hw.VSX->get_fault_status(alias.Slot_17_VSX, Energy_fault_exausted, ch_mask_exausted);  
	Fault_exausted.set_site_value(1, Energy_fault_exausted);
	Fault_exausted.set_site_value(2, Energy_fault_exausted);

	UF.Timer.Delay(300e-3);	//wait time, work around for spr "is_instrument_ready"
	hw.vi->is_instrument_ready(pin.VSX1_F_A,4,vsx_status_a);  // 3 second time out 

	// set number of samples to 10
	hw.vi->measure_current(pin.VSX1_F_A, Curr_recharged, 1e-3 );
	UF.Timer.Delay(50e-3);
	hw.VSX->get_gate_credit(alias.Slot_17_VSX, VSX_CS_CHAN_0, credit_s1);
	hw.VSX->get_gate_credit(alias.Slot_17_VSX, VSX_CS_CHAN_2, credit_s2);
	GG_recharged.set_site_value(1, credit_s1);
	GG_recharged.set_site_value(2, credit_s2);
	hw.VSX->get_fault_status(alias.Slot_17_VSX, Energy_fault_recharged, ch_mask_recharged);  
	Fault_recharged.set_site_value(1, Energy_fault_recharged);
	Fault_recharged.set_site_value(2, Energy_fault_recharged);
	
	//Clean Up
	hw.vi->set_dc(pin.VSX1_F_A, 0, 1e-3 );
	UF.Timer.Delay(30e-3);	//wait time
	hw.vi->disconnect(pin.VSX1_F_A);	

	//datalog
	int testno = 1;
	smartDatalog(GG_start,			POWER_UNIT, testno++, pin.VSX1_F_A,	DATALOG_AVG);
	smartDatalog(Fault_start,		POWER_UNIT, testno++, pin.VSX1_F_A);
	smartDatalog(GG_draw_down,		POWER_UNIT, testno++, pin.VSX1_F_A,	DATALOG_AVG);
	smartDatalog(Fault_draw_down,	POWER_UNIT, testno++, pin.VSX1_F_A);
	smartDatalog(GG_exausted,		POWER_UNIT, testno++, pin.VSX1_F_A,	DATALOG_AVG);
	smartDatalog(Fault_exausted,	POWER_UNIT, testno++, pin.VSX1_F_A);
	smartDatalog(GG_recharged,		POWER_UNIT, testno++, pin.VSX1_F_A,	DATALOG_AVG);
	smartDatalog(Fault_recharged,	POWER_UNIT, testno++, pin.VSX1_F_A);

	hw.vi->enable_alarm_checking();
	UF.Timer.Delay(3e-3);	//wait time
}
