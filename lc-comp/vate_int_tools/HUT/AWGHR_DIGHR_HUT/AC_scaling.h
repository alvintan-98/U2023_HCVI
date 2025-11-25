//==============================================================================
// AC_scaling.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void AC_scaling_user_init(test_function& func);

// ***********************************************************

void initialize_AC_scaling(short test_entry,test_function& func,char **function_name)
{
	AC_scaling_user_init(func);
}

// ***********************************************************

void setup_AC_scaling(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
