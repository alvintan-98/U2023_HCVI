//==============================================================================
// oal.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void oal_user_init(test_function& func);

// ***********************************************************

void initialize_oal(short test_entry,test_function& func,char **function_name)
{
	oal_user_init(func);
}

// ***********************************************************

void setup_oal(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
