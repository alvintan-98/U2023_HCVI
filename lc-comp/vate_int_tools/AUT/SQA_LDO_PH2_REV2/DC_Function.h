//==============================================================================
// DC_Function.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void DC_Function_user_init(test_function& func);

// ***********************************************************

void initialize_DC_Function(short test_entry,test_function& func,char **function_name)
{
	DC_Function_user_init(func);
}

// ***********************************************************

void setup_DC_Function(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
