//==============================================================================
// dvi2k_LL.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void dvi2k_LL_user_init(test_function& func);

// ***********************************************************

void initialize_dvi2k_LL(short test_entry,test_function& func,char **function_name)
{
	dvi2k_LL_user_init(func);
}

// ***********************************************************

void setup_dvi2k_LL(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
