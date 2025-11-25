//==============================================================================
// ACS_LoopControl.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void ACS_LoopControl_user_init(test_function& func);

// ***********************************************************

void initialize_ACS_LoopControl(short test_entry,test_function& func,char **function_name)
{
	ACS_LoopControl_user_init(func);
}

// ***********************************************************

void setup_ACS_LoopControl(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
