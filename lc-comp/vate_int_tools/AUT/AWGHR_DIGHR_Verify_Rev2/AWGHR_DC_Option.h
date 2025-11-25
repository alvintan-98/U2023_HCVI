//==============================================================================
// AWGHR_DC_Option.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void AWGHR_DC_Option_user_init(test_function& func);

// ***********************************************************

void initialize_AWGHR_DC_Option(short test_entry,test_function& func,char **function_name)
{
	AWGHR_DC_Option_user_init(func);
}

// ***********************************************************

void setup_AWGHR_DC_Option(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
