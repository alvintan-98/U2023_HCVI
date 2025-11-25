//==============================================================================
// Alt_Meas.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Alt_Meas_user_init(test_function& func);

// ***********************************************************

void initialize_Alt_Meas(short test_entry,test_function& func,char **function_name)
{
	Alt_Meas_user_init(func);
}

// ***********************************************************

void setup_Alt_Meas(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
