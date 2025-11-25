//==============================================================================
// get_gate_credit.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void get_gate_credit_user_init(test_function& func);

// ***********************************************************

void initialize_get_gate_credit(short test_entry,test_function& func,char **function_name)
{
	get_gate_credit_user_init(func);
}

// ***********************************************************

void setup_get_gate_credit(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
