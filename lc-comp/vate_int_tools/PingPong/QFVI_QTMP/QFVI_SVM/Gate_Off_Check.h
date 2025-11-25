//==============================================================================
// Gate_Off_Check.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Gate_Off_Check_user_init(test_function& func);

// ***********************************************************

void initialize_Gate_Off_Check(short test_entry,test_function& func,char **function_name)
{
	Gate_Off_Check_user_init(func);
}

// ***********************************************************

void setup_Gate_Off_Check(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
