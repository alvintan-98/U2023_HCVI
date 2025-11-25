//==============================================================================
// CPU_Patt_Flags.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void CPU_Patt_Flags_user_init(test_function& func);

// ***********************************************************

void initialize_CPU_Patt_Flags(short test_entry,test_function& func,char **function_name)
{
	CPU_Patt_Flags_user_init(func);
}

// ***********************************************************

void setup_CPU_Patt_Flags(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
