//==============================================================================
// SW_CPU_trigger.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void SW_CPU_trigger_user_init(test_function& func);

// ***********************************************************

void initialize_SW_CPU_trigger(short test_entry,test_function& func,char **function_name)
{
	SW_CPU_trigger_user_init(func);
}

// ***********************************************************

void setup_SW_CPU_trigger(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
