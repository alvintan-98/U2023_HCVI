//==============================================================================
// capture_test.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void capture_test_user_init(test_function& func);

// ***********************************************************

void initialize_capture_test(short test_entry,test_function& func,char **function_name)
{
	capture_test_user_init(func);
}

// ***********************************************************

void setup_capture_test(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
