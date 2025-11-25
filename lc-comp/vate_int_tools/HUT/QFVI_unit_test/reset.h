//==============================================================================
// reset.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void reset_user_init(test_function& func);

// ***********************************************************

void initialize_reset(short test_entry,test_function& func,char **function_name)
{
	reset_user_init(func);
}

// ***********************************************************

void setup_reset(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
