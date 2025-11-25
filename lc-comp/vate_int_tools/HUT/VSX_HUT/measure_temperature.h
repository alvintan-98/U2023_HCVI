//==============================================================================
// measure_temperature.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void measure_temperature_user_init(test_function& func);

// ***********************************************************

void initialize_measure_temperature(short test_entry,test_function& func,char **function_name)
{
	measure_temperature_user_init(func);
}

// ***********************************************************

void setup_measure_temperature(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
