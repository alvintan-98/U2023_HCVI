
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1989. All rights reserved.

	Module: bldt - display the build date.

	Created: Don Organ - October 30, 1989
     History:  Rev   Date     Intls  Comments
               ---   ------   -----  --------------------------------------------
               R5.6  06/25/96 DHJ    LTXtr06412:  Display RevisionData and
                                     remove TARGET_NAME in help revision.

 ***************************************************************************/

#define COMPILE_SCCS 1
/* This file uses the SCCS string of shmem_struct.h, so instead of effecting
   99 % of the code, we turn it on here where it is used. */
#define NEED_SHMEM_STRUCT_SCCS
#undef COMPILE_SCCS

#include <stdio.h>
#include <primitives.h>

/* ********************************************************** */
/* Must include target_name.h to get TARGET_NAME              */
/* ********************************************************** */
#ifndef TARGET_NAME
#define TARGET_NAME "Unknown"
#endif


#ifndef __TIME__
#define __TIME__ MYTIME
#endif

#ifndef __DATE__
#define __DATE__ MYDATE
#endif

#include "stgcore/licensing/client/Check.h"
NO_LICENSE_CHECK();

/*-------------------------------------------
	tr_main()
  -------------------------------------------*/
int 
tr_main (int /*  argc  */, char * [] /* argv */ )
{
    printf ("\nBuild name: %s, Built: %s %s\n", EV_NS(ev_GetTargetName()),  EV_NS(__TIME__), EV_NS(__DATE__));
    return 1;
}				       /* tr_main() */
