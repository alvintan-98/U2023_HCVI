//==============================================================================
// xvi_LL.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void xvi_LL_user_init(test_function& func);

// ***********************************************************

void initialize_xvi_LL(short test_entry,test_function& func,char **function_name)
{
	xvi_LL_user_init(func);
}

// ***********************************************************

void setup_xvi_LL(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
