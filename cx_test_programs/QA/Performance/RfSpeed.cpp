/*
 * Copyright (c) 2000 StepTech Inc.
 * All Rights Reserved
 */

//---------------------------------------------------------------------------
// RF API performance tests.
//---------------------------------------------------------------------------

#include "StdAfx.h"
#include "TestExecApi.h"
#include "Performance.h"
#include "StepDll.h"

#ifdef WIN32
#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif
#endif

#define ITERATIONS 100

void MeasureRf16 ()
{
    if (! rf16->IsRf16(100))
        tester->SetFailed();
    tester->DLog(600, "Rf API Measurements", NOLIMIT, U_NULL, "Subsystem Detect");

    if (rf16->IsRf16(100))
    {
    }
}
