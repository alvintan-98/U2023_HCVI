//==============================================================================
// release_all_waveforms.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void release_all_waveforms_user_init(test_function& func);

// ***********************************************************

void initialize_release_all_waveforms(short test_entry,test_function& func,char **function_name)
{
	release_all_waveforms_user_init(func);
}

// ***********************************************************

void setup_release_all_waveforms(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
