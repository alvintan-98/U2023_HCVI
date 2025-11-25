//==============================================================================
// Waveforms_both.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Waveforms_both_user_init(test_function& func);

// ***********************************************************

void initialize_Waveforms_both(short test_entry,test_function& func,char **function_name)
{
	Waveforms_both_user_init(func);
}

// ***********************************************************

void setup_Waveforms_both(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
