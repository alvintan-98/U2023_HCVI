//==============================================================================
// enable_disable.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void enable_disable_user_init(test_function& func);

// ***********************************************************

void initialize_enable_disable(short test_entry,test_function& func,char **function_name)
{
	enable_disable_user_init(func);
}

// ***********************************************************

void setup_enable_disable(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
