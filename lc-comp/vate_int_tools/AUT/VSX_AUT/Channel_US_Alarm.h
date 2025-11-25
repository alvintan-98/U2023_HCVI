//==============================================================================
// Channel_US_Alarm.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Channel_US_Alarm_user_init(test_function& func);

// ***********************************************************

void initialize_Channel_US_Alarm(short test_entry,test_function& func,char **function_name)
{
	Channel_US_Alarm_user_init(func);
}

// ***********************************************************

void setup_Channel_US_Alarm(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
