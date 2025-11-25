//==============================================================================
// setup_gate.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void setup_gate_user_init(test_function& func);

// ***********************************************************

void initialize_setup_gate(short test_entry,test_function& func,char **function_name)
{
	setup_gate_user_init(func);
}

// ***********************************************************

void setup_setup_gate(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
