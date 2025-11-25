//==============================================================================
// Credit_System.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Credit_System_user_init(test_function& func);

// ***********************************************************

void initialize_Credit_System(short test_entry,test_function& func,char **function_name)
{
	Credit_System_user_init(func);
}

// ***********************************************************

void setup_Credit_System(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
