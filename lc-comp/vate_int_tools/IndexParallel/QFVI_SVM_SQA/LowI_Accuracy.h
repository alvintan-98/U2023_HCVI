//==============================================================================
// LowI_Accuracy.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void LowI_Accuracy_user_init(test_function& func);

// ***********************************************************

void initialize_LowI_Accuracy(short test_entry,test_function& func,char **function_name)
{
	LowI_Accuracy_user_init(func);
}

// ***********************************************************

void setup_LowI_Accuracy(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
