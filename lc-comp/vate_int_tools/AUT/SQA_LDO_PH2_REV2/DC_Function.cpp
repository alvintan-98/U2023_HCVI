//==============================================================================
// DC_Function.cpp (User function)
//
//	void DC_Function_user_init(test_function& func)
//	void DC_Function(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "DC_Function.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void DC_Function_user_init(test_function& func)
{
	DC_Function_params *ours;
	ours = (DC_Function_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void DC_Function(test_function& func)
{
	// The two lines below must be the first two in the function.
	DC_Function_params *ours;
	ours = (DC_Function_params *)func.params;


	TimeMarker_t tmz = UF.Timer.GetTimeMarker(0);// Time Marker tmz reference
	msDouble TT_Store(pin.DummyPin);

// When a fixed delay is required for the hw or for the DUT to settle, the CPU should be processing data.
// So instead of setting a fixed delay, use WaitForTimeMarkerDelta (see on line help) 
// The following is an example for the connect API. This way, the APIs Test Time are CPU speed independent.

	TimeMarker_t tm0 = UF.Timer.GetTimeMarker(0);// Time Marker tm0 reference

	// Initial setup
	hw.vi->connect(pin_group.all_pins);

	// Smart Variables. Keep CPU busy
	msDouble	accuracy_vmeas_1( pin.OUT_S, ours->count), 
				accuracy_vmeas_2( pin.OUT_S, ours->count),
				accuracy_vmeas_3( pin.OUT_S, ours->count),
				iout_meas( pin.OUT_S, ours->count),
				offset(pin.IN_S, ours->count + 50), // fixed a min count for dvi differential v
				result_1_dvi(pin.IN_S, ours->count + 50), // fixed  a min count for dvi differential v

				result_1(pin.IN_S, ours->count),
				result_50(pin.IN_S, ours->count),
				result_80(pin.IN_S, ours->count),
				ib_meas(pin.SHDN_S, ours->count),
				isupply_meas(pin.IN_S, ours->count);
	msBool ready(pin.OUT_S);//
	UF.Timer.WaitForTimeMarkerDelta(tm0, 1e-3); // guarantee at least 1ms from tmo


//test #1 Vout accuracy Iout=0.1mA

	// setup the test conditions
	hw.vi->set_dc(pin.SHDN_S,  0 , 5, 100e-6, 300e-6);
	hw.vi->set_dc(pin.IN_S,  ours->v1, 10, 100e-3, 100e-3);
	UF.Timer.Delay(500e-6); 
	hw.vi->set_dc( pin.OUT_S, ours->v2,  10, ours->i7,  10e-3);
	hw.vi->set_dc(pin.IN_S,  ours->v2,  10, ours->i1, 100e-3);
	UF.Timer.Delay(500e-6); 
	hw.vi->set_dc(pin.SHDN_S,  2 , 5, 100e-6, 300e-6);
	UF.Timer.Delay(500e-6); 
	hw.vi->set_dc( pin.OUT_S, ours->v6,  10, ours->i7,  10e-3);
	UF.Timer.Delay(1e-3); 

	//example how to find the measure_voltage Test Time
//	tm0 = UF.Timer.GetTimeMarker(0);// Set Time Marker tm0 as reference
	hw.vi->measure_voltage( pin.OUT_S, accuracy_vmeas_1, 0.3e-3);
//	d0 = UF.Timer.ElapsedTime(tm0); // Read elapsed time from tm0
//	printf("measure_voltage TT = %G\n", d0);

	// math opeartion with m-site variable
	// accuracy_vmeas_1 = (accuracy_vmeas_1-5.0)*100/5.0;

	//datalog measured value
	smartDatalog(accuracy_vmeas_1, POWER_UNIT, 1, pin.OUT_S, DATALOG_AVG);

	// test #2 Vout accuracy Iout=50mA
	hw.vi->set_dc(pin.IN_S,   ours->v3, 10, 100.0e-3, 100.0e-3);
	hw.vi->set_dc( pin.OUT_S, ours->v6, 10,  50.0e-3, 100.0e-3);
	UF.Timer.Delay(1500e-6);

	//measure voltage
	hw.vi->measure_voltage( pin.OUT_S, accuracy_vmeas_2, 0.3e-3);

	hw.vi->set_dc( pin.OUT_S, 5.0, 5, 0.1e-3, 1.0e-3);

	// math operation with m-site variable
	// accuracy_vmeas_2 = (accuracy_vmeas_2-5.0)*100/5.0;

	smartDatalog(accuracy_vmeas_2, POWER_UNIT, 2, pin.OUT_S);

	// test #3 Vout accuracy Iout=90mA
	hw.vi->set_dc(pin.IN_S,  ours->v3, 10, 100.0e-3, 100.0e-3);
	hw.vi->set_dc( pin.OUT_S, ours->v6, 5,  ours->i3, 100.0e-3);
	UF.Timer.Delay(2e-3);

	hw.vi->measure_voltage( pin.OUT_S, accuracy_vmeas_3, 0.3e-3);
	// reduced load
	hw.vi->set_dc( pin.IN_S, 3.5, 5, 2e-3, 100.0e-3);
	hw.vi->set_dc( pin.OUT_S,3.0, 5, 1e-3, 100.0e-3);

	// math operation with m-site variable
	// accuracy_vmeas_3 = (accuracy_vmeas_3-5.0)*100/5.0;

	smartDatalog(accuracy_vmeas_3, POWER_UNIT, 3, pin.OUT_S);

	// the following are three Vdrop Tests
	// test #4 Vdrop  1mA by differential (+ offset cal if DVIs are used) 
	// test #5 Vdrop 50mA by differential measurement
	// test #6 Vdrop 80mA by differential measurement + current pulse gating  

	hw.vi->set_dc(pin.IN_S,  ours->v7, 5, ours->i1, 100.0e-3);
	hw.vi->set_dc(pin.OUT_S, ours->v8, 5, ours->i6, 100.0e-3);
	UF.Timer.Delay(1e-3);// hi


	if (!ours->xvi_hw){
		// cal dvi 
		hw.DVI->close_relay(alias.power1, DVI_CHANNEL_SHORT);
		hw.DVI->close_relay(alias.power2, DVI_CHANNEL_SHORT);
		hw.DVI->close_relay(alias.power3, DVI_CHANNEL_SHORT);
		hw.DVI->close_relay(alias.power4, DVI_CHANNEL_SHORT);
		UF.Timer.Delay(1e-3);// hi

		hw.vi->measure_diff_voltage(pin.IN_S, pin.OUT_S, offset, 20e-3, 0.5e-3);

		hw.DVI->open_relay(alias.power1, DVI_CHANNEL_SHORT);
		hw.DVI->open_relay(alias.power2, DVI_CHANNEL_SHORT);
		hw.DVI->open_relay(alias.power3, DVI_CHANNEL_SHORT);
		hw.DVI->open_relay(alias.power4, DVI_CHANNEL_SHORT);
		UF.Timer.Delay(1e-3);// hi
		hw.vi->measure_diff_voltage(pin.IN_S, pin.OUT_S, result_1_dvi, 20e-3, 0.5e-3);
		result_1_dvi -= offset; // offset = 0 with XVI
		smartDatalog(result_1_dvi, POWER_MILLI, 4, pin.IN_S);
	}

	if (ours->xvi_hw){

		hw.vi->measure_diff_voltage(pin.IN_S, pin.OUT_S, result_1, 20e-3, 0.5e-3);
		smartDatalog(result_1, POWER_MILLI, 4, pin.IN_S);
	}

	
	// test #5 Vdrop 50mA differential method
	hw.vi->set_dc(pin.IN_S,  ours->v7, 5, ours->i1, 100.0e-3);
	hw.vi->set_dc( pin.OUT_S, ours->v8, 5, ours->i4, 100.0e-3);
	UF.Timer.Delay(300e-6);
	hw.vi->measure_diff_voltage(pin.IN_S,  pin.OUT_S, result_50, 0.2, 300e-6);
	smartDatalog(result_50, POWER_MILLI, 5, pin.IN_S);

	
	// test #6 Vdrop 80mA differential in current pulse
	// Calculate pulse width based on Fs and count
	// Set a wait for the span of the current pulse

	double pw = (1/(ours->Fs))*ours->count*1.1 + 600e-6;
	hw.vi->setup_gate(pin.OUT_S, ours->v8, 5, ours->i3, 100.0e-3, pw); // current pulse
	hw.vi->is_instrument_ready(pin.OUT_S, 1e-3, ready);//
	tm0 = UF.Timer.GetTimeMarker(0);// Time Marker tm0 reference
	UF.Timer.Delay(200e-6);
	hw.vi->gate_on(pin.OUT_S);
	UF.Timer.Delay(200e-6);
	hw.vi->measure_diff_voltage(pin.IN_S,  pin.OUT_S, result_80, 0.2, 200e-6);
	smartDatalog(result_80, POWER_MILLI, 6, pin.IN_S);

	hw.vi->gate_off( pin.OUT_S); 
	hw.vi->set_dc( pin.OUT_S, 0.0, 5, 0.1e-3, 0.1e-3);
	// There is no duty cycle restriction as long as pulse current is < 100mA
	UF.Timer.WaitForTimeMarkerDelta(tm0, pw); 


	// test #7 Shutdown input bias current
	hw.vi->set_dc( pin.OUT_S, 5.0, 5, 0.1e-3, 0.1e-3);
	hw.vi->set_dc(pin.IN_S, 5.0, 5, 1.0e-3, 1.0e-3);
	hw.vi->set_dc(pin.SHDN_S, 5.0, 5, 0.3e-3, 0.3e-3);
	hw.vi->set_dc( pin.OUT_S, 5.0, 5, 0.1e-3, 0.1e-3);
	UF.Timer.Delay(1e-3);
	hw.vi->measure_current(pin.SHDN_S, ib_meas, 1.0e-3);
	ib_meas = fabs(ib_meas);
	smartDatalog(ib_meas, POWER_MICRO, 7, pin.SHDN_S);

	//charge up cap
	hw.vi->set_dc(pin.IN_S, 5.5, 10, 90e-3, 90e-3);

	// test #8 Shutdown supply current
	hw.vi->set_dc(pin.SHDN_S, 0.1, 10.0e-6);
	UF.Timer.Delay(300e-6);
	hw.vi->set_dc(pin.IN_S, 5.45, 10.0e-6);
	UF.Timer.Delay(300e-6);
	hw.vi->set_dc( pin.OUT_S, 0.1, 10.0e-3);
	UF.Timer.Delay(5e-3);
	hw.vi->measure_current(pin.IN_S, isupply_meas, 1.0e-3);
	hw.vi->set_dc( pin.OUT_S, 5.0, 10.0e-3);

//	hw.vi->disconnect(pin_group.all_pins); // removed
//	UF.Timer.Delay(0.5e-3);

	isupply_meas = fabs(isupply_meas);
	smartDatalog(isupply_meas, POWER_MICRO, 8, pin.IN_S);
	hw.vi->set_dc(pin.SHDN_S, 2.4, 10.0e-6);

	TT_Store = UF.Timer.ElapsedTime(tmz); // Read elapsed time from tmz
	// printf(" Function TT = %G\n", d0); 
	smartDatalog(TT_Store, POWER_MILLI, 9, pin.DummyPin, DATALOG_AVG);

}

