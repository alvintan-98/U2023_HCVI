//==============================================================================
// Loop_Wait.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Loop_Wait_user_init(test_function& func);

// ***********************************************************

void initialize_Loop_Wait(short test_entry,test_function& func,char **function_name)
{
	Loop_Wait_user_init(func);
}

// ***********************************************************

void setup_Loop_Wait(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
