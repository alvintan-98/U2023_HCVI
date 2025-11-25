//==============================================================================
// Regulation.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Regulation_user_init(test_function& func);

// ***********************************************************

void initialize_Regulation(short test_entry,test_function& func,char **function_name)
{
	Regulation_user_init(func);
}

// ***********************************************************

void setup_Regulation(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
