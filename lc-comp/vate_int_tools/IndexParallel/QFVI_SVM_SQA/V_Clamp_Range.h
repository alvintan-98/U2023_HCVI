//==============================================================================
// V_Clamp_Range.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void V_Clamp_Range_user_init(test_function& func);

// ***********************************************************

void initialize_V_Clamp_Range(short test_entry,test_function& func,char **function_name)
{
	V_Clamp_Range_user_init(func);
}

// ***********************************************************

void setup_V_Clamp_Range(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
