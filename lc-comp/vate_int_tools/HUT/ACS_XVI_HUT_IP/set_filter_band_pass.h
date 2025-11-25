//==============================================================================
// set_filter_band_pass.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void set_filter_band_pass_user_init(test_function& func);

// ***********************************************************

void initialize_set_filter_band_pass(short test_entry,test_function& func,char **function_name)
{
	set_filter_band_pass_user_init(func);
}

// ***********************************************************

void setup_set_filter_band_pass(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
