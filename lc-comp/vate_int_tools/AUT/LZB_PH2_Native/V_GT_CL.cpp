//==============================================================================
// V_GT_CL.cpp (User function)
//
//	void V_GT_CL_user_init(test_function& func)
//	void V_GT_CL(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "V_GT_CL.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void V_GT_CL_user_init(test_function& func)
{
	V_GT_CL_params *ours;
	ours = (V_GT_CL_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void V_GT_CL(test_function& func)
{
	// The two lines below must be the first two in the function.
	V_GT_CL_params *ours;
	ours = (V_GT_CL_params *)func.params;

	TimeMarker_t tmz = UF.Timer.GetTimeMarker(0);// Time Marker tmz reference
	msDouble TT_Store(pin.DummyPin);

    msDouble Vlzb20V(pin.R2), Ilzb10mA(pin.R2);

	// Instrument Initialization
	hw.LZB->initialize(alias.TRIM); // for lack of APIs to open LZB_CONN_OUT, LZB_CONN_GND
	hw.trim->connect_to_gnd(pin.R_Common);

	hw.trim->setup_pulse(pin.R2, 0.1, 5e-3, 40e-3,13,TRUE,TRIM_MEAS_MODE_VOLTAGE);
	UF.Timer.Delay(2e-3);
	
	//with Clamp = 14V,  vi= 20V /10mA 
	// 38mA
	hw.trim->setup_pulse(pin.R2,ours->VZap_V,ours->Ilzb_10mA,40e-3,14,TRUE,TRIM_MEAS_MODE_VOLTAGE);
	hw.trim->pulse(pin.R2, 5e-3, 15, 20e-3, Vlzb20V);// connect R2, measures open, then disconnect R2
	smartDatalog(Vlzb20V,POWER_UNIT, 1, pin.R2);

	hw.trim->setup_pulse(pin.R2,ours->VZap_V,ours->Ilzb_10mA,40e-3,14,TRUE,TRIM_MEAS_MODE_CURRENT);
	hw.trim->pulse(pin.R2, 5e-3, 15, 20e-3, Ilzb10mA);
	smartDatalog(Ilzb10mA,POWER_MILLI, 2, pin.R2);

	//with Clamp = no Clamp,  vi= 20V /10mA 
	// 38mA
	hw.trim->setup_pulse(pin.R2,ours->VZap_V,ours->Ilzb_10mA,40e-3,14,FALSE,TRIM_MEAS_MODE_VOLTAGE);
	hw.trim->pulse(pin.R2, 5e-3, 15, 20e-3, Vlzb20V);// connect R2, measures open, then disconnect R2
	smartDatalog(Vlzb20V,POWER_UNIT, 3, pin.R2);

	hw.trim->setup_pulse(pin.R2,ours->VZap_V,ours->Ilzb_10mA,40e-3,14,FALSE,TRIM_MEAS_MODE_CURRENT);
	hw.trim->pulse(pin.R2, 5e-3, 15, 20e-3, Ilzb10mA);
	smartDatalog(Ilzb10mA,POWER_MILLI, 4, pin.R2);

	//	Unwind
	hw.trim->setup_pulse(pin_group.allpins, 0, 0.1e-3, 4, 13, FALSE, TRIM_MEAS_MODE_VOLTAGE);
	hw.trim->disconnect(pin_group.allpins);
	hw.trim->disconnect_from_gnd(pin_group.allpins);


	TT_Store  = UF.Timer.ElapsedTime(tmz); // Read elapsed time from tmz
	smartDatalog(TT_Store, POWER_MILLI, 5, pin.DummyPin, DATALOG_AVG);


}
