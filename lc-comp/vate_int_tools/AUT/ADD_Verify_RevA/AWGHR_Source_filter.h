//==============================================================================
// AWGHR_Source_filter.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void AWGHR_Source_filter_user_init(test_function& func);

// ***********************************************************

void initialize_AWGHR_Source_filter(short test_entry,test_function& func,char **function_name)
{
	AWGHR_Source_filter_user_init(func);
}

// ***********************************************************

void setup_AWGHR_Source_filter(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
