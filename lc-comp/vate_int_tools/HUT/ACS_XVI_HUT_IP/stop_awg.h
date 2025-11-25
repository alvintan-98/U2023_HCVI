//==============================================================================
// stop_awg.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void stop_awg_user_init(test_function& func);

// ***********************************************************

void initialize_stop_awg(short test_entry,test_function& func,char **function_name)
{
	stop_awg_user_init(func);
}

// ***********************************************************

void setup_stop_awg(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
