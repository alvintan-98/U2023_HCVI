//==============================================================================
// Rise_Fall_Shmoo.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Rise_Fall_Shmoo_user_init(test_function& func);

// ***********************************************************

void initialize_Rise_Fall_Shmoo(short test_entry,test_function& func,char **function_name)
{
	Rise_Fall_Shmoo_user_init(func);
}

// ***********************************************************

void setup_Rise_Fall_Shmoo(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
void RiseFall_meas_shmoo(char arm_type, int arm_pin, int meas_pin, const char *patt_path, char *label_name, UINT32 num_samples, TIME_SLOPE_TYPE meas_slope, TIME_SLOPE_TYPE arm_slope, double llimit, double hlimit, int *subtest_number);