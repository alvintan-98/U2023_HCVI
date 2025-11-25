//==============================================================================
// Cross_spectral.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Cross_spectral_user_init(test_function& func);

// ***********************************************************

void initialize_Cross_spectral(short test_entry,test_function& func,char **function_name)
{
	Cross_spectral_user_init(func);
}

// ***********************************************************

void setup_Cross_spectral(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
