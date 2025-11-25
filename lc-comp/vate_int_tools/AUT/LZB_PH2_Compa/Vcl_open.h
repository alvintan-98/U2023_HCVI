//==============================================================================
// Vcl_open.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Vcl_open_user_init(test_function& func);

// ***********************************************************

void initialize_Vcl_open(short test_entry,test_function& func,char **function_name)
{
	func.dlog->set_datalog_inactive();

	Vcl_open_user_init(func);

	func.dlog->test_offset = test_entry + 1;
}

// ***********************************************************

void setup_Vcl_open(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
