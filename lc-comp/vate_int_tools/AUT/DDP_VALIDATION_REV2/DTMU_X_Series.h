//==============================================================================
// DTMU_X_Series.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void DTMU_X_Series_user_init(test_function& func);

// ***********************************************************

void initialize_DTMU_X_Series(short test_entry,test_function& func,char **function_name)
{
	DTMU_X_Series_user_init(func);
}

// ***********************************************************

void setup_DTMU_X_Series(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
