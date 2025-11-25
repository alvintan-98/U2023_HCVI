//==============================================================================
// config_clock_source_none.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void config_clock_source_none_user_init(test_function& func);

// ***********************************************************

void initialize_config_clock_source_none(short test_entry,test_function& func,char **function_name)
{
	config_clock_source_none_user_init(func);
}

// ***********************************************************

void setup_config_clock_source_none(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
