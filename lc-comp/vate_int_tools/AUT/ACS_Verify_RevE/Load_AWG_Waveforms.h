//==============================================================================
// Load_AWG_Waveforms.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Load_AWG_Waveforms_user_init(test_function& func);

// ***********************************************************

void initialize_Load_AWG_Waveforms(short test_entry,test_function& func,char **function_name)
{
	Load_AWG_Waveforms_user_init(func);
}

// ***********************************************************

void setup_Load_AWG_Waveforms(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
