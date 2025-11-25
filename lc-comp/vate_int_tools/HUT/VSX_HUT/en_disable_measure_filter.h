//==============================================================================
// en_disable_measure_filter.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void en_disable_measure_filter_user_init(test_function& func);

// ***********************************************************

void initialize_en_disable_measure_filter(short test_entry,test_function& func,char **function_name)
{
	en_disable_measure_filter_user_init(func);
}

// ***********************************************************

void setup_en_disable_measure_filter(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
