//==============================================================================
// Timer_Test.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Timer_Test_user_init(test_function& func);

// ***********************************************************

void initialize_Timer_Test(short test_entry,test_function& func,char **function_name)
{
	Timer_Test_user_init(func);
}

// ***********************************************************

void setup_Timer_Test(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
