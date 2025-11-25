/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1990. All rights reserved.

	Module: exec_globals.cxx

	Created: M. Deome 6-20-91

	Purpose: Global variables for ev_exec (formally Ghost).

	History:
		6-20-91		MED	Broken out from Ghost.cxx
	       10-12-93  vas  Added TPA BID configuration arrays
        1-24-94     Ivy  Added foreman pointer

 ***************************************************************************/

#include <RunTimeData.hxx>

int ev_msgid = -1;				// message id number
EVR_NestLevel evR_nest_level;                  // present level of breakpoint nesting
EVR_DebuggerNestLevel evR_debugger_nest_level; // present level of TestTool debugger breakpoint
boolean ev_InContext = FALSE;			// are we in my context

EVR_RuntimeData ev_RunTime;			// run-time data structure

