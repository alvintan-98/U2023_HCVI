//==============================================================================
// V_Supp_Mode.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void V_Supp_Mode_user_init(test_function& func);

// ***********************************************************

void initialize_V_Supp_Mode(short test_entry,test_function& func,char **function_name)
{
	V_Supp_Mode_user_init(func);
}

// ***********************************************************

void setup_V_Supp_Mode(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
