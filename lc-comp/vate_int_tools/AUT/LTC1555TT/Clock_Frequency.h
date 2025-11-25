//==============================================================================
// Clock_Frequency.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Clock_Frequency_user_init(test_function& func);

// ***********************************************************

void initialize_Clock_Frequency(short test_entry,test_function& func,char **function_name)
{
	Clock_Frequency_user_init(func);
}

// ***********************************************************

void setup_Clock_Frequency(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
