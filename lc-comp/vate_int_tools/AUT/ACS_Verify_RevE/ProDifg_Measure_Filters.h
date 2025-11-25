//==============================================================================
// ProDifg_Measure_Filters.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void ProDifg_Measure_Filters_user_init(test_function& func);

// ***********************************************************

void initialize_ProDifg_Measure_Filters(short test_entry,test_function& func,char **function_name)
{
	ProDifg_Measure_Filters_user_init(func);
}

// ***********************************************************

void setup_ProDifg_Measure_Filters(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
