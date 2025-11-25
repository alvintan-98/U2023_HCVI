//==============================================================================
// Async_Recv.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Async_Recv_user_init(test_function& func);

// ***********************************************************

void initialize_Async_Recv(short test_entry,test_function& func,char **function_name)
{
	Async_Recv_user_init(func);
}

// ***********************************************************

void setup_Async_Recv(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
