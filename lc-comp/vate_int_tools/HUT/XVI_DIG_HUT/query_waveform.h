//==============================================================================
// query_waveform.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void query_waveform_user_init(test_function& func);

// ***********************************************************

void initialize_query_waveform(short test_entry,test_function& func,char **function_name)
{
	query_waveform_user_init(func);
}

// ***********************************************************

void setup_query_waveform(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
