//==============================================================================
// set_get_relay_state.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void set_get_relay_state_user_init(test_function& func);

// ***********************************************************

void initialize_set_get_relay_state(short test_entry,test_function& func,char **function_name)
{
	set_get_relay_state_user_init(func);
}

// ***********************************************************

void setup_set_get_relay_state(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
