//==============================================================================
// oal_LL.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void oal_LL_user_init(test_function& func);

// ***********************************************************

void initialize_oal_LL(short test_entry,test_function& func,char **function_name)
{
	oal_LL_user_init(func);
}

// ***********************************************************

void setup_oal_LL(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
