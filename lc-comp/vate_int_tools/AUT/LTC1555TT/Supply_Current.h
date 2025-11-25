//==============================================================================
// Supply_Current.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Supply_Current_user_init(test_function& func);

// ***********************************************************

void initialize_Supply_Current(short test_entry,test_function& func,char **function_name)
{
	Supply_Current_user_init(func);
}

// ***********************************************************

void setup_Supply_Current(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
