//==============================================================================
// xvi_performance.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void xvi_performance_user_init(test_function& func);

// ***********************************************************

void initialize_xvi_performance(short test_entry,test_function& func,char **function_name)
{
	func.dlog->set_datalog_inactive();

	xvi_performance_user_init(func);

	func.dlog->test_offset = test_entry + 1;
}

// ***********************************************************

void setup_xvi_performance(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
