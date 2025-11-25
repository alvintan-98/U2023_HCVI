//==============================================================================
// Waveforms_second.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Waveforms_second_user_init(test_function& func);

// ***********************************************************

void initialize_Waveforms_second(short test_entry,test_function& func,char **function_name)
{
	Waveforms_second_user_init(func);
}

// ***********************************************************

void setup_Waveforms_second(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
