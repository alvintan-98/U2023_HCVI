//==============================================================================
// VRange_Outside.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void VRange_Outside_user_init(test_function& func);

// ***********************************************************

void initialize_VRange_Outside(short test_entry,test_function& func,char **function_name)
{
	VRange_Outside_user_init(func);
}

// ***********************************************************

void setup_VRange_Outside(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
