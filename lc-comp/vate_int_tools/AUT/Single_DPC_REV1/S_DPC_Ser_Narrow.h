//==============================================================================
// S_DPC_Ser_Narrow.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void S_DPC_Ser_Narrow_user_init(test_function& func);

// ***********************************************************

void initialize_S_DPC_Ser_Narrow(short test_entry,test_function& func,char **function_name)
{
	S_DPC_Ser_Narrow_user_init(func);
}

// ***********************************************************

void setup_S_DPC_Ser_Narrow(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
