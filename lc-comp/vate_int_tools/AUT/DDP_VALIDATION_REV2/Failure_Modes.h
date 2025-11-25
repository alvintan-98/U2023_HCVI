//==============================================================================
// Failure_Modes.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Failure_Modes_user_init(test_function& func);

// ***********************************************************

void initialize_Failure_Modes(short test_entry,test_function& func,char **function_name)
{
	Failure_Modes_user_init(func);
}

// ***********************************************************

void setup_Failure_Modes(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
