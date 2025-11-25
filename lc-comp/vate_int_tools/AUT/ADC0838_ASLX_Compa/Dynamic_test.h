//==============================================================================
// Dynamic_test.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Dynamic_test_user_init(test_function& func);

// ***********************************************************

void initialize_Dynamic_test(short test_entry,test_function& func,char **function_name)
{
	func.dlog->set_datalog_inactive();

	Dynamic_test_user_init(func);

	func.dlog->test_offset = test_entry + 1;
}

// ***********************************************************

void setup_Dynamic_test(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
