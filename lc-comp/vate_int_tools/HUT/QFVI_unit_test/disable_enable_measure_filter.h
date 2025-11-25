//==============================================================================
// disable_enable_measure_filter.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void disable_enable_measure_filter_user_init(test_function& func);

// ***********************************************************

void initialize_disable_enable_measure_filter(short test_entry,test_function& func,char **function_name)
{
	disable_enable_measure_filter_user_init(func);
}

// ***********************************************************

void setup_disable_enable_measure_filter(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
