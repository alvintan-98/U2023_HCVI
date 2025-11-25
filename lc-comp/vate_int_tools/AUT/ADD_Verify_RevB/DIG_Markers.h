//==============================================================================
// DIG_Markers.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void DIG_Markers_user_init(test_function& func);

// ***********************************************************

void initialize_DIG_Markers(short test_entry,test_function& func,char **function_name)
{
	DIG_Markers_user_init(func);
}

// ***********************************************************

void setup_DIG_Markers(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
