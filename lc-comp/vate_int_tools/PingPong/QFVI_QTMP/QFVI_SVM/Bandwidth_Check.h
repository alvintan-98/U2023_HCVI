//==============================================================================
// Bandwidth_Check.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Bandwidth_Check_user_init(test_function& func);

// ***********************************************************

void initialize_Bandwidth_Check(short test_entry,test_function& func,char **function_name)
{
	Bandwidth_Check_user_init(func);
}

// ***********************************************************

void setup_Bandwidth_Check(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
