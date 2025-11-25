//==============================================================================
// BenchMark_DPC.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void BenchMark_DPC_user_init(test_function& func);

// ***********************************************************

void initialize_BenchMark_DPC(short test_entry,test_function& func,char **function_name)
{
	BenchMark_DPC_user_init(func);
}

// ***********************************************************

void setup_BenchMark_DPC(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
