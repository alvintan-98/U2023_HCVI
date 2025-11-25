//==============================================================================
// alarm_check.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void alarm_check_user_init(test_function& func);

// ***********************************************************

void initialize_alarm_check(short test_entry,test_function& func,char **function_name)
{
	alarm_check_user_init(func);
}

// ***********************************************************

void setup_alarm_check(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
