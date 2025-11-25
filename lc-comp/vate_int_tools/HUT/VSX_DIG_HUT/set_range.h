//==============================================================================
// set_range.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void set_range_user_init(test_function& func);

// ***********************************************************

void initialize_set_range(short test_entry,test_function& func,char **function_name)
{
	set_range_user_init(func);
}

// ***********************************************************

void setup_set_range(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
