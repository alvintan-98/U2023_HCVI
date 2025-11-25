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

extern "C" TESTAPP_API void ChannelIteratorPinTest()
{
    char buf[512];

    ev_SiteInfo actSites(MSDGetSiteInfo(MSD_ACTIVE_SITES));
    int numSites = actSites.NumberOfSites();
    int actSiteList[16];
    memset(actSiteList, 0, sizeof(actSiteList));

    {
        ev_SiteIterator siteLoop(actSites);
        int n = 0;
        for (int site = siteLoop.Start(); !siteLoop.Done(); site = siteLoop.Next()) {
            actSiteList[n++] = site;
        }
    }

    int expected, expSite, expPin;
    EV_Pgid tmp;

    // ----------------------------------------------------------------
    // Test EV_Pgid::NIL
    // ----------------------------------------------------------------
    {
        MsdChannelIterator i(EV_Pgid::NIL);
        int n = 0;
        for (i.Start(); !i.Done(); i.Next()) {
            // pin 1 is defined as {0,16,32,48} in PackageTool
            expected = -11111;
            sprintf(buf, "MsdChannelIterator pin test \"EV_Pgid::NIL\" site %d", i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdChannelIterator pin test \"EV_Pgid::NIL\" number of iterations");
        TestInt(0, buf, n, 0);
    }

    // ----------------------------------------------------------------
    // Test TR_NULL_PIN
    // ----------------------------------------------------------------
    {
        tmp = TR_NULL_PIN;
        MsdChannelIterator i(tmp);
        int n = 0;
        for (i.Start(); !i.Done(); i.Next()) {
            // pin 1 is defined as {0,16,32,48} in PackageTool
            expected = -11111;
            sprintf(buf, "MsdChannelIterator pin test \"TR_NULL_PIN\" site %d", i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdChannelIterator pin test \"TR_NULL_PIN\" number of iterations");
        TestInt(0, buf, n, 0);
    }

    // ----------------------------------------------------------------
    // Test single pin
    // ----------------------------------------------------------------
    EV_Pgid p1 = fx1->CreatePgid("p1");
    {
        MsdChannelIterator i(p1);
        int n = 0;
        for (i.Start(); !i.Done(); i.Next()) {
            expSite = actSiteList[n];
            sprintf(buf, "MsdSitePinIterator pin test \"p1\" iteration %d expected site", n);
            TestInt(0, buf, i.Site(), expSite);

            expPin = 0;
            sprintf(buf, "MsdSitePinIterator pin test \"p1\" iteration %d expected pin index", n);
            TestInt(0, buf, i.PinIndex(), expPin);

            sprintf(buf, "MsdSitePinIterator pin test \"p1\" iteration %d expected chan index", n);
            TestInt(0, buf, i.ChanIndex(), n);

            // pin 1 is defined as {0,16,32,48} in PackageTool
            expected = 16 * (i.Site() - 1);
            sprintf(buf, "MsdChannelIterator pin test \"p1\" site %d", i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdChannelIterator pin test \"p1\" number of iterations");
        TestInt(0, buf, n, numSites);
    }

    // ----------------------------------------------------------------
    // Incrementing pin list
    // ----------------------------------------------------------------
    tmp = MSDCreateTmpPgid();
    tmp += p1;
    char pinName[8];
    for (int numPins = 2; numPins < 17; numPins++) {
        sprintf(pinName, "p%d", numPins);
        EV_Pgid nextPin = fx1->CreatePgid(pinName);
        tmp += nextPin;
        {
            MsdChannelIterator i(tmp);
            int n = 0;
            for (i.Start(); !i.Done(); i.Next()) {
                expSite = actSiteList[n % numSites];
                sprintf(buf, "MsdChannelIterator pin test \"p1..%s\" iteration %d expected site", pinName, n);
                TestInt(0, buf, i.Site(), expSite);

                expPin = n / numSites;
                sprintf(buf, "MsdChannelIterator pin test \"p1..%s\" iteration %d expected pin index", pinName, n);
                TestInt(0, buf, i.PinIndex(), expPin);

                sprintf(buf, "MsdChannelIterator pin test \"p1..%s\" iteration %d expected chan index", pinName, n);
                TestInt(0, buf, i.ChanIndex(), n);

                // pin 1 is defined as {0,16,32,48} in PackageTool
                expected = i.PinIndex() + 16 * (i.Site() - 1);
                sprintf(buf, "MsdChannelIterator pin test \"p1..%s\" pin index %d site %d", pinName, i.PinIndex(), i.Site());
                TestInt(0, buf, i.Channel(), expected);
                n++;
            }
            sprintf(buf, "MsdChannelIterator pin test \"p1..%s\" number of iterations", pinName);
            TestInt(0, buf, n, numPins * numSites);
        }
    }

    EV_Pgid p[17];
    for (int pinIndex = 1; pinIndex < 17; pinIndex++) {
        sprintf(pinName, "p%d", pinIndex);
        p[pinIndex] = fx1->CreatePgid(pinName);
    }

    // ----------------------------------------------------------------
    // Clear pgid test
    // ----------------------------------------------------------------
    tmp.Clear();
    {
        MsdChannelIterator i(tmp);
        for (i.Start(); !i.Done(); i.Next()) {
            TestResult(0, "MsdChannelIterator clear pgid iteration", false);
            break;
        }
    }

    // ----------------------------------------------------------------
    // Reverse-order 16 pin list
    // ----------------------------------------------------------------
    for (int pinIndex = 16; pinIndex > 0; pinIndex--) {
        tmp += p[pinIndex];
    }

    {
        MsdChannelIterator i(tmp);
        int n = 0;
        int numPins = 16;
        for (i.Start(); !i.Done(); i.Next()) {
            expSite = actSiteList[n % numSites];
            sprintf(buf, "MsdChannelIterator pin test \"p16..p1\" iteration %d expected site", n);
            TestInt(0, buf, i.Site(), expSite);

            expPin = n / numSites;
            sprintf(buf, "MsdChannelIterator pin test \"p16..p1\" iteration %d expected pin index", n);
            TestInt(0, buf, i.PinIndex(), expPin);

            sprintf(buf, "MsdChannelIterator pin test \"p16..p1\" iteration %d expected chan index", n);
            TestInt(0, buf, i.ChanIndex(), n);

            // pin 1 is defined as {0,16,32,48} in PackageTool
            expected = 15 - i.PinIndex() + 16 * (i.Site() - 1);
            sprintf(buf, "MsdChannelIterator pin test \"p16..p1\" pin index %d site %d", i.PinIndex(), i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdChannelIterator pin test \"p16..p1\" number of iterations");
        TestInt(0, buf, n, 16 * numSites);
    }

    // ----------------------------------------------------------------
    // Random list of 16 pins
    // ----------------------------------------------------------------
    int pinOrder[16] = {4,8,5,2, 1,9,10,3, 16,14,12,15, 6,7,11,13};
    char pinListStr[128] = "";
    tmp.Clear();
    for (int pinIndex = 0; pinIndex < 16; pinIndex++) {
        sprintf(pinName, "p%d, ", pinOrder[pinIndex]);
        tmp += p[pinOrder[pinIndex]];
        strcat(pinListStr, pinName);
    }
    pinListStr[strlen(pinListStr) - 2] = '\0';

    {
        MsdChannelIterator i(tmp);
        int n = 0;
        for (i.Start(); !i.Done(); i.Next()) {
            expSite = actSiteList[n % numSites];
            sprintf(buf, "MsdChannelIterator pin test \"%s\" iteration %d expected site", pinListStr, n);
            TestInt(0, buf, i.Site(), expSite);

            expPin = n / numSites;
            sprintf(buf, "MsdChannelIterator pin test \"%s\" iteration %d expected pin index", pinListStr, n);
            TestInt(0, buf, i.PinIndex(), expPin);

            sprintf(buf, "MsdChannelIterator pin test \"%s\" iteration %d expected chan index", pinListStr, n);
            TestInt(0, buf, i.ChanIndex(), n);

            // pin 1 is defined as {0,16,32,48} in PackageTool
            expected = pinOrder[i.PinIndex()] - 1 + 16 * (i.Site() - 1);
            sprintf(buf, "MsdChannelIterator pin test \"%s\" pin index %d site %d", pinListStr, i.PinIndex(), i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdChannelIterator pin test \"%s\" number of iterations", pinListStr);
        TestInt(0, buf, n, 16 * numSites);
    }
}

extern "C" TESTAPP_API void ChannelIteratorChanTest()
{
    char buf[512];

    ev_SiteInfo actSites(MSDGetSiteInfo(MSD_ACTIVE_SITES));
    int numSites = actSites.NumberOfSites();

    int actSiteList[16];
    memset(actSiteList, 0, sizeof(actSiteList));

    {
        ev_SiteIterator siteLoop(actSites);
        int n = 0;
        for (int site = siteLoop.Start(); !siteLoop.Done(); site = siteLoop.Next()) {
            actSiteList[n++] = site;
        }
    }

    // ----------------------------------------------------------------
    // Single channel pgid
    // ----------------------------------------------------------------
    int expected = 3, expPin, expSite;
    EV_Pgid tmp = fx1->ChannelToPgid(expected);

    {
        MsdChannelIterator i(tmp);
        int n = 0;
        for (i.Start(); !i.Done(); i.Next()) {
            expSite = actSiteList[0];
            sprintf(buf, "MsdChannelIterator channel %d iteration %d expected site", expected, n);
            TestInt(0, buf, i.Site(), expSite);

            expPin = n;
            sprintf(buf, "MsdChannelIterator channel %d iteration %d expected pin index", expected, n);
            TestInt(0, buf, i.PinIndex(), expPin);

            sprintf(buf, "MsdChannelIterator channel %d iteration %d expected chan index", expected, n);
            TestInt(0, buf, i.ChanIndex(), n);

            // pin 1 is defined as {0,16,32,48} in PackageTool
            sprintf(buf, "MsdChannelIterator channel %d test site %d", expected, i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdChannelIterator channel %d test number of iterations", expected);
        TestInt(0, buf, n, 1);
    }

    // ----------------------------------------------------------------
    // Channel list pgid
    // ----------------------------------------------------------------
    tmp = MSDCreateTmpPgid();
    for (int numChans = 1; numChans < 5; numChans++) {
        tmp += fx1->ChannelToPgid(numChans - 1);
        {
            MsdChannelIterator i(tmp);
            int n = 0;
            for (i.Start(); !i.Done(); i.Next()) {
                expSite = actSiteList[0];
                sprintf(buf, "MsdChannelIterator channels 0..%d iteration %d expected site", (numChans - 1), n);
                TestInt(0, buf, i.Site(), expSite);

                expPin = n;
                sprintf(buf, "MsdChannelIterator channels 0..%d iteration %d expected pin index", (numChans - 1), n);
                TestInt(0, buf, i.PinIndex(), expPin);

                sprintf(buf, "MsdChannelIterator channels 0..%d iteration %d expected chan index", (numChans - 1), n);
                TestInt(0, buf, i.ChanIndex(), n);

                // pin 1 is defined as {0,16,32,48} in PackageTool
                expected = i.PinIndex();
                sprintf(buf, "MsdChannelIterator channels 0..%d test site %d", (numChans - 1), i.Site());
                TestInt(0, buf, i.Channel(), expected);
                n++;
            }
            sprintf(buf, "MsdChannelIterator channels 0..%d test number of iterations", (numChans - 1));
            TestInt(0, buf, n, numChans);
        }
    }

    // ----------------------------------------------------------------
    // Reversed channel list pgid
    // ----------------------------------------------------------------
    tmp = MSDCreateTmpPgid();
    for (int lastChan = 27; lastChan >= 0; lastChan-=3) {
        tmp += fx1->ChannelToPgid(lastChan);
        {
            MsdChannelIterator i(tmp);
            int n = 0;
            for (i.Start(); !i.Done(); i.Next()) {
                expSite = actSiteList[0];
                sprintf(buf, "MsdChannelIterator channels 27..%d iteration %d expected site", lastChan, n);
                TestInt(0, buf, i.Site(), expSite);

                expPin = n;
                sprintf(buf, "MsdChannelIterator channels 27..%d iteration %d expected pin index", lastChan, n);
                TestInt(0, buf, i.PinIndex(), expPin);

                sprintf(buf, "MsdChannelIterator channels 27..%d iteration %d expected chan index", lastChan, n);
                TestInt(0, buf, i.ChanIndex(), n);

                // pin 1 is defined as {0,16,32,48} in PackageTool
                expected = 27 - i.PinIndex() * 3;
                sprintf(buf, "MsdChannelIterator channels 27..%d test site %d", lastChan, i.Site());
                TestInt(0, buf, i.Channel(), expected);
                n++;
            }
            sprintf(buf, "MsdChannelIterator channels 27..%d test number of iterations", lastChan);
            TestInt(0, buf, n, (27 - lastChan)/3 + 1);
        }
    }

    // ----------------------------------------------------------------
    // Random channel list pgid
    // ----------------------------------------------------------------
    int chanOrder[32] = { 4,23, 8,17, 5,16, 2,31,  1,22,27,28, 9,18,10, 3, 
                         60,20,14,19,12,47,15,36,  6,54, 7,34,11,61,62,13};
    tmp.Clear();
    for (int chanIndex = 0; chanIndex < 32; chanIndex++) {
        tmp += fx1->ChannelToPgid(chanOrder[chanIndex]);
    }

    {
        MsdChannelIterator i(tmp);
        int n = 0;
        for (i.Start(); !i.Done(); i.Next()) {
            expSite = actSiteList[0];
            sprintf(buf, "MsdChannelIterator random chan list iteration %d expected site", n);
            TestInt(0, buf, i.Site(), expSite);

            expPin = n;
            sprintf(buf, "MsdChannelIterator random chan list iteration %d expected pin index", n);
            TestInt(0, buf, i.PinIndex(), expPin);

            sprintf(buf, "MsdChannelIterator random chan list iteration %d expected chan index", n);
            TestInt(0, buf, i.ChanIndex(), n);

            // pin 1 is defined as {0,16,32,48} in PackageTool
            expected = chanOrder[i.PinIndex()];
            sprintf(buf, "MsdChannelIterator random chan list test pin index %d site %d", i.PinIndex(), i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdChannelIterator random chan list test number of iterations");
        TestInt(0, buf, n, 32);
    }
}

extern "C" TESTAPP_API void ChannelIteratorPinGroupTest()
{
    char buf[512];

    ev_SiteInfo actSites(MSDGetSiteInfo(MSD_ACTIVE_SITES));
    int numSites = actSites.NumberOfSites();
    int actSiteList[16];
    memset(actSiteList, 0, sizeof(actSiteList));

    {
        ev_SiteIterator siteLoop(actSites);
        int n = 0;
        for (int site = siteLoop.Start(); !siteLoop.Done(); site = siteLoop.Next()) {
            actSiteList[n++] = site;
        }
    }

    int expected, expSite, expPin;
    EV_Pgid tmp;
    // ----------------------------------------------------------------
    // Incrementing pin list
    // ----------------------------------------------------------------
    char groupName[16];
    for (int numPins = 2; numPins < 17; numPins++) {
        sprintf(groupName, "p1p%d", numPins);
        tmp = fx1->CreatePgid(groupName);
        {
            MsdChannelIterator i(tmp);
            int n = 0;
            for (i.Start(); !i.Done(); i.Next()) {
                expSite = actSiteList[n % numSites];
                sprintf(buf, "MsdChannelIterator pin group test \"%s\" iteration %d expected site", groupName, n);
                TestInt(0, buf, i.Site(), expSite);

                expPin = n / numSites;
                sprintf(buf, "MsdChannelIterator pin group test \"%s\" iteration %d expected pin index", groupName, n);
                TestInt(0, buf, i.PinIndex(), expPin);

                sprintf(buf, "MsdChannelIterator pin group test \"%s\" iteration %d expected chan index", groupName, n);
                TestInt(0, buf, i.ChanIndex(), n);

                // pin 1 is defined as {0,16,32,48} in PackageTool
                expected = i.PinIndex() + 16 * (i.Site() - 1);
                sprintf(buf, "MsdChannelIterator pin group test \"%s\" pin index %d site %d", groupName, i.PinIndex(), i.Site());
                TestInt(0, buf, i.Channel(), expected);
                n++;
            }
            sprintf(buf, "MsdChannelIterator pin group test \"%s\" number of iterations", groupName);
            TestInt(0, buf, n, numPins * numSites);
        }
    }

    // ----------------------------------------------------------------
    // Decrementing pin groups
    // ----------------------------------------------------------------
    for (int lastPin = 15; lastPin > 0; lastPin--) {
        sprintf(groupName, "p16p%d", lastPin);
        tmp = fx1->CreatePgid(groupName);
        {
            MsdChannelIterator i(tmp);
            int n = 0;
            for (i.Start(); !i.Done(); i.Next()) {
                expSite = actSiteList[n % numSites];
                sprintf(buf, "MsdChannelIterator pin group test \"%s\" iteration %d expected site", groupName, n);
                TestInt(0, buf, i.Site(), expSite);

                expPin = n / numSites;
                sprintf(buf, "MsdChannelIterator pin group test \"%s\" iteration %d expected pin index", groupName, n);
                TestInt(0, buf, i.PinIndex(), expPin);

                sprintf(buf, "MsdChannelIterator pin group test \"%s\" iteration %d expected chan index", groupName, n);
                TestInt(0, buf, i.ChanIndex(), n);

                // pin 1 is defined as {0,16,32,48} in PackageTool
                expected = 15 - i.PinIndex() + 16 * (i.Site() - 1);
                sprintf(buf, "MsdChannelIterator pin group test \"%s\" pin index %d site %d", groupName, i.PinIndex(), i.Site());
                TestInt(0, buf, i.Channel(), expected);
                n++;
            }
            sprintf(buf, "MsdChannelIterator pin group test \"%s\" number of iterations", groupName);
            TestInt(0, buf, n, (17 - lastPin) * numSites);
        }
    }

    // ----------------------------------------------------------------
    // Random pin group
    // ----------------------------------------------------------------
    int pinOrder[16] = {4,13,3,16,15,1,7,5,11,10,9,6,8,12,2,14};
    tmp = fx1->CreatePgid("r16");
    {
        MsdChannelIterator i(tmp);
        int n = 0;
        for (i.Start(); !i.Done(); i.Next()) {
            expSite = actSiteList[n % numSites];
            sprintf(buf, "MsdChannelIterator pin group test \"r16\" iteration %d expected site", n);
            TestInt(0, buf, i.Site(), expSite);

            expPin = n / numSites;
            sprintf(buf, "MsdChannelIterator pin group test \"r16\" iteration %d expected pin index", n);
            TestInt(0, buf, i.PinIndex(), expPin);

            sprintf(buf, "MsdChannelIterator pin group test \"r16\" iteration %d expected chan index", n);
            TestInt(0, buf, i.ChanIndex(), n);

            // pin 1 is defined as {0,16,32,48} in PackageTool
            expected = pinOrder[i.PinIndex()] - 1 + 16 * (i.Site() - 1);
            sprintf(buf, "MsdChannelIterator pin group test \"r16\" pin index %d site %d", i.PinIndex(), i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdChannelIterator pin group test \"r16\" number of iterations");
        TestInt(0, buf, n, 16 * numSites);
    }

    int pinOrder2[16] = {13,1,2,11,15,14,5,6,7,3,16,8,4,10,12,9};
    tmp = fx1->CreatePgid("r16_2");
    {
        MsdChannelIterator i(tmp);
        int n = 0;
        for (i.Start(); !i.Done(); i.Next()) {
            expSite = actSiteList[n % numSites];
            sprintf(buf, "MsdChannelIterator pin group test \"r16_2\" iteration %d expected site", n);
            TestInt(0, buf, i.Site(), expSite);

            expPin = n / numSites;
            sprintf(buf, "MsdChannelIterator pin group test \"r16_2\" iteration %d expected pin index", n);
            TestInt(0, buf, i.PinIndex(), expPin);

            sprintf(buf, "MsdChannelIterator pin group test \"r16_2\" iteration %d expected chan index", n);
            TestInt(0, buf, i.ChanIndex(), n);

            expected = pinOrder2[i.PinIndex()] - 1 + 16 * (i.Site() - 1);
            sprintf(buf, "MsdChannelIterator pin group test \"r16_2\" pin index %d site %d", i.PinIndex(), i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdChannelIterator pin group test \"r16_2\" number of iterations");
        TestInt(0, buf, n, 16 * numSites);
    }

}

extern "C" TESTAPP_API void ChannelIteratorMixedPgidTest()
{
    char buf[512];

    ev_SiteInfo actSites(MSDGetSiteInfo(MSD_ACTIVE_SITES));
    int numSites = actSites.NumberOfSites();
    int expected;
    int idx = -1;

    // ----------------------------------------------------------------
    // Pin + channel
    // ----------------------------------------------------------------
    EV_Pgid tmp = MSDCreateTmpPgid();
    {
        int chanOrder[32] = { 1, 17, 33, 49,  5,  5,  5,  5,
                             -1, -1, -1, -1, -1, -1, -1, -1,
                             -1, -1, -1, -1, -1, -1, -1, -1,
                             -1, -1, -1, -1, -1, -1, -1, -1 };
        tmp += fx1->CreatePgid("p2");
        tmp += fx1->ChannelToPgid(5);
        MsdChannelIterator i(tmp);
        int n = 0;
        for (i.Start(); !i.Done(); i.Next()) {
            idx = (i.PinIndex() * 4) + (i.Site() - 1);
            expected = chanOrder[idx];
            sprintf(buf, "MsdChannelIterator mixed pgid test \"p2, ch5\" pin index %d site %d", i.PinIndex(), i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdChannelIterator mixed pgid test \"p2, ch5\" number of iterations");
        TestInt(0, buf, n, numSites + 1);

    }

    // ----------------------------------------------------------------
    // Channel + pin
    // ----------------------------------------------------------------
    tmp = MSDCreateTmpPgid();
    {
        int chanOrder[256] = { 7,  7,  7,  7,  2, 18, 34, 50,
                              -1, -1, -1, -1, -1, -1, -1, -1,
                              -1, -1, -1, -1, -1, -1, -1, -1,
                              -1, -1, -1, -1, -1, -1, -1, -1 };
        tmp += fx1->ChannelToPgid(7);
        tmp += fx1->CreatePgid("p3");
        MsdChannelIterator i(tmp);
        int n = 0;
        for (i.Start(); !i.Done(); i.Next()) {
            idx = (i.PinIndex() * 4) + (i.Site() - 1);
            expected = chanOrder[idx];
            sprintf(buf, "MsdChannelIterator mixed pgid test \"ch7, p3\" pin index %d site %d", i.PinIndex(), i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdChannelIterator mixed pgid test \"ch7, p3\" number of iterations");
        TestInt(0, buf, n, numSites + 1);

    }

    // ----------------------------------------------------------------
    // pin + pin + pin group
    // ----------------------------------------------------------------
    tmp = MSDCreateTmpPgid();
    {
        int chanOrder[256] = { 2, 18, 34, 50,  0, 16, 32, 48,
                              15, 31, 47, 63, 14, 30, 46, 62,
                              -1, -1, -1, -1, -1, -1, -1, -1,
                              -1, -1, -1, -1, -1, -1, -1, -1 };
        tmp += fx1->CreatePgid("p3");
        tmp += fx1->CreatePgid("p1");
        tmp += fx1->CreatePgid("p16p15");
        MsdChannelIterator i(tmp);
        int n = 0;
        for (i.Start(); !i.Done(); i.Next()) {
            idx = (i.PinIndex() * 4) + (i.Site() - 1);
            expected = chanOrder[idx];
            sprintf(buf, "MsdChannelIterator mixed pgid test \"p3, p1, p16p15\" pin index %d site %d", i.PinIndex(), i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdChannelIterator mixed pgid test \"p3, p1, p16p15\" number of iterations");
        TestInt(0, buf, n, 4 * numSites);

    }

    // ----------------------------------------------------------------
    // pin group + pin + pin group
    // ----------------------------------------------------------------
    tmp = MSDCreateTmpPgid();
    {
        int chanOrder[256] = { 0, 16, 32, 48, 1, 17, 33, 49,
                               2, 18, 34, 50, 5, 21, 37, 53,
                              15, 31, 47, 63, 14, 30, 46, 62,
                              -1, -1, -1, -1, -1, -1, -1, -1,
                              -1, -1, -1, -1, -1, -1, -1, -1 };

        tmp += fx1->CreatePgid("p1p3");
        tmp += fx1->CreatePgid("p6");
        tmp += fx1->CreatePgid("p16p15");
        MsdChannelIterator i(tmp);
        int n = 0;
        for (i.Start(); !i.Done(); i.Next()) {
            idx = (i.PinIndex() * 4) + (i.Site() - 1);
            expected = chanOrder[idx];
            sprintf(buf, "MsdChannelIterator mixed pgid test \"p1p3, p6, p16p15\" pin index %d site %d", i.PinIndex(), i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdChannelIterator mixed pgid test \"p1p3, p6, p16p15\" number of iterations");
        TestInt(0, buf, n, 6 * numSites);

    }

    // ----------------------------------------------------------------
    // pin group + channel
    // ----------------------------------------------------------------
    tmp = MSDCreateTmpPgid();
    {
        int chanOrder[256] = { 0, 16, 32, 48, 1, 17, 33, 49,
                               2, 18, 34, 50, 3, 19, 35, 51,
                              62, 62, 62, 62, -1, -1, -1, -1,
                              -1, -1, -1, -1, -1, -1, -1, -1,
                              -1, -1, -1, -1, -1, -1, -1, -1 };

        tmp += fx1->CreatePgid("p1p4");
        tmp += fx1->ChannelToPgid(62);
        MsdChannelIterator i(tmp);
        int n = 0;
        for (i.Start(); !i.Done(); i.Next()) {
            idx = (i.PinIndex() * 4) + (i.Site() - 1);
            expected = chanOrder[idx];
            sprintf(buf, "MsdChannelIterator mixed pgid test \"p1p4, ch62\" pin index %d site %d", i.PinIndex(), i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdChannelIterator mixed pgid test \"p1p4, ch62\" number of iterations");
        TestInt(0, buf, n, 4 * numSites + 1);
    }

    // ----------------------------------------------------------------
    // channel + pin group
    // ----------------------------------------------------------------
    tmp = MSDCreateTmpPgid();
    {
        int chanOrder[256] = {41, 41, 41, 41, 15, 31, 47, 63, 
                              14, 30, 46, 62, 13, 29, 45, 61,
                              -1, -1, -1, -1, -1, -1, -1, -1,
                              -1, -1, -1, -1, -1, -1, -1, -1 };

        tmp += fx1->ChannelToPgid(41);
        tmp += fx1->CreatePgid("p16p14");
        MsdChannelIterator i(tmp);
        int n = 0;
        for (i.Start(); !i.Done(); i.Next()) {
            idx = (i.PinIndex() * 4) + (i.Site() - 1);
            expected = chanOrder[idx];
            sprintf(buf, "MsdChannelIterator mixed pgid test \"ch41, p16p14\" pin index %d site %d", i.PinIndex(), i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdChannelIterator mixed pgid test \"ch41, p16p14\" number of iterations");
        TestInt(0, buf, n, 3 * numSites + 1);
    }

    // ----------------------------------------------------------------
    // channel + pin + pin group
    // ----------------------------------------------------------------
    tmp = MSDCreateTmpPgid();
    {
        int chanOrder[256] = {20, 20, 20, 20,  0, 16, 32, 48,
                              15, 31, 47, 63, 14, 30, 46, 62, 
                              13, 29, 45, 61, -1, -1, -1, -1,
                              -1, -1, -1, -1, -1, -1, -1, -1 };

        tmp += fx1->ChannelToPgid(20);
        tmp += fx1->CreatePgid("p1");
        tmp += fx1->CreatePgid("p16p14");
        MsdChannelIterator i(tmp);
        int n = 0;
        for (i.Start(); !i.Done(); i.Next()) {
            idx = (i.PinIndex() * 4) + (i.Site() - 1);
            expected = chanOrder[idx];
            sprintf(buf, "MsdChannelIterator mixed pgid test \"ch20, p1, p16p14\" pin index %d site %d", i.PinIndex(), i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdChannelIterator mixed pgid test \"ch20, p1, p16p14\" number of iterations");
        TestInt(0, buf, n, 4 * numSites + 1);
    }

    // ----------------------------------------------------------------
    // pin group + channel + pin
    // ----------------------------------------------------------------
    tmp = MSDCreateTmpPgid();
    {
        int chanOrder[256] = { 0, 16, 32, 48,  1, 17, 33, 49,
                              23, 23, 23, 23, 15, 31, 47, 63,
                              -1, -1, -1, -1, -1, -1, -1, -1,
                              -1, -1, -1, -1, -1, -1, -1, -1 };

        tmp += fx1->CreatePgid("p1p2");
        tmp += fx1->ChannelToPgid(23);
        tmp += fx1->CreatePgid("p16");
        MsdChannelIterator i(tmp);
        int n = 0;
        for (i.Start(); !i.Done(); i.Next()) {
            idx = (i.PinIndex() * 4) + (i.Site() - 1);
            expected = chanOrder[idx];
            sprintf(buf, "MsdChannelIterator mixed pgid test \"p1p2, ch23, p16\" pin index %d site %d", i.PinIndex(), i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdChannelIterator mixed pgid test \"p1p2, ch23, p16\" number of iterations");
        TestInt(0, buf, n, 3 * numSites + 1);
    }

    // ----------------------------------------------------------------
    // pin + pin + pin group + channel
    // ----------------------------------------------------------------
    tmp = MSDCreateTmpPgid();
    {
        int chanOrder[256] = { 3, 19, 35, 51,  5, 21, 37, 53,
                               0, 16, 32, 48,  1, 17, 33, 49,
                               2, 18, 34, 50, 45, 45, 45, 45,
                              -1, -1, -1, -1, -1, -1, -1, -1 };

        tmp += fx1->CreatePgid("p4");
        tmp += fx1->CreatePgid("p6");
        tmp += fx1->CreatePgid("p1p3");
        tmp += fx1->ChannelToPgid(45);
        MsdChannelIterator i(tmp);
        int n = 0;
        for (i.Start(); !i.Done(); i.Next()) {
            idx = (i.PinIndex() * 4) + (i.Site() - 1);
            expected = chanOrder[idx];
            sprintf(buf, "MsdChannelIterator mixed pgid test \"p4, p6, p1p3, ch45\" pin index %d site %d", i.PinIndex(), i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdChannelIterator mixed pgid test \"p4, p6, p1p3, ch45\" number of iterations");
        TestInt(0, buf, n, 5 * numSites + 1);
    }

}

extern "C" TESTAPP_API void ChannelIteratorMissingPinsTest()
{
    char buf[512];

    ev_SiteInfo actSites(MSDGetSiteInfo(MSD_ACTIVE_SITES));
    int numSites = actSites.NumberOfSites();
    int expected;
    int idx = -1;

    // ----------------------------------------------------------------
    // Pins 17 - 32
    // ----------------------------------------------------------------
    EV_Pgid tmp = fx1->CreatePgid("b17b32");
    {
        // this pin group should be treated as empty
        MsdChannelIterator i(tmp);
        int n = 0;
        expected = -1;
        for (i.Start(); !i.Done(); i.Next()) {
            sprintf(buf, "MsdChannelIterator pin group test \"b17b32\" pin index %d site %d", i.PinIndex(), i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdChannelIterator pin group test \"b17b32\" number of iterations");
        TestInt(0, buf, n, 0);
    }

    // ----------------------------------------------------------------
    // Pins 1 - 17
    // ----------------------------------------------------------------
    tmp = fx1->CreatePgid("b1b17");
    {
        MsdChannelIterator i(tmp);
        int n = 0;
        expected = -1;
        for (i.Start(); !i.Done(); i.Next()) {
            expected = i.PinIndex() < 16 ? i.PinIndex() + 16 * (i.Site() - 1) : -1;
            sprintf(buf, "MsdChannelIterator pin group test \"b1b17\" pin index %d site %d", i.PinIndex(), i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdChannelIterator pin group test \"b1b17\" number of iterations");
        TestInt(0, buf, n, 16 * numSites);
    }

    // ----------------------------------------------------------------
    // Pins 1 - 32
    // ----------------------------------------------------------------
    tmp = fx1->CreatePgid("b1b32");
    {
        MsdChannelIterator i(tmp);
        int n = 0;
        for (i.Start(); !i.Done(); i.Next()) {
            expected = i.PinIndex() < 16 ? i.PinIndex() + 16 * (i.Site() - 1) : -1;
            sprintf(buf, "MsdChannelIterator pin group test \"b1b32\" pin index %d site %d", i.PinIndex(), i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdChannelIterator pin group test \"b1b32\" number of iterations");
        TestInt(0, buf, n, 16 * numSites);
    }

    // ----------------------------------------------------------------
    // Pins 2, 17, 5, 32
    // ----------------------------------------------------------------
    tmp = fx1->CreatePgid("b2b17b5b32");
    {
        MsdChannelIterator i(tmp);
        int pinOrder[16] = { 2, 5, -1, -1,   -1, -1, -1, -1,   -1, -1, -1, -1,   -1, -1, -1, -1};
        int n = 0;
        for (i.Start(); !i.Done(); i.Next()) {
            expected = pinOrder[i.PinIndex()] - 1 + 16 * (i.Site() - 1);
            sprintf(buf, "MsdChannelIterator pin group test \"b2b17b5b32\" pin index %d site %d", i.PinIndex(), i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdChannelIterator pin group test \"b2b17b5b32\" number of iterations");
        TestInt(0, buf, n, 2 * numSites);
    }

}

extern "C" TESTAPP_API void ChannelIteratorDuplicateTest()
{
    char buf[512];

    ev_SiteInfo actSites(MSDGetSiteInfo(MSD_ACTIVE_SITES));
    int numSites = actSites.NumberOfSites();
    int expected;
    EV_Pgid tmp;

    // ----------------------------------------------------------
    // Adding separate pins
    // ----------------------------------------------------------
    tmp = MSDCreateTmpPgid();
    {
        tmp += fx1->CreatePgid("p1");
        tmp += fx1->CreatePgid("p3");
        tmp += fx1->CreatePgid("p1");
        tmp += fx1->CreatePgid("p4");
        tmp += fx1->CreatePgid("p3");
        int pinOrder[16] = {1, 3, 4, -1,  -1, -1, -1, -1,  -1, -1, -1, -1,   -1, -1, -1, -1};

        MsdChannelIterator i(tmp);
        int n = 0;
        for (i.Start(); !i.Done(); i.Next()) {
            expected = pinOrder[i.PinIndex()] > 0 ? pinOrder[i.PinIndex()] - 1 + 16 * (i.Site() - 1) : -1;
            sprintf(buf, "MsdChannelIterator duplicate test \"p1,p3,p1,p4,p3\" pin index %d site %d", i.PinIndex(), i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdChannelIterator duplicate test \"p1,p3,p1,p4,p3\" number of iterations");
        TestInt(0, buf, n, 3 * numSites);
    }

    // ----------------------------------------------------------
    // Adding separate pins to pin group
    // ----------------------------------------------------------
    tmp = MSDCreateTmpPgid();
    {
        tmp += fx1->CreatePgid("p1p3");
        tmp += fx1->CreatePgid("p3");
        tmp += fx1->CreatePgid("p1");
        tmp += fx1->CreatePgid("p7");
        tmp += fx1->CreatePgid("p3");
        tmp += fx1->CreatePgid("p5");
        int pinOrder[16] = {1, 2, 3, 7, 5, -1, -1, -1,  -1, -1, -1, -1,   -1, -1, -1, -1};

        MsdChannelIterator i(tmp);
        int n = 0;
        for (i.Start(); !i.Done(); i.Next()) {
            expected = pinOrder[i.PinIndex()] > 0 ? pinOrder[i.PinIndex()] - 1 + 16 * (i.Site() - 1) : -1;
            sprintf(buf, "MsdChannelIterator duplicate test \"p1p3,p3,p1,p7,p3,p5\" pin index %d site %d", i.PinIndex(), i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdChannelIterator duplicate test \"p1p3,p3,p1,p7,p3,p5\" number of iterations");
        TestInt(0, buf, n, 5 * numSites);
    }

    // ----------------------------------------------------------
    // Adding pin groups
    // ----------------------------------------------------------
    tmp = MSDCreateTmpPgid();
    {
        tmp += fx1->CreatePgid("p1p12");
        tmp += fx1->CreatePgid("p1p10");
        tmp += fx1->CreatePgid("p16p7");
        int pinOrder[64] = { 1,  2,  3,  4,     5,  6,  7,  8,    9, 10, 11, 12,    16, 15, 14, 13, 
                            -1, -1, -1, -1,    -1, -1, -1, -1,   -1, -1, -1, -1,    -1, -1, -1, -1,
                            -1, -1, -1, -1,    -1, -1, -1, -1,   -1, -1, -1, -1,    -1, -1, -1, -1,
                            -1, -1, -1, -1,    -1, -1, -1, -1,   -1, -1, -1, -1,    -1, -1, -1, -1 };

        MsdChannelIterator i(tmp);
        int n = 0;
        for (i.Start(); !i.Done(); i.Next()) {
            expected = pinOrder[i.PinIndex()] > 0 ? pinOrder[i.PinIndex()] - 1 + 16 * (i.Site() - 1) : -1;
            sprintf(buf, "MsdChannelIterator duplicate test \"p1p12,p1p10,p16p7\" pin index %d site %d", i.PinIndex(), i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdChannelIterator duplicate test \"p1p12,p1p10,p16p7\" number of iterations");
        TestInt(0, buf, n, 16 * numSites);
    }

    // ----------------------------------------------------------
    // Single channels
    // ----------------------------------------------------------
    tmp = MSDCreateTmpPgid();
    {
        tmp += fx1->ChannelToPgid(17);
        tmp += fx1->ChannelToPgid(23);
        tmp += fx1->ChannelToPgid(16);
        tmp += fx1->ChannelToPgid(17);
        tmp += fx1->ChannelToPgid(23);
        tmp += fx1->ChannelToPgid(19);
        int chanOrder[64] = { 17, 23, 16, 19,    -1, -1, -1, -1,   -1, -1, -1, -1,    -1, -1, -1, -1, 
                              -1, -1, -1, -1,    -1, -1, -1, -1,   -1, -1, -1, -1,    -1, -1, -1, -1,
                              -1, -1, -1, -1,    -1, -1, -1, -1,   -1, -1, -1, -1,    -1, -1, -1, -1,
                              -1, -1, -1, -1,    -1, -1, -1, -1,   -1, -1, -1, -1,    -1, -1, -1, -1 };

        MsdChannelIterator i(tmp);
        int n = 0;
        for (i.Start(); !i.Done(); i.Next()) {
            expected = chanOrder[i.PinIndex()];
            sprintf(buf, "MsdChannelIterator duplicate test \"ch17,ch23,ch16,ch17,ch23,ch19\" pin index %d site %d", i.PinIndex(), i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdChannelIterator duplicate test \"ch17,ch23,ch16,ch17,ch23,ch19\" number of iterations");
        TestInt(0, buf, n, 4);
    }

    // ----------------------------------------------------------
    // Channel groups
    // ----------------------------------------------------------
    tmp = MSDCreateTmpPgid();
    {
        EV_Pgid tmp1 = MSDCreateTmpPgid();
        tmp1 += fx1->ChannelToPgid(0);
        tmp1 += fx1->ChannelToPgid(1);
        tmp1 += fx1->ChannelToPgid(2);
        tmp1 += fx1->ChannelToPgid(3);
        tmp1 += fx1->ChannelToPgid(4);

        EV_Pgid tmp2 = MSDCreateTmpPgid();
        tmp2 += fx1->ChannelToPgid(6);
        tmp2 += fx1->ChannelToPgid(5);
        tmp2 += fx1->ChannelToPgid(4);
        tmp2 += fx1->ChannelToPgid(3);
        tmp2 += fx1->ChannelToPgid(2);

        tmp += tmp1;
        tmp += tmp2;
        int chanOrder[64] = {  0,  1,  2,  3,     4,  6,  5, -1,   -1, -1, -1, -1,    -1, -1, -1, -1, 
                              -1, -1, -1, -1,    -1, -1, -1, -1,   -1, -1, -1, -1,    -1, -1, -1, -1,
                              -1, -1, -1, -1,    -1, -1, -1, -1,   -1, -1, -1, -1,    -1, -1, -1, -1,
                              -1, -1, -1, -1,    -1, -1, -1, -1,   -1, -1, -1, -1,    -1, -1, -1, -1 };

        MsdChannelIterator i(tmp);
        int n = 0;
        for (i.Start(); !i.Done(); i.Next()) {
            expected = chanOrder[i.PinIndex()];
            sprintf(buf, "MsdChannelIterator duplicate test \"ch0ch4,ch6ch2\" pin index %d site %d", i.PinIndex(), i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdChannelIterator duplicate test \"ch0ch4,ch6ch2\" number of iterations");
        TestInt(0, buf, n, 7);
    }

    // ----------------------------------------------------------
    // Adding single channels to pins
    // Peculiar behavior - single channels are added to group even if
    // they are already included in previously added pins.
    // ----------------------------------------------------------
    tmp = MSDCreateTmpPgid();
    {
        tmp += fx1->CreatePgid("p1");
        tmp += fx1->CreatePgid("p2");
        tmp += fx1->CreatePgid("p1");  // ignored
        tmp += fx1->ChannelToPgid(0);  // NOT ignored, although already included in p1
        tmp += fx1->ChannelToPgid(16); // NOT ignored, although already included in p1
        tmp += fx1->ChannelToPgid(5);
        tmp += fx1->ChannelToPgid(16); // ignored
        tmp += fx1->ChannelToPgid(0);  // ignored
        tmp += fx1->ChannelToPgid(33); // NOT ignored, although already included in p1

        int chanOrder[64] = {  0, 16, 32, 48,     1, 17, 33, 49,    0,  0,  0,  0,    16, 16, 16, 16, 
                               5,  5,  5,  5,    33, 33, 33, 33,   -1, -1, -1, -1,    -1, -1, -1, -1,
                              -1, -1, -1, -1,    -1, -1, -1, -1,   -1, -1, -1, -1,    -1, -1, -1, -1,
                              -1, -1, -1, -1,    -1, -1, -1, -1,   -1, -1, -1, -1,    -1, -1, -1, -1 };

        MsdChannelIterator i(tmp);
        int n = 0;
        for (i.Start(); !i.Done(); i.Next()) {
            expected = chanOrder[i.PinIndex() * 4 + i.Site() - 1];
            sprintf(buf, "MsdChannelIterator duplicate test \"p1,p2,p1,ch0,ch16,ch5,ch16,ch0,ch33\" pin index %d site %d", i.PinIndex(), i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdChannelIterator duplicate test \"p1,p2,p1,ch0,ch16,ch5,ch16,ch0,ch33\" number of iterations");
        TestInt(0, buf, n, 2 * numSites + 4);
    }

    // ----------------------------------------------------------
    // Adding pins and single channels to pin group
    // Peculiar behavior - single channels are added to group even if
    // they are already included in previously added pins.
    // ----------------------------------------------------------
    tmp = MSDCreateTmpPgid();
    {
        tmp += fx1->CreatePgid("p1p5");
        tmp += fx1->CreatePgid("p2");  // ignored
        tmp += fx1->CreatePgid("p4");  // ignored
        tmp += fx1->CreatePgid("p16");
        tmp += fx1->ChannelToPgid(0);  // NOT ignored, although already included in p1
        tmp += fx1->ChannelToPgid(16); // NOT ignored, although already included in p1
        tmp += fx1->ChannelToPgid(5);
        tmp += fx1->ChannelToPgid(16); // ignored
        tmp += fx1->ChannelToPgid(0);  // ignored
        tmp += fx1->ChannelToPgid(33); // NOT ignored, although already included in p1

        int chanOrder[64] = {  0, 16, 32, 48,     1, 17, 33, 49,   2, 18, 34, 50,     3, 19, 35, 51,    
                               4, 20, 36, 52,    15, 31, 47, 63,    0,  0,  0,  0,    16, 16, 16, 16,
                               5,  5,  5,  5,    33, 33, 33, 33,   -1, -1, -1, -1,    -1, -1, -1, -1,
                              -1, -1, -1, -1,    -1, -1, -1, -1,   -1, -1, -1, -1,    -1, -1, -1, -1 };

        MsdChannelIterator i(tmp);
        int n = 0;
        for (i.Start(); !i.Done(); i.Next()) {
            expected = chanOrder[i.PinIndex() * 4 + i.Site() - 1];
            sprintf(buf, "MsdChannelIterator duplicate test \"p1p5,p2,p4,p16,ch0,ch16,ch5,ch16,ch0,ch33\" pin index %d site %d", i.PinIndex(), i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdChannelIterator duplicate test \"p1p5,p2,p4,p16,ch0,ch16,ch5,ch16,ch0,ch33\" number of iterations");
        TestInt(0, buf, n, 6 * numSites + 4);
    }

}

