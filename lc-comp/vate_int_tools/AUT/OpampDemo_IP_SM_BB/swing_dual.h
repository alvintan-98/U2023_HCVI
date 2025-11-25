//==============================================================================
// swing_dual.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void swing_dual_user_init(test_function& func);

// ***********************************************************

void initialize_swing_dual(short test_entry,test_function& func,char **function_name)
{
	swing_dual_user_init(func);
}

// ***********************************************************

void setup_swing_dual(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
