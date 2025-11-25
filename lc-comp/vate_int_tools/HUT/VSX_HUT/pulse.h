//==============================================================================
// pulse.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void pulse_user_init(test_function& func);

// ***********************************************************

void initialize_pulse(short test_entry,test_function& func,char **function_name)
{
	pulse_user_init(func);
}

// ***********************************************************

void setup_pulse(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
