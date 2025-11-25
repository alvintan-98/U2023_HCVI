//==============================================================================
// Sinewave_Gain_Shmoo.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Sinewave_Gain_Shmoo_user_init(test_function& func);

// ***********************************************************

void initialize_Sinewave_Gain_Shmoo(short test_entry,test_function& func,char **function_name)
{
	Sinewave_Gain_Shmoo_user_init(func);
}

// ***********************************************************

void setup_Sinewave_Gain_Shmoo(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
