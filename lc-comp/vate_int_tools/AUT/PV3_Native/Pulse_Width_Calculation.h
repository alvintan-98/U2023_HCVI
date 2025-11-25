//==============================================================================
// Pulse_Width_Calculation.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Pulse_Width_Calculation_user_init(test_function& func);

// ***********************************************************

void initialize_Pulse_Width_Calculation(short test_entry,test_function& func,char **function_name)
{
	Pulse_Width_Calculation_user_init(func);
}

// ***********************************************************

void setup_Pulse_Width_Calculation(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
