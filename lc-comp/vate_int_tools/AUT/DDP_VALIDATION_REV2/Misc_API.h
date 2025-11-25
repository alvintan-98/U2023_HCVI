//==============================================================================
// Misc_API.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Misc_API_user_init(test_function& func);

// ***********************************************************

void initialize_Misc_API(short test_entry,test_function& func,char **function_name)
{
	Misc_API_user_init(func);
}

// ***********************************************************

void setup_Misc_API(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
