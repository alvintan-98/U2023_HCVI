//==============================================================================
// Contact.h 
//==============================================================================

#include "asl.h"
#include "function.h"

void Contact_user_init(test_function& func);

// ***********************************************************

void initialize_Contact(short test_entry,test_function& func,char **function_name)
{
	Contact_user_init(func);
}

// ***********************************************************

void setup_Contact(test_function &func,char **function_name,char *heading_line,unsigned short *want_print,char manual_setup)
{
}

// ***********************************************************
