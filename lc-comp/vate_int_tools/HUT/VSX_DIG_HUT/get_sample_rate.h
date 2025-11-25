//==============================================================================
// get_sample_rate.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void get_sample_rate_user_init(test_function& func);

// ***********************************************************

void initialize_get_sample_rate(short test_entry,test_function& func,char **function_name)
{
	get_sample_rate_user_init(func);
}

// ***********************************************************

void setup_get_sample_rate(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
