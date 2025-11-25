//==============================================================================
// arm_config_arm_source.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void arm_config_arm_source_user_init(test_function& func);

// ***********************************************************

void initialize_arm_config_arm_source(short test_entry,test_function& func,char **function_name)
{
	arm_config_arm_source_user_init(func);
}

// ***********************************************************

void setup_arm_config_arm_source(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
