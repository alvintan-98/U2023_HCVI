//==============================================================================
// setup_neg_pulse_measurement.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void setup_neg_pulse_measurement_user_init(test_function& func);

// ***********************************************************

void initialize_setup_neg_pulse_measurement(short test_entry,test_function& func,char **function_name)
{
	setup_neg_pulse_measurement_user_init(func);
}

// ***********************************************************

void setup_setup_neg_pulse_measurement(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
