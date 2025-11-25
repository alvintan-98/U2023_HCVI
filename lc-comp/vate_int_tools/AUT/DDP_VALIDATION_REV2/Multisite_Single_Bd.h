//==============================================================================
// Multisite_Single_Bd.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Multisite_Single_Bd_user_init(test_function& func);

// ***********************************************************

void initialize_Multisite_Single_Bd(short test_entry,test_function& func,char **function_name)
{
	Multisite_Single_Bd_user_init(func);
}

// ***********************************************************

void setup_Multisite_Single_Bd(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
