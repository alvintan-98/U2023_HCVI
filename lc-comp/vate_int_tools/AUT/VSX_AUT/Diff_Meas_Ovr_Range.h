//==============================================================================
// Diff_Meas_Ovr_Range.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Diff_Meas_Ovr_Range_user_init(test_function& func);

// ***********************************************************

void initialize_Diff_Meas_Ovr_Range(short test_entry,test_function& func,char **function_name)
{
	Diff_Meas_Ovr_Range_user_init(func);
}

// ***********************************************************

void setup_Diff_Meas_Ovr_Range(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
