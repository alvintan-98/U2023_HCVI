//==============================================================================
// initialize.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void initialize_user_init(test_function& func);

// ***********************************************************

void initialize_initialize(short test_entry,test_function& func,char **function_name)
{
	initialize_user_init(func);
}

// ***********************************************************

void setup_initialize(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
