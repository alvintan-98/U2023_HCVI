//==============================================================================
// dvi200.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void dvi200_user_init(test_function& func);

// ***********************************************************

void initialize_dvi200(short test_entry,test_function& func,char **function_name)
{
	dvi200_user_init(func);
}

// ***********************************************************

void setup_dvi200(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
