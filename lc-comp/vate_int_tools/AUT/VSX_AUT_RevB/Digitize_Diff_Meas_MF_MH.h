//==============================================================================
// Digitize_Diff_Meas_MF_MH.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Digitize_Diff_Meas_MF_MH_user_init(test_function& func);

// ***********************************************************

void initialize_Digitize_Diff_Meas_MF_MH(short test_entry,test_function& func,char **function_name)
{
	Digitize_Diff_Meas_MF_MH_user_init(func);
}

// ***********************************************************

void setup_Digitize_Diff_Meas_MF_MH(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
