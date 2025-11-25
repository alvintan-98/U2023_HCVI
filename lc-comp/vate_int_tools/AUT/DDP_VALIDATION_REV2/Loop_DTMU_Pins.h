//==============================================================================
// Loop_DTMU_Pins.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Loop_DTMU_Pins_user_init(test_function& func);

// ***********************************************************

void initialize_Loop_DTMU_Pins(short test_entry,test_function& func,char **function_name)
{
	Loop_DTMU_Pins_user_init(func);
}

// ***********************************************************

void setup_Loop_DTMU_Pins(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
