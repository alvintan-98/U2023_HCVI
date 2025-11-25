//==============================================================================
// set_power_region.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void set_power_region_user_init(test_function& func);

// ***********************************************************

void initialize_set_power_region(short test_entry,test_function& func,char **function_name)
{
	set_power_region_user_init(func);
}

// ***********************************************************

void setup_set_power_region(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
