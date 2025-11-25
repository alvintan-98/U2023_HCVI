//==============================================================================
// Redo_QFVI_Digitizer_IMeas.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Redo_QFVI_Digitizer_IMeas_user_init(test_function& func);

// ***********************************************************

void initialize_Redo_QFVI_Digitizer_IMeas(short test_entry,test_function& func,char **function_name)
{
	Redo_QFVI_Digitizer_IMeas_user_init(func);
}

// ***********************************************************

void setup_Redo_QFVI_Digitizer_IMeas(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
