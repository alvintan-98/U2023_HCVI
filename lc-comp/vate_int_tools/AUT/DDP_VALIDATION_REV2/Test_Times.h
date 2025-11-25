//==============================================================================
// Test_Times.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Test_Times_user_init(test_function& func);

// ***********************************************************

void initialize_Test_Times(short test_entry,test_function& func,char **function_name)
{
	Test_Times_user_init(func);
}

// ***********************************************************

void setup_Test_Times(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
