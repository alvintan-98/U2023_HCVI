//==============================================================================
// connect_awg.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void connect_awg_user_init(test_function& func);

// ***********************************************************

void initialize_connect_awg(short test_entry,test_function& func,char **function_name)
{
	connect_awg_user_init(func);
}

// ***********************************************************

void setup_connect_awg(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
