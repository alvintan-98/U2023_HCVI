//==============================================================================
// set_sample_count.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void set_sample_count_user_init(test_function& func);

// ***********************************************************

void initialize_set_sample_count(short test_entry,test_function& func,char **function_name)
{
	set_sample_count_user_init(func);
}

// ***********************************************************

void setup_set_sample_count(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
