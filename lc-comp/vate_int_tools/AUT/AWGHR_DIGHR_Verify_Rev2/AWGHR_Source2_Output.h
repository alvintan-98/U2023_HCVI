//==============================================================================
// AWGHR_Source2_Output.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void AWGHR_Source2_Output_user_init(test_function& func);

// ***********************************************************

void initialize_AWGHR_Source2_Output(short test_entry,test_function& func,char **function_name)
{
	AWGHR_Source2_Output_user_init(func);
}

// ***********************************************************

void setup_AWGHR_Source2_Output(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
