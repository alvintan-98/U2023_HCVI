//==============================================================================
// Filters.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Filters_user_init(test_function& func);

// ***********************************************************

void initialize_Filters(short test_entry,test_function& func,char **function_name)
{
	Filters_user_init(func);
}

// ***********************************************************

void setup_Filters(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
