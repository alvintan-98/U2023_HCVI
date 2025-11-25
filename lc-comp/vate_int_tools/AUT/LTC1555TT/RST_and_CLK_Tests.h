//==============================================================================
// RST_and_CLK_Tests.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void RST_and_CLK_Tests_user_init(test_function& func);

// ***********************************************************

void initialize_RST_and_CLK_Tests(short test_entry,test_function& func,char **function_name)
{
	RST_and_CLK_Tests_user_init(func);
}

// ***********************************************************

void setup_RST_and_CLK_Tests(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
