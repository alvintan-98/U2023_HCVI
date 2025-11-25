//==============================================================================
// Pulse_Width_Calculation.cpp (User function)
//
//	void Pulse_Width_Calculation_user_init(test_function& func)
//	void Pulse_Width_Calculation(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Pulse_Width_Calculation.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Pulse_Width_Calculation_user_init(test_function& func)
{
	Pulse_Width_Calculation_params *ours;
	ours = (Pulse_Width_Calculation_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Pulse_Width_Calculation(test_function& func)
{
	// The two lines below must be the first two in the function.
	Pulse_Width_Calculation_params *ours;
	ours = (Pulse_Width_Calculation_params *)func.params;

	TimeMarker_t tmz = UF.Timer.GetTimeMarker(0);// Time Marker tmz reference
	msDouble TT(pin.DummyPin);

		msDouble calc_time(pin.DummyPin);
	
//***calculate time 100A******************
	if (ours->dut_i > 30.0f) //if on the 100A range, force 300us
		calc_time = 300e-6f;
	else
		calc_time = 7.0e-3 * ((63.0f - (ours->dut_v + 10.0f)) / ours->dut_i);
	//---datalog the results
	smartDatalog(calc_time, POWER_MILLI, 1, pin.DummyPin, DATALOG_AVG);

//***calculate time 50A******************
	if (ours->dut_i1 > 30.0f) //if on the 100A range, force 300us
		calc_time = 300e-6f;
	else
		calc_time = 7.0e-3 * ((63.0f - (ours->dut_v + 10.0f)) / ours->dut_i1);
	//---datalog the results
	smartDatalog(calc_time, POWER_MILLI, 2, pin.DummyPin, DATALOG_AVG);


//***calculate time 30A******************
	if (ours->dut_i2 > 30.0f) //if on the 100A range, force 300us
		calc_time = 300e-6f;
	else
		calc_time = 7.0e-3 * ((63.0f - (ours->dut_v + 10.0f)) / ours->dut_i2);
	//---datalog the results
	smartDatalog(calc_time, POWER_MILLI, 3, pin.DummyPin, DATALOG_AVG);

//***calculate time 20A******************
	if (ours->dut_i3 > 30.0f) //if on the 100A range, force 300us
		calc_time = 300e-6f;
	else
		calc_time = 7.0e-3 * ((63.0f - (ours->dut_v + 10.0f)) / ours->dut_i3);
	//---datalog the results
	smartDatalog(calc_time, POWER_MILLI, 4, pin.DummyPin, DATALOG_AVG);

//***calculate time 10A******************
	if (ours->dut_i4 > 30.0f) //if on the 100A range, force 300us
		calc_time = 300e-6f;
	else
		calc_time = 7.0e-3 * ((63.0f - (ours->dut_v + 10.0f)) / ours->dut_i4);
	//---datalog the results
	smartDatalog(calc_time, POWER_MILLI, 5, pin.DummyPin, DATALOG_AVG);

	TT  = UF.Timer.ElapsedTime(tmz); // Read elapsed time from tmz
	smartDatalog(TT, POWER_MILLI, 6, pin.DummyPin, DATALOG_AVG);


}
