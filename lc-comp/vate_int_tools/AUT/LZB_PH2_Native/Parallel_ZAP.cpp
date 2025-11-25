//==============================================================================
// Parallel_ZAP.cpp (User function)
//
//	void Parallel_ZAP_user_init(test_function& func)
//	void Parallel_ZAP(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Parallel_ZAP.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Parallel_ZAP_user_init(test_function& func)
{
	Parallel_ZAP_params *ours;
	ours = (Parallel_ZAP_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Parallel_ZAP(test_function& func)
{
	// The two lines below must be the first two in the function.
	Parallel_ZAP_params *ours;
	ours = (Parallel_ZAP_params *)func.params;

	TimeMarker_t tmz = UF.Timer.GetTimeMarker(0);// Time Marker tmz reference
	msDouble TT_Store(pin.DummyPin);


// For R1 msVariable definition
	msDouble Vlzb38mA(pin.R1);
//	msDouble Vlzb38mA_R2(pin.R2);// open
	msDouble Ilzb38mA(pin.R1);

	msDouble Vlzb42mA(pin.R1);
//	msDouble Vlzb42mA_R2(pin.R2);// open
	msDouble Ilzb42mA(pin.R1);

	msDouble Vlzb280mA(pin.R1);
//	msDouble Vlzb280mA_R2(pin.R2);// open
	msDouble Ilzb280mA(pin.R1);

	msDouble Vlzb410mA(pin.R1);
	msDouble Vlzb410mA_parallel(pin_group.r1_r4);
//	msDouble Vlzb410mA_R2(pin.R2);// open
	msDouble Ilzb410mA(pin.R1);

// Instrument Initialization
	hw.LZB->initialize(alias.TRIM); // for lack of APIs to open LZB_CONN_OUT, LZB_CONN_GND
	hw.trim->setup_pulse(pin.R1, 0.1, 5e-3, 40e-3,13,TRUE,TRIM_MEAS_MODE_VOLTAGE);
	hw.trim->connect_to_gnd(pin.R_Common);

	//////////////////////////////////////////////
	//	Test Voltage result of 38mA on 10 Ohms. //
	//////////////////////////////////////////////
	
	//	Clamp Can be measured when Vzap is > clamp voltage

	hw.trim->connect(pin.R4); // in parallel with R1. done in the parallel function only
	UF.Timer.Delay(2e-3);

	hw.trim->setup_pulse(pin.R1,ours->VZap_V,ours->IZap_mA_38,400e-3,13,TRUE,TRIM_MEAS_MODE_VOLTAGE);// I range
	hw.trim->pulse(pin.R1, 5e-3, 15, 20e-3, Vlzb38mA);// connects R1, measures, then disconnects R1
	smartDatalog(Vlzb38mA,POWER_UNIT, 1, pin.R1);
/*
//	Simulate blown fuse with no R on LZB_MUX_OUT_2. Verify voltage = programmed V <not the Clamp>

	hw.trim->setup_pulse(pin.R2,ours->VZap_V,ours->IZap_mA_38,40e-3,13,TRUE,TRIM_MEAS_MODE_VOLTAGE);
	hw.trim->pulse(pin.R2, 5e-3, 15, 20e-3, Vlzb38mA_R2);
	smartDatalog(Vlzb38mA_R2,POWER_UNIT, 2, pin.R2);
*/
//	Measure Current
	hw.trim->setup_pulse(pin.R1, ours->VZap_V, ours->IZap_mA_38, 400e-3,13,TRUE,TRIM_MEAS_MODE_CURRENT);
	hw.trim->pulse(pin.R1, 5e-3, 15, 20e-3, Ilzb38mA);// connects R1, measures, then disconnects R1
	smartDatalog(Ilzb38mA,POWER_MILLI, 2, pin.R1);

	//////////////////////////////////////////////
	//	Test Voltage result of 42mA on 10 Ohms. //
	//////////////////////////////////////////////
	
	hw.trim->setup_pulse(pin.R1,ours->VZap_V,ours->IZap_mA_42,400e-3,13,TRUE,TRIM_MEAS_MODE_VOLTAGE);
	hw.trim->pulse(pin.R1, 5e-3, 15, 20e-3, Vlzb42mA);// connects R1, measures, then disconnects R1
	smartDatalog(Vlzb42mA,POWER_UNIT, 3, pin.R1);
/*
//	Simulate blown fuse with no R on LZB_MUX_OUT_2. Verify voltage = programmed V <not the Clamp>
	hw.trim->setup_pulse(pin.R2,ours->VZap_V,ours->IZap_mA_42,400e-3,13,TRUE,TRIM_MEAS_MODE_VOLTAGE);
	hw.trim->pulse(pin.R2, 5e-3, 15, 20e-3, Vlzb42mA_R2);
	smartDatalog(Vlzb42mA_R2,POWER_UNIT, 5, pin.R2);
*/

//	Measure Current
	hw.trim->setup_pulse(pin.R1,ours->VZap_V,ours->IZap_mA_42,400e-3,13,TRUE,TRIM_MEAS_MODE_CURRENT);
	hw.trim->pulse(pin.R1, 5e-3, 15, 20e-3, Ilzb42mA);// connects R1, measures, then disconnects R1
	smartDatalog(Ilzb42mA,POWER_MILLI, 4, pin.R1);

	///////////////////////////////////////////////
	//	Test Voltage result of 280mA on 10 Ohms. //
	///////////////////////////////////////////////
	
	hw.trim->setup_pulse(pin.R1,ours->VZap_V,ours->IZap_mA_280,4,13,TRUE,TRIM_MEAS_MODE_VOLTAGE);
	hw.trim->pulse(pin.R1, 5e-3, 15, 20e-3, Vlzb280mA);// connects R1, measures, then disconnects R1
	smartDatalog(Vlzb280mA,POWER_UNIT, 5, pin.R1);
/*
//	Simulate blown fuse with no R on LZB_MUX_OUT_2. Verify voltage = programmed V <not the Clamp>
	hw.trim->setup_pulse(pin.R2,ours->VZap_V,ours->IZap_mA_280,400e-3,13,TRUE,TRIM_MEAS_MODE_VOLTAGE);
	hw.trim->pulse(pin.R2, 5e-3, 15, 20e-3, Vlzb280mA_R2);
	smartDatalog(Vlzb280mA_R2,POWER_UNIT, 8, pin.R2);
*/
//	Measure Current
	hw.trim->setup_pulse(pin.R1,ours->VZap_V,ours->IZap_mA_280,4,13,TRUE,TRIM_MEAS_MODE_CURRENT);
	hw.trim->pulse(pin.R1, 5e-3, 15, 20e-3, Ilzb280mA);// connects R1, measures, then disconnects R1
	smartDatalog(Ilzb280mA,POWER_MILLI, 6, pin.R1);

	///////////////////////////////////////////////
	//	Test Voltage result of 410mA on 10 Ohms. //
	///////////////////////////////////////////////
	
	hw.trim->connect_to_gnd(pin.R_Common);
	hw.trim->setup_pulse(pin.R1,ours->VZap_V,ours->IZap_mA_410, 4, 13,TRUE,TRIM_MEAS_MODE_VOLTAGE);
//	hw.trim->setup_pulse(pin_group.r1_r4,ours->VZap_V,ours->IZap_mA_410, 4, 13,TRUE,TRIM_MEAS_MODE_VOLTAGE);
	hw.trim->pulse(pin.R1, 5e-3, 15, 20e-3, Vlzb410mA);// connects R1, measures, then disconnects R1
//	hw.trim->pulse(pin_group.r1_r4, 5e-3, 15, 20e-3, Vlzb410mA_parallel);// connects R1, measures, then disconnects R1
	smartDatalog(Vlzb410mA,POWER_UNIT, 7, pin.R1);
/*
//	Simulate blown fuse with no R on LZB_MUX_OUT_2. Verify voltage = programmed V <not the Clamp>
	hw.trim->setup_pulse(pin.R2,ours->VZap_V,ours->IZap_mA_410, 4,13,TRUE,TRIM_MEAS_MODE_VOLTAGE);
	hw.trim->pulse(pin.R2, 5e-3, 15, 20e-3, Vlzb410mA_R2);
	smartDatalog(Vlzb410mA_R2,POWER_UNIT, 11, pin.R2);
*/
//	Measure Current
	hw.trim->setup_pulse(pin.R1,ours->VZap_V,ours->IZap_mA_410, 4,13,TRUE,TRIM_MEAS_MODE_CURRENT);
	hw.trim->pulse(pin.R1, 5e-3, 15, 20e-3, Ilzb410mA);// connects R1, measures, then disconnects R1
	smartDatalog(Ilzb410mA,POWER_MILLI, 8, pin.R1);

	//	Unwind
	hw.trim->setup_pulse(pin_group.allpins, 0, 0.1e-3, 4, 13, FALSE, TRIM_MEAS_MODE_VOLTAGE);
	hw.trim->disconnect(pin_group.allpins);
	hw.trim->disconnect_from_gnd(pin_group.allpins);

	TT_Store  = UF.Timer.ElapsedTime(tmz); // Read elapsed time from tmz
	smartDatalog(TT_Store, POWER_MILLI, 9, pin.DummyPin, DATALOG_AVG);

}
