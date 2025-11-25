#ifndef INTEGRITY_TEST_HXX
#define INTEGRITY_TEST_HXX
/***************************************************************************

	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	integrity_tests.h - Contains a list of all the test functions to
		be executed (by sur_main) to verify that the run-time
		software is internally consistent.

		This file should only be included by the tr_integrity_tests.c
		file: no other software should include this file.

	Maintenance Information:
		Programmers may write routines that somehow verifies the
		integrity of their data structures and add the names of
		these routines to this list. All the routines in this list
		may be executed under a variety of situations (such as by
		a command line argument to sur_main). These routines should:
			- be reasonably fast (no more than a second or so) to
				encourage their usage.
			- except a single paramter, a boolean flag. If this
				flag is TRUE, the routine should write to
				standard output to identify itself and its
				revision.
				If this flag is FALSE, the routine should
				not write to standard output or to standard
				error UNLESS an error is found.
			- report errors encountered to standard error output.
				The assert macro may be used, although this is
				not recommended since it may be commented out
				in production versions of the software.
			- return a value indicating whether any errors were
				discovered. FALSE (0) indicates a PASS, TRUE (1)
				indicates a FAIL (errors were discovered).
			- not be too big. These routines will be bound into the
				production version of the run-time software, so
				there may be future space considerations.

	Created: Don Organ, March 15, 1989

	History:
		2-21-90 .MED. Removed chk_reg_info as it was moved to an ART test.

 ***************************************************************************/

#include "primitives.h"

/*
int chk_reg_info(boolean);
*/
int tr_chk_func_table(boolean);
int chk_tr_typedefs(boolean = FALSE);
int chk_statement_ids (boolean);
int chk_magic_num (boolean);

static struct {
    int (*test_proc) (boolean);	       /* the test routine */
    const char *name;			       /* A name so the software can identify this test routine. */
} test_list[] = {
    {chk_statement_ids,	"chk_statement_ids"},
    {chk_magic_num,	"chk_magic_num"},
    {tr_chk_func_table,	"tr_chk_func_table"},
    {chk_tr_typedefs,	"chk_tr_typedefs"},
    {NULL, NULL}			       /* Must be the last entry */
};				       /* test_list */

#endif
