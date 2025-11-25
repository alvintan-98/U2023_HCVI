//==============================================================================
// configure.cpp (User function)
//
//	void configure_user_init(test_function& func)
//	void configure(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "configure.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void configure_user_init(test_function& func)
{
	configure_params *ours;
	ours = (configure_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void configure(test_function& func)
{
	// The two lines below must be the first two in the function.
	configure_params *ours;
	ours = (configure_params *)func.params;

	hw.vi->disable_alarm_checking();
	hw.CBITS->initialize(alias.CBITS_23);
	hw.DVI->initialize(alias.DVI_9);
	hw.MUX->initialize(alias.MUX_20);
	hw.MUX->initialize(alias.MUX_24);
	hw.QFVI->initialize(alias.QFVI_2);
	
	msDouble meas1(pin.sense_h);
	msDouble meas1current(pin.sense_h);
	msDouble meas2(pin.ch2_sense_h);
	msDouble meas3(pin.ch3_sense_h);
	msDouble meas4(pin.ch4_sense_h);
	msDouble measAll(pin_group.group_qfvi_all_senses);
	msDouble measAllcurrent(pin_group.group_qfvi_all_senses);
	msDouble measInter(pin_group.sense_interconnected);
	msDouble measInterCurrent(pin_group.sense_interconnected);
	msDouble force_volt_smart(pin.force_h);
	msDouble force_current_smart(pin.force_h);
	msDouble force_volt_interconnect(pin_group.force_interconnect);
	msDouble force_current_interconnect(pin_group.force_interconnect);
	msDouble force_volt_all(pin_group.group_qfvi_all_forces);
	msDouble force_current_all(pin_group.group_qfvi_all_forces);

	msDouble voltage_clamp(pin_group.group_qfvi_all_forces);
	msDouble voltage_clamp_interconnect(pin_group.group_qfvi_all_forces);
	double meas_holdoff = 0.1;
	double clearance = 0.25;
	int test_number =1;
	voltage_clamp_interconnect = 1.0;
	hw.vi->disable_alarm_checking();
	hw.vi->connect(pin_group.group_qfvi_all_forces_senses);
	hw.vi->clear_alarm_status();
	//***********config 1 all independed i1************
	force_volt_all.set_value(60.0);
	force_current_all.set_value(1.0);
	hw.relay->close(pin_group.group_conf1);		//R1,R2,R3,R4 QFVI channels structured as four independent supplies
	hw.vi->configure(pin_group.group_qfvi_all_forces_senses,60.0,5.0);
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status();
	UF.Timer.Delay(0.1);
	//force voltage pos/neg
	hw.vi->set_dc(pin_group.group_qfvi_all_forces,force_volt_all,60.0,force_current_all,1.0);
	hw.vi->measure_voltage(pin_group.group_qfvi_all_senses, measAll, meas_holdoff,60.0);
	hw.vi->measure_current(pin_group.group_qfvi_all_senses, measAllcurrent, meas_holdoff,1.0);
	hw.vi->gate_off(pin_group.group_qfvi_all_forces);
	smartDatalog(measAll, POWER_UNIT,test_number, pin.sense_h);
	test_number++; //1
	smartDatalog(measAll, POWER_UNIT,test_number, pin.ch2_sense_h);
	test_number++; //2
	smartDatalog(measAll, POWER_UNIT,test_number, pin.ch3_sense_h);
	test_number++; //3
	smartDatalog(measAll, POWER_UNIT,test_number, pin.ch4_sense_h);
	test_number++; //4
	hw.vi->gate_off(pin_group.group_qfvi_all_forces);
	smartDatalog(measAllcurrent, POWER_UNIT,test_number, pin.sense_h);
	test_number++;//5
	smartDatalog(measAllcurrent, POWER_UNIT,test_number, pin.ch2_sense_h);
	test_number++;//6
	smartDatalog(measAllcurrent, POWER_UNIT,test_number, pin.ch3_sense_h);
	test_number++;//7
	smartDatalog(measAllcurrent, POWER_UNIT,test_number, pin.ch4_sense_h);
	test_number++;//8
	UF.Timer.Delay(0.1);
	//negative voltage
	hw.vi->set_dc(pin_group.group_qfvi_all_forces,-force_volt_all,60.0,force_current_all,1.0);
	hw.vi->measure_voltage(pin_group.group_qfvi_all_senses, measAll, meas_holdoff,60.0);
	hw.vi->measure_current(pin_group.group_qfvi_all_senses, measAllcurrent, meas_holdoff,1.0);
	hw.vi->gate_off(pin_group.group_qfvi_all_forces);

	smartDatalog(measAll, POWER_UNIT,test_number, pin.sense_h);
	test_number++;//9
	smartDatalog(measAll, POWER_UNIT,test_number, pin.ch2_sense_h);
	test_number++;//10
	smartDatalog(measAll, POWER_UNIT,test_number, pin.ch3_sense_h);
	test_number++;//11
	smartDatalog(measAll, POWER_UNIT,test_number, pin.ch4_sense_h);
	test_number++;//12
	smartDatalog(measAllcurrent, POWER_UNIT,test_number, pin.sense_h);
	test_number++;//13
	smartDatalog(measAllcurrent, POWER_UNIT,test_number, pin.ch2_sense_h);
	test_number++;//14
	smartDatalog(measAllcurrent, POWER_UNIT,test_number, pin.ch3_sense_h);
	test_number++;//15
	smartDatalog(measAllcurrent, POWER_UNIT,test_number, pin.ch4_sense_h);
	test_number++;//16
	hw.relay->open(pin_group.group_conf1);		// quit config 1 
	UF.Timer.Delay(0.1);

	//*****************config 2  all serial********************
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status();
	hw.relay->close(pin_group.group_conf2);	 //	R5,R6,R7,R16	// QFVI channels structured as s4
	hw.vi->configure(pin.force_h,220.0,5.0);
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status(pin.force_h);
	force_volt_smart.set_value(200.0);
	force_current_smart.set_value(1.0);
	UF.Timer.Delay(0.1);
	//force voltage pos/neg
	hw.vi->set_dc(pin.force_h,force_volt_smart,240.0,force_current_smart,1.0);
	hw.vi->measure_voltage(pin.sense_h, meas1, meas_holdoff,240.0);
	hw.vi->measure_current(pin.sense_h, meas1current, meas_holdoff,1.0);
	hw.vi->gate_off(pin.force_h);
	smartDatalog(meas1, POWER_UNIT,test_number, pin.sense_h);
	test_number++;//17
	smartDatalog(meas1current, POWER_UNIT,test_number, pin.sense_h);
	test_number++;//18
	hw.vi->gate_off(pin.force_h);
	UF.Timer.Delay(0.1);
	hw.vi->set_dc(pin.force_h,-force_volt_smart,240.0,force_current_smart,1.0);
	hw.vi->measure_voltage(pin.sense_h, meas1, meas_holdoff,240.0);
	hw.vi->measure_current(pin.sense_h, meas1current, meas_holdoff,1.0);
	hw.vi->gate_off(pin.force_h);
	smartDatalog(meas1, POWER_UNIT,test_number, pin.sense_h);
	test_number++;//19
	smartDatalog(meas1current, POWER_UNIT,test_number, pin.sense_h);
	test_number++;	//20
	UF.Timer.Delay(0.5);
	hw.relay->open(pin_group.group_conf2);	 // quit config 2 
	hw.vi->disable_alarm_checking();
	hw.vi->configure(pin.force_h,60.0,5.0);
	hw.vi->disable_alarm_checking();
	hw.vi->configure(pin_group.group_qfvi_all_forces_senses,60.0,5.0);
	hw.vi->disable_alarm_checking();
	//******************config 3 all parallel***************************
	hw.vi->disable_alarm_checking();
	//hw.vi->clear_alarm_status();
	hw.relay->close(pin_group.group_conf3);	 //	R8,R9,R10,R11,R12,R13,R14	// QFVI channels structured as p4
	hw.vi->configure(pin.force_h,60.0,20.0);
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status(pin.force_h);
	force_volt_smart.set_value(60.0);
	force_current_smart.set_value(4.0);
	//force voltage pos/neg
	hw.vi->force_i(pin.force_h,0.06,0.1,-1,+60);
	hw.vi->gate_on(pin.force_h);
	//hw.vi->set_dc(pin.force_h,force_volt_smart,60.0,force_current_smart,4.0);
	hw.vi->measure_voltage(pin.sense_h, meas1, meas_holdoff,60.0);
	hw.vi->measure_current(pin.sense_h, meas1current, meas_holdoff);
	hw.vi->gate_off(pin.force_h);
	smartDatalog(meas1, POWER_UNIT,test_number, pin.sense_h);
	test_number++;//21
	UF.Timer.Delay(0.1);
	smartDatalog(meas1current, POWER_UNIT,test_number, pin.sense_h);
	test_number++;//22
	hw.vi->force_i(pin.force_h,-0.06,0.1,-60,+1);
	hw.vi->gate_on(pin.force_h);
	//hw.vi->set_dc(pin.force_h,-force_volt_smart,60.0,force_current_smart,4.0);
	hw.vi->measure_voltage(pin.sense_h, meas1, meas_holdoff,60.0);
	hw.vi->measure_current(pin.sense_h, meas1current, meas_holdoff);
	hw.vi->gate_off(pin.force_h);
	smartDatalog(meas1, POWER_UNIT,test_number, pin.sense_h);
	test_number++;//23
	smartDatalog(meas1current, POWER_UNIT,test_number, pin.sense_h);
	test_number++;	//24
	UF.Timer.Delay(0.1);
	hw.vi->disable_alarm_checking();
	hw.vi->configure(pin.force_h,60.0,5.0);
	hw.vi->disable_alarm_checking();
	hw.vi->configure(pin_group.group_qfvi_all_forces_senses,60.0,5.0);
	hw.vi->disable_alarm_checking();
	hw.relay->open(pin_group.group_conf3);	 // quit config 3 
	

	//*******************config 4  2 groups serial***************************
	hw.relay->close(pin_group.group_conf4);	 //	R5,R7,R14,R15	// QFVI channels structured as s2s2
	hw.vi->configure(pin_group.force_interconnect,120.0,5.0);
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status(pin_group.force_interconnect);
	UF.Timer.Delay(0.1);
	force_volt_interconnect.set_value(120.0);
	force_current_interconnect.set_value(1.0);
	//force voltage pos/neg
	hw.vi->set_dc(pin_group.force_interconnect,force_volt_interconnect,120.0,force_current_interconnect,1.0);
	hw.vi->measure_voltage(pin_group.sense_interconnected, measInter, meas_holdoff,120.0);
	hw.vi->measure_current(pin_group.sense_interconnected, measInterCurrent, meas_holdoff,1);
	hw.vi->gate_off(pin_group.force_interconnect);
	smartDatalog(measInter, POWER_UNIT,test_number, pin.sense_h);
	test_number++;//25
	smartDatalog(measInter, POWER_UNIT,test_number, pin.ch3_sense_h);
	test_number++;//26
	smartDatalog(measInterCurrent, POWER_UNIT,test_number, pin.sense_h);
	test_number++;//27
	smartDatalog(measInterCurrent, POWER_UNIT,test_number, pin.ch3_sense_h);
	test_number++;//28
	UF.Timer.Delay(0.1);

	hw.vi->set_dc(pin_group.force_interconnect,-force_volt_interconnect,120.0,force_current_interconnect,1.0);
	hw.vi->measure_voltage(pin_group.sense_interconnected, measInter, meas_holdoff,120.0);
	hw.vi->measure_current(pin_group.sense_interconnected, measInterCurrent, meas_holdoff,1);
	hw.vi->gate_off(pin_group.force_interconnect);
	smartDatalog(measInter, POWER_UNIT,test_number, pin.sense_h);
	test_number++;//29
	smartDatalog(measInter, POWER_UNIT,test_number, pin.ch3_sense_h);
	test_number++;//30
	smartDatalog(measInterCurrent, POWER_UNIT,test_number, pin.sense_h);
	test_number++;//31
	smartDatalog(measInterCurrent, POWER_UNIT,test_number, pin.ch3_sense_h);
	test_number++;//32
	UF.Timer.Delay(0.1);
	hw.vi->disable_alarm_checking();
	hw.vi->configure(pin_group.force_interconnect,60.0,5.0);
	hw.vi->disable_alarm_checking();
	hw.vi->configure(pin_group.group_qfvi_all_forces_senses,60.0,5.0);
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status();
	hw.relay->open(pin_group.group_conf4);	 // quit config  4

	//*********************config 5  2 groups parallel**********************
	hw.relay->close(pin_group.group_conf5);	 //	R8,R9,R12,R13,R14,R15	// QFVI channels structured as p2p2
	hw.vi->configure(pin_group.force_interconnect,60.0,10.0);
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status(pin_group.force_interconnect);
	UF.Timer.Delay(0.1);
	hw.vi->disable_alarm_checking();
	force_volt_interconnect.set_value(60.0);
	force_current_interconnect.set_value(2.0);

	//force voltage pos/neg
	hw.vi->force_i(pin_group.force_interconnect,0.2,1,-1,+60);
	hw.vi->gate_on(pin_group.force_interconnect);
	//hw.vi->set_dc(pin_group.force_interconnect,force_volt_interconnect,60.0,force_current_interconnect,2.0);
	hw.vi->measure_voltage(pin_group.sense_interconnected, measInter, meas_holdoff,60.0);
	hw.vi->measure_current(pin_group.sense_interconnected, measInterCurrent, meas_holdoff,2);
	hw.vi->gate_off(pin_group.force_interconnect);
	smartDatalog(measInter, POWER_UNIT,test_number, pin.sense_h);
	test_number++;//33
	smartDatalog(measInter, POWER_UNIT,test_number, pin.ch3_sense_h);
	test_number++;//34
	smartDatalog(measInterCurrent, POWER_UNIT,test_number, pin.sense_h);
	test_number++;//35
	smartDatalog(measInterCurrent, POWER_UNIT,test_number, pin.ch3_sense_h);
	test_number++;//36
	UF.Timer.Delay(0.1);
	hw.vi->force_i(pin_group.force_interconnect,-0.20,1,-60,+1);
	hw.vi->gate_on(pin_group.force_interconnect);
	//hw.vi->set_dc(pin_group.force_interconnect,-force_volt_interconnect,60.0,force_current_interconnect,2.0);
	hw.vi->measure_voltage(pin_group.sense_interconnected, measInter, meas_holdoff,60.0);
	hw.vi->measure_current(pin_group.sense_interconnected, measInterCurrent, meas_holdoff,2);
	hw.vi->gate_off(pin_group.force_interconnect);
	smartDatalog(measInter, POWER_UNIT,test_number, pin.sense_h);
	test_number++;//37
	smartDatalog(measInter, POWER_UNIT,test_number, pin.ch3_sense_h);
	test_number++;//38
	smartDatalog(measInterCurrent, POWER_UNIT,test_number, pin.sense_h);
	test_number++;//39
	smartDatalog(measInterCurrent, POWER_UNIT,test_number, pin.ch3_sense_h);
	test_number++;//40
	UF.Timer.Delay(0.5);
	hw.vi->disable_alarm_checking();
	hw.vi->configure(pin_group.force_interconnect,60.0,5.0);
	hw.vi->disable_alarm_checking();
	hw.vi->configure(pin_group.group_qfvi_all_forces_senses,60.0,5.0);
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status();

	hw.relay->open(pin_group.group_conf5);	 // quit config  5

	//***********************config 6  2 groups parallel and serial*****************
	hw.relay->close(pin_group.group_conf6);

	UF.Timer.Delay(0.1);//	R6,R8,R9,R12,R13,R16	// QFVI channels structured as p2s2
	hw.vi->configure(pin.force_h,120.0,10.0);
	hw.vi->disable_alarm_checking();
	hw.vi->clear_alarm_status(pin.force_h);
	force_volt_smart.set_value(120.0);
	force_current_smart.set_value(2.0);
	//force voltage pos/neg
	hw.vi->set_dc(pin.force_h,force_volt_smart,120.0,force_current_smart,2.0);
	hw.vi->measure_voltage(pin.sense_h, meas1, meas_holdoff,120.0);
	hw.vi->measure_current(pin.sense_h, meas1current, meas_holdoff,2.0);
	hw.vi->gate_off(pin.force_h);
	smartDatalog(meas1, POWER_UNIT,test_number, pin.sense_h);
	test_number++;//41
	smartDatalog(meas1current, POWER_UNIT,test_number, pin.sense_h);
	test_number++;//42
	UF.Timer.Delay(0.1);
	hw.vi->set_dc(pin.force_h,-force_volt_smart,120.0,force_current_smart,2.0);
	hw.vi->measure_voltage(pin.sense_h, meas1, meas_holdoff,120.0);
	hw.vi->measure_current(pin.sense_h, meas1current, meas_holdoff,2.0);
	hw.vi->gate_off(pin.force_h);
	smartDatalog(meas1, POWER_UNIT,test_number, pin.sense_h);
	test_number++;//43
	smartDatalog(meas1current, POWER_UNIT,test_number, pin.sense_h);
	test_number++;//44

	hw.relay->open(pin_group.group_conf6);	 // quit config  6
	hw.QFVI->initialize(alias.QFVI_2);
}
