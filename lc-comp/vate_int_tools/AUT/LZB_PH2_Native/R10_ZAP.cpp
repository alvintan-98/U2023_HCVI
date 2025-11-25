//==============================================================================
// R10_ZAP.cpp (User function)
//
//	void R10_ZAP_user_init(test_function& func)
//	void R10_ZAP(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "R10_ZAP.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void R10_ZAP_user_init(test_function& func)
{
	R10_ZAP_params *ours;
	ours = (R10_ZAP_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void R10_ZAP(test_function& func)
{
	// The two lines below must be the first two in the function.
	R10_ZAP_params *ours;
	ours = (R10_ZAP_params *)func.params;


	TimeMarker_t tmz = UF.Timer.GetTimeMarker(0);// Time Marker tmz reference
	msDouble TT_Store(pin.DummyPin);

// For R1 msVariable definition
	msDouble Vlzb38mA(pin.R1);
	msDouble Ilzb38mA(pin.R1);

	msDouble Vlzb42mA(pin.R4);
	msDouble Ilzb42mA(pin.R4);

	msDouble Vlzb280mA(pin.R1);
	msDouble Ilzb280mA(pin.R1);

	msDouble Vlzb410mA(pin.R4);
	msDouble Ilzb410mA(pin.R4);

// Instrument Initialization
	hw.LZB->initialize(alias.TRIM); // for lack of APIs to open LZB_CONN_OUT, LZB_CONN_GND
	hw.trim->setup_pulse(pin.R1, 0.1, 5e-3, 40e-3,13,TRUE,TRIM_MEAS_MODE_VOLTAGE);
	hw.trim->connect_to_gnd(pin.R_Common);

	////////////////////////////////////////////////
	//	Test Voltage result of 38mA on 10 Ohms. R1//
	////////////////////////////////////////////////
	
	//	Clamp is measured when Vzap is > clamp voltage

	// hw.trim->connect(pin.R4); // in parallel with R1. done in the parallel function only
	UF.Timer.Delay(2e-3);

	hw.trim->setup_pulse(pin.R1,ours->VZap_V,ours->IZap_mA_38,40e-3,13,TRUE,TRIM_MEAS_MODE_VOLTAGE);
	hw.trim->pulse(pin.R1, 5e-3, 15, 20e-3, Vlzb38mA);// connects R1, measures, then disconnects R1
	smartDatalog(Vlzb38mA,POWER_UNIT, 1, pin.R1);

//	Measure Current
	hw.trim->setup_pulse(pin.R1, ours->VZap_V, ours->IZap_mA_38, 40e-3,13,TRUE,TRIM_MEAS_MODE_CURRENT);
	hw.trim->pulse(pin.R1, 5e-3, 15, 20e-3, Ilzb38mA);// connects R1, measures, then disconnects R1
	smartDatalog(Ilzb38mA,POWER_MILLI, 2, pin.R1);

	////////////////////////////////////////////////
	//	Test Voltage result of 42mA on 10 Ohms. R4//
	////////////////////////////////////////////////
	
	hw.trim->setup_pulse(pin.R4,ours->VZap_V,ours->IZap_mA_42,400e-3,13,TRUE,TRIM_MEAS_MODE_VOLTAGE);
	hw.trim->pulse(pin.R4, 5e-3, 15, 20e-3, Vlzb42mA);// connects R4, measures, then disconnects R4
	smartDatalog(Vlzb42mA,POWER_UNIT, 3, pin.R4);

//	Measure Current
	hw.trim->setup_pulse(pin.R4,ours->VZap_V,ours->IZap_mA_42,400e-3,13,TRUE,TRIM_MEAS_MODE_CURRENT);
	hw.trim->pulse(pin.R4, 5e-3, 15, 20e-3, Ilzb42mA);// connects R4, measures, then disconnects R4
	smartDatalog(Ilzb42mA,POWER_MILLI, 4, pin.R4);

	/////////////////////////////////////////////////
	//	Test Voltage result of 280mA on 10 Ohms. R1//
	/////////////////////////////////////////////////
	
	hw.trim->setup_pulse(pin.R1,ours->VZap_V,ours->IZap_mA_280,400e-3,13,TRUE,TRIM_MEAS_MODE_VOLTAGE);
	hw.trim->pulse(pin.R1, 5e-3, 15, 20e-3, Vlzb280mA);// connects R1, measures, then disconnects R1
	smartDatalog(Vlzb280mA,POWER_UNIT, 5, pin.R1);

//	Measure Current
	hw.trim->setup_pulse(pin.R1,ours->VZap_V,ours->IZap_mA_280,400e-3,13,TRUE,TRIM_MEAS_MODE_CURRENT);
	hw.trim->pulse(pin.R1, 5e-3, 15, 20e-3, Ilzb280mA);// connects R1, measures, then disconnects R1
	smartDatalog(Ilzb280mA,POWER_MILLI, 6, pin.R1);

	/////////////////////////////////////////////////
	//	Test Voltage result of 410mA on 10 Ohms. R4//
	/////////////////////////////////////////////////
	
	hw.trim->connect_to_gnd(pin.R_Common);
	hw.trim->setup_pulse(pin.R4,ours->VZap_V,ours->IZap_mA_410, 4, 13,TRUE,TRIM_MEAS_MODE_VOLTAGE);
	hw.trim->pulse(pin.R4, 5e-3, 15, 20e-3, Vlzb410mA);// connects R4, measures, then disconnects R4
	smartDatalog(Vlzb410mA,POWER_UNIT, 7, pin.R4);

//	Measure Current
	hw.trim->setup_pulse(pin.R4,ours->VZap_V,ours->IZap_mA_410, 4,13,TRUE,TRIM_MEAS_MODE_CURRENT);
	hw.trim->pulse(pin.R4, 5e-3, 15, 20e-3, Ilzb410mA);// connects R4, measures, then disconnects R4
	smartDatalog(Ilzb410mA,POWER_MILLI, 8, pin.R4);

	//	Unwind
	hw.trim->setup_pulse(pin_group.allpins, 0, 0.1e-3, 4, 13, FALSE, TRIM_MEAS_MODE_VOLTAGE);
	hw.trim->disconnect(pin_group.allpins);
	hw.trim->disconnect_from_gnd(pin_group.allpins);

	TT_Store  = UF.Timer.ElapsedTime(tmz); // Read elapsed time from tmz
	smartDatalog(TT_Store, POWER_MILLI, 9, pin.DummyPin, DATALOG_AVG);
}
