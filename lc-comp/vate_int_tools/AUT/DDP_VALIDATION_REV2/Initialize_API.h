//==============================================================================
// Initialize_API.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Initialize_API_user_init(test_function& func);

// ***********************************************************

void initialize_Initialize_API(short test_entry,test_function& func,char **function_name)
{
	Initialize_API_user_init(func);
}

// ***********************************************************

void setup_Initialize_API(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
