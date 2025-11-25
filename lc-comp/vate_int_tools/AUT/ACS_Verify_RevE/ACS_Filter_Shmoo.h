//==============================================================================
// ACS_Filter_Shmoo.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void ACS_Filter_Shmoo_user_init(test_function& func);

// ***********************************************************

void initialize_ACS_Filter_Shmoo(short test_entry,test_function& func,char **function_name)
{
	ACS_Filter_Shmoo_user_init(func);
}

// ***********************************************************

void setup_ACS_Filter_Shmoo(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
