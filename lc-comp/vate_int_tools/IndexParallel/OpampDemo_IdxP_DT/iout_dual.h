//==============================================================================
// iout_dual.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void iout_dual_user_init(test_function& func);

// ***********************************************************

void initialize_iout_dual(short test_entry,test_function& func,char **function_name)
{
	iout_dual_user_init(func);
}

// ***********************************************************

void setup_iout_dual(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
