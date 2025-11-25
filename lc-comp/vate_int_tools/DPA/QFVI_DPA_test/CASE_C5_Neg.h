//==============================================================================
// CASE_C5_Neg.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void CASE_C5_Neg_user_init(test_function& func);

// ***********************************************************

void initialize_CASE_C5_Neg(short test_entry,test_function& func,char **function_name)
{
	CASE_C5_Neg_user_init(func);
}

// ***********************************************************

void setup_CASE_C5_Neg(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
