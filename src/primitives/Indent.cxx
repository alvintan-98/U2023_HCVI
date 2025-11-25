/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

	Primitive: ev_Indent() - used for formatting in DebugDumps()

	Created: Don Organ, August 11, 1993 - broke out from
		BaseSharedObject::Indent() - so can be used in the TPA
		without the overhead of BaseSharedObject.cxx.
	
 ***************************************************************************/

#include <stdio.h>
#include <ctype.h>
#include <math.h>
#include "primitives.h"
#include "string.h"



 /* Create one long blank string. Make an array (indexed by the "indent" argument) that points into
    the long blank string such that the string length is 4 characters X indent. (i.e. indent of 0
    should return a pointer to '\0' at the end of the string, indent of 1 should return a pointer
    to a space that is 4 spaces before the end of the string. */
const char blank_string[] = "                                                                                   "
"                                                                                                                "
"                                                                                                                ";

#define MAX_INDENT 30
static const char *indents[MAX_INDENT];
static int initialized = 0;


/*-------------------------------------------
	do_initialization()
  -------------------------------------------*/
static void
do_initialization ()
{
    const char *ptr = &blank_string[sizeof (blank_string) -1 ];
    for (int ii = 0; ii < MAX_INDENT; ii++) {
	indents[ii] = ptr - (ii * 4);
	EV_ASSERT4 (indents[ii] >= blank_string,
		    "ev_Indent()'s initialization: indents[%d]=%p blank_string=%p (need to make blank_string longer! size=%lu)",
		    ii, indents[ii], blank_string, sizeof(blank_string));
	EV_ASSERT2 (indents[ii][0] == ((ii == 0) ? '\0' : ' '), "ev_Indent() initialization error! indents[%d]=%x",
		    ii, indents[ii][0]);
    }
    initialized = 1;
}				       /* do_initialization() */

/*-------------------------------------------
	ev_Indent()
  -------------------------------------------*/
const char *
ev_Indent (int indent)
{
    if (initialized == 0)
	do_initialization ();
    EV_ASSERT1 (indent >= 0, "ev_Indent(%d) Negative indent!", indent);
    if (indent >= MAX_INDENT)
	indent = MAX_INDENT - 1;
    const char *return_ptr = indents[indent];
    EV_ASSERT4 (return_ptr >= blank_string, "ev_Indent(%d), blank_string is not long enough! indents[%d]=%p, blank_string=%p",
		indent, indent, return_ptr, blank_string);
    EV_ASSERT5 (return_ptr <= (blank_string + sizeof (blank_string)),
		"ev_Indent(%d), initialization error! indents[%d]=%p, blank_string=%p, sizeof(blank_string)=%lu",
		indent, indent, return_ptr, blank_string, sizeof (blank_string));
    return return_ptr;
}				       /* ev_Indent() */


/*-------------------------------------------
        ev_DumpEnable()
  -------------------------------------------*/
boolean
ev_DumpEnable (FILE * fout, const char *selector, const char *section, const char *description)
{
    if (selector == NULL)
	selector = "all";
    if (strcmp (selector, "all") == 0)
	return TRUE;
    if ((strcmp (selector, "help") == 0) || (strcmp (selector, "?") == 0)) {
	fprintf (fout, "%20s : %s\n",
		EV_NS(section),
		EV_NS(description));
	return FALSE;
    }
    if (section == NULL)
	return FALSE;
    return (strstr (section, selector) == NULL) ? FALSE : TRUE;
}				       /* ev_DumpEnable() */
