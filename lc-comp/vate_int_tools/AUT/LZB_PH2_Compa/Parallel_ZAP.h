//==============================================================================
// Parallel_ZAP.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Parallel_ZAP_user_init(test_function& func);

// ***********************************************************

void initialize_Parallel_ZAP(short test_entry,test_function& func,char **function_name)
{
	func.dlog->set_datalog_inactive();

	Parallel_ZAP_user_init(func);

	func.dlog->test_offset = test_entry + 1;
}

// ***********************************************************

void setup_Parallel_ZAP(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
