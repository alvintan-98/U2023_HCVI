//==============================================================================
// Diff_TwoChannels.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Diff_TwoChannels_user_init(test_function& func);

// ***********************************************************

void initialize_Diff_TwoChannels(short test_entry,test_function& func,char **function_name)
{
	Diff_TwoChannels_user_init(func);
}

// ***********************************************************

void setup_Diff_TwoChannels(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
