//==============================================================================
// config_clock_source_external.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void config_clock_source_external_user_init(test_function& func);

// ***********************************************************

void initialize_config_clock_source_external(short test_entry,test_function& func,char **function_name)
{
	config_clock_source_external_user_init(func);
}

// ***********************************************************

void setup_config_clock_source_external(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
