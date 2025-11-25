//==============================================================================
// dvi_ext_drv.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void dvi_ext_drv_user_init(test_function& func);

// ***********************************************************

void initialize_dvi_ext_drv(short test_entry,test_function& func,char **function_name)
{
	dvi_ext_drv_user_init(func);
}

// ***********************************************************

void setup_dvi_ext_drv(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
