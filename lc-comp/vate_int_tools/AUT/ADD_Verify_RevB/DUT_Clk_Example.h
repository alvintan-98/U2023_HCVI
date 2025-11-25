//==============================================================================
// DUT_Clk_Example.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void DUT_Clk_Example_user_init(test_function& func);

// ***********************************************************

void initialize_DUT_Clk_Example(short test_entry,test_function& func,char **function_name)
{
	DUT_Clk_Example_user_init(func);
}

// ***********************************************************

void setup_DUT_Clk_Example(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
