//==============================================================================
// Keep_Alive.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Keep_Alive_user_init(test_function& func);

// ***********************************************************

void initialize_Keep_Alive(short test_entry,test_function& func,char **function_name)
{
	Keep_Alive_user_init(func);
}

// ***********************************************************

void setup_Keep_Alive(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
