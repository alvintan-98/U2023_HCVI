//==============================================================================
// Supply_Current_Shutdown2.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Supply_Current_Shutdown2_user_init(test_function& func);

// ***********************************************************

void initialize_Supply_Current_Shutdown2(short test_entry,test_function& func,char **function_name)
{
	Supply_Current_Shutdown2_user_init(func);
}

// ***********************************************************

void setup_Supply_Current_Shutdown2(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
