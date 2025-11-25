//==============================================================================
// AWG_NR.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void AWG_NR_user_init(test_function& func);

// ***********************************************************

void initialize_AWG_NR(short test_entry,test_function& func,char **function_name)
{
	AWG_NR_user_init(func);
}

// ***********************************************************

void setup_AWG_NR(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
