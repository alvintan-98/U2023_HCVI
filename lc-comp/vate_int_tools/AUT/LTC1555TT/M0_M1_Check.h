//==============================================================================
// M0_M1_Check.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void M0_M1_Check_user_init(test_function& func);

// ***********************************************************

void initialize_M0_M1_Check(short test_entry,test_function& func,char **function_name)
{
	M0_M1_Check_user_init(func);
}

// ***********************************************************

void setup_M0_M1_Check(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
