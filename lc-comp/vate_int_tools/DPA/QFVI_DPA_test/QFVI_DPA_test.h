//==============================================================================
// QFVI_DPA_test.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void QFVI_DPA_test_user_init(test_function& func);

// ***********************************************************

void initialize_QFVI_DPA_test(short test_entry,test_function& func,char **function_name)
{
	QFVI_DPA_test_user_init(func);
}

// ***********************************************************

void setup_QFVI_DPA_test(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
