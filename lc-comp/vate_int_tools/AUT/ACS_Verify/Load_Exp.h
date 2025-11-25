//==============================================================================
// Load_Exp.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Load_Exp_user_init(test_function& func);

// ***********************************************************

void initialize_Load_Exp(short test_entry,test_function& func,char **function_name)
{
	Load_Exp_user_init(func);
}

// ***********************************************************

void setup_Load_Exp(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
