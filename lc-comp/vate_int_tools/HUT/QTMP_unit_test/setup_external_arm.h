//==============================================================================
// setup_external_arm.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void setup_external_arm_user_init(test_function& func);

// ***********************************************************

void initialize_setup_external_arm(short test_entry,test_function& func,char **function_name)
{
	setup_external_arm_user_init(func);
}

// ***********************************************************

void setup_setup_external_arm(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
