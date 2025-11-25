//==============================================================================
// Band_Reject.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Band_Reject_user_init(test_function& func);

// ***********************************************************

void initialize_Band_Reject(short test_entry,test_function& func,char **function_name)
{
	Band_Reject_user_init(func);
}

// ***********************************************************

void setup_Band_Reject(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
