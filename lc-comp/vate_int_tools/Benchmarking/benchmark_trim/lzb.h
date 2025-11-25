//==============================================================================
// lzb.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void lzb_user_init(test_function& func);

// ***********************************************************

void initialize_lzb(short test_entry,test_function& func,char **function_name)
{
	lzb_user_init(func);
}

// ***********************************************************

void setup_lzb(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
