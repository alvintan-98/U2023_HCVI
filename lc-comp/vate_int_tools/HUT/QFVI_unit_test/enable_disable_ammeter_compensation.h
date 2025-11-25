//==============================================================================
// enable_disable_ammeter_compensation.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void enable_disable_ammeter_compensation_user_init(test_function& func);

// ***********************************************************

void initialize_enable_disable_ammeter_compensation(short test_entry,test_function& func,char **function_name)
{
	enable_disable_ammeter_compensation_user_init(func);
}

// ***********************************************************

void setup_enable_disable_ammeter_compensation(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
