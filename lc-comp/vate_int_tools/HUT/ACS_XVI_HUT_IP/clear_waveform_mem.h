//==============================================================================
// clear_waveform_mem.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void clear_waveform_mem_user_init(test_function& func);

// ***********************************************************

void initialize_clear_waveform_mem(short test_entry,test_function& func,char **function_name)
{
	clear_waveform_mem_user_init(func);
}

// ***********************************************************

void setup_clear_waveform_mem(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
