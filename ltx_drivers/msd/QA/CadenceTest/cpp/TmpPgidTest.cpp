/*
 * Copyright (c) 2004 LTX Corporation.
 * All Rights Reserved
 */
#include "StdAfx.h"
#include "TestExecApi.h"
#include "FxSqaCommon.h"
#include "EVm_ChanMapImp.h"

#ifdef DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

bool TestPinChannels(const EV_Pgid& pgid, int pinNumber);

extern "C" TESTAPP_API void TmpPgidTest()
{
    char buf[512];
    EV_Pgid permPgid = MSDCreatePgid();

    EV_Pgid p1 = fx1->CreatePgid("p1");
    permPgid += p1;

    EV_Pgid tmp = MSDCreateTmpPgid();
    EV_Pgid p2 = fx1->CreatePgid("p2");
    int startTmpPool = tmp;
    int x = 0;
    int p = tmp;
    while (x < 20000) {
        tmp = MSDCreateTmpPgid();
        p = tmp;
        if (p == (int) permPgid) {
            TestResult(0, "Allocated pgid reused as temporary", false);
            break;
        }

        tmp += p2;
        if (p == startTmpPool) {
            break;
        }
        x++;
    }
    TestResult(0, "Temporary pgid pool cycle", x < 20000);

    TestResult(0, "Named pin pgid verify", TestPinChannels(p1, 1));

    TestResult(0, "Allocated pgid verify", TestPinChannels(permPgid, 1));

    MSDDeallocatePgid(permPgid);
}

bool TestPinChannels(const EV_Pgid& pgid, int pinNumber)
{
    bool result = true;
    char buf[512];
    MsdChannelIterator i(pgid);
    int expected;
    for (i.Start(); !i.Done(); i.Next()) {
        // pin 1 is defined as {0,16,32,48} in PackageTool
        expected = (pinNumber - 1) + (16 * (i.Site() - 1));
        sprintf(buf, "Test channel: pin %d[%d]", i.PinIndex(), i.Site());
        TestInt(0, buf, i.Channel(), expected);
    }

    return result;
}

