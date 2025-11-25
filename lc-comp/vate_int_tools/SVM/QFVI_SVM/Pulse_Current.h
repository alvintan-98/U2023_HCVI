//==============================================================================
// Pulse_Current.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Pulse_Current_user_init(test_function& func);

// ***********************************************************

void initialize_Pulse_Current(short test_entry,test_function& func,char **function_name)
{
	Pulse_Current_user_init(func);
}

// ***********************************************************

void setup_Pulse_Current(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
