//==============================================================================
// Sinewave_Demo.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Sinewave_Demo_user_init(test_function& func);

// ***********************************************************

void initialize_Sinewave_Demo(short test_entry,test_function& func,char **function_name)
{
	Sinewave_Demo_user_init(func);
}

// ***********************************************************

void setup_Sinewave_Demo(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
