//==============================================================================
// config_clock_source_internal.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void config_clock_source_internal_user_init(test_function& func);

// ***********************************************************

void initialize_config_clock_source_internal(short test_entry,test_function& func,char **function_name)
{
	config_clock_source_internal_user_init(func);
}

// ***********************************************************

void setup_config_clock_source_internal(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
