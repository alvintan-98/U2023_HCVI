//==============================================================================
// S_DPC_Ser_Wide.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void S_DPC_Ser_Wide_user_init(test_function& func);

// ***********************************************************

void initialize_S_DPC_Ser_Wide(short test_entry,test_function& func,char **function_name)
{
	S_DPC_Ser_Wide_user_init(func);
}

// ***********************************************************

void setup_S_DPC_Ser_Wide(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
