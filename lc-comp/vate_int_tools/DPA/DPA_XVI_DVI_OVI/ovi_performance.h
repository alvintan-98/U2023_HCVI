//==============================================================================
// ovi_performance.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void ovi_performance_user_init(test_function& func);

// ***********************************************************

void initialize_ovi_performance(short test_entry,test_function& func,char **function_name)
{
	ovi_performance_user_init(func);
}

// ***********************************************************

void setup_ovi_performance(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
