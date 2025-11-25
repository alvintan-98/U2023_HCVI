
/***************************************************************************
	Copyright (C) Trillium A Division of LTX 1992. All rights reserved.

	Module: ev_pseq_dlog.cxx 

	Created: Ivy Chow April 29, 1992

	Purpose: Contains member functions for EV_PSeqDlog class
		

	Example:

	Performance: 

	Bugs:

	Limitations & Side effects: 

	Coding and Maintenance Information: 

	History:
        08-19-99  rst   change exec_fp[xx] to get_execfp(xx) because of possible
                        NULL pointer.
		

 ***************************************************************************/

#include <stdio.h>
#include <string.h>
#include <dlog/EV_PSeqDlog.hxx>

EV_PSeqDlog::
EV_PSeqDlog()
  : EV_DlogFuncBase(EV_DLTestPinsSeq)
{
}

void EV_PSeqDlog::
Format(evm_BaseDlogMethod* method, FILE* file, boolean immediate)
{
    method->TestPinsSeq(*this, file, immediate);
}

void EV_PSeqDlog::
DebugDump()
{
    fprintf(stderr,"\nTEST_PATTERN_SEQUENCE:\n");
    EV_DlogFuncBase::DebugDump();
}

EV_PSeqDlog::
~EV_PSeqDlog()
{
}
