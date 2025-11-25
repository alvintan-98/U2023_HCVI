//==============================================================================
// HRAM_Check.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void HRAM_Check_user_init(test_function& func);

// ***********************************************************

void initialize_HRAM_Check(short test_entry,test_function& func,char **function_name)
{
	HRAM_Check_user_init(func);
}

// ***********************************************************

void setup_HRAM_Check(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
