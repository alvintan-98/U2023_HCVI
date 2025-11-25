//==============================================================================
// mux.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void mux_user_init(test_function& func);

// ***********************************************************

void initialize_mux(short test_entry,test_function& func,char **function_name)
{
	mux_user_init(func);
}

// ***********************************************************

void setup_mux(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
