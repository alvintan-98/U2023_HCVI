//==============================================================================
// Single_DPC_Para.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Single_DPC_Para_user_init(test_function& func);

// ***********************************************************

void initialize_Single_DPC_Para(short test_entry,test_function& func,char **function_name)
{
	Single_DPC_Para_user_init(func);
}

// ***********************************************************

void setup_Single_DPC_Para(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
