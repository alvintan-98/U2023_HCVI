//==============================================================================
// vsx_dig.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void vsx_dig_user_init(test_function& func);

// ***********************************************************

void initialize_vsx_dig(short test_entry,test_function& func,char **function_name)
{
	vsx_dig_user_init(func);
}

// ***********************************************************

void setup_vsx_dig(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
