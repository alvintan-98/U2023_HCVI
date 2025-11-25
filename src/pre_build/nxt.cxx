
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: nxt - name the xterm window

	Created: Don Organ - July 11, 1989

	Purpose: Use within an xterm window to change the windows name.
		ie.  nxt New Name

 ***************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <tr_typedefs.h>

/*-------------------------------------------
	main()
  -------------------------------------------*/
 /* Use the escape sequence defined on page 314 of the "X Window System User's Guide" (i.e. Volume
    Three - the pink one) to change the xterm window's name and title from within the window. */

int main (int argc, char *argv[])
{
    int ESC = 0x1b;
    int BEL = 7;
    char buffer[200];
    int ii;

    char *terminal_type = getenv ("TERM");

    if ((terminal_type != NULL) && (strcmp (terminal_type, "xterm") == 0)) {

	if (argc < 2) {
	    fprintf (stderr, "Usage: %s New Window Name\n", EV_NS(argv[0]));
	    exit (1);
	}

	buffer[0] = '\0';

	for (ii = 1; ii < argc; ii++) {
	    strcat (buffer, argv[ii]);
	    strcat (buffer, " ");
	}

	printf ("%c]0;%s%c",  ESC, EV_NS(buffer), BEL);
    }
    return 0;
}

#if 0
const char *
EV_NS(const char *str)
{
   return str ? str : "(null)";
}
 
char *
EV_NS(char *str)
{
   return str ? str : (char *)"(null)";
}

#endif
