//==============================================================================
// XVI_Digitizer_Example.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void XVI_Digitizer_Example_user_init(test_function& func);

// ***********************************************************

void initialize_XVI_Digitizer_Example(short test_entry,test_function& func,char **function_name)
{
	XVI_Digitizer_Example_user_init(func);
}

// ***********************************************************

void setup_XVI_Digitizer_Example(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
