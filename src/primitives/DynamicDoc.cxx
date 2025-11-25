/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: DynamicDoc.cxx - routines to help create Dynamic
			FrameMaker documents from within a TestMethod.

	Created: Don Organ - May 28, 1991

	Purpose: FrameMaker supplies the capability to format ASCII
		text, and to display this formatted text from a
		programmed interface. These routines package this
		interface to be slightly easier to use for a
		TestMethod programmer.

 ***************************************************************************/

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fm_tool_help.h>
#include <sys/types.h>
#include <linux/limits.h>
extern char *tr_program_name;

static char temp_file[PATH_MAX] = "";
static FILE *ftemp = NULL;
static int debug_flag = 0;

