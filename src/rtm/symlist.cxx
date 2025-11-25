
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1994. All rights reserved.

	Module: symlist.cxx 

	Created: June 27, 1994

	Purpose: This file does stack dumping, it uses ldd command to
                 open libraries, build symbol table for each library,
                 sort the library, then compare the pc counter value
                 against each library to find the symbol, then print
                 the symbol out. It takes a file pointer or default
                 to stderr.

	History:
		

 ***************************************************************************/

#include <stdio.h>

#include <sys/types.h>
#include <unistd.h>
#include <stdlib.h>
#include <string.h>

/*  test case 
void handler(int sig, int code, struct sigcontext *scp, char *add)
{
    dump_stack(scp, stderr);
    exit(1);
}

void aaa()
{
    char *p = 0;

    strcpy(p,"This"); 
}

tr_main(int argc, char *argv[])
{
    ev_signal(SIGSEGV,(SIG_PF)handler);
    tr_program_name = argv[0];
    aaa();
}
*/
