//==============================================================================
// setup_duty_cycle_measurement.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void setup_duty_cycle_measurement_user_init(test_function& func);

// ***********************************************************

void initialize_setup_duty_cycle_measurement(short test_entry,test_function& func,char **function_name)
{
	setup_duty_cycle_measurement_user_init(func);
}

// ***********************************************************

void setup_setup_duty_cycle_measurement(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
