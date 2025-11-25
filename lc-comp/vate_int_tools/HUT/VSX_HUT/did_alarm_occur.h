//==============================================================================
// did_alarm_occur.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void did_alarm_occur_user_init(test_function& func);

// ***********************************************************

void initialize_did_alarm_occur(short test_entry,test_function& func,char **function_name)
{
	did_alarm_occur_user_init(func);
}

// ***********************************************************

void setup_did_alarm_occur(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
