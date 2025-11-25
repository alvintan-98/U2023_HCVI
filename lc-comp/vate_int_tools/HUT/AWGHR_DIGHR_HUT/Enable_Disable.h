//==============================================================================
// Enable_Disable.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Enable_Disable_user_init(test_function& func);

// ***********************************************************

void initialize_Enable_Disable(short test_entry,test_function& func,char **function_name)
{
	Enable_Disable_user_init(func);
}

// ***********************************************************

void setup_Enable_Disable(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
