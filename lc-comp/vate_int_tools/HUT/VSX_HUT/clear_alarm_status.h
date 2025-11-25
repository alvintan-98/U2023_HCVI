//==============================================================================
// clear_alarm_status.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void clear_alarm_status_user_init(test_function& func);

// ***********************************************************

void initialize_clear_alarm_status(short test_entry,test_function& func,char **function_name)
{
	clear_alarm_status_user_init(func);
}

// ***********************************************************

void setup_clear_alarm_status(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
