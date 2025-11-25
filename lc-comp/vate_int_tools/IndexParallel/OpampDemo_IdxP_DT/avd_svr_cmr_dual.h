//==============================================================================
// avd_svr_cmr_dual.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void avd_svr_cmr_dual_user_init(test_function& func);

// ***********************************************************

void initialize_avd_svr_cmr_dual(short test_entry,test_function& func,char **function_name)
{
	avd_svr_cmr_dual_user_init(func);
}

// ***********************************************************

void setup_avd_svr_cmr_dual(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
