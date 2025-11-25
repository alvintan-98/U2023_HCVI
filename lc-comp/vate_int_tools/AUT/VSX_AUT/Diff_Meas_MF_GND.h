//==============================================================================
// Diff_Meas_MF_GND.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Diff_Meas_MF_GND_user_init(test_function& func);

// ***********************************************************

void initialize_Diff_Meas_MF_GND(short test_entry,test_function& func,char **function_name)
{
	Diff_Meas_MF_GND_user_init(func);
}

// ***********************************************************

void setup_Diff_Meas_MF_GND(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
