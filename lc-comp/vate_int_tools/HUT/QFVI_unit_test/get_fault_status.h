//==============================================================================
// get_fault_status.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void get_fault_status_user_init(test_function& func);

// ***********************************************************

void initialize_get_fault_status(short test_entry,test_function& func,char **function_name)
{
	get_fault_status_user_init(func);
}

// ***********************************************************

void setup_get_fault_status(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
