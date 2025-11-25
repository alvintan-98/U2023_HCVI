/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: TargetRoot.cxx - Locate the root directory for this
			target.

	Created: Don Organ - May 28, 1991

	Purpose: Just a klugey routine that routines the target root.
		It has to go through some contortions to get it.

 ***************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <primitives.h>
#include <target_name.h>

/*-------------------------------------------
	ev_GetTargetRoot()
  -------------------------------------------*/
const char *
ev_GetTargetRoot ()
{
    static char buffer[500];
    char *envision = getenv ("ENVISION");

    EV_ASSERT0 (envision != NULL, "ev_GetTargetRoot(): getenv(ENVISION) failed!");

    /* Note - will get a compile-time error if compiled with unknown tester or architecture. Just
       add it in, and re-compile. */

#ifdef TARGET_NAME
    const char *target_name = TARGET_NAME;
    int target_index = strlen (target_name) - 1;	/* Point to the last character in
							   TARGET_NAME. */

    while ((target_index > 0) && (target_name[target_index] != '\0'))
	if (target_name[target_index] == ':') {
	    target_index++;
	    break;
	}
	else
	    target_index--;
#endif				       /* TARGET_ROOT */

    const char *tester = "DNT";

    const char *arch = "i686";

    snprintf (buffer, 500, "%s/%s/%s/%s", EV_NS(envision), EV_NS(target_name + target_index), EV_NS(tester), EV_NS(arch));
    return buffer;

};				       /* ev_GetTargetRoot() */
