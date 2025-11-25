//==============================================================================
// VRange_Power_Meas.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void VRange_Power_Meas_user_init(test_function& func);

// ***********************************************************

void initialize_VRange_Power_Meas(short test_entry,test_function& func,char **function_name)
{
	VRange_Power_Meas_user_init(func);
}

// ***********************************************************

void setup_VRange_Power_Meas(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
