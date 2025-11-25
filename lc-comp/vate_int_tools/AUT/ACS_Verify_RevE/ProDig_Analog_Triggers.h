//==============================================================================
// ProDig_Analog_Triggers.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void ProDig_Analog_Triggers_user_init(test_function& func);

// ***********************************************************

void initialize_ProDig_Analog_Triggers(short test_entry,test_function& func,char **function_name)
{
	ProDig_Analog_Triggers_user_init(func);
}

// ***********************************************************

void setup_ProDig_Analog_Triggers(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
