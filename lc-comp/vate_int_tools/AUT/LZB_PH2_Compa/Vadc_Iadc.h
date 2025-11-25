//==============================================================================
// Vadc_Iadc.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Vadc_Iadc_user_init(test_function& func);

// ***********************************************************

void initialize_Vadc_Iadc(short test_entry,test_function& func,char **function_name)
{
	func.dlog->set_datalog_inactive();

	Vadc_Iadc_user_init(func);

	func.dlog->test_offset = test_entry + 1;
}

// ***********************************************************

void setup_Vadc_Iadc(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
