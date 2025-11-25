//==============================================================================
// XVI_Digitizer_Ext_Trig.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void XVI_Digitizer_Ext_Trig_user_init(test_function& func);

// ***********************************************************

void initialize_XVI_Digitizer_Ext_Trig(short test_entry,test_function& func,char **function_name)
{
	XVI_Digitizer_Ext_Trig_user_init(func);
}

// ***********************************************************

void setup_XVI_Digitizer_Ext_Trig(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
