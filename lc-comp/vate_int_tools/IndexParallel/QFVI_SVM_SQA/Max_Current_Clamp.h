//==============================================================================
// Max_Current_Clamp.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Max_Current_Clamp_user_init(test_function& func);

// ***********************************************************

void initialize_Max_Current_Clamp(short test_entry,test_function& func,char **function_name)
{
	Max_Current_Clamp_user_init(func);
}

// ***********************************************************

void setup_Max_Current_Clamp(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
