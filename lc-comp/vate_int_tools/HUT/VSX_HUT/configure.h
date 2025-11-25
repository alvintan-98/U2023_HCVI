//==============================================================================
// configure.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void configure_user_init(test_function& func);

// ***********************************************************

void initialize_configure(short test_entry,test_function& func,char **function_name)
{
	configure_user_init(func);
}

// ***********************************************************

void setup_configure(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
