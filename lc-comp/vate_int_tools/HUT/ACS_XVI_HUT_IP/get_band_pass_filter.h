//==============================================================================
// get_band_pass_filter.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void get_band_pass_filter_user_init(test_function& func);

// ***********************************************************

void initialize_get_band_pass_filter(short test_entry,test_function& func,char **function_name)
{
	get_band_pass_filter_user_init(func);
}

// ***********************************************************

void setup_get_band_pass_filter(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
