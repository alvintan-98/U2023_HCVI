//==============================================================================
// Frequency.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Frequency_user_init(test_function& func);

// ***********************************************************

void initialize_Frequency(short test_entry,test_function& func,char **function_name)
{
	Frequency_user_init(func);
}

// ***********************************************************

void setup_Frequency(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
