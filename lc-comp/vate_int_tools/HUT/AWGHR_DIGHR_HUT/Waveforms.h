//==============================================================================
// Waveforms.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Waveforms_user_init(test_function& func);

// ***********************************************************

void initialize_Waveforms(short test_entry,test_function& func,char **function_name)
{
	Waveforms_user_init(func);
}

// ***********************************************************

void setup_Waveforms(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
