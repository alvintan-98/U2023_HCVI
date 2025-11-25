//==============================================================================
// load_waveform.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void load_waveform_user_init(test_function& func);

// ***********************************************************

void initialize_load_waveform(short test_entry,test_function& func,char **function_name)
{
	load_waveform_user_init(func);
}

// ***********************************************************

void setup_load_waveform(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
