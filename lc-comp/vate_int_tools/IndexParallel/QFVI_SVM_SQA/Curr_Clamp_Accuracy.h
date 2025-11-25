//==============================================================================
// Curr_Clamp_Accuracy.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Curr_Clamp_Accuracy_user_init(test_function& func);

// ***********************************************************

void initialize_Curr_Clamp_Accuracy(short test_entry,test_function& func,char **function_name)
{
	Curr_Clamp_Accuracy_user_init(func);
}

// ***********************************************************

void setup_Curr_Clamp_Accuracy(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
