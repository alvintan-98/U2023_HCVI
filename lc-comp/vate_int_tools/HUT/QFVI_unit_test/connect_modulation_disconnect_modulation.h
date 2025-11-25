//==============================================================================
// connect_modulation_disconnect_modulation.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void connect_modulation_disconnect_modulation_user_init(test_function& func);

// ***********************************************************

void initialize_connect_modulation_disconnect_modulation(short test_entry,test_function& func,char **function_name)
{
	connect_modulation_disconnect_modulation_user_init(func);
}

// ***********************************************************

void setup_connect_modulation_disconnect_modulation(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
