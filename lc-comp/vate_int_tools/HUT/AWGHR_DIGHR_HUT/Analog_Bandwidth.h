//==============================================================================
// Analog_Bandwidth.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Analog_Bandwidth_user_init(test_function& func);

// ***********************************************************

void initialize_Analog_Bandwidth(short test_entry,test_function& func,char **function_name)
{
	Analog_Bandwidth_user_init(func);
}

// ***********************************************************

void setup_Analog_Bandwidth(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
