//==============================================================================
// Example_Serial_Ganged.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Example_Serial_Ganged_user_init(test_function& func);

// ***********************************************************

void initialize_Example_Serial_Ganged(short test_entry,test_function& func,char **function_name)
{
	Example_Serial_Ganged_user_init(func);
}

// ***********************************************************

void setup_Example_Serial_Ganged(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
