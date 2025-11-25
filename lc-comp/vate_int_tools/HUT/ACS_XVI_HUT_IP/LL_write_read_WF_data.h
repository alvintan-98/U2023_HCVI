//==============================================================================
// LL_write_read_WF_data.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void LL_write_read_WF_data_user_init(test_function& func);

// ***********************************************************

void initialize_LL_write_read_WF_data(short test_entry,test_function& func,char **function_name)
{
	LL_write_read_WF_data_user_init(func);
}

// ***********************************************************

void setup_LL_write_read_WF_data(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
