//==============================================================================
// Pulse_Width_100V.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Pulse_Width_100V_user_init(test_function& func);

// ***********************************************************

void initialize_Pulse_Width_100V(short test_entry,test_function& func,char **function_name)
{
	Pulse_Width_100V_user_init(func);
}

// ***********************************************************

void setup_Pulse_Width_100V(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
void PulseWidth_100V_meas(char arm_type, int arm_pin, int meas_pin, double start_level, double stop_level, UINT num_samples, double period, TIME_SLOPE_TYPE start_slope, TIME_SLOPE_TYPE stop_slope, TIME_SLOPE_TYPE arm_slope, double llimit, double hlimit, int *subtest_number);
