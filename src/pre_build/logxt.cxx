
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: logxt - modify loggin on the xterm window.

	Created: Don Organ - August 17, 1989

	Purpose: Use within an xterm window to change the window's logging.
		Useful within command files.

	Examples:
		logxt help	# Gives examples of how recognized arguments.
       
        History: Modified to build under C++ -Neela 09/16/93

 ***************************************************************************/

#include <stdlib.h>
#include <stdio.h>
#include <sys/param.h>
#include <assert.h>
#include <string.h>

/*-------------------------------------------
	print_help()
  -------------------------------------------*/
void
print_help (char *name)
{
    printf ("Help for %s:\n", EV_NS(name));
    printf ("\t%s\t\t# Display this help message.\n", EV_NS(name));
    printf ("\t%s off\t# Turn off logging.\n", EV_NS(name));
    printf ("\t%s on\t# Turn on logging.\n", EV_NS(name));
    printf ("\t%s filename\t# Turn on logging - using filename as the log file.\n", EV_NS(name));
    printf ("\t\t\t# (filename will be in the current working directory unless\n");
    printf ("\t\t\t# a full pathname is specified).\n");
    printf ("\t\t\t# Note: \"logxt on\" and \"logxt off\" are equivalent to\n");
    printf ("\t\t\t#\tusing the popup menu from the xterm.\n");
}				       /* print_help */

/*-------------------------------------------
	main()
  -------------------------------------------*/
 /* Use the escape sequence defined on page 312 - 314 of the "X Window System User's Guide" (i.e.
    Volume Three - the pink one) to change the xterm window's logging from within the window. */

main (int argc, char *argv[])

{
    int ESC = 0x1b;
    int BEL = 7;

    if (argc < 2) {
	print_help (argv[0]);
	exit (0);
    }

    if (argc > 2) {
	fprintf (stderr, "%s - Too many command line arguments!\n", EV_NS(argv[0]));
	print_help (argv[0]);
	exit (1);
    }

    assert (argc == 2);

    if (strcmp ("off", argv[1]) == 0) {
	printf ("%c[?46l", ESC);       /* Turn Logging off */
	exit (0);
    }

    if (strcmp ("on", argv[1]) == 0) {
	printf ("%c[?46h", ESC);       /* Turn logging on */
	exit (0);
    }

    /* If get here - then start logging with the given log file name */
    printf ("%c[?46l", ESC);	       /* Turn logging off */

    /* Now assign the log file name */
    if (argv[1][0] == '/')	       /* A full path is specified */
	printf ("%c]46;%s%c",  ESC, EV_NS(argv[1]), BEL);	/* Set the log file name */
    else {			       /* No full path specified - put in the current working
				          directory (by default - the logfile would go into
				          wherever the xterm started from) */
	char pathname[MAXPATHLEN];

	if (getcwd (pathname, sizeof (pathname)) == NULL) {	/* Find the current working
								   directory */
	    perror ("getcwd");
	    exit (1);
	}
	printf ("%c]46;%s/%s%c",  ESC, EV_NS(pathname), EV_NS(argv[1]), BEL);	/* Set the log file name */
    }
    printf ("%c[?46h", ESC);	       /* Turn Logging on */
}				       /* main() */
