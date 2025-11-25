//==============================================================================
// ACS_Source_Filters.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void ACS_Source_Filters_user_init(test_function& func);

// ***********************************************************

void initialize_ACS_Source_Filters(short test_entry,test_function& func,char **function_name)
{
	ACS_Source_Filters_user_init(func);
}

// ***********************************************************

void setup_ACS_Source_Filters(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
