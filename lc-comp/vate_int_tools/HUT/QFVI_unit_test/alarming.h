//==============================================================================
// alarming.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void alarming_user_init(test_function& func);

// ***********************************************************

void initialize_alarming(short test_entry,test_function& func,char **function_name)
{
	alarming_user_init(func);
}

// ***********************************************************

void setup_alarming(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
