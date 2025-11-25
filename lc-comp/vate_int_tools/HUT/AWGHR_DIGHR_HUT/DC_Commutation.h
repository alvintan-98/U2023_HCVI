//==============================================================================
// DC_Commutation.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void DC_Commutation_user_init(test_function& func);

// ***********************************************************

void initialize_DC_Commutation(short test_entry,test_function& func,char **function_name)
{
	DC_Commutation_user_init(func);
}

// ***********************************************************

void setup_DC_Commutation(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
