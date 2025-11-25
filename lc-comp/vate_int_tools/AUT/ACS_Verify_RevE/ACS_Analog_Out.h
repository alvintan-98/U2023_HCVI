//==============================================================================
// ACS_Analog_Out.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void ACS_Analog_Out_user_init(test_function& func);

// ***********************************************************

void initialize_ACS_Analog_Out(short test_entry,test_function& func,char **function_name)
{
	ACS_Analog_Out_user_init(func);
}

// ***********************************************************

void setup_ACS_Analog_Out(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
