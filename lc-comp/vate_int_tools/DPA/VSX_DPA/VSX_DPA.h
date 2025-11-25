//==============================================================================
// VSX_DPA.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void VSX_DPA_user_init(test_function& func);

// ***********************************************************

void initialize_VSX_DPA(short test_entry,test_function& func,char **function_name)
{
	VSX_DPA_user_init(func);
}

// ***********************************************************

void setup_VSX_DPA(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
