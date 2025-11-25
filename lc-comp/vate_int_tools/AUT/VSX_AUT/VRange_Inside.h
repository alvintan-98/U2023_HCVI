//==============================================================================
// VRange_Inside.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void VRange_Inside_user_init(test_function& func);

// ***********************************************************

void initialize_VRange_Inside(short test_entry,test_function& func,char **function_name)
{
	VRange_Inside_user_init(func);
}

// ***********************************************************

void setup_VRange_Inside(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
