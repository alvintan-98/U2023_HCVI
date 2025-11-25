//==============================================================================
// V_GT_CL.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void V_GT_CL_user_init(test_function& func);

// ***********************************************************

void initialize_V_GT_CL(short test_entry,test_function& func,char **function_name)
{
	V_GT_CL_user_init(func);
}

// ***********************************************************

void setup_V_GT_CL(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
