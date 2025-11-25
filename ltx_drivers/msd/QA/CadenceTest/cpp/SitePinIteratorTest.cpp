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

extern "C" TESTAPP_API void SitePinIteratorPinTest()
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

    int expected;
    int expSite, expPin;
    EV_Pgid tmp;

    // ----------------------------------------------------------------
    // Test EV_Pgid::NIL
    // ----------------------------------------------------------------
    {
        MsdSitePinIterator i(EV_Pgid::NIL);
        int n = 0;
        for (i.Start(); !i.Done(); i.Next()) {
            // pin 1 is defined as {0,16,32,48} in PackageTool
            expected = -1111111;
            sprintf(buf, "MsdSitePinIterator pin test \"EV_Pgid::NIL\" site %d", i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdSitePinIterator pin test \"EV_Pgid::NIL\" number of iterations");
        TestInt(0, buf, n, 0);
    }

    // ----------------------------------------------------------------
    // Test TR_NULL_PIN
    // ----------------------------------------------------------------
    {
        tmp = TR_NULL_PIN;
        MsdSitePinIterator i(tmp);
        int n = 0;
        for (i.Start(); !i.Done(); i.Next()) {
            // pin 1 is defined as {0,16,32,48} in PackageTool
            expected = -1111111;
            sprintf(buf, "MsdSitePinIterator pin test \"TR_NULL_PIN\" site %d", i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdSitePinIterator pin test \"TR_NULL_PIN\" number of iterations");
        TestInt(0, buf, n, 0);
    }

    // ----------------------------------------------------------------
    // Test single pin
    // ----------------------------------------------------------------
    EV_Pgid p1 = fx1->CreatePgid("p1");
    {
        MsdSitePinIterator i(p1);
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

            expected = 16 * (i.Site() - 1);
            sprintf(buf, "MsdSitePinIterator pin test \"p1\" site %d channel", i.Site());
            TestInt(0, buf, i.Channel(), expected);

            n++;
        }
        sprintf(buf, "MsdSitePinIterator pin test \"p1\" number of iterations");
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
            MsdSitePinIterator i(tmp);
            int n = 0;
            for (i.Start(); !i.Done(); i.Next()) {
                expSite = actSiteList[n / numPins];
                sprintf(buf, "MsdSitePinIterator pin test \"p1..%s\" iteration %d expected site", pinName, n);
                TestInt(0, buf, i.Site(), expSite);

                expPin = n % numPins;
                sprintf(buf, "MsdSitePinIterator pin test \"p1..%s\" iteration %d expected pin index", pinName, n);
                TestInt(0, buf, i.PinIndex(), expPin);

                sprintf(buf, "MsdSitePinIterator pin test \"p1..%s\" iteration %d expected chan index", pinName, n);
                TestInt(0, buf, i.ChanIndex(), n);

                // pin 1 is defined as {0,16,32,48} in PackageTool
                expected = i.PinIndex() + 16 * (i.Site() - 1);
                sprintf(buf, "MsdSitePinIterator pin test \"p1..%s\" pin index %d site %d", pinName, i.PinIndex(), i.Site());
                TestInt(0, buf, i.Channel(), expected);
                n++;
            }
            sprintf(buf, "MsdSitePinIterator pin test \"p1..%s\" number of iterations", pinName);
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
        MsdSitePinIterator i(tmp);
        for (i.Start(); !i.Done(); i.Next()) {
            TestResult(0, "MsdSitePinIterator clear pgid iteration", false);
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
        MsdSitePinIterator i(tmp);
        int n = 0;
        int numPins = 16;
        for (i.Start(); !i.Done(); i.Next()) {
            expSite = actSiteList[n / numPins];
            sprintf(buf, "MsdSitePinIterator pin test \"p16..p1\" iteration %d expected site", n);
            TestInt(0, buf, i.Site(), expSite);

            expPin = n % numPins;
            sprintf(buf, "MsdSitePinIterator pin test \"p16..p1\" iteration %d expected pin index", n);
            TestInt(0, buf, i.PinIndex(), expPin);

            sprintf(buf, "MsdSitePinIterator pin test \"p16..p1\" iteration %d expected chan index", n);
            TestInt(0, buf, i.ChanIndex(), n);

            // pin 1 is defined as {0,16,32,48} in PackageTool
            expected = 15 - i.PinIndex() + 16 * (i.Site() - 1);
            sprintf(buf, "MsdSitePinIterator pin test \"p16..p1\" pin index %d site %d", i.PinIndex(), i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdSitePinIterator pin test \"p16..p1\" number of iterations");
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
        MsdSitePinIterator i(tmp);
        int n = 0;
        int numPins = 16;
        for (i.Start(); !i.Done(); i.Next()) {
            expSite = actSiteList[n / numPins];
            sprintf(buf, "MsdSitePinIterator pin test \"%s\" iteration %d expected site", pinListStr, n);
            TestInt(0, buf, i.Site(), expSite);

            expPin = n % numPins;
            sprintf(buf, "MsdSitePinIterator pin test \"%s\" iteration %d expected pin index", pinListStr, n);
            TestInt(0, buf, i.PinIndex(), expPin);

            sprintf(buf, "MsdSitePinIterator pin test \"%s\" iteration %d expected chan index", pinListStr, n);
            TestInt(0, buf, i.ChanIndex(), n);

            // pin 1 is defined as {0,16,32,48} in PackageTool
            expected = pinOrder[i.PinIndex()] - 1 + 16 * (i.Site() - 1);
            sprintf(buf, "MsdSitePinIterator pin test \"%s\" pin index %d site %d", pinListStr, i.PinIndex(), i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdSitePinIterator pin test \"%s\" number of iterations", pinListStr);
        TestInt(0, buf, n, 16 * numSites);
    }
}

extern "C" TESTAPP_API void SitePinIteratorChanTest()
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
    int expected = 3;
    int expPin, expSite;
    EV_Pgid tmp = fx1->ChannelToPgid(expected);

    {
        MsdSitePinIterator i(tmp);
        int n = 0;
        for (i.Start(); !i.Done(); i.Next()) {
            expSite = actSiteList[n];
            sprintf(buf, "MsdSitePinIterator channel %d iteration %d expected site", expected, n);
            TestInt(0, buf, i.Site(), expSite);

            expPin = 0;
            sprintf(buf, "MsdSitePinIterator channel %d iteration %d expected pin index", expected, n);
            TestInt(0, buf, i.PinIndex(), expPin);

            sprintf(buf, "MsdSitePinIterator channel %d iteration %d expected chan index", expected, n);
            TestInt(0, buf, i.ChanIndex(), n);

            // pin 1 is defined as {0,16,32,48} in PackageTool
            sprintf(buf, "MsdSitePinIterator channel %d test site %d", expected, i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdSitePinIterator channel %d test number of iterations", expected);
        TestInt(0, buf, n, 1);
    }

    // ----------------------------------------------------------------
    // Channel list pgid
    // ----------------------------------------------------------------
    tmp = MSDCreateTmpPgid();
    for (int numChans = 1; numChans < 5; numChans++) {
        tmp += fx1->ChannelToPgid(numChans - 1);
        {
            MsdSitePinIterator i(tmp);
            int n = 0;
            for (i.Start(); !i.Done(); i.Next()) {
                expSite = actSiteList[n / numChans];
                sprintf(buf, "MsdSitePinIterator channels 0..%d iteration %d expected site", (numChans - 1), n);
                TestInt(0, buf, i.Site(), expSite);

                expPin = n % numChans;
                sprintf(buf, "MsdSitePinIterator channels 0..%d iteration %d expected pin index", (numChans - 1), n);
                TestInt(0, buf, i.PinIndex(), expPin);

                sprintf(buf, "MsdSitePinIterator channels 0..%d iteration %d expected chan index", (numChans - 1), n);
                TestInt(0, buf, i.ChanIndex(), n);

                // pin 1 is defined as {0,16,32,48} in PackageTool
                expected = i.PinIndex();
                sprintf(buf, "MsdSitePinIterator channels 0..%d test site %d", (numChans - 1), i.Site());
                TestInt(0, buf, i.Channel(), expected);
                n++;
            }
            sprintf(buf, "MsdSitePinIterator channels 0..%d test number of iterations", (numChans - 1));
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
            int numChans = (27 - lastChan) / 3 + 1;
            for (i.Start(); !i.Done(); i.Next()) {
                expSite = actSiteList[n / numChans];
                sprintf(buf, "MsdSitePinIterator channels 27..%d iteration %d expected site", lastChan, n);
                TestInt(0, buf, i.Site(), expSite);

                expPin = n % numChans;
                sprintf(buf, "MsdSitePinIterator channels 27..%d iteration %d expected pin index", lastChan, n);
                TestInt(0, buf, i.PinIndex(), expPin);

                sprintf(buf, "MsdSitePinIterator channels 27..%d iteration %d expected chan index", lastChan, n);
                TestInt(0, buf, i.ChanIndex(), n);

                // pin 1 is defined as {0,16,32,48} in PackageTool
                expected = 27 - i.PinIndex() * 3;
                sprintf(buf, "MsdSitePinIterator channels 27..%d test site %d", lastChan, i.Site());
                TestInt(0, buf, i.Channel(), expected);
                n++;
            }
            sprintf(buf, "MsdSitePinIterator channels 27..%d test number of iterations", lastChan);
            TestInt(0, buf, n, numChans);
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
        int numChans = 32;
        for (i.Start(); !i.Done(); i.Next()) {
            expSite = actSiteList[n / numChans];
            sprintf(buf, "MsdSitePinIterator random chan list iteration %d expected site", n);
            TestInt(0, buf, i.Site(), expSite);

            expPin = n % numChans;
            sprintf(buf, "MsdSitePinIterator random chan list iteration %d expected pin index", n);
            TestInt(0, buf, i.PinIndex(), expPin);

            sprintf(buf, "MsdSitePinIterator random chan list iteration %d expected chan index", n);
            TestInt(0, buf, i.ChanIndex(), n);

            // pin 1 is defined as {0,16,32,48} in PackageTool
            expected = chanOrder[i.PinIndex()];
            sprintf(buf, "MsdSitePinIterator random chan list test pin index %d site %d", i.PinIndex(), i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdSitePinIterator random chan list test number of iterations");
        TestInt(0, buf, n, numChans);
    }
}

extern "C" TESTAPP_API void SitePinIteratorPinGroupTest()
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
            MsdSitePinIterator i(tmp);
            int n = 0;
            for (i.Start(); !i.Done(); i.Next()) {
                expSite = actSiteList[n / numPins];
                sprintf(buf, "MsdSitePinIterator pin group test \"%s\" iteration %d expected site", groupName, n);
                TestInt(0, buf, i.Site(), expSite);

                expPin = n % numPins;
                sprintf(buf, "MsdSitePinIterator pin group test \"%s\" iteration %d expected pin index", groupName, n);
                TestInt(0, buf, i.PinIndex(), expPin);

                sprintf(buf, "MsdSitePinIterator pin group test \"%s\" iteration %d expected chan index", groupName, n);
                TestInt(0, buf, i.ChanIndex(), n);

                // pin 1 is defined as {0,16,32,48} in PackageTool
                expected = i.PinIndex() + 16 * (i.Site() - 1);
                sprintf(buf, "MsdSitePinIterator pin group test \"%s\" pin index %d site %d", groupName, i.PinIndex(), i.Site());
                TestInt(0, buf, i.Channel(), expected);
                n++;
            }
            sprintf(buf, "MsdSitePinIterator pin group test \"%s\" number of iterations", groupName);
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
            MsdSitePinIterator i(tmp);
            int n = 0;
            int numPins = 17 - lastPin;
            for (i.Start(); !i.Done(); i.Next()) {
                expSite = actSiteList[n / numPins];
                sprintf(buf, "MsdSitePinIterator pin group test \"%s\" iteration %d expected site", groupName, n);
                TestInt(0, buf, i.Site(), expSite);

                expPin = n % numPins;
                sprintf(buf, "MsdSitePinIterator pin group test \"%s\" iteration %d expected pin index", groupName, n);
                TestInt(0, buf, i.PinIndex(), expPin);

                sprintf(buf, "MsdSitePinIterator pin group test \"%s\" iteration %d expected chan index", groupName, n);
                TestInt(0, buf, i.ChanIndex(), n);

                // pin 1 is defined as {0,16,32,48} in PackageTool
                expected = 15 - i.PinIndex() + 16 * (i.Site() - 1);
                sprintf(buf, "MsdSitePinIterator pin group test \"%s\" pin index %d site %d", groupName, i.PinIndex(), i.Site());
                TestInt(0, buf, i.Channel(), expected);
                n++;
            }
            sprintf(buf, "MsdSitePinIterator pin group test \"%s\" number of iterations", groupName);
            TestInt(0, buf, n, numPins * numSites);
        }
    }

    // ----------------------------------------------------------------
    // Random pin group
    // ----------------------------------------------------------------
    int pinOrder[16] = {4,13,3,16,15,1,7,5,11,10,9,6,8,12,2,14};
    tmp = fx1->CreatePgid("r16");
    {
        MsdSitePinIterator i(tmp);
        int n = 0;
        int numPins = 16;
        for (i.Start(); !i.Done(); i.Next()) {
            expSite = actSiteList[n / numPins];
            sprintf(buf, "MsdSitePinIterator pin group test \"%s\" iteration %d expected site", groupName, n);
            TestInt(0, buf, i.Site(), expSite);

            expPin = n % numPins;
            sprintf(buf, "MsdSitePinIterator pin group test \"%s\" iteration %d expected pin index", groupName, n);
            TestInt(0, buf, i.PinIndex(), expPin);

            sprintf(buf, "MsdSitePinIterator pin group test \"%s\" iteration %d expected chan index", groupName, n);
            TestInt(0, buf, i.ChanIndex(), n);

            // pin 1 is defined as {0,16,32,48} in PackageTool
            expected = pinOrder[i.PinIndex()] - 1 + 16 * (i.Site() - 1);
            sprintf(buf, "MsdSitePinIterator pin group test \"r16\" pin index %d site %d", i.PinIndex(), i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdSitePinIterator pin group test \"r16\" number of iterations");
        TestInt(0, buf, n, numPins * numSites);
    }

    int pinOrder2[16] = {13,1,2,11,15,14,5,6,7,3,16,8,4,10,12,9};
    tmp = fx1->CreatePgid("r16_2");
    {
        MsdSitePinIterator i(tmp);
        int n = 0;
        int numPins = 16;
        for (i.Start(); !i.Done(); i.Next()) {
            expSite = actSiteList[n / numPins];
            sprintf(buf, "MsdSitePinIterator pin group test \"%s\" iteration %d expected site", groupName, n);
            TestInt(0, buf, i.Site(), expSite);

            expPin = n % numPins;
            sprintf(buf, "MsdSitePinIterator pin group test \"%s\" iteration %d expected pin index", groupName, n);
            TestInt(0, buf, i.PinIndex(), expPin);

            sprintf(buf, "MsdSitePinIterator pin group test \"%s\" iteration %d expected chan index", groupName, n);
            TestInt(0, buf, i.ChanIndex(), n);

            expected = pinOrder2[i.PinIndex()] - 1 + 16 * (i.Site() - 1);
            sprintf(buf, "MsdSitePinIterator pin group test \"r16_2\" pin index %d site %d", i.PinIndex(), i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdSitePinIterator pin group test \"r16_2\" number of iterations");
        TestInt(0, buf, n, numPins * numSites);
    }

}

extern "C" TESTAPP_API void SitePinIteratorMissingPinsTest()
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

    int expected, expPin, expSite;
    int idx = -1;

    // ----------------------------------------------------------------
    // Pins 17 - 32
    // ----------------------------------------------------------------
    EV_Pgid tmp = fx1->CreatePgid("b17b32");
    {
        // this pin group should be treated as empty
        MsdSitePinIterator i(tmp);
        int n = 0;
        expected = -1111111;
        for (i.Start(); !i.Done(); i.Next()) {
            sprintf(buf, "MsdSitePinIterator pin group test \"b17b32\" pin index %d site %d", i.PinIndex(), i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdSitePinIterator pin group test \"b17b32\" number of iterations");
        TestInt(0, buf, n, 0);
    }

    // ----------------------------------------------------------------
    // Pins 1 - 17
    // ----------------------------------------------------------------
    tmp = fx1->CreatePgid("b1b17");
    {
        MsdSitePinIterator i(tmp);
        int n = 0;
        int numPins = 16;
        expected = -1;
        for (i.Start(); !i.Done(); i.Next()) {
            expSite = actSiteList[n / numPins];
            sprintf(buf, "MsdSitePinIterator pin group test \"b1b17\" iteration %d expected site", n);
            TestInt(0, buf, i.Site(), expSite);

            expPin = n % numPins;
            sprintf(buf, "MsdSitePinIterator pin group test \"b1b17\" iteration %d expected pin index", n);
            TestInt(0, buf, i.PinIndex(), expPin);

            sprintf(buf, "MsdSitePinIterator pin group test \"b1b17\" iteration %d expected chan index", n);
            TestInt(0, buf, i.ChanIndex(), n);

            expected = i.PinIndex() < 16 ? i.PinIndex() + 16 * (i.Site() - 1) : -111111;
            sprintf(buf, "MsdSitePinIterator pin group test \"b1b17\" pin index %d site %d", i.PinIndex(), i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdSitePinIterator pin group test \"b1b17\" number of iterations");
        TestInt(0, buf, n, numPins * numSites);
    }

    // ----------------------------------------------------------------
    // Pins 1 - 32
    // ----------------------------------------------------------------
    tmp = fx1->CreatePgid("b1b32");
    {
        MsdSitePinIterator i(tmp);
        int n = 0;
        int numPins = 16;
        for (i.Start(); !i.Done(); i.Next()) {
            expSite = actSiteList[n / numPins];
            sprintf(buf, "MsdSitePinIterator pin group test \"b1b32\" iteration %d expected site", n);
            TestInt(0, buf, i.Site(), expSite);

            expPin = n % numPins;
            sprintf(buf, "MsdSitePinIterator pin group test \"b1b32\" iteration %d expected pin index", n);
            TestInt(0, buf, i.PinIndex(), expPin);

            sprintf(buf, "MsdSitePinIterator pin group test \"b1b32\" iteration %d expected chan index", n);
            TestInt(0, buf, i.ChanIndex(), n);

            expected = i.PinIndex() < 16 ? i.PinIndex() + 16 * (i.Site() - 1) : -111111;
            sprintf(buf, "MsdSitePinIterator pin group test \"b1b32\" pin index %d site %d", i.PinIndex(), i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdSitePinIterator pin group test \"b1b32\" number of iterations");
        TestInt(0, buf, n, numPins * numSites);
    }

    // ----------------------------------------------------------------
    // Pins 2, 17, 5, 32
    // ----------------------------------------------------------------
    tmp = fx1->CreatePgid("b2b17b5b32");
    {
        MsdSitePinIterator i(tmp);
        int pinOrder[16] = { 2, 5, -1, -1,   -1, -1, -1, -1,   -1, -1, -1, -1,   -1, -1, -1, -1};
        int n = 0;
        int numPins = 2;
        for (i.Start(); !i.Done(); i.Next()) {
            expSite = actSiteList[n / numPins];
            sprintf(buf, "MsdSitePinIterator pin group test \"b2b17b5b32\" iteration %d expected site", n);
            TestInt(0, buf, i.Site(), expSite);

            expPin = n % numPins;
            sprintf(buf, "MsdSitePinIterator pin group test \"b2b17b5b32\" iteration %d expected pin index", n);
            TestInt(0, buf, i.PinIndex(), expPin);

            sprintf(buf, "MsdSitePinIterator pin group test \"b2b17b5b32\" iteration %d expected chan index", n);
            TestInt(0, buf, i.ChanIndex(), n);

            expected = pinOrder[i.PinIndex()] - 1 + 16 * (i.Site() - 1);
            sprintf(buf, "MsdSitePinIterator pin group test \"b2b17b5b32\" pin index %d site %d", i.PinIndex(), i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdSitePinIterator pin group test \"b2b17b5b32\" number of iterations");
        TestInt(0, buf, n, numPins * numSites);
    }

}

extern "C" TESTAPP_API void SitePinIteratorDuplicateTest()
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

        MsdSitePinIterator i(tmp);
        int n = 0;
        int numPins = 3;
        for (i.Start(); !i.Done(); i.Next()) {
            expSite = actSiteList[n / numPins];
            sprintf(buf, "MsdSitePinIterator duplicate test \"p1,p3,p1,p4,p3\" iteration %d expected site", n);
            TestInt(0, buf, i.Site(), expSite);

            expPin = n % numPins;
            sprintf(buf, "MsdSitePinIterator duplicate test \"p1,p3,p1,p4,p3\" iteration %d expected pin index", n);
            TestInt(0, buf, i.PinIndex(), expPin);

            sprintf(buf, "MsdSitePinIterator duplicate test \"p1,p3,p1,p4,p3\" iteration %d expected chan index", n);
            TestInt(0, buf, i.ChanIndex(), n);

            expected = pinOrder[i.PinIndex()] > 0 ? pinOrder[i.PinIndex()] - 1 + 16 * (i.Site() - 1) : -11111;
            sprintf(buf, "MsdSitePinIterator duplicate test \"p1,p3,p1,p4,p3\" pin index %d site %d", i.PinIndex(), i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdSitePinIterator duplicate test \"p1,p3,p1,p4,p3\" number of iterations");
        TestInt(0, buf, n, numPins * numSites);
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

        MsdSitePinIterator i(tmp);
        int n = 0;
        int numPins = 5;
        for (i.Start(); !i.Done(); i.Next()) {
            expSite = actSiteList[n / numPins];
            sprintf(buf, "MsdSitePinIterator duplicate test \"p1p3,p3,p1,p7,p3,p5\" iteration %d expected site", n);
            TestInt(0, buf, i.Site(), expSite);

            expPin = n % numPins;
            sprintf(buf, "MsdSitePinIterator duplicate test \"p1p3,p3,p1,p7,p3,p5\" iteration %d expected pin index", n);
            TestInt(0, buf, i.PinIndex(), expPin);

            sprintf(buf, "MsdSitePinIterator duplicate test \"p1p3,p3,p1,p7,p3,p5\" iteration %d expected chan index", n);
            TestInt(0, buf, i.ChanIndex(), n);

            expected = pinOrder[i.PinIndex()] > 0 ? pinOrder[i.PinIndex()] - 1 + 16 * (i.Site() - 1) : -11111;
            sprintf(buf, "MsdSitePinIterator duplicate test \"p1p3,p3,p1,p7,p3,p5\" pin index %d site %d", i.PinIndex(), i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdSitePinIterator duplicate test \"p1p3,p3,p1,p7,p3,p5\" number of iterations");
        TestInt(0, buf, n, numPins * numSites);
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

        MsdSitePinIterator i(tmp);
        int n = 0;
        int numPins = 16;
        for (i.Start(); !i.Done(); i.Next()) {
            expSite = actSiteList[n / numPins];
            sprintf(buf, "MsdSitePinIterator duplicate test \"p1p12,p1p10,p16p7\" iteration %d expected site", n);
            TestInt(0, buf, i.Site(), expSite);

            expPin = n % numPins;
            sprintf(buf, "MsdSitePinIterator duplicate test \"p1p12,p1p10,p16p7\" iteration %d expected pin index", n);
            TestInt(0, buf, i.PinIndex(), expPin);

            sprintf(buf, "MsdSitePinIterator duplicate test \"p1p12,p1p10,p16p7\" iteration %d expected chan index", n);
            TestInt(0, buf, i.ChanIndex(), n);

            expected = pinOrder[i.PinIndex()] > 0 ? pinOrder[i.PinIndex()] - 1 + 16 * (i.Site() - 1) : -11111;
            sprintf(buf, "MsdSitePinIterator duplicate test \"p1p12,p1p10,p16p7\" pin index %d site %d", i.PinIndex(), i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdSitePinIterator duplicate test \"p1p12,p1p10,p16p7\" number of iterations");
        TestInt(0, buf, n, numPins * numSites);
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
        int numChans = 4;
        for (i.Start(); !i.Done(); i.Next()) {
            expSite = actSiteList[n / numChans];
            sprintf(buf, "MsdSitePinIterator duplicate test \"ch17,ch23,ch16,ch17,ch23,ch19\" iteration %d expected site", n);
            TestInt(0, buf, i.Site(), expSite);

            expPin = n % numChans;
            sprintf(buf, "MsdSitePinIterator duplicate test \"ch17,ch23,ch16,ch17,ch23,ch19\" iteration %d expected pin index", n);
            TestInt(0, buf, i.PinIndex(), expPin);

            sprintf(buf, "MsdSitePinIterator duplicate test \"ch17,ch23,ch16,ch17,ch23,ch19\" iteration %d expected chan index", n);
            TestInt(0, buf, i.ChanIndex(), n);

            expected = chanOrder[i.PinIndex()];
            sprintf(buf, "MsdSitePinIterator duplicate test \"ch17,ch23,ch16,ch17,ch23,ch19\" pin index %d site %d", i.PinIndex(), i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdSitePinIterator duplicate test \"ch17,ch23,ch16,ch17,ch23,ch19\" number of iterations");
        TestInt(0, buf, n, numChans);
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

        MsdSitePinIterator i(tmp);
        int n = 0;
        int numChans = 7;
        for (i.Start(); !i.Done(); i.Next()) {
            expSite = actSiteList[n / numChans];
            sprintf(buf, "MsdSitePinIterator duplicate test \"ch0ch4,ch6ch2\" iteration %d expected site", n);
            TestInt(0, buf, i.Site(), expSite);

            expPin = n % numChans;
            sprintf(buf, "MsdSitePinIterator duplicate test \"ch0ch4,ch6ch2\" iteration %d expected pin index", n);
            TestInt(0, buf, i.PinIndex(), expPin);

            sprintf(buf, "MsdSitePinIterator duplicate test \"ch0ch4,ch6ch2\" iteration %d expected chan index", n);
            TestInt(0, buf, i.ChanIndex(), n);

            expected = chanOrder[i.PinIndex()];
            sprintf(buf, "MsdSitePinIterator duplicate test \"ch0ch4,ch6ch2\" pin index %d site %d", i.PinIndex(), i.Site());
            TestInt(0, buf, i.Channel(), expected);
            n++;
        }
        sprintf(buf, "MsdSitePinIterator duplicate test \"ch0ch4,ch6ch2\" number of iterations");
        TestInt(0, buf, n, numChans);
    }
}

