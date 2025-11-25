//==============================================================================
// Bandwidth.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Bandwidth_user_init(test_function& func);

// ***********************************************************

void initialize_Bandwidth(short test_entry,test_function& func,char **function_name)
{
	Bandwidth_user_init(func);
}

// ***********************************************************

void setup_Bandwidth(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
