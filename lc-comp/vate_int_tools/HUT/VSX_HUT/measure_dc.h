//==============================================================================
// measure_dc.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void measure_dc_user_init(test_function& func);

// ***********************************************************

void initialize_measure_dc(short test_entry,test_function& func,char **function_name)
{
	measure_dc_user_init(func);
}

// ***********************************************************

void setup_measure_dc(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
