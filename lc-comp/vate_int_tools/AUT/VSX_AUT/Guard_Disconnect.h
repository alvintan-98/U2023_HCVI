//==============================================================================
// Guard_Disconnect.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Guard_Disconnect_user_init(test_function& func);

// ***********************************************************

void initialize_Guard_Disconnect(short test_entry,test_function& func,char **function_name)
{
	Guard_Disconnect_user_init(func);
}

// ***********************************************************

void setup_Guard_Disconnect(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
