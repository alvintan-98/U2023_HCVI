//==============================================================================
// RMS_meter_Frequency_Response.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void RMS_meter_Frequency_Response_user_init(test_function& func);

// ***********************************************************

void initialize_RMS_meter_Frequency_Response(short test_entry,test_function& func,char **function_name)
{
	RMS_meter_Frequency_Response_user_init(func);
}

// ***********************************************************

void setup_RMS_meter_Frequency_Response(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
