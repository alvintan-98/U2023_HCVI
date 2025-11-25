//==============================================================================
// Rise_Fall_60V.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Rise_Fall_60V_user_init(test_function& func);

// ***********************************************************

void initialize_Rise_Fall_60V(short test_entry,test_function& func,char **function_name)
{
	Rise_Fall_60V_user_init(func);
}

// ***********************************************************

void setup_Rise_Fall_60V(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
void RiseFall_60V_meas(char arm_type, int arm_pin, int meas_pin, double start_level, double stop_level, UINT num_samples, double period, TIME_SLOPE_TYPE meas_slope, TIME_SLOPE_TYPE arm_slope, double llimit, double hlimit, int *subtest_number);
