/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1993. All rights reserved.

	Module: PerfReport.cxx -  A routine to dump out processes statistics

	Created: Don Organ  July 23, 1993
     History:  Rev   Date     Intls  Comments
               ---   ------   -----  --------------------------------------------
               R5.6  06/25/96 DHJ    LTXtr06412:  Display RevisionData and
                                     remove BUILD_ID in help revision.

 ***************************************************************************/


#include <sys/time.h>
#include <sys/resource.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <TestProg.hxx>
#include <errno.h>
#include <pwd.h>

extern "C" int getpagesize (void);
extern char* tr_program_name;
