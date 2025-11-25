//==============================================================================
// Waveforms_life.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Waveforms_life_user_init(test_function& func);

// ***********************************************************

void initialize_Waveforms_life(short test_entry,test_function& func,char **function_name)
{
	Waveforms_life_user_init(func);
}

// ***********************************************************

void setup_Waveforms_life(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
