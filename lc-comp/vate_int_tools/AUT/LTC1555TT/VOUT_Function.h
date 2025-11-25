//==============================================================================
// VOUT_Function.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void VOUT_Function_user_init(test_function& func);

// ***********************************************************

void initialize_VOUT_Function(short test_entry,test_function& func,char **function_name)
{
	VOUT_Function_user_init(func);
}

// ***********************************************************

void setup_VOUT_Function(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
