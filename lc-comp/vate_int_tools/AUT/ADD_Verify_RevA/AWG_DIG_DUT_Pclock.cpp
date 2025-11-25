//==============================================================================
// AWG_DIG_DUT_Pclock.cpp (User function)
//
//	void AWG_DIG_DUT_Pclock_user_init(test_function& func)
//	void AWG_DIG_DUT_Pclock(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "AWG_DIG_DUT_Pclock.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void AWG_DIG_DUT_Pclock_user_init(test_function& func)
{
	AWG_DIG_DUT_Pclock_params *ours;
	ours = (AWG_DIG_DUT_Pclock_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************
void AWG_DIG_DUT_Pclock(test_function& func)
{
	// The two lines below must be the first two in the function.
	AWG_DIG_DUT_Pclock_params *ours;
	ours = (AWG_DIG_DUT_Pclock_params *)func.params;

	int test_frequency = ours->Source_Frequency; // 1000000 Hz
	int output_mode;
	msDouble freq_AWGHR_P_clock(pin.AWGHR_PCLK);
	msDouble freq_DIGHR_P_clock(pin.DIGHR_PCLK);

	// Sinewave
	output_mode = 0;

	DUT_Clock_Test(pin.AWGHR_PCLK,
					output_mode, // 0 - Sinewave, 1 - Squarewave, 
					test_frequency,
					freq_AWGHR_P_clock);

	DUT_Clock_Test(pin.DIGHR_PCLK,
					output_mode, // 0 - Sinewave, 1 - Squarewave, 
					test_frequency,
					freq_DIGHR_P_clock);

	// Datalog

	smartDatalog(freq_AWGHR_P_clock, POWER_KILO, 1, pin.AWGHR_PCLK, DATALOG_AVG, 1);
	smartDatalog(freq_DIGHR_P_clock, POWER_KILO, 2, pin.DIGHR_PCLK, DATALOG_AVG, 1);

	// Squarewave
	output_mode = 1;

	DUT_Clock_Test(pin.AWGHR_PCLK,
					output_mode, // 0 - Sinewave, 1 - Squarewave, 
					test_frequency,
					freq_AWGHR_P_clock);

	DUT_Clock_Test(pin.DIGHR_PCLK,
					output_mode, // 0 - Sinewave, 1 - Squarewave, 
					test_frequency,
					freq_DIGHR_P_clock);

	// Datalog

	smartDatalog(freq_AWGHR_P_clock, POWER_KILO, 3, pin.AWGHR_PCLK, DATALOG_AVG, 1);
	smartDatalog(freq_DIGHR_P_clock, POWER_KILO, 4, pin.DIGHR_PCLK, DATALOG_AVG, 1);
}
