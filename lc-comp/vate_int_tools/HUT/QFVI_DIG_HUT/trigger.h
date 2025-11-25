//==============================================================================
// trigger.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void trigger_user_init(test_function& func);

// ***********************************************************

void initialize_trigger(short test_entry,test_function& func,char **function_name)
{
	trigger_user_init(func);
}

// ***********************************************************

void setup_trigger(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
