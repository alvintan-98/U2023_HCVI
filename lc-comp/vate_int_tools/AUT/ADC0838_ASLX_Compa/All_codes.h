//==============================================================================
// All_codes.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void All_codes_user_init(test_function& func);

// ***********************************************************

void initialize_All_codes(short test_entry,test_function& func,char **function_name)
{
	func.dlog->set_datalog_inactive();

	All_codes_user_init(func);

	func.dlog->test_offset = test_entry + 1;
}

// ***********************************************************

void setup_All_codes(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
