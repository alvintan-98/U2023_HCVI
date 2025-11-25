//==============================================================================
// xvi.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void xvi_user_init(test_function& func);

// ***********************************************************

void initialize_xvi(short test_entry,test_function& func,char **function_name)
{
	xvi_user_init(func);
}

// ***********************************************************

void setup_xvi(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
