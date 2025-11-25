//==============================================================================
// Experimental_AWG_DIG.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Experimental_AWG_DIG_user_init(test_function& func);

// ***********************************************************

void initialize_Experimental_AWG_DIG(short test_entry,test_function& func,char **function_name)
{
	Experimental_AWG_DIG_user_init(func);
}

// ***********************************************************

void setup_Experimental_AWG_DIG(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
