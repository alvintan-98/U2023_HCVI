//==============================================================================
// define_waveform.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void define_waveform_user_init(test_function& func);

// ***********************************************************

void initialize_define_waveform(short test_entry,test_function& func,char **function_name)
{
	define_waveform_user_init(func);
}

// ***********************************************************

void setup_define_waveform(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
