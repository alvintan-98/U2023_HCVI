//==============================================================================
// dvi2k.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void dvi2k_user_init(test_function& func);

// ***********************************************************

void initialize_dvi2k(short test_entry,test_function& func,char **function_name)
{
	dvi2k_user_init(func);
}

// ***********************************************************

void setup_dvi2k(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
