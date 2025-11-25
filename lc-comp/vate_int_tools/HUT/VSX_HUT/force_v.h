//==============================================================================
// force_v.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void force_v_user_init(test_function& func);

// ***********************************************************

void initialize_force_v(short test_entry,test_function& func,char **function_name)
{
	force_v_user_init(func);
}

// ***********************************************************

void setup_force_v(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
