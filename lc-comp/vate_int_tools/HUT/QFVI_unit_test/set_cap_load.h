//==============================================================================
// set_cap_load.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void set_cap_load_user_init(test_function& func);

// ***********************************************************

void initialize_set_cap_load(short test_entry,test_function& func,char **function_name)
{
	set_cap_load_user_init(func);
}

// ***********************************************************

void setup_set_cap_load(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
