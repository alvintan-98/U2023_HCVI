//==============================================================================
// select_capture_type.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void select_capture_type_user_init(test_function& func);

// ***********************************************************

void initialize_select_capture_type(short test_entry,test_function& func,char **function_name)
{
	select_capture_type_user_init(func);
}

// ***********************************************************

void setup_select_capture_type(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
