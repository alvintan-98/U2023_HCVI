//==============================================================================
// cbits_LL.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void cbits_LL_user_init(test_function& func);

// ***********************************************************

void initialize_cbits_LL(short test_entry,test_function& func,char **function_name)
{
	cbits_LL_user_init(func);
}

// ***********************************************************

void setup_cbits_LL(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
