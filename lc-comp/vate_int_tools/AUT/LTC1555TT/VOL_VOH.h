//==============================================================================
// VOL_VOH.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void VOL_VOH_user_init(test_function& func);

// ***********************************************************

void initialize_VOL_VOH(short test_entry,test_function& func,char **function_name)
{
	VOL_VOH_user_init(func);
}

// ***********************************************************

void setup_VOL_VOH(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
