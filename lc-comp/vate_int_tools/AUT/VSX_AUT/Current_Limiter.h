//==============================================================================
// Current_Limiter.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Current_Limiter_user_init(test_function& func);

// ***********************************************************

void initialize_Current_Limiter(short test_entry,test_function& func,char **function_name)
{
	Current_Limiter_user_init(func);
}

// ***********************************************************

void setup_Current_Limiter(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
