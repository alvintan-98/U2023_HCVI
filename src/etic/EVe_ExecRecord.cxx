//
// Copyright (C) Trillium A Division of LTX 1995
//               ALL RIGHTS RESERVED
//
// Author: Michael D. Carney 
// Module: EVe_ExecRecord.cxx
// Created: Mar 02, 1995
// Description:
//     Support functions for the Microflow callbacks.
//
// History:
//     5-16-95  JFA  Added additional functions.
//     6- 2-95  JFA  Completed all updates to the callback support functions.
//     1-20-96  JFA  Corrected problem with the GetMultiFloatString function.
//     6-25-96 DHJ    LTXtr06412:  Display RevisionData and
//                      remove TARGET_NAME in help revision.

#include <etic/EVe_ExecRecord.hxx>
#include <RunTimeData.hxx>
#include <math.h>
#include <pwd.h>
#include <sys/types.h>
#include <unistd.h>
#include <errno.h>

EVe_ExecFrame EVe_ExecRecord::Frame[EVe_ExecRecord::MAX_FRAMES];

extern EVR_NestLevel evR_nest_level;

EVe_ExecFrame::
EVe_ExecFrame()
{
    Init();
}

EVe_ExecFrame::
~EVe_ExecFrame()
{
    Init();
}

void EVe_ExecFrame::
Init()
{
    First = Last = 0; 
}
void EVe_ExecRecord::
Register(EVe_BaseEtic* etic)
{
}






