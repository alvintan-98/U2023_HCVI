//==============================================================================
// AWG_BP_DIG_Notch_DUT.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void AWG_BP_DIG_Notch_DUT_user_init(test_function& func);

// ***********************************************************

void initialize_AWG_BP_DIG_Notch_DUT(short test_entry,test_function& func,char **function_name)
{
	AWG_BP_DIG_Notch_DUT_user_init(func);
}

// ***********************************************************

void setup_AWG_BP_DIG_Notch_DUT(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
