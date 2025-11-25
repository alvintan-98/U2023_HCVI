//==============================================================================
// Relay_Control.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Relay_Control_user_init(test_function& func);

// ***********************************************************

void initialize_Relay_Control(short test_entry,test_function& func,char **function_name)
{
	Relay_Control_user_init(func);
}

// ***********************************************************

void setup_Relay_Control(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
