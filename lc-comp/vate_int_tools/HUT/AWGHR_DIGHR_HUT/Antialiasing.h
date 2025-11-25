//==============================================================================
// Antialiasing.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Antialiasing_user_init(test_function& func);

// ***********************************************************

void initialize_Antialiasing(short test_entry,test_function& func,char **function_name)
{
	Antialiasing_user_init(func);
}

// ***********************************************************

void setup_Antialiasing(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
