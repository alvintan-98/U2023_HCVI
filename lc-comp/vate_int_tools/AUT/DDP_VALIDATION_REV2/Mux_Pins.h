//==============================================================================
// Mux_Pins.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Mux_Pins_user_init(test_function& func);

// ***********************************************************

void initialize_Mux_Pins(short test_entry,test_function& func,char **function_name)
{
	Mux_Pins_user_init(func);
}

// ***********************************************************

void setup_Mux_Pins(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
