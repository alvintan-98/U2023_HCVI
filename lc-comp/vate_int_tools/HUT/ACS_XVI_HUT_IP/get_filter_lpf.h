//==============================================================================
// get_filter_lpf.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void get_filter_lpf_user_init(test_function& func);

// ***********************************************************

void initialize_get_filter_lpf(short test_entry,test_function& func,char **function_name)
{
	get_filter_lpf_user_init(func);
}

// ***********************************************************

void setup_get_filter_lpf(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
