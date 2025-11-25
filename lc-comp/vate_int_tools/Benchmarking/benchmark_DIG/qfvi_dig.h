//==============================================================================
// qfvi_dig.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void qfvi_dig_user_init(test_function& func);

// ***********************************************************

void initialize_qfvi_dig(short test_entry,test_function& func,char **function_name)
{
	qfvi_dig_user_init(func);
}

// ***********************************************************

void setup_qfvi_dig(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
