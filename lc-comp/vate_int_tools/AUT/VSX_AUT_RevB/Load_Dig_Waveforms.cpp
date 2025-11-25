//==============================================================================
// Load_Dig_Waveforms.cpp (User function)
//
//	void Load_Dig_Waveforms_user_init(test_function& func)
//	void Load_Dig_Waveforms(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Load_Dig_Waveforms.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Load_Dig_Waveforms_user_init(test_function& func)
{
	Load_Dig_Waveforms_params *ours;
	ours = (Load_Dig_Waveforms_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Load_Dig_Waveforms(test_function& func)
{
	// The two lines below must be the first two in the function.
	Load_Dig_Waveforms_params *ours;
	ours = (Load_Dig_Waveforms_params *)func.params;

	if (LoadWaveforms){

	}



}
