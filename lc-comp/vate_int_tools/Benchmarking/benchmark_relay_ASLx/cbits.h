//==============================================================================
// cbits.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void cbits_user_init(test_function& func);

// ***********************************************************

void initialize_cbits(short test_entry,test_function& func,char **function_name)
{
	cbits_user_init(func);
}

// ***********************************************************

void setup_cbits(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
