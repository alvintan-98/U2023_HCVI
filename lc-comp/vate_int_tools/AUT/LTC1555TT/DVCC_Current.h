//==============================================================================
// DVCC_Current.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void DVCC_Current_user_init(test_function& func);

// ***********************************************************

void initialize_DVCC_Current(short test_entry,test_function& func,char **function_name)
{
	DVCC_Current_user_init(func);
}

// ***********************************************************

void setup_DVCC_Current(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
