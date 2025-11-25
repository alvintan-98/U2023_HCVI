//==============================================================================
// gbw_dual_acs.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void gbw_dual_acs_user_init(test_function& func);

// ***********************************************************

void initialize_gbw_dual_acs(short test_entry,test_function& func,char **function_name)
{
	gbw_dual_acs_user_init(func);
}

// ***********************************************************

void setup_gbw_dual_acs(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
