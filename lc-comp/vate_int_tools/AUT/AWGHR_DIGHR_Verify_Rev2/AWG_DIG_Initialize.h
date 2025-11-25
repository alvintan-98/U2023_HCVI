//==============================================================================
// AWG_DIG_Initialize.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void AWG_DIG_Initialize_user_init(test_function& func);

// ***********************************************************

void initialize_AWG_DIG_Initialize(short test_entry,test_function& func,char **function_name)
{
	AWG_DIG_Initialize_user_init(func);
}

// ***********************************************************

void setup_AWG_DIG_Initialize(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
