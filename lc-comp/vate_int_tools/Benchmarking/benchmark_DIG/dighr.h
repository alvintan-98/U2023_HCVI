//==============================================================================
// dighr.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void dighr_user_init(test_function& func);

// ***********************************************************

void initialize_dighr(short test_entry,test_function& func,char **function_name)
{
	dighr_user_init(func);
}

// ***********************************************************

void setup_dighr(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
