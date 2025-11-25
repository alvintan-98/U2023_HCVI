//==============================================================================
// save_event_times_vcd.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void save_event_times_vcd_user_init(test_function& func);

// ***********************************************************

void initialize_save_event_times_vcd(short test_entry,test_function& func,char **function_name)
{
	save_event_times_vcd_user_init(func);
}

// ***********************************************************

void setup_save_event_times_vcd(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
