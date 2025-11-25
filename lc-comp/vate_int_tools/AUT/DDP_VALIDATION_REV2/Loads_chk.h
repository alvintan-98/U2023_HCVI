//==============================================================================
// Loads_chk.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Loads_chk_user_init(test_function& func);

// ***********************************************************

void initialize_Loads_chk(short test_entry,test_function& func,char **function_name)
{
	Loads_chk_user_init(func);
}

// ***********************************************************

void setup_Loads_chk(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
