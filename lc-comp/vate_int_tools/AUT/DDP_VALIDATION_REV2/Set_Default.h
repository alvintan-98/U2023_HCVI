//==============================================================================
// Set_Default.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Set_Default_user_init(test_function& func);

// ***********************************************************

void initialize_Set_Default(short test_entry,test_function& func,char **function_name)
{
	Set_Default_user_init(func);
}

// ***********************************************************

void setup_Set_Default(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
