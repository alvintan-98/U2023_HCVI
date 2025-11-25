//==============================================================================
// Vcl_open.cpp (User function)
//
//	void Vcl_open_user_init(test_function& func)
//	void Vcl_open(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Vcl_open.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Vcl_open_user_init(test_function& func)
{
	Vcl_open_params *ours;
	ours = (Vcl_open_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Vcl_open(test_function& func)
{
	// The two lines below must be the first two in the function.
	Vcl_open_params *ours;
	ours = (Vcl_open_params *)func.params;

	// This function verifies the clamp to determine
	// 1- the open circuit conditions of simulating a blown link
	// 2- open test: the measured V/I values when V is set to > or < the set clamp value
	// 3- the clamp current sinking capability. Scope for glitches during Debug

	TimeMarker_t tmz = UF.Timer.GetTimeMarker(0);// Time Marker tmz reference
	msDouble TT_Store(pin.DummyPin);
	
	msDouble Vclamp38mA(pin.R2), Vclamp42mA(pin.R2), Vclamp280mA(pin.R2), Vclamp410mA(pin.R2);
    msDouble Iclamp38mA(pin.R2), Iclamp42mA(pin.R2), Iclamp280mA(pin.R2), Iclamp410mA(pin.R2);

	// Instrument Initialization
	hw.LZB->initialize(alias.TRIM); // for lack of APIs to open LZB_CONN_OUT, LZB_CONN_GND
	hw.trim->connect_to_gnd(pin.R_Common);

	hw.trim->setup_pulse(pin.R2, 0.1, 5e-3, 40e-3,13,TRUE,TRIM_MEAS_MODE_VOLTAGE);
	UF.Timer.Delay(2e-3);
	
	// --------------- Vclamp = 0 Tests ---------------------
	// 38mA
	hw.trim->setup_pulse(pin.R4,ours->VZap_V,ours->IZap_mA_38,40e-3,0,TRUE,TRIM_MEAS_MODE_VOLTAGE);
	hw.trim->pulse(pin.R2, 5e-3, 15, 20e-3, Vclamp38mA);// connect R2, measures open, then disconnect R2
	smartDatalog(Vclamp38mA,POWER_UNIT, 1, pin.R2);

	hw.trim->setup_pulse(pin.R4,ours->VZap_V,ours->IZap_mA_38,40e-3,0,TRUE,TRIM_MEAS_MODE_CURRENT);
	hw.trim->pulse(pin.R2, 5e-3, 15, 20e-3, Vclamp38mA);
	smartDatalog(Vclamp38mA,POWER_MILLI, 2, pin.R2);

	// 42mA
	hw.trim->setup_pulse(pin.R4,ours->VZap_V,ours->IZap_mA_42,400e-3,0,TRUE,TRIM_MEAS_MODE_VOLTAGE);
	hw.trim->pulse(pin.R2, 5e-3, 15, 20e-3, Vclamp42mA);// connect R2, measures open, then disconnect R2
	smartDatalog(Vclamp42mA,POWER_UNIT, 3, pin.R2);

	hw.trim->setup_pulse(pin.R4,ours->VZap_V,ours->IZap_mA_42,400e-3,0,TRUE,TRIM_MEAS_MODE_CURRENT);
	hw.trim->pulse(pin.R2, 5e-3, 15, 20e-3, Vclamp42mA);
	smartDatalog(Vclamp42mA,POWER_MILLI, 4, pin.R2);

	// 280mA
	hw.trim->setup_pulse(pin.R4,ours->VZap_V,ours->IZap_mA_280,400e-3,0,TRUE,TRIM_MEAS_MODE_VOLTAGE);
	hw.trim->pulse(pin.R2, 5e-3, 15, 20e-3, Vclamp280mA);// connect R2, measures open, then disconnect R2
	smartDatalog(Vclamp280mA,POWER_UNIT, 5, pin.R2);

	hw.trim->setup_pulse(pin.R4,ours->VZap_V,ours->IZap_mA_280,400e-3,0,TRUE,TRIM_MEAS_MODE_CURRENT);
	hw.trim->pulse(pin.R2, 5e-3, 15, 20e-3, Vclamp280mA);
	smartDatalog(Vclamp280mA,POWER_MILLI, 6, pin.R2);

	// 410mA
	hw.trim->setup_pulse(pin.R4,ours->VZap_V,ours->IZap_mA_410,4,0,TRUE,TRIM_MEAS_MODE_VOLTAGE);
	hw.trim->pulse(pin.R2, 5e-3, 15, 20e-3, Vclamp410mA);// connect R2, measures open, then disconnect R2
	smartDatalog(Vclamp410mA,POWER_UNIT, 7, pin.R2);

	hw.trim->setup_pulse(pin.R4,ours->VZap_V,ours->IZap_mA_410,4,0,TRUE,TRIM_MEAS_MODE_CURRENT);
	hw.trim->pulse(pin.R2, 5e-3, 15, 20e-3, Vclamp410mA);
	smartDatalog(Vclamp410mA,POWER_MILLI, 8, pin.R2);


	// --------------- Vclamp = 7 Tests ---------------------
	// 38mA
	hw.trim->setup_pulse(pin.R4,ours->VZap_V,ours->IZap_mA_38,40e-3,7,TRUE,TRIM_MEAS_MODE_VOLTAGE);
	hw.trim->pulse(pin.R2, 5e-3, 15, 20e-3, Vclamp38mA);// connect R2, measures open, then disconnect R2
	smartDatalog(Vclamp38mA,POWER_UNIT, 9, pin.R2);

	hw.trim->setup_pulse(pin.R4,ours->VZap_V,ours->IZap_mA_38,40e-3,7,TRUE,TRIM_MEAS_MODE_CURRENT);
	hw.trim->pulse(pin.R2, 5e-3, 15, 20e-3, Vclamp38mA);
	smartDatalog(Vclamp38mA,POWER_MILLI, 10, pin.R2);

	// 42mA
	hw.trim->setup_pulse(pin.R4,ours->VZap_V,ours->IZap_mA_42,400e-3,7,TRUE,TRIM_MEAS_MODE_VOLTAGE);
	hw.trim->pulse(pin.R2, 5e-3, 15, 20e-3, Vclamp42mA);// connect R2, measures open, then disconnect R2
	smartDatalog(Vclamp42mA,POWER_UNIT, 11, pin.R2);

	hw.trim->setup_pulse(pin.R4,ours->VZap_V,ours->IZap_mA_42,400e-3,7,TRUE,TRIM_MEAS_MODE_CURRENT);
	hw.trim->pulse(pin.R2, 5e-3, 15, 20e-3, Vclamp42mA);
	smartDatalog(Vclamp42mA,POWER_MILLI, 12, pin.R2);

	// 280mA
	hw.trim->setup_pulse(pin.R4,ours->VZap_V,ours->IZap_mA_280,400e-3,7,TRUE,TRIM_MEAS_MODE_VOLTAGE);
	hw.trim->pulse(pin.R2, 5e-3, 15, 20e-3, Vclamp280mA);// connect R2, measures open, then disconnect R2
	smartDatalog(Vclamp280mA,POWER_UNIT, 13, pin.R2);

	hw.trim->setup_pulse(pin.R4,ours->VZap_V,ours->IZap_mA_280,400e-3,7,TRUE,TRIM_MEAS_MODE_CURRENT);
	hw.trim->pulse(pin.R2, 5e-3, 15, 20e-3, Vclamp280mA);
	smartDatalog(Vclamp280mA,POWER_MILLI, 14, pin.R2);

	// 410mA
	hw.trim->setup_pulse(pin.R4,ours->VZap_V,ours->IZap_mA_410,4,7,TRUE,TRIM_MEAS_MODE_VOLTAGE);
	hw.trim->pulse(pin.R2, 5e-3, 15, 20e-3, Vclamp410mA);// connect R2, measures open, then disconnect R2
	smartDatalog(Vclamp410mA,POWER_UNIT, 15, pin.R2);

	hw.trim->setup_pulse(pin.R4,ours->VZap_V,ours->IZap_mA_410,4,7,TRUE,TRIM_MEAS_MODE_CURRENT);
	hw.trim->pulse(pin.R2, 5e-3, 15, 20e-3, Vclamp410mA);
	smartDatalog(Vclamp410mA,POWER_MILLI, 16, pin.R2);

	// --------------- Vclamp = 14 Tests ---------------------
	// 38mA
	hw.trim->setup_pulse(pin.R4,ours->VZap_V,ours->IZap_mA_38,40e-3,14,TRUE,TRIM_MEAS_MODE_VOLTAGE);
	hw.trim->pulse(pin.R2, 5e-3, 15, 20e-3, Vclamp38mA);// connect R2, measures open, then disconnect R2
	smartDatalog(Vclamp38mA,POWER_UNIT, 17, pin.R2);

	hw.trim->setup_pulse(pin.R4,ours->VZap_V,ours->IZap_mA_38,40e-3,14,TRUE,TRIM_MEAS_MODE_CURRENT);
	hw.trim->pulse(pin.R2, 5e-3, 15, 20e-3, Vclamp38mA);
	smartDatalog(Vclamp38mA,POWER_MILLI, 18, pin.R2);

	// 42mA
	hw.trim->setup_pulse(pin.R4,ours->VZap_V,ours->IZap_mA_42,400e-3,14,TRUE,TRIM_MEAS_MODE_VOLTAGE);
	hw.trim->pulse(pin.R2, 5e-3, 15, 20e-3, Vclamp42mA);// connect R2, measures open, then disconnect R2
	smartDatalog(Vclamp42mA,POWER_UNIT, 19, pin.R2);

	hw.trim->setup_pulse(pin.R4,ours->VZap_V,ours->IZap_mA_42,400e-3,14,TRUE,TRIM_MEAS_MODE_CURRENT);
	hw.trim->pulse(pin.R2, 5e-3, 15, 20e-3, Vclamp42mA);
	smartDatalog(Vclamp42mA,POWER_MILLI, 20, pin.R2);

	// 280mA
	hw.trim->setup_pulse(pin.R4,ours->VZap_V,ours->IZap_mA_280,400e-3,14,TRUE,TRIM_MEAS_MODE_VOLTAGE);
	hw.trim->pulse(pin.R2, 5e-3, 15, 20e-3, Vclamp280mA);// connect R2, measures open, then disconnect R2
	smartDatalog(Vclamp280mA,POWER_UNIT, 21, pin.R2);

	hw.trim->setup_pulse(pin.R4,ours->VZap_V,ours->IZap_mA_280,400e-3,14,TRUE,TRIM_MEAS_MODE_CURRENT);
	hw.trim->pulse(pin.R2, 5e-3, 15, 20e-3, Vclamp280mA);
	smartDatalog(Vclamp280mA,POWER_MILLI, 22, pin.R2);

	// 410mA
	hw.trim->setup_pulse(pin.R4,ours->VZap_V,ours->IZap_mA_410,4,14,TRUE,TRIM_MEAS_MODE_VOLTAGE);
	hw.trim->pulse(pin.R2, 5e-3, 15, 20e-3, Vclamp410mA);// connect R2, measures open, then disconnect R2
	smartDatalog(Vclamp410mA,POWER_UNIT, 23, pin.R2);

	hw.trim->setup_pulse(pin.R4,ours->VZap_V,ours->IZap_mA_410,4,14,TRUE,TRIM_MEAS_MODE_CURRENT);
	hw.trim->pulse(pin.R2, 5e-3, 15, 20e-3, Vclamp410mA);
	smartDatalog(Vclamp410mA,POWER_MILLI, 24, pin.R2);

	TT_Store  = UF.Timer.ElapsedTime(tmz); // Read elapsed time from tmz
	smartDatalog(TT_Store, POWER_MILLI, 25, pin.DummyPin, DATALOG_AVG);

}
