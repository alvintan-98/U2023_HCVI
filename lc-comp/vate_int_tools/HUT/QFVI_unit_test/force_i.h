//==============================================================================
// force_i.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void force_i_user_init(test_function& func);

// ***********************************************************

void initialize_force_i(short test_entry,test_function& func,char **function_name)
{
	force_i_user_init(func);
}

// ***********************************************************

void setup_force_i(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
