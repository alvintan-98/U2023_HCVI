//==============================================================================
// Band_Pass.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Band_Pass_user_init(test_function& func);

// ***********************************************************

void initialize_Band_Pass(short test_entry,test_function& func,char **function_name)
{
	Band_Pass_user_init(func);
}

// ***********************************************************

void setup_Band_Pass(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
