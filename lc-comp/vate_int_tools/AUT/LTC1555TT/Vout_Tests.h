//==============================================================================
// Vout_Tests.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Vout_Tests_user_init(test_function& func);

// ***********************************************************

void initialize_Vout_Tests(short test_entry,test_function& func,char **function_name)
{
	Vout_Tests_user_init(func);
}

// ***********************************************************

void setup_Vout_Tests(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
