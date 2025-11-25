//==============================================================================
// tmu.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void tmu_user_init(test_function& func);

// ***********************************************************

void initialize_tmu(short test_entry,test_function& func,char **function_name)
{
	tmu_user_init(func);
}

// ***********************************************************

void setup_tmu(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
