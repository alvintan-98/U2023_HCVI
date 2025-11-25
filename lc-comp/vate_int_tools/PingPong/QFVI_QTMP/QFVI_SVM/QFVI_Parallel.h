//==============================================================================
// QFVI_Parallel.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void QFVI_Parallel_user_init(test_function& func);

// ***********************************************************

void initialize_QFVI_Parallel(short test_entry,test_function& func,char **function_name)
{
	QFVI_Parallel_user_init(func);
}

// ***********************************************************

void setup_QFVI_Parallel(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
