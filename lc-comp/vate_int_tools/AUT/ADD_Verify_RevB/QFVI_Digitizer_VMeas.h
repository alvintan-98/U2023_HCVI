//==============================================================================
// QFVI_Digitizer_VMeas.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void QFVI_Digitizer_VMeas_user_init(test_function& func);

// ***********************************************************

void initialize_QFVI_Digitizer_VMeas(short test_entry,test_function& func,char **function_name)
{
	QFVI_Digitizer_VMeas_user_init(func);
}

// ***********************************************************

void setup_QFVI_Digitizer_VMeas(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
