//==============================================================================
// ACS_SYNC_Bits.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void ACS_SYNC_Bits_user_init(test_function& func);

// ***********************************************************

void initialize_ACS_SYNC_Bits(short test_entry,test_function& func,char **function_name)
{
	ACS_SYNC_Bits_user_init(func);
}

// ***********************************************************

void setup_ACS_SYNC_Bits(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
