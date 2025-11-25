//==============================================================================
// set_bandwidth.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void set_bandwidth_user_init(test_function& func);

// ***********************************************************

void initialize_set_bandwidth(short test_entry,test_function& func,char **function_name)
{
	set_bandwidth_user_init(func);
}

// ***********************************************************

void setup_set_bandwidth(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
