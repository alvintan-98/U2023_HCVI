//==============================================================================
// set_relative_threshold_mode.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void set_relative_threshold_mode_user_init(test_function& func);

// ***********************************************************

void initialize_set_relative_threshold_mode(short test_entry,test_function& func,char **function_name)
{
	set_relative_threshold_mode_user_init(func);
}

// ***********************************************************

void setup_set_relative_threshold_mode(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
