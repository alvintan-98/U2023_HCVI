//==============================================================================
// ACS_Ext_Clk.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void ACS_Ext_Clk_user_init(test_function& func);

// ***********************************************************

void initialize_ACS_Ext_Clk(short test_entry,test_function& func,char **function_name)
{
	ACS_Ext_Clk_user_init(func);
}

// ***********************************************************

void setup_ACS_Ext_Clk(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
