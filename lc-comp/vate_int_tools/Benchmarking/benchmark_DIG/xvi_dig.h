//==============================================================================
// xvi_dig.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void xvi_dig_user_init(test_function& func);

// ***********************************************************

void initialize_xvi_dig(short test_entry,test_function& func,char **function_name)
{
	xvi_dig_user_init(func);
}

// ***********************************************************

void setup_xvi_dig(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
