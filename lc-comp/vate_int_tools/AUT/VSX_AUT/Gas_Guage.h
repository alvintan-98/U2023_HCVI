//==============================================================================
// Gas_Guage.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Gas_Guage_user_init(test_function& func);

// ***********************************************************

void initialize_Gas_Guage(short test_entry,test_function& func,char **function_name)
{
	Gas_Guage_user_init(func);
}

// ***********************************************************

void setup_Gas_Guage(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
