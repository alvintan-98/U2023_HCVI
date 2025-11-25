//==============================================================================
// Redo_QFVI_Digitizer_IMeas.cpp (User function)
//
//	void Redo_QFVI_Digitizer_IMeas_user_init(test_function& func)
//	void Redo_QFVI_Digitizer_IMeas(test_function& func)
//
//==============================================================================

#include "asl.h"
// Disable warning C4244 "conversion from 'const double' to 'float', possible loss of data"
#pragma warning (disable : 4244)

#include "Redo_QFVI_Digitizer_IMeas.h"

// !!!! User #includes and externs can be placed between the comments
// !!!!

// *************************************************************************

void Redo_QFVI_Digitizer_IMeas_user_init(test_function& func)
{
	Redo_QFVI_Digitizer_IMeas_params *ours;
	ours = (Redo_QFVI_Digitizer_IMeas_params *)func.params;

// !!!! User initialization code below this comment (do not remove comment)

// !!!! User initialization code above this comment (do not remove comment)
}

// *************************************************************************

void Redo_QFVI_Digitizer_IMeas(test_function& func)
{
	// The two lines below must be the first two in the function.
	Redo_QFVI_Digitizer_IMeas_params *ours;
	ours = (Redo_QFVI_Digitizer_IMeas_params *)func.params;

}
