//==============================================================================
// QFVI_Ripple.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void QFVI_Ripple_user_init(test_function& func);

// ***********************************************************

void initialize_QFVI_Ripple(short test_entry,test_function& func,char **function_name)
{
	QFVI_Ripple_user_init(func);
}

// ***********************************************************

void setup_QFVI_Ripple(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
