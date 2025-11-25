//==============================================================================
// LL_enable_disable_pattern_loop.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void LL_enable_disable_pattern_loop_user_init(test_function& func);

// ***********************************************************

void initialize_LL_enable_disable_pattern_loop(short test_entry,test_function& func,char **function_name)
{
	LL_enable_disable_pattern_loop_user_init(func);
}

// ***********************************************************

void setup_LL_enable_disable_pattern_loop(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
