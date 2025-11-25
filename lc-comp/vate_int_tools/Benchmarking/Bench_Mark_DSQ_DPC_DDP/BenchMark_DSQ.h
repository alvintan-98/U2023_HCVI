//==============================================================================
// BenchMark_DSQ.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void BenchMark_DSQ_user_init(test_function& func);

// ***********************************************************

void initialize_BenchMark_DSQ(short test_entry,test_function& func,char **function_name)
{
	BenchMark_DSQ_user_init(func);
}

// ***********************************************************

void setup_BenchMark_DSQ(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
