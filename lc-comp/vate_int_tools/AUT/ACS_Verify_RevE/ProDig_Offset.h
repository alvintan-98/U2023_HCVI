//==============================================================================
// ProDig_Offset.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void ProDig_Offset_user_init(test_function& func);

// ***********************************************************

void initialize_ProDig_Offset(short test_entry,test_function& func,char **function_name)
{
	ProDig_Offset_user_init(func);
}

// ***********************************************************

void setup_ProDig_Offset(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
