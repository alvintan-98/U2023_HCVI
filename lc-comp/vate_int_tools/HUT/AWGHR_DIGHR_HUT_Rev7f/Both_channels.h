//==============================================================================
// Both_channels.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Both_channels_user_init(test_function& func);

// ***********************************************************

void initialize_Both_channels(short test_entry,test_function& func,char **function_name)
{
	Both_channels_user_init(func);
}

// ***********************************************************

void setup_Both_channels(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
