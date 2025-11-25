//==============================================================================
// ACS_CLK_Select.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void ACS_CLK_Select_user_init(test_function& func);

// ***********************************************************

void initialize_ACS_CLK_Select(short test_entry,test_function& func,char **function_name)
{
	ACS_CLK_Select_user_init(func);
}

// ***********************************************************

void setup_ACS_CLK_Select(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
