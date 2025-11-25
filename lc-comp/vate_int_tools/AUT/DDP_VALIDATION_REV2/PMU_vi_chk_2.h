//==============================================================================
// PMU_vi_chk_2.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void PMU_vi_chk_2_user_init(test_function& func);

// ***********************************************************

void initialize_PMU_vi_chk_2(short test_entry,test_function& func,char **function_name)
{
	PMU_vi_chk_2_user_init(func);
}

// ***********************************************************

void setup_PMU_vi_chk_2(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
