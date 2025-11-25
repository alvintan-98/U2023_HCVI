//==============================================================================
// setup_event_capture.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void setup_event_capture_user_init(test_function& func);

// ***********************************************************

void initialize_setup_event_capture(short test_entry,test_function& func,char **function_name)
{
	setup_event_capture_user_init(func);
}

// ***********************************************************

void setup_setup_event_capture(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
