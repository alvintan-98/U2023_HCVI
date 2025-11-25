//==============================================================================
// Force_Current_Range.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Force_Current_Range_user_init(test_function& func);

// ***********************************************************

void initialize_Force_Current_Range(short test_entry,test_function& func,char **function_name)
{
	Force_Current_Range_user_init(func);
}

// ***********************************************************

void setup_Force_Current_Range(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
