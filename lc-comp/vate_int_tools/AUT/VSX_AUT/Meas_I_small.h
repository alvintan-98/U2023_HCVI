//==============================================================================
// Meas_I_small.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Meas_I_small_user_init(test_function& func);

// ***********************************************************

void initialize_Meas_I_small(short test_entry,test_function& func,char **function_name)
{
	Meas_I_small_user_init(func);
}

// ***********************************************************

void setup_Meas_I_small(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
