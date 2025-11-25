//==============================================================================
// Ramp_Demo.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Ramp_Demo_user_init(test_function& func);

// ***********************************************************

void initialize_Ramp_Demo(short test_entry,test_function& func,char **function_name)
{
	Ramp_Demo_user_init(func);
}

// ***********************************************************

void setup_Ramp_Demo(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
