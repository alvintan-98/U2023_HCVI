//==============================================================================
// gate_off_mode.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void gate_off_mode_user_init(test_function& func);

// ***********************************************************

void initialize_gate_off_mode(short test_entry,test_function& func,char **function_name)
{
	gate_off_mode_user_init(func);
}

// ***********************************************************

void setup_gate_off_mode(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
