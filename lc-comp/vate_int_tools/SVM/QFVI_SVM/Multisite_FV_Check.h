//==============================================================================
// Multisite_FV_Check.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Multisite_FV_Check_user_init(test_function& func);

// ***********************************************************

void initialize_Multisite_FV_Check(short test_entry,test_function& func,char **function_name)
{
	Multisite_FV_Check_user_init(func);
}

// ***********************************************************

void setup_Multisite_FV_Check(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
