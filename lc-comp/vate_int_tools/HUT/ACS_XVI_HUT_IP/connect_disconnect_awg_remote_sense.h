//==============================================================================
// connect_disconnect_awg_remote_sense.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void connect_disconnect_awg_remote_sense_user_init(test_function& func);

// ***********************************************************

void initialize_connect_disconnect_awg_remote_sense(short test_entry,test_function& func,char **function_name)
{
	connect_disconnect_awg_remote_sense_user_init(func);
}

// ***********************************************************

void setup_connect_disconnect_awg_remote_sense(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
