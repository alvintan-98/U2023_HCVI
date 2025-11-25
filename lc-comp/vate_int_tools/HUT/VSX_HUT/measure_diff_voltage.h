//==============================================================================
// measure_diff_voltage.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void measure_diff_voltage_user_init(test_function& func);

// ***********************************************************

void initialize_measure_diff_voltage(short test_entry,test_function& func,char **function_name)
{
	measure_diff_voltage_user_init(func);
}

// ***********************************************************

void setup_measure_diff_voltage(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
