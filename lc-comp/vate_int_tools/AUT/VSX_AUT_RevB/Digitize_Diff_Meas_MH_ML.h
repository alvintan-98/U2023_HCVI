//==============================================================================
// Digitize_Diff_Meas_MH_ML.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Digitize_Diff_Meas_MH_ML_user_init(test_function& func);

// ***********************************************************

void initialize_Digitize_Diff_Meas_MH_ML(short test_entry,test_function& func,char **function_name)
{
	Digitize_Diff_Meas_MH_ML_user_init(func);
}

// ***********************************************************

void setup_Digitize_Diff_Meas_MH_ML(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
