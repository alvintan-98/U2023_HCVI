/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: statement_id - dump information about the statement_id.h
			enumeration.

	Created: Don Organ - September 6, 1989

        History: 09/16/93 Modified for C++ - Neela

 ***************************************************************************/

#define COMPILE_SCCS 1
#include "statement_id.h"
#undef COMPILE_SCCS

#include <stdio.h>
#include "primitives.h"

/*-------------------------------------------
	prinit()
  -------------------------------------------*/
void
printit (statement_id id)
{
    printf ("%5d, hex=%02x, x4=%03x: %s\n",  id, id, id * sizeof(int), EV_NS(statement_id_to_name (id) ));
}				       /* printit() */


/*-------------------------------------------
	tr_main()
  -------------------------------------------*/
/* This program can be used in several ways - depending on the command line arguments:
	if no arguments, then all statement_ids are listed.
	if command line arguments, then each is processed independently, if the argument`
		is (the ASCII name of) a statement_id, then it and its decimal and hex values
		are displayed. If the argument is a decimal number, then the corresponding
		statement_id is displayed. If it is a hexadecimal number, then the corresponding
		statement_id is displayed. The Decimal notation is prefered over Hex notation,
		although any number may be made hex by preceding with a '0x' (i.e. 0x20).
*/
int
tr_main (int argc, char *argv[])
{
    int ii,id;

    if (argc <= 1) {		       /* if no command line arguments */
	for (id = FIRST_ID; id <= LAST_ID; id++)
	    printit ((statement_id)id);
    }				       /* if argc <= 1 */
    else {			       /* process command line arguments */
	for (ii = 1; ii < argc; ii++) {/* loop through each argument */
	    if ((id = name_to_statement_id (argv[ii])) != FIRST_ID)	/* is it a statement_id? */
		printit ((statement_id)id);
	    else if ((id = (statement_id) atoi (argv[ii])) != 0)	/* is it a decimal number? */
		printit ((statement_id)id);
	    else if ((id = (statement_id) strtol (argv[ii], (char **) NULL, 16)) != 0)	/* is it a hexadecimal
											   number? */
		printit ((statement_id)id);
	    else		       /* What else can it be? Give up trying. */
		printf ("%s: What is %s? (Can't decode it)\n", EV_NS(argv[0]), EV_NS(argv[ii]));
	}			       /* for ii */
    }				       /* if argc else */
    return(0);
}				       /* main() */
