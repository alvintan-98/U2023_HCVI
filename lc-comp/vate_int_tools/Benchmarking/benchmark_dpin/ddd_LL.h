//==============================================================================
// ddd_LL.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void ddd_LL_user_init(test_function& func);

// ***********************************************************

void initialize_ddd_LL(short test_entry,test_function& func,char **function_name)
{
	ddd_LL_user_init(func);
}

// ***********************************************************

void setup_ddd_LL(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
