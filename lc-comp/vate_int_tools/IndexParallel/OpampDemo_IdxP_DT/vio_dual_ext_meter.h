//==============================================================================
// vio_dual_ext_meter.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void vio_dual_ext_meter_user_init(test_function& func);

// ***********************************************************

void initialize_vio_dual_ext_meter(short test_entry,test_function& func,char **function_name)
{
	vio_dual_ext_meter_user_init(func);
}

// ***********************************************************

void setup_vio_dual_ext_meter(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
