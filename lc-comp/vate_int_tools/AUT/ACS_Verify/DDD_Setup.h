//==============================================================================
// DDD_Setup.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void DDD_Setup_user_init(test_function& func);

// ***********************************************************

void initialize_DDD_Setup(short test_entry,test_function& func,char **function_name)
{
	DDD_Setup_user_init(func);
}

// ***********************************************************

void setup_DDD_Setup(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
