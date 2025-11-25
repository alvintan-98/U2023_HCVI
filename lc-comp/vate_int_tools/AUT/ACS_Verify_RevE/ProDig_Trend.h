//==============================================================================
// ProDig_Trend.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void ProDig_Trend_user_init(test_function& func);

// ***********************************************************

void initialize_ProDig_Trend(short test_entry,test_function& func,char **function_name)
{
	ProDig_Trend_user_init(func);
}

// ***********************************************************

void setup_ProDig_Trend(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
