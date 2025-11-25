//==============================================================================
// qtmp_LL.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void qtmp_LL_user_init(test_function& func);

// ***********************************************************

void initialize_qtmp_LL(short test_entry,test_function& func,char **function_name)
{
	qtmp_LL_user_init(func);
}

// ***********************************************************

void setup_qtmp_LL(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
