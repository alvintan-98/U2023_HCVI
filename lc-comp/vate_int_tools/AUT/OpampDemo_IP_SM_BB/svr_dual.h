//==============================================================================
// svr_dual.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void svr_dual_user_init(test_function& func);

// ***********************************************************

void initialize_svr_dual(short test_entry,test_function& func,char **function_name)
{
	svr_dual_user_init(func);
}

// ***********************************************************

void setup_svr_dual(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
