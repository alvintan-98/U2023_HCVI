//==============================================================================
// Duty_Cycle_2_5V.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Duty_Cycle_2_5V_user_init(test_function& func);

// ***********************************************************

void initialize_Duty_Cycle_2_5V(short test_entry,test_function& func,char **function_name)
{
	Duty_Cycle_2_5V_user_init(func);
}

// ***********************************************************

void setup_Duty_Cycle_2_5V(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
void DutyCycle_meas(char arm_type, int arm_pin, int meas_pin, const char *patt_path, char *label_name, UINT32 num_avg, msDouble& ms_frequency, TIME_SLOPE_TYPE meas_slope, TIME_SLOPE_TYPE arm_slope, double llimit, double hlimit, int *subtest_number);
