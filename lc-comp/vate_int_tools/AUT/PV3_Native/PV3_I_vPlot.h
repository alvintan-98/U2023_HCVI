//==============================================================================
// PV3_I_vPlot.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void PV3_I_vPlot_user_init(test_function& func);

// ***********************************************************

void initialize_PV3_I_vPlot(short test_entry,test_function& func,char **function_name)
{
	PV3_I_vPlot_user_init(func);
}

// ***********************************************************

void setup_PV3_I_vPlot(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
