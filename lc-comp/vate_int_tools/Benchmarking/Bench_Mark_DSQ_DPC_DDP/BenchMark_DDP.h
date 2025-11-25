//==============================================================================
// BenchMark_DDP.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void BenchMark_DDP_user_init(test_function& func);

// ***********************************************************

void initialize_BenchMark_DDP(short test_entry,test_function& func,char **function_name)
{
	BenchMark_DDP_user_init(func);
}

// ***********************************************************

void setup_BenchMark_DDP(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
