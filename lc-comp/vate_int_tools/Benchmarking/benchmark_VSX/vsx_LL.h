//==============================================================================
// vsx_LL.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void vsx_LL_user_init(test_function& func);

// ***********************************************************

void initialize_vsx_LL(short test_entry,test_function& func,char **function_name)
{
	vsx_LL_user_init(func);
}

// ***********************************************************

void setup_vsx_LL(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
