//==============================================================================
// arm_immediate.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void arm_immediate_user_init(test_function& func);

// ***********************************************************

void initialize_arm_immediate(short test_entry,test_function& func,char **function_name)
{
	arm_immediate_user_init(func);
}

// ***********************************************************

void setup_arm_immediate(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
