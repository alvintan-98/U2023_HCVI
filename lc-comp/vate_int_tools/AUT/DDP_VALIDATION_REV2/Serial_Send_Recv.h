//==============================================================================
// Serial_Send_Recv.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Serial_Send_Recv_user_init(test_function& func);

// ***********************************************************

void initialize_Serial_Send_Recv(short test_entry,test_function& func,char **function_name)
{
	Serial_Send_Recv_user_init(func);
}

// ***********************************************************

void setup_Serial_Send_Recv(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
