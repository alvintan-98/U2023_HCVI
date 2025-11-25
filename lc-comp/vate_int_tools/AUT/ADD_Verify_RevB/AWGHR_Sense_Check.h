//==============================================================================
// AWGHR_Sense_Check.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void AWGHR_Sense_Check_user_init(test_function& func);

// ***********************************************************

void initialize_AWGHR_Sense_Check(short test_entry,test_function& func,char **function_name)
{
	AWGHR_Sense_Check_user_init(func);
}

// ***********************************************************

void setup_AWGHR_Sense_Check(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
