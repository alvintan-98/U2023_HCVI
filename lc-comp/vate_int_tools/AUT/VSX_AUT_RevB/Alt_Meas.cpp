//==============================================================================
// Alt_Meas.cpp (User function)
//
//	void Alt_Meas_user_init(test_function& func)
//	void Alt_Meas(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Alt_Meas.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Alt_Meas_user_init(test_function& func)
{
	Alt_Meas_params *ours;
	ours = (Alt_Meas_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Alt_Meas(test_function& func)
{
	// The two lines below must be the first two in the function.
	Alt_Meas_params *ours;
	ours = (Alt_Meas_params *)func.params;

	msDouble volts(pin.OVI1_F);
	msDouble curr(pin.OVI1_F);
	msDouble IMeas_100ua(pin.OVI1_F, 20);
	msDouble IMeas_500ua(pin.OVI1_F, 20);
	msDouble IMeas_1p6ma(pin.OVI1_F, 20);
	msDouble IMeas_2p4ma(pin.OVI1_F, 20);
	msDouble VMeas_100ua(pin.OVI1_F, 20);
	msDouble VMeas_500ua(pin.OVI1_F, 20);
	msDouble VMeas_1p6ma(pin.OVI1_F, 20);
	msDouble VMeas_2p4ma(pin.OVI1_F, 20);
	msDouble B_path_1250V(pin.VSX1_F_B, 20);
	msDouble B_path_625V(pin.VSX1_F_B, 20);
	msDouble B_path_250V(pin.VSX1_F_B, 20);
	msDouble B_path_125V(pin.VSX1_F_B, 20);
	msDouble B_path_curr_1250V(pin.VSX1_F_B, 20);
	msDouble B_path_curr_625V(pin.VSX1_F_B, 20);
	msDouble B_path_curr_250V(pin.VSX1_F_B, 20);
	msDouble B_path_curr_125V(pin.VSX1_F_B, 20);
	msDouble VMeas_3p2ma_B_path(pin.OVI1_F, 20);
	msDouble IMeas_3p2ma_B_path(pin.OVI1_F, 20);
	msBool	 vsx_status_a (pin.VSX1_F_A,1);

	hw.vi->disable_alarm_checking();
	hw.vi->disconnect(pin_group.OVI1_Force);//cleanup, make sure everything is disconnected before we start
	hw.vi->disconnect(pin_group.OVI2_Force);//cleanup, make sure everything is disconnected before we start
	hw.vi->disconnect(pin_group.ALT_A);//cleanup, make sure everything is disconnected before we start
	hw.vi->disconnect(pin_group.ALL_FA);//cleanup, make sure everything is disconnected before we start

	hw.relay->open(pin_group.ALL_CBITS);
	hw.relay->close(pin.k101_201);
	hw.relay->close(pin.k105_205);
	UF.Timer.Delay(1e-3);	//wait time

//	vsx_status_a =  VSX_Initialize(pin.VSX1_F_A, pin_group.ALL_FA,pin_group.ALL_MA); //single pin for board init, pins to connect 
	hw.vi->is_instrument_ready(pin.VSX1_F_A,3,vsx_status_a);  // 3 second time out 

//--------> Connect to alternate path 
	hw.vi->clear_alarm_status(pin.OVI1_F);
	hw.vi->connect(pin.ALT_A1);
	UF.Timer.Delay(3e-3);	//wait time
	
	hw.vi->connect(pin.OVI_GND);
	hw.vi->connect(pin.OVI1_F);
	UF.Timer.Delay(3e-3);	//wait time

////////////// syntax for forcing ovi /////////////////////
	volts = 0.5;
	curr = 100e-6;
	hw.vi->set_dc(pin.OVI1_F,volts, curr);
	UF.Timer.Delay(3e-3);	//wait time 
	hw.vi->measure_voltage(pin.OVI1_F, VMeas_100ua, 1e-3 );
	hw.vi->measure_current(pin.OVI1_F, IMeas_100ua, 1e-3 );

	volts = 2.5;
	curr = 500e-6;
	hw.vi->set_dc(pin.OVI1_F,volts, curr);
	UF.Timer.Delay(3e-3);	//wait time
	hw.vi->measure_voltage(pin.OVI1_F, VMeas_500ua, 1e-3 );
	hw.vi->measure_current(pin.OVI1_F, IMeas_500ua, 1e-3 );

	volts = 8;
	curr = 1.6e-3; //1.6e-3;
	hw.vi->set_dc(pin.OVI1_F,volts, curr);
	UF.Timer.Delay(3e-3);	//wait time
	hw.vi->measure_voltage(pin.OVI1_F, VMeas_1p6ma, 1e-3 );
	hw.vi->measure_current(pin.OVI1_F, IMeas_1p6ma, 1e-3 );

	volts = 12;
	curr = 2.4e-3;
	hw.vi->set_dc(pin.OVI1_F,volts, curr);
	UF.Timer.Delay(3e-3);	//wait time
	hw.vi->measure_voltage(pin.OVI1_F, VMeas_2p4ma, 3e-3 );
	hw.vi->measure_current(pin.OVI1_F, IMeas_2p4ma, 3e-3 );
	
	volts = 0.0;
	hw.vi->set_dc(pin.OVI1_F,volts, curr);
	UF.Timer.Delay(1e-3);	//wait time
	hw.vi->disconnect(pin.OVI1_F);
	UF.Timer.Delay(3e-3);	//wait time
	hw.vi->disconnect(pin.ALT_A1);

//--------> switch back to direct path on VSX
	hw.relay->open(pin.k101_201);
	hw.relay->open(pin.k105_205);
	UF.Timer.Delay(1e-3);	//wait time
	hw.relay->close(pin.k104_204);

//--------> switch to B path on the VSX
	hw.vi->connect(pin.VSX1_F_B);
	hw.VSX->set_sample_period(alias.Slot_17_VSX, 15, 1e-3, VSX_MEASURE_VI);
	hw.vi->set_bandwidth( pin.VSX1_F_B, 800.0);

	hw.vi->force_v(pin.VSX1_F_B, 1250, 1250, -10e-3, 10e-3);
	UF.Timer.Delay(50e-3);	//wait time
	hw.vi->measure_voltage(pin.VSX1_F_B, B_path_1250V, 1e-3 );
	hw.vi->measure_current(pin.VSX1_F_B, B_path_curr_1250V, 1e-3 );
	
	hw.vi->force_v(pin.VSX1_F_B, 625, 625, -10e-3, 10e-3);
	UF.Timer.Delay(3e-3);	//wait time
	hw.vi->measure_voltage(pin.VSX1_F_B, B_path_625V, 1e-3 );
	hw.vi->measure_current(pin.VSX1_F_B, B_path_curr_625V, 1e-3 );

	hw.vi->force_v(pin.VSX1_F_B, 250, 250, -10e-3, 10e-3);
	UF.Timer.Delay(3e-3);	//wait time
	hw.vi->measure_voltage(pin.VSX1_F_B, B_path_250V, 1e-3 );
	hw.vi->measure_current(pin.VSX1_F_B, B_path_curr_250V, 1e-3 );

	hw.vi->force_v(pin.VSX1_F_B, 125, 125, -10e-3, 10e-3);
	UF.Timer.Delay(3e-3);	//wait time
	hw.vi->measure_voltage(pin.VSX1_F_B, B_path_125V, 1e-3 );
	hw.vi->measure_current(pin.VSX1_F_B, B_path_curr_125V, 1e-3 );

	hw.vi->force_v(pin.VSX1_F_B, 0.0, 125, -10e-3, 10e-3);
	UF.Timer.Delay(3e-3);	//wait time

	hw.relay->open(pin.k104_204);
	hw.VSX->set_sample_period(alias.Slot_17_VSX, 0x0F, 5e-6, VSX_MEASURE_V);
	hw.VSX->set_sample_period(alias.Slot_17_VSX, 0x0F, 50e-6, VSX_MEASURE_I);

	hw.vi->disconnect(pin.VSX1_F_B);
	UF.Timer.Delay(3e-3);	//wait time

//--------> switch to alternate path syntax
	hw.relay->close(pin.k101_201);
	hw.vi->connect(pin.ALT_B1);
	UF.Timer.Delay(3e-3);	//wait time

	hw.vi->connect(pin.OVI1_F);
	UF.Timer.Delay(1e-3);	//wait time

	volts = 15;
	curr = 3.0e-3;
	hw.vi->set_dc(pin.OVI1_F,volts, curr);
	UF.Timer.Delay(3e-3);	//wait time
	hw.vi->measure_voltage(pin.OVI1_F, VMeas_3p2ma_B_path, 1e-3 );
	//hw.vi->measure_current(pin.OVI1_F, IMeas_3p2ma_B_path, 1e-3 ); // debug
	
	volts = 0.0;
	curr = 1e-3;
	hw.vi->set_dc(pin.OVI1_F,volts, curr);
	UF.Timer.Delay(3e-3);	//wait time
	hw.vi->disconnect(pin.OVI1_F);
	UF.Timer.Delay(3e-3);	//wait time

	//Clean Up
	hw.vi->disconnect(pin.ALT_B1);
	hw.relay->open(pin.k101_201);
	hw.relay->open(pin_group.ALL_CBITS);
	
	//datalog
	int testno = 1;
	smartDatalog(VMeas_100ua,	POWER_UNIT,  testno++, pin.OVI1_F,	DATALOG_AVG);
	smartDatalog(VMeas_500ua,	POWER_UNIT,  testno++, pin.OVI1_F,	DATALOG_AVG);
	smartDatalog(VMeas_1p6ma,	POWER_UNIT,  testno++, pin.OVI1_F,	DATALOG_AVG);
	smartDatalog(VMeas_2p4ma,	POWER_UNIT,  testno++, pin.OVI1_F,	DATALOG_AVG);
	smartDatalog(IMeas_100ua,	POWER_MICRO, testno++, pin.OVI1_F,	DATALOG_AVG);
	smartDatalog(IMeas_500ua,	POWER_MICRO, testno++, pin.OVI1_F,	DATALOG_AVG);
	smartDatalog(IMeas_1p6ma,	POWER_MILLI, testno++, pin.OVI1_F,	DATALOG_AVG);
	smartDatalog(IMeas_2p4ma,	POWER_MILLI, testno++, pin.OVI1_F,	DATALOG_AVG);
	smartDatalog(B_path_1250V,	POWER_UNIT, testno++, pin.VSX1_F_B,	DATALOG_AVG);
	smartDatalog(B_path_625V,	POWER_UNIT, testno++, pin.VSX1_F_B,	DATALOG_AVG);
	smartDatalog(B_path_250V,	POWER_UNIT, testno++, pin.VSX1_F_B,	DATALOG_AVG);
	smartDatalog(B_path_125V,	POWER_UNIT, testno++, pin.VSX1_F_B,	DATALOG_AVG);
	smartDatalog(B_path_curr_1250V,	POWER_MILLI, testno++, pin.VSX1_F_B,	DATALOG_AVG);
	smartDatalog(B_path_curr_625V,	POWER_MILLI, testno++, pin.VSX1_F_B,	DATALOG_AVG);
	smartDatalog(B_path_curr_250V,	POWER_MILLI, testno++, pin.VSX1_F_B,	DATALOG_AVG);
	smartDatalog(B_path_curr_125V,	POWER_MILLI, testno++, pin.VSX1_F_B,	DATALOG_AVG);
	smartDatalog(VMeas_3p2ma_B_path,POWER_UNIT, testno++, pin.OVI1_F,	DATALOG_AVG);
	
	hw.vi->enable_alarm_checking();
	HVSX_EOT(pin_group.ALL_FB,pin_group.ALL_MB,pin_group.ALL_CBITS);  //end of test
}
