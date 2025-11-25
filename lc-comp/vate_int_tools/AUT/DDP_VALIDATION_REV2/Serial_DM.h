//==============================================================================
// Serial_DM.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Serial_DM_user_init(test_function& func);

// ***********************************************************

void initialize_Serial_DM(short test_entry,test_function& func,char **function_name)
{
	Serial_DM_user_init(func);
}

// ***********************************************************

void setup_Serial_DM(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
