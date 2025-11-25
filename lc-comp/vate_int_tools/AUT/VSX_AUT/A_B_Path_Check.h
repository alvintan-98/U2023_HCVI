//==============================================================================
// A_B_Path_Check.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void A_B_Path_Check_user_init(test_function& func);

// ***********************************************************

void initialize_A_B_Path_Check(short test_entry,test_function& func,char **function_name)
{
	A_B_Path_Check_user_init(func);
}

// ***********************************************************

void setup_A_B_Path_Check(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
