//==============================================================================
// Deferred_read.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Deferred_read_user_init(test_function& func);

// ***********************************************************

void initialize_Deferred_read(short test_entry,test_function& func,char **function_name)
{
	Deferred_read_user_init(func);
}

// ***********************************************************

void setup_Deferred_read(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
