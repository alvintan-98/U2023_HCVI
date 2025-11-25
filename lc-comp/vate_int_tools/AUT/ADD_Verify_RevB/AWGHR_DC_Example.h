//==============================================================================
// AWGHR_DC_Example.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void AWGHR_DC_Example_user_init(test_function& func);

// ***********************************************************

void initialize_AWGHR_DC_Example(short test_entry,test_function& func,char **function_name)
{
	AWGHR_DC_Example_user_init(func);
}

// ***********************************************************

void setup_AWGHR_DC_Example(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
