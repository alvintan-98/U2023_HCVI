//==============================================================================
// is_instrument_ready.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void is_instrument_ready_user_init(test_function& func);

// ***********************************************************

void initialize_is_instrument_ready(short test_entry,test_function& func,char **function_name)
{
	is_instrument_ready_user_init(func);
}

// ***********************************************************

void setup_is_instrument_ready(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
