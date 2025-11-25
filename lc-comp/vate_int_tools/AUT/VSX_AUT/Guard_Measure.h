//==============================================================================
// Guard_Measure.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Guard_Measure_user_init(test_function& func);

// ***********************************************************

void initialize_Guard_Measure(short test_entry,test_function& func,char **function_name)
{
	Guard_Measure_user_init(func);
}

// ***********************************************************

void setup_Guard_Measure(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
