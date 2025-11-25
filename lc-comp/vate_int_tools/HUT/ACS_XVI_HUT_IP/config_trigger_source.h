//==============================================================================
// config_trigger_source.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void config_trigger_source_user_init(test_function& func);

// ***********************************************************

void initialize_config_trigger_source(short test_entry,test_function& func,char **function_name)
{
	config_trigger_source_user_init(func);
}

// ***********************************************************

void setup_config_trigger_source(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
