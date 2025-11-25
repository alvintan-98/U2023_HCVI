//==============================================================================
// set_ref_clock.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void set_ref_clock_user_init(test_function& func);

// ***********************************************************

void initialize_set_ref_clock(short test_entry,test_function& func,char **function_name)
{
	set_ref_clock_user_init(func);
}

// ***********************************************************

void setup_set_ref_clock(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
