//==============================================================================
// Continuity.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Continuity_user_init(test_function& func);

// ***********************************************************

void initialize_Continuity(short test_entry,test_function& func,char **function_name)
{
	Continuity_user_init(func);
}

// ***********************************************************

void setup_Continuity(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
