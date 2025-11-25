
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: comment_cnt - count number of characters inside and outside
		comments in a source file.

	Created: Don Organ - January 22, 1990

        History: Modified to build under C++  09/16/93  -Neela

 ***************************************************************************/

#include <stdio.h>

typedef enum mode_type { NORMAL, IN_STRING, IN_C_COMMENT, IN_CXX_COMMENT } mode_type;



/*-------------------------------------------
	main()
  -------------------------------------------*/
 /* Measures the content of a file for comments, output is two numbers, the total number of
    characters in a comments and the number of characters not in comments. */
void
main (argc, argv)
    int argc;
    char *argv[];

{
    FILE *fin;
    int ii;
    int comment_chars;
    int non_comment_chars;
    int ch;
    mode_type mode;

    /* Loop through the files passed as command line arguments */
    for (ii = 1; ii < argc; ii++) {
	if ((fin = fopen (argv[ii], "r")) == NULL) {
	    fprintf (stderr, "Can\'t open %s for reading\n", EV_NS(argv[ii]));
	    continue;
	}
	comment_chars = non_comment_chars = 0;
	mode = NORMAL;
	while ((ch = getc (fin)) != EOF) {
	    switch (mode) {
	    case NORMAL:	       /* Non-comment */
		switch (ch) {
		case '/':
		    switch (getc (fin)) {
		    case '*':
			mode = IN_C_COMMENT;	/* entered a c_comment */
			comment_chars += 2;
			break;
		    case '/':
			mode = IN_CXX_COMMENT;	/* entered a c++ comment (THIS IS NOT CORRECT FOR C
						   CODE) */
			comment_chars += 2;
			break;
		    default:
			non_comment_chars += 2;
			break;
		    }		       /* switch ch */
		    break;
		case '"':
		    mode = IN_STRING;  /* entered a string */
		    non_comment_chars++;
		    break;
		default:
		    non_comment_chars++;
		    break;
		}
		break;
	    case IN_STRING:
		switch (ch) {
		case '"':
		    mode = NORMAL;     /* exited string */
		    non_comment_chars++;
		    break;
		case '\\':
		    ch = getc (fin);   /* get past a possible \" */
		    non_comment_chars += 2;
		    break;
		default:
		    non_comment_chars++;
		    break;
		}		       /* switch ch */
		break;
	    case IN_C_COMMENT:
		comment_chars++;
		switch (ch) {
		case '*':
		    while (ch == '*') {
			ch = getc (fin);
			comment_chars++;
		    }
		    if (ch == '/')
			mode = NORMAL; /* exited comment */
		    break;
		default:
		    break;
		}
		break;
	    case IN_CXX_COMMENT:
		if (ch == '\n')
		    mode = NORMAL;     /* exited comment */
		comment_chars++;
		break;
	    default:
		fprintf (stderr, "%s Internal error: mode=%d\n", EV_NS(argv[0]), mode);
	    }			       /* switch mode */

	}			       /* while */
	fclose (fin);
	printf ("%s: %d %d\n", EV_NS(argv[ii]), comment_chars, non_comment_chars);
    }				       /* for ii */
}				       /* main */
