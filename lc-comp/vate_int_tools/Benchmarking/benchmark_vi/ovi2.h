//==============================================================================
// ovi2.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void ovi2_user_init(test_function& func);

// ***********************************************************

void initialize_ovi2(short test_entry,test_function& func,char **function_name)
{
	ovi2_user_init(func);
}

// ***********************************************************

void setup_ovi2(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
