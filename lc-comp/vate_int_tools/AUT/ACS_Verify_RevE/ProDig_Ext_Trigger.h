//==============================================================================
// ProDig_Ext_Trigger.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void ProDig_Ext_Trigger_user_init(test_function& func);

// ***********************************************************

void initialize_ProDig_Ext_Trigger(short test_entry,test_function& func,char **function_name)
{
	ProDig_Ext_Trigger_user_init(func);
}

// ***********************************************************

void setup_ProDig_Ext_Trigger(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
