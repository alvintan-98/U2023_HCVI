//==============================================================================
// DIGHR_Measure_filters.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void DIGHR_Measure_filters_user_init(test_function& func);

// ***********************************************************

void initialize_DIGHR_Measure_filters(short test_entry,test_function& func,char **function_name)
{
	DIGHR_Measure_filters_user_init(func);
}

// ***********************************************************

void setup_DIGHR_Measure_filters(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
