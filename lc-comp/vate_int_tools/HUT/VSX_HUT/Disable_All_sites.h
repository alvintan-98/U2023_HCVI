//==============================================================================
// Disable_All_sites.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Disable_All_sites_user_init(test_function& func);

// ***********************************************************

void initialize_Disable_All_sites(short test_entry,test_function& func,char **function_name)
{
	Disable_All_sites_user_init(func);
}

// ***********************************************************

void setup_Disable_All_sites(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
