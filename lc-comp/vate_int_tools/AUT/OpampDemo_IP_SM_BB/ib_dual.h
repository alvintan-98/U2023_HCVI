//==============================================================================
// ib_dual.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void ib_dual_user_init(test_function& func);

// ***********************************************************

void initialize_ib_dual(short test_entry,test_function& func,char **function_name)
{
	ib_dual_user_init(func);
}

// ***********************************************************

void setup_ib_dual(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
