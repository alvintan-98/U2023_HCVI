//==============================================================================
// Step_Function.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Step_Function_user_init(test_function& func);

// ***********************************************************

void initialize_Step_Function(short test_entry,test_function& func,char **function_name)
{
	Step_Function_user_init(func);
}

// ***********************************************************

void setup_Step_Function(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
