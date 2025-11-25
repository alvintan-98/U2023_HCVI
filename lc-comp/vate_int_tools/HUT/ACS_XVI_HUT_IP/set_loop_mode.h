//==============================================================================
// set_loop_mode.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void set_loop_mode_user_init(test_function& func);

// ***********************************************************

void initialize_set_loop_mode(short test_entry,test_function& func,char **function_name)
{
	set_loop_mode_user_init(func);
}

// ***********************************************************

void setup_set_loop_mode(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
