//==============================================================================
// ProDig_HF_Analog_IN.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void ProDig_HF_Analog_IN_user_init(test_function& func);

// ***********************************************************

void initialize_ProDig_HF_Analog_IN(short test_entry,test_function& func,char **function_name)
{
	ProDig_HF_Analog_IN_user_init(func);
}

// ***********************************************************

void setup_ProDig_HF_Analog_IN(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
