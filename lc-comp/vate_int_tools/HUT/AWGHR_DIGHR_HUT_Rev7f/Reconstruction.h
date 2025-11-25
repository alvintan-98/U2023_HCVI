//==============================================================================
// Reconstruction.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Reconstruction_user_init(test_function& func);

// ***********************************************************

void initialize_Reconstruction(short test_entry,test_function& func,char **function_name)
{
	Reconstruction_user_init(func);
}

// ***********************************************************

void setup_Reconstruction(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
