//==============================================================================
// DSQ_Init.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void DSQ_Init_user_init(test_function& func);

// ***********************************************************

void initialize_DSQ_Init(short test_entry,test_function& func,char **function_name)
{
	DSQ_Init_user_init(func);
}

// ***********************************************************

void setup_DSQ_Init(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
