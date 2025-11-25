//==============================================================================
// vio_dual.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void vio_dual_user_init(test_function& func);

// ***********************************************************

void initialize_vio_dual(short test_entry,test_function& func,char **function_name)
{
	vio_dual_user_init(func);
}

// ***********************************************************

void setup_vio_dual(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
