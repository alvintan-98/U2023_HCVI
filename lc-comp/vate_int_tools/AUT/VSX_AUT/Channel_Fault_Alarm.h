//==============================================================================
// Channel_Fault_Alarm.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Channel_Fault_Alarm_user_init(test_function& func);

// ***********************************************************

void initialize_Channel_Fault_Alarm(short test_entry,test_function& func,char **function_name)
{
	Channel_Fault_Alarm_user_init(func);
}

// ***********************************************************

void setup_Channel_Fault_Alarm(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
