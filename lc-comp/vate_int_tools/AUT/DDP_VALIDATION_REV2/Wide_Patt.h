//==============================================================================
// Wide_Patt.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Wide_Patt_user_init(test_function& func);

// ***********************************************************

void initialize_Wide_Patt(short test_entry,test_function& func,char **function_name)
{
	Wide_Patt_user_init(func);
}

// ***********************************************************

void setup_Wide_Patt(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
