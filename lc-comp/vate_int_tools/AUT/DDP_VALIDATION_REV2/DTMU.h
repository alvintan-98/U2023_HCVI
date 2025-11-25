//==============================================================================
// DTMU.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void DTMU_user_init(test_function& func);

// ***********************************************************

void initialize_DTMU(short test_entry,test_function& func,char **function_name)
{
	DTMU_user_init(func);
}

// ***********************************************************

void setup_DTMU(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
