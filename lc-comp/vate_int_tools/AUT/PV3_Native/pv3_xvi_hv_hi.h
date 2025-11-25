//==============================================================================
// pv3_xvi_hv_hi.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void pv3_xvi_hv_hi_user_init(test_function& func);

// ***********************************************************

void initialize_pv3_xvi_hv_hi(short test_entry,test_function& func,char **function_name)
{
	pv3_xvi_hv_hi_user_init(func);
}

// ***********************************************************

void setup_pv3_xvi_hv_hi(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
