//==============================================================================
// AWG_WF_Looping.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void AWG_WF_Looping_user_init(test_function& func);

// ***********************************************************

void initialize_AWG_WF_Looping(short test_entry,test_function& func,char **function_name)
{
	AWG_WF_Looping_user_init(func);
}

// ***********************************************************

void setup_AWG_WF_Looping(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
