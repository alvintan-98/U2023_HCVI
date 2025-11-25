//==============================================================================
// xvi_1_board.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void xvi_1_board_user_init(test_function& func);

// ***********************************************************

void initialize_xvi_1_board(short test_entry,test_function& func,char **function_name)
{
	xvi_1_board_user_init(func);
}

// ***********************************************************

void setup_xvi_1_board(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
