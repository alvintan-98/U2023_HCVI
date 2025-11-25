//==============================================================================
// Run_Func_Patt.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Run_Func_Patt_user_init(test_function& func);

// ***********************************************************

void initialize_Run_Func_Patt(short test_entry,test_function& func,char **function_name)
{
	Run_Func_Patt_user_init(func);
}

// ***********************************************************

void setup_Run_Func_Patt(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
