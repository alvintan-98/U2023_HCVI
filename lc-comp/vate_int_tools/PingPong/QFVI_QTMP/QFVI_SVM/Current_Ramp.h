//==============================================================================
// Current_Ramp.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Current_Ramp_user_init(test_function& func);

// ***********************************************************

void initialize_Current_Ramp(short test_entry,test_function& func,char **function_name)
{
	Current_Ramp_user_init(func);
}

// ***********************************************************

void setup_Current_Ramp(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
