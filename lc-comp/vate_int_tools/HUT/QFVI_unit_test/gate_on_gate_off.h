//==============================================================================
// gate_on_gate_off.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void gate_on_gate_off_user_init(test_function& func);

// ***********************************************************

void initialize_gate_on_gate_off(short test_entry,test_function& func,char **function_name)
{
	gate_on_gate_off_user_init(func);
}

// ***********************************************************

void setup_gate_on_gate_off(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
