/*************************************************************************\
* (c) Copyright 2016-2016, LTX-Credence Corporation                       *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
 *   writing by LTX-Credence, you have no license to use or exploit this   *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of LTX-Credence.           *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/

#ifndef RUNTIMEDATA_HXX
#include "RunTimeData.hxx"
#endif
#include <EVO_SyncReference.hxx>

#include "UnisonDriver.h"
#include "unit_test/LtxUtso.h"
#include "dev/unit_test/UTL_UnitTestUtilities.h"
#include "utl_PinML.h"

#include "testerbus/hwaccess/HWContext.h"
#include "testerbus/manager/TesterBusIf.h"
#include "testerbus/resource/Resource.h"
#include "testerbus/manager/ThreadInfo.h"
#include "XDB/Phoenix/derived/registers/PHX_AT1x.h"

using namespace UTL;
using namespace LTXC;
using namespace Core;
using namespace TesterBus;
using namespace XDB;
using namespace Cosmos;
using namespace std;

using namespace PHX_AT1x;
using namespace SEG1;
using namespace CHEZ;

#include "viAT1xBenchmark.h"
#include <unistd.h>
#include <sys/utsname.h>
extern UTL_PROPERTY_MANAGER* viPropertyManager;
#define CONNECT_ENABLE            1
#define TRIGGER_ENABLE            1
#define FORCE_ENABLE              1
#define MEASURE_ENABLE            1
#define SEQUENCE_ENABLE           1
#define MISC_ENABLE               1
#define TRANSIENT_DETECT_ENABLE   1
#define READCOUNT_ENABLE          1
#define MEASUREIAVERAGE_ENABLE    1
#define MEASUREISAMPLES_ENABLE    1
#define READMEASUREAVERAGE_ENABLE 1
#define READMEASURESAMPLES_ENABLE 1
#define READMEASUREWF_ENABLE      1



////////////////////////////////////////////////////////////////////////////////
//
////////////////////////////////////////////////////////////////////////////////
//
#if 1
TEST(Init)
{
    static int loopNo = 1;

    if (loopNo == 1)
    {
        time_t tm = time(NULL);
        struct utsname uts;
        uname(&uts);
        char hostName[HOST_NAME_MAX] = "Unknown";
        char userName[LOGIN_NAME_MAX] = "Unknown";
        gethostname(hostName, HOST_NAME_MAX);
        getlogin_r(userName, LOGIN_NAME_MAX);

        printf("Date          = %s", asctime(localtime(&tm)));
        printf("Build         = %s\n", getenv("TARGET_NAME"));
        printf("System        = %s %s\n", uts.sysname, uts.release);
        printf("Host          = %s\n", hostName);
        printf("User          = %s\n", userName);

        BoardInfoStruct boardInfoStruct = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);
        printf("Load board    = %04d-%02d %02d %2s %-30s\n", (int) boardInfoStruct.Prefix, (int) boardInfoStruct.PartNumber, (int) boardInfoStruct.Variation, (const char*) boardInfoStruct.Revision, "");  //(const char*) boardInfoStruct.PartName);

        StringS ActiveAdapterName = TestProg.GetActiveAdapterboard().GetName();
        PinML adapterBoardPins = TestProg.GetActiveAdapterboard().GetPinList();
        cout << endl;

        cout << "Adapter Board = \"" << ActiveAdapterName << "\"" << endl;
        displayPins(adapterBoardPins);
        cout << endl;

        const char* falseTrue[] = { "false", "true" };
        printf("Simulator      = %s\n", falseTrue[isSim()]);
        printf("\n");
    }

    printf("The following is comma separated spreadsheet.\n");
    printf("################ Benchmark Test Begin ##############################\n");
    printf("\n");

    loopNo++;
}
#endif


////////////////////////////////////////////////////////////////////////////////
//
#if MISC_ENABLE
TEST(Initialize)
{
    PrintTestName(false);
    
    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;

    printf("Time (ms) vs number of pins and number of sites.\n");
    printf("%20s,", "pins/sites");
    for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        printf("%20d,", siteNo);
    }
    printf("\n");

    PinML pins;

    for (int pinNo = 0; pinNo < numPins; pinNo++)
    {
        Sites sites;
        pins += testPins[pinNo];
        printf("%20d,", pins.GetNumPins());

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            sites += it.GetValue();
            RunTime.SetActiveSites(sites);
            double time = 0;
            int maxLoops = 32;
            for (int loopNo = 0; loopNo < maxLoops; loopNo++)
            {
                TIME.WaitForAllDelays();
                TIME.StartTimer();               
                VI.Initialize(pins);
                time += TIME.StopTimer();
            }
            printf("%20g,", time / maxLoops * 1e3);
        }
        printf("\n");
    }
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");

    RunTime.SetActiveSites(savedSites);
}

////////////////////////////////////////////////////////////////////////////////
//
TEST(Wait)
{
    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;
    {
        PrintTestName(false);
        printf("Time (ms) vs number of samples and number of sites. Number of pins =  %d.\n", numPins);
        printf("%20s,", "samples/sites");
     
        for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
        {
            SITE siteNo = *siteItr;
            printf("%20d,", siteNo);
        }
        printf("\n");
    
        PinML pins = testPins;
        VI.SetTimeout(0.5);
        VI.SetMeasureDelay(pins, 20e-6);
        vector<int> numSamples = { 1, 128, 256, 512, 1024 };
        int maxLoops = 32;
        for (vector<int>::iterator it = numSamples.begin(); it != numSamples.end(); it++)
        {
            int numSample = *it;
    
            Sites sites;
            printf("%20d,", numSample);
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
    
                VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
                TIME.WaitForAllDelays();  // let the posted delay expire
                double time = 0;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES, UTL_VOID, numSample, 20e-6);
                    TIME.StartTimer();
                    VI.Wait(pins);
                    time += TIME.StopTimer();
                }
                VI.Disconnect(pins);
    
                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }    
        printf("\n\n\n\n\n\n\n\n\n\n\n\n");
    }
    {
        int numWavelets = 1000;
        PrintTestName(false);
        printf("Time (ms) vs number of pins and number of sites. Number of wavelets =  %d.\n", numWavelets);
        printf("%20s,", "pins/sites");
        for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
        {
            SITE siteNo = *siteItr;
            printf("%20d,", siteNo);
        }
        printf("\n");
  
        PinML pins;
        int maxLoops = 32;
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            Sites sites;
            pins += testPins[pinNo];

            printf("%20d,", pins.GetNumPins());

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
                TIME.WaitForAllDelays();
                double time = 0;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    VI.DeleteAllSequences();
                    VI.DefineSequence("seq", pins);
                    for (int waveletNo = 0; waveletNo < numWavelets; waveletNo++)
                    {
                        VI.AddWavelet("seq", VILeakageWavelet(1.0, 1 * 20e-6, UTL_VOID, false, 0));
                    }
                    VI.EndSequence("seq");
    
                    TIME.WaitForAllDelays();
                    VI.StartSequence("seq", pins);
                    TIME.StartTimer();
                    VI.Wait(pins);
                    time += TIME.StopTimer();
                }           
                VI.Disconnect(pins);
                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
        printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
    }

    RunTime.SetActiveSites(savedSites);
}
#endif


////////////////////////////////////////////////////////////////////////////////
//
#if CONNECT_ENABLE
TEST(Connect)
{
    PrintTestName(false);

    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;

    printf("Time (ms) vs number of pins and number of sites.\n");
    printf("%20s,", "pins/sites");
    for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        printf("%20d,", siteNo);
    }
    printf("\n");

    PinML pins;

    for (int pinNo = 0; pinNo < numPins; pinNo++)
    {
        Sites sites;
        pins += testPins[pinNo];
        printf("%20d,", pins.GetNumPins());

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            sites += it.GetValue();
            RunTime.SetActiveSites(sites);
            double time = 0;
            int maxLoops = 32;
            for (int loopNo = 0; loopNo < maxLoops; loopNo++)
            {
                TIME.WaitForAllDelays();
                TIME.StartTimer();
                VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
                time += TIME.StopTimer();
                VI.Disconnect(pins, VI_TO_DUT);
            }
            printf("%20g,", time / maxLoops * 1e3);
        }
        printf("\n");
    }
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");

    RunTime.SetActiveSites(savedSites);
}


////////////////////////////////////////////////////////////////////////////////
//
TEST(Disconnect)
{
    PrintTestName(false);

    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;

    printf("Time (ms) vs number of pins and number of sites.\n");
    printf("%20s,", "pins/sites");
    for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        printf("%20d,", siteNo);
    }
    printf("\n");
    PinML pins;

    for (int pinNo = 0; pinNo < numPins; pinNo++)
    {
        Sites sites;
        pins += testPins[pinNo];
        printf("%20d,", pins.GetNumPins());

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            sites += it.GetValue();
            RunTime.SetActiveSites(sites);
            double time = 0;
            int maxLoops = 32;
            for (int loopNo = 0; loopNo < maxLoops; loopNo++)
            {
                VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
                TIME.WaitForAllDelays();
                TIME.StartTimer();
                VI.Disconnect(pins, VI_TO_DUT);
                time += TIME.StopTimer();
            }
            printf("%20g,", time / maxLoops * 1e3);
        }
        printf("\n");
    }
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");

    RunTime.SetActiveSites(savedSites);
}
#endif

#if TRIGGER_ENABLE
////////////////////////////////////////////////////////////////////////////////
//
TEST(ConnectMeasureTrigger)
{
    PrintTestName(false);

    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;
    ////////////////////////////////////////////////////////////////////////////
    // Triggers
    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());

    printf("Time (ms) vs number of pins and number of sites.\n");
    printf("%20s,", "pins/sites");
    for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        printf("%20d,", siteNo);
    }
    printf("\n");

    PinML pins;
    for (int pinNo = 0; pinNo < numPins; pinNo++)
    {
        Sites sites;
        pins += testPins[pinNo];
        printf("%20d,", pins.GetNumPins());

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            sites += it.GetValue();
            RunTime.SetActiveSites(sites);
            double time = 0;
            int maxLoops = 32;
            for (int loopNo = 0; loopNo < maxLoops; loopNo++)
            {
                TIME.WaitForAllDelays();
                TIME.StartTimer();
                VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "SyncRef1");
                time += TIME.StopTimer();
                VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);
            }
            printf("%20g,", time / maxLoops * 1e3);
        }
        printf("\n");
    }
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");

    RunTime.SetActiveSites(savedSites);
}

////////////////////////////////////////////////////////////////////////////////
//
TEST(DisconnectMeasureTrigger)
{
    PrintTestName(false);

    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;
    ////////////////////////////////////////////////////////////////////////////
    // Triggers
    UnitTestSetupObjects setupObjects("SyncTable1");
    CHECK(setupObjects.Valid());

    printf("Time (ms) vs number of pins and number of sites.\n");
    printf("%20s,", "pins/sites");
    for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        printf("%20d,", siteNo);
    }
    printf("\n");

    PinML pins;

    for (int pinNo = 0; pinNo < numPins; pinNo++)
    {
        Sites sites;
        pins += testPins[pinNo];
        printf("%20d,", pins.GetNumPins());

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            sites += it.GetValue();
            RunTime.SetActiveSites(sites);
            double time = 0;
            int maxLoops = 32;
            for (int loopNo = 0; loopNo < maxLoops; loopNo++)
            {
                VI.ConnectMeasureTrigger(pins, VI_TRIGGER_START, "SyncRef1");
                TIME.WaitForAllDelays();
                TIME.StartTimer();
                VI.DisconnectMeasureTrigger(pins, VI_TRIGGER_START);
                time += TIME.StopTimer();                
                VI.Disconnect(pins, VI_TO_DUT);
            }
            printf("%20g,", time / maxLoops * 1e3);
        }
        printf("\n");
    }
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");


    RunTime.SetActiveSites(savedSites);
}
#endif

#if FORCE_ENABLE
////////////////////////////////////////////////////////////////////////////////
//
TEST(Force)
{
    PrintTestName(false);

    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;

    printf("Time (ms) vs number of pins and number of sites.\n");
    printf("%20s,", "pins/sites");
    for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        printf("%20d,", siteNo);
    }
    printf("\n");

    PinML pins;

    for (int pinNo = 0; pinNo < numPins; pinNo++)
    {
        Sites sites;
        pins += testPins[pinNo];
        printf("%20d,", pins.GetNumPins());

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            sites += it.GetValue();
            RunTime.SetActiveSites(sites);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);

            double time = 0;
            int maxLoops = 32;
            for (int loopNo = 0; loopNo < maxLoops; loopNo++)
            {
                TIME.WaitForAllDelays();
                TIME.StartTimer();
                VI.Force(pins, VI_FORCE_V, 0.0, 100, 12);
                time += TIME.StopTimer();
            }
            VI.Disconnect(pins, VI_TO_DUT);
            printf("%20g,", time / maxLoops * 1e3);
        }
        printf("\n");
    }
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");

    RunTime.SetActiveSites(savedSites);
}

////////////////////////////////////////////////////////////////////////////////
//
TEST(ForceV)
{
    PrintTestName(false);

    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;

    printf("Time (ms) vs number of pins and number of sites.\n");
    printf("%20s,", "pins/sites");
    for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        printf("%20d,", siteNo);
    }
    printf("\n");

    PinML pins;

    for (int pinNo = 0; pinNo < numPins; pinNo++)
    {
        Sites sites;
        pins += testPins[pinNo];
        printf("%20d,", pins.GetNumPins());

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            sites += it.GetValue();
            RunTime.SetActiveSites(sites);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);

            double time = 0;
            int maxLoops = 32;
            for (int loopNo = 0; loopNo < maxLoops; loopNo++)
            {
                TIME.WaitForAllDelays();
                TIME.StartTimer();
                VI.ForceV(pins, 4.0);
                time += TIME.StopTimer();
            }
            VI.Disconnect(pins, VI_TO_DUT);
            printf("%20g,", time / maxLoops * 1e3);
        }
        printf("\n");
    }
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");

    RunTime.SetActiveSites(savedSites);
}

////////////////////////////////////////////////////////////////////////////////
//
TEST(SetRails)
{
    PrintTestName(false);

    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;

    printf("Time (ms) vs number of pins and number of sites.\n");
    printf("%20s,", "pins/sites");
    for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        printf("%20d,", siteNo);
    }
    printf("\n");

    PinML pins;

    for (int pinNo = 0; pinNo < numPins; pinNo++)
    {
        Sites sites;
        pins += testPins[pinNo];
        printf("%20d,", pins.GetNumPins());

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            sites += it.GetValue();
            RunTime.SetActiveSites(sites);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
            VI.ForceV(pins, 0.0);
            double time = 0;
            int maxLoops = 32;
            for (int loopNo = 0; loopNo < maxLoops; loopNo++)
            {
                TIME.WaitForAllDelays();
                TIME.StartTimer();
                VI.SetRailsV(pins, UTL_VOID, UTL_VOID, VI_RAILS_POSITIVE);
                time += TIME.StopTimer();
            }
            VI.Disconnect(pins, VI_TO_DUT);
            printf("%20g,", time / maxLoops * 1e3);
        }
        printf("\n");
    }
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
    RunTime.SetActiveSites(savedSites);
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if MEASURE_ENABLE
TEST(SetMeasureDelay)
{
    PrintTestName(false);

    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;

    printf("Time (ms) vs number of pins and number of sites.\n");
    printf("%20s,", "pins/sites");
    for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        printf("%20d,", siteNo);
    }
    printf("\n");

    PinML pins;

    for (int pinNo = 0; pinNo < numPins; pinNo++)
    {
        Sites sites;
        pins += testPins[pinNo];
        printf("%20d,", pins.GetNumPins());

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            sites += it.GetValue();
            RunTime.SetActiveSites(sites);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
            double time = 0;
            int maxLoops = 32;
            for (int loopNo = 0; loopNo < maxLoops; loopNo++)
            {
                TIME.WaitForAllDelays();
                TIME.StartTimer();
                VI.SetMeasureDelay(pins, 20e-6);
                time += TIME.StopTimer();
            }
            VI.Disconnect(pins, VI_TO_DUT);
            printf("%20g,", time / maxLoops * 1e3);
        }
        printf("\n");
    }
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");

    RunTime.SetActiveSites(savedSites);
}

////////////////////////////////////////////////////////////////////////////////
//
TEST(SetMeasureSamples)
{
    PrintTestName(false);

    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;

    printf("Time (ms) vs number of pins and number of sites.\n");
    printf("%20s,", "pins/sites");
    for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        printf("%20d,", siteNo);
    }
    printf("\n");

    PinML pins;

    for (int pinNo = 0; pinNo < numPins; pinNo++)
    {
        Sites sites;
        pins += testPins[pinNo];
        printf("%20d,", pins.GetNumPins());

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            sites += it.GetValue();
            RunTime.SetActiveSites(sites);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);

            double time = 0;
            int maxLoops = 32;
            for (int loopNo = 0; loopNo < maxLoops; loopNo++)
            {
                TIME.WaitForAllDelays();
                TIME.StartTimer();
                VI.SetMeasureSamples(pins, 100);
                time += TIME.StopTimer();
            }
            VI.Disconnect(pins, VI_TO_DUT);
            printf("%20g,", time / maxLoops * 1e3);
        }
        printf("\n");
    }
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");

    RunTime.SetActiveSites(savedSites);
}


////////////////////////////////////////////////////////////////////////////////
//
TEST(StartMeasure)
{
    PrintTestName(false);

    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;

    printf("Time (ms) vs number of pins and number of sites.\n");
    printf("%20s,", "pins/sites");
    for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        printf("%20d,", siteNo);
    }
    printf("\n");

    PinML pins;

    for (int pinNo = 0; pinNo < numPins; pinNo++)
    {
        Sites sites;
        pins += testPins[pinNo];
        printf("%20d,", pins.GetNumPins());

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            sites += it.GetValue();
            RunTime.SetActiveSites(sites);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
            VI.ForceV(pins, 0.0);

            double time = 0;
            int maxLoops = 32;
            for (int loopNo = 0; loopNo < maxLoops; loopNo++)
            {
                TIME.WaitForAllDelays();
                TIME.StartTimer();
                VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES);
                time += TIME.StopTimer();
            }
            VI.Disconnect(pins, VI_TO_DUT);
            printf("%20g,", time / maxLoops * 1e3);
        }
        printf("\n");
    }
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");

    RunTime.SetActiveSites(savedSites);
}
#endif

#if MEASUREIAVERAGE_ENABLE
////////////////////////////////////////////////////////////////////////////////
//
TEST(MeasureIAverage)
{
    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;
    int maxLoops = 32;  
    vector<int> numSamples = { 1, 256, 512, 1024};
    for (vector<int>::iterator it = numSamples.begin(); it != numSamples.end(); ++it)
    {
        int samples = *it;
        PrintTestName(true);
        printf("Time (ms) vs number of pins and number of sites.  Number of samples = %d\n", samples);

        printf("%20s,", "pins/sites");
        for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
        {
            SITE siteNo = *siteItr;
            printf("%20d,", siteNo);
        }
        printf("\n");
    
        PinML pins;
    
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            Sites sites;
            pins += testPins[pinNo];
            printf("%20d,", pins.GetNumPins());
            
            VI.SetMeasureSamples(pins, samples);
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
                VI.ForceV(pins, 0.0);
    
                double time = 0;                
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    FloatM1D results;
                    TIME.WaitForAllDelays();
                    TIME.StartTimer();
                    VI.MeasureIAverage(pins, results, results);
                    time += TIME.StopTimer();
                }
                VI.Disconnect(pins, VI_TO_DUT);
                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
        printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
    }  
    RunTime.SetActiveSites(savedSites);
}
#endif

#if MEASUREISAMPLES_ENABLE
////////////////////////////////////////////////////////////////////////////////
//
TEST(MeasureISamples)
{

    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;
    int maxLoops = 32;  
    vector<int> numSamples = { 1, 256, 512, 1024};
    for (vector<int>::iterator it = numSamples.begin(); it != numSamples.end(); ++it)
    {
        int samples = *it;
        PrintTestName(true);    
        printf("Time (ms) vs number of pins and number of sites.  Number of samples = %d\n", samples);
        printf("%20s,", "pins/sites");
        for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
        {
            SITE siteNo = *siteItr;
            printf("%20d,", siteNo);
        }
        printf("\n");
    
        PinML pins;
        
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            Sites sites;
            pins += testPins[pinNo];
            printf("%20d,", pins.GetNumPins());
    
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
                VI.ForceV(pins, 0.0);
    
                double time = 0;
                VI.SetMeasureSamples(pins, samples);
                  
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    FloatM2D results(pins.GetNumPins(), samples, 0);
                    TIME.WaitForAllDelays();
                    TIME.StartTimer();
                    VI.MeasureISamples(pins, results, results);
                    time += TIME.StopTimer();
                }
                VI.Disconnect(pins, VI_TO_DUT);
                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
        printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
    }
    RunTime.SetActiveSites(savedSites);
}
#endif

#if READMEASURESAMPLES_ENABLE
////////////////////////////////////////////////////////////////////////////////
//
TEST(ReadMeasureSamples_SingleShot)
{
    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;
    int maxLoops = 32;  

    vector<int> numSamples = { 1, 256, 512, 1024};
    for (vector<int>::iterator it = numSamples.begin(); it != numSamples.end(); ++it)
    {
        int samples = *it;
        PrintTestName(true);
        printf("Time (ms) vs number of pins and number of sites.  Number of samples = %d\n", samples);

        printf("%20s,", "pins/sites");
        for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
        {
            SITE siteNo = *siteItr;
            printf("%20d,", siteNo);
        }
        printf("\n");
    
        PinML pins;
    
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            Sites sites;
            pins += testPins[pinNo];
            printf("%20d,", pins.GetNumPins());
            
            VI.SetMeasureSamples(pins, samples);
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
                VI.ForceV(pins, 0.0);
    
                double time = 0;                
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES);
                    VI.Wait(pins);
                    FloatM2D results(numPins, samples, 0);
                    TIME.WaitForAllDelays();
                    TIME.StartTimer();
                    VI.ReadMeasureSamples(pins, results, results);
                    time += TIME.StopTimer();
                }
                VI.Disconnect(pins, VI_TO_DUT);
                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
        printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
    }
    RunTime.SetActiveSites(savedSites);
}
#endif

#if READMEASUREAVERAGE_ENABLE
////////////////////////////////////////////////////////////////////////////////
//
TEST(ReadMeasureAverage_SingleShot)
{
    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;
    int maxLoops = 32;  
    vector<int> numSamples = { 1, 256, 512, 1024};
    for (vector<int>::iterator it = numSamples.begin(); it != numSamples.end(); ++it)
    {
        int samples = *it;
        PrintTestName(true);
        printf("Time (ms) vs number of pins and number of sites.  Number of samples = %d\n", samples);\
        printf("%20s,", "pins/sites");
        for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
        {
            SITE siteNo = *siteItr;
            printf("%20d,", siteNo);
        }
        printf("\n");
    
        PinML pins;
    
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            Sites sites;
            pins += testPins[pinNo];
            printf("%20d,", pins.GetNumPins());
            
            VI.SetMeasureSamples(pins, samples);
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
                VI.ForceV(pins, 0.0);
    
                double time = 0;                
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    VI.StartMeasure(pins, VI_MEASURE_I, VI_MEASURE_SAMPLES);
                    VI.Wait(pins);
                    FloatM1D results;
                    TIME.WaitForAllDelays();
                    TIME.StartTimer();
                    VI.ReadMeasureAverage(pins, results, results);
                    time += TIME.StopTimer();
                }
                VI.Disconnect(pins, VI_TO_DUT);
                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }        
        printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
    }
    
    RunTime.SetActiveSites(savedSites);
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if SEQUENCE_ENABLE
TEST(DefineSequence)
{
    PrintTestName(false);

    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;
    printf("Time (ms) vs number of pins and number of sites.\n");
    printf("%20s,", "pins/sites");
    for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        printf("%20d,", siteNo);
    }
    printf("\n");

    PinML pins;
    char seqName[10];
    for (int pinNo = 0; pinNo < numPins; pinNo++)
    {
        Sites sites;
        pins += testPins[pinNo];
        printf("%20d,", pins.GetNumPins());

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            sites += it.GetValue();
            RunTime.SetActiveSites(sites);

            double time = 0;
            int maxLoops = 32;
            for (int loopNo = 0; loopNo < maxLoops; loopNo++)
            {
                
                TIME.WaitForAllDelays();                
                sprintf(seqName, "seq_%d", loopNo);
                TIME.StartTimer();               
                VI.DefineSequence(seqName, pins);
                time += TIME.StopTimer();
                VI.AddWavelet(seqName, VILeakageWavelet(1.0, 1 * 20e-6, UTL_VOID, false, 0));
                VI.EndSequence(seqName);
            }
            VI.DeleteAllSequences(); 
            printf("%20g,", time / maxLoops * 1e3);
        }
        printf("\n");
    }
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");

    RunTime.SetActiveSites(savedSites);
}

////////////////////////////////////////////////////////////////////////////////
//
TEST(AddWavelet)
{
    PrintTestName(false);

    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;

    printf("Time (ms) vs number of wavelets and number of sites.\n");
    printf("%20s,", "wavelets/sites");
    for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        printf("%20d,", siteNo);
    }
    printf("\n");

    PinML pins = testPins;

    vector<int> numWavelets = { 1, 500, 1000, 1500, 2000, 2500, 3000, 3500, 4000 };

    for (vector<int>::iterator it = numWavelets.begin(); it != numWavelets.end(); it++)
    {
        int numWavelets = *it;

        Sites sites;
        printf("%20d,", numWavelets);

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            sites += it.GetValue();
            RunTime.SetActiveSites(sites);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);

            double time = 0;
            int maxLoops = 32;
            for (int loopNo = 0; loopNo < maxLoops; loopNo++)
            {
                VI.DeleteAllSequences();                
                VI.DefineSequence("seq", pins);
                TIME.WaitForAllDelays();
                TIME.StartTimer();                
                for (int waveletNo = 0; waveletNo < numWavelets; waveletNo++)
                {
                    VI.AddWavelet("seq", VILeakageWavelet(1.0, 1 * 20e-6, UTL_VOID, false, 0));
                }
                time += TIME.StopTimer();
                VI.EndSequence("seq");
            }
            VI.Disconnect(pins, VI_TO_DUT);
            printf("%20g,", time / maxLoops * 1e3);
        }
        printf("\n");
    }
    printf("\n\n\n\n\n\n\n\n");

    RunTime.SetActiveSites(savedSites);
}

////////////////////////////////////////////////////////////////////////////////
//
TEST(EndSequence)
{
    

    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;
    {
        PrintTestName(true);
        printf("Time (ms) vs number of wavelets and number of sites.  All wavelets are non-zeros.\n");
        printf("%20s,", "wavelets/sites");
        for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
        {
            SITE siteNo = *siteItr;
            printf("%20d,", siteNo);
        }
        printf("\n");
    
        PinML pins = testPins;
        vector<int> numWavelets = { 1, 10, 20, 50, 100, 200, 500, 1000, 1500, 2000, 2500, 3000, 3500, 4000 };
    
        for (vector<int>::iterator it = numWavelets.begin(); it != numWavelets.end(); it++)
        {
            int numWavelets = *it;
    
            Sites sites;
            printf("%20d,", numWavelets);
    
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
    
                double time = 0;
                int maxLoops = 32;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    VI.DeleteAllSequences();
                    VI.DefineSequence("seq", pins);
                    for (int waveletNo = 0; waveletNo < numWavelets; waveletNo++)
                    {
                        VI.AddWavelet("seq", VILeakageWavelet(1.0, 1 * 20e-6, UTL_VOID, false, 0));
                    }
    
                    TIME.WaitForAllDelays();
                    TIME.StartTimer();
                    VI.EndSequence("seq");
                    time += TIME.StopTimer();
                }
                VI.Disconnect(pins, VI_TO_DUT);
                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
        printf("\n\n\n");
    }
    {
        PrintTestName(true);    
        printf("Time (ms) vs number of pins and number of sites. Sequence contains only zero forceV \n");
        printf("%20s,", "pins/sites");
        for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
        {
            SITE siteNo = *siteItr;
            printf("%20d,", siteNo);
        }
        printf("\n");

        PinML pins = testPins;
        vector<int> numWavelets = { 1, 10, 20, 50, 100, 200, 500, 1000, 1500, 2000, 2500, 3000, 3500, 4000 };
    
        for (vector<int>::iterator it = numWavelets.begin(); it != numWavelets.end(); it++)
        {
            int numWavelets = *it;
    
            Sites sites;
            printf("%20d,", numWavelets);
    
            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);
    
                double time = 0;
                int maxLoops = 32;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    VI.DeleteAllSequences();
                    VI.DefineSequence("seq", pins);
                    for (int waveletNo = 0; waveletNo < numWavelets; waveletNo++)
                    {
                        VI.AddWavelet("seq", VILeakageWavelet(0.0, 1 * 20e-6, UTL_VOID, false, 0));
                    }
    
                    TIME.WaitForAllDelays();
                    TIME.StartTimer();
                    VI.EndSequence("seq");
                    time += TIME.StopTimer();
                }
                VI.Disconnect(pins, VI_TO_DUT);
                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
        printf("\n\n\n");
    }
    
    
    RunTime.SetActiveSites(savedSites);
}

////////////////////////////////////////////////////////////////////////////////
//
TEST(StartSequence)
{
    PrintTestName(false);

    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;

    int numWavelets = 10;
    printf("Time (ms) vs number of pins and number of sites.\n");
    printf("%20s,", "pins/sites");
    for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        printf("%20d,", siteNo);
    }
    printf("\n");

    PinML pins;

    for (int pinNo = 0; pinNo < numPins; pinNo++)
    {
        Sites sites;
        pins += testPins[pinNo];
        printf("%20d,", pins.GetNumPins());

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            sites += it.GetValue();
            RunTime.SetActiveSites(sites);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);

            double time = 0;
            int maxLoops = 32;
            for (int loopNo = 0; loopNo < maxLoops; loopNo++)
            {
                VI.DeleteAllSequences();
                VI.DefineSequence("seq", pins);

                for (int waveletNo = 0; waveletNo < numWavelets; waveletNo++)
                {
                    VI.AddWavelet("seq", VILeakageWavelet(1.0, 1 * 20e-6, UTL_VOID, false, 0));
                }
                VI.EndSequence("seq");

                TIME.WaitForAllDelays();
                TIME.StartTimer();
                VI.StartSequence("seq", pins);
                time += TIME.StopTimer();
            }
            VI.Disconnect(pins, VI_TO_DUT);
            printf("%20g,", time / maxLoops * 1e3);
        }
        printf("\n");
    }
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");

    RunTime.SetActiveSites(savedSites);
}
#endif

#if READCOUNT_ENABLE
////////////////////////////////////////////////////////////////////////////////
//
//
TEST(ReadMeasureWaveformCount)
{
    PrintTestName(false);

    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;

    int numWavelets = 10;
    printf("Time (ms) vs number of pins and number of sites. Number of wavelets =  %d.\n", numWavelets);
    printf("%20s,", "pins/sites");
    for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        printf("%20d,", siteNo);
    }
    printf("\n");

    PinML pins;
    for (int pinNo = 0; pinNo < numPins; pinNo++)
    {
        Sites sites;
        pins += testPins[pinNo];
        printf("%20d,", pins.GetNumPins());

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            sites += it.GetValue();
            RunTime.SetActiveSites(sites);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);

            double time = 0;
            int maxLoops = 32;
            for (int loopNo = 0; loopNo < maxLoops; loopNo++)
            {
                VI.DeleteAllSequences();
                VI.DefineSequence("seq", pins);

                for (int waveletNo = 0; waveletNo < numWavelets; waveletNo++)
                {
                    VI.AddWavelet("seq", VILeakageWavelet(1.0, 1 * 20e-6, UTL_VOID, false, 0));
                }
                VI.EndSequence("seq");
                VI.StartSequence("seq", pins);
                VI.Wait(pins);

                UnsignedM1D results;
                TIME.WaitForAllDelays();
                TIME.StartTimer();
                VI.ReadMeasureWaveformCount(pins, results, results);
                time += TIME.StopTimer();
            }
            VI.Disconnect(pins, VI_TO_DUT);
            printf("%20g,", time / maxLoops * 1e3);
        }
        printf("\n");
    }    
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
    RunTime.SetActiveSites(savedSites);
}

////////////////////////////////////////////////////////////////////////////////
//
TEST(ReadMeasureCount)
{
    PrintTestName(false);

    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;

    int numWavelets = 10;
    printf("Time (ms) vs number of pins and number of sites. Number of wavelets =  %d.\n", numWavelets);
    printf("%20s,", "pins/sites");
    for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        printf("%20d,", siteNo);
    }
    printf("\n");

    PinML pins;
    for (int pinNo = 0; pinNo < numPins; pinNo++)
    {
        Sites sites;
        pins += testPins[pinNo];
        printf("%20d,", pins.GetNumPins());

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            sites += it.GetValue();
            RunTime.SetActiveSites(sites);
            VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);

            double time = 0;
            int maxLoops = 32;
            for (int loopNo = 0; loopNo < maxLoops; loopNo++)
            {
                VI.DeleteAllSequences();
                VI.DefineSequence("seq", pins);

                for (int waveletNo = 0; waveletNo < numWavelets; waveletNo++)
                {
                    VI.AddWavelet("seq", VILeakageWavelet(1.0, 1 * 20e-6, UTL_VOID, false, 0));
                }
                VI.EndSequence("seq");
                VI.StartSequence("seq", pins);
                VI.Wait(pins);

                UnsignedM1D results;
                TIME.WaitForAllDelays();
                TIME.StartTimer();
                VI.ReadMeasureCount(pins, results, results);
                time += TIME.StopTimer();
            }
            VI.Disconnect(pins, VI_TO_DUT);
            printf("%20g,", time / maxLoops * 1e3);
        }
        printf("\n");
    }
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");

    RunTime.SetActiveSites(savedSites);
}

#endif

#if READMEASUREWF_ENABLE
////////////////////////////////////////////////////////////////////////////////
//
TEST(ReadMeasureWaveform)
{
    PrintTestName(true);

    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;

    {
        printf("Time (ms) vs number of samples and number of sites. Number of pins =  %d.\n", numPins);
        printf("%20s,", "samples/sites");
        for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
        {
            SITE siteNo = *siteItr;
            printf("%20d,", siteNo);
        }
        printf("\n");

        PinML pins = testPins;
        vector<int> numWavelets = { 1, 500, 1000, 1500, 2000, 2500, 3000, 3500, 4000 };

        for (vector<int>::iterator it = numWavelets.begin(); it != numWavelets.end(); it++)
        {
            int numWavelets = *it;

            Sites sites;
            printf("%20d,", numWavelets);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);

                double time = 0;
                int maxLoops = 32;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    VI.DeleteAllSequences();
                    VI.DefineSequence("seq", pins);

                    for (int waveletNo = 0; waveletNo < numWavelets; waveletNo++)
                    {
                        VI.AddWavelet("seq", VILeakageWavelet(1.0, 1 * 20e-6, UTL_VOID, false, 0));
                    }
                    VI.EndSequence("seq");
                    VI.StartSequence("seq", pins);
                    VI.Wait(pins);

                    FloatS floatDataSampleRate;
                    FloatM2D results(numPins, numWavelets, 0);
                    TIME.WaitForAllDelays();
                    TIME.StartTimer();
                    VI.ReadMeasureWaveform(pins, floatDataSampleRate, results, results); // HELP: this should be multi-threaded
                    time += TIME.StopTimer();
                }
                VI.Disconnect(pins, VI_TO_DUT);
                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
        printf("\n\n\n\n\n\n\n\n");
    }


    RunTime.SetActiveSites(savedSites);
}
#endif

#if READMEASURESAMPLES_ENABLE
////////////////////////////////////////////////////////////////////////////////
//
TEST(ReadMeasureSamples)
{
    PrintTestName(true);

    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;

    {
        printf("Time (ms) vs number of samples and number of sites. Number of pins =  %d.\n", numPins);
        printf("%20s,", "samples/sites");
        for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
        {
            SITE siteNo = *siteItr;
            printf("%20d,", siteNo);
        }
        printf("\n");

        PinML pins = testPins;
        vector<int> numSamples = { 1, 250, 500, 750, 1000 };

        for (vector<int>::iterator it = numSamples.begin(); it != numSamples.end(); it++)
        {
            int numSamples = *it;

            Sites sites;
            printf("%20d,", numSamples);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);

                double time = 0;
                int maxLoops = 32;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    VI.DeleteAllSequences();
                    VI.DefineSequence("seq", pins);

                    VI.AddWavelet("seq", VILeakageWavelet(1.0, 4000 * 20e-6, UTL_VOID, false, numSamples));
                    VI.EndSequence("seq");
                    VI.StartSequence("seq", pins);
                    VI.Wait(pins);

                    FloatM2D results(numPins, numSamples, 0);
                    TIME.WaitForAllDelays();
                    TIME.StartTimer();
                    VI.ReadMeasureSamples(pins, results, results); // HELP: This should be multi-threaded
                    time += TIME.StopTimer();
                }
                VI.Disconnect(pins, VI_TO_DUT);
                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
        printf("\n\n\n\n\n\n\n\n\n\n\n\n");
    }

    RunTime.SetActiveSites(savedSites);
}

////////////////////////////////////////////////////////////////////////////////
//
TEST(ReadLeakageResults)
{
    PrintTestName(true);

    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;

    {
        int numSamples = 1000;
        printf("Time (ms) vs number of pins and number of sites. Number of samples =  %d.\n", numSamples);
        printf("%20s,", "pins/sites");
        for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
        {
            SITE siteNo = *siteItr;
            printf("%20d,", siteNo);
        }
        printf("\n");

        PinML pins;
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            Sites sites;
            pins += testPins[pinNo];
            printf("%20d,", pins.GetNumPins());

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                VI.Connect(pins, VI_TO_DUT, VI_MODE_LOCAL);

                double time = 0;
                int maxLoops = 32;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    VI.DeleteAllSequences();
                    VI.DefineSequence("seq", pins);

                    VI.AddWavelet("seq", VILeakageWavelet(0, 10 * 20e-6, 5e-3, false, 0));
                    VI.AddWavelet("seq", VILeakageWavelet(3.0, 10 * 20e-6, 0.0007, false, 0));
                    VI.AddWavelet("seq", VILeakageWavelet(0, 10 * 20e-6, 5e-3, false, 0));
                    VI.AddWavelet("seq", VILeakageWavelet(0.0, 4000 * 20e-6, UTL_VOID, false, numSamples));

                    VI.EndSequence("seq");
                    VI.StartSequence("seq", pins);
                    VI.Wait(pins);

                    VILeakageResultStruct results;
                    TIME.WaitForAllDelays();
                    TIME.StartTimer();
                    VI.ReadLeakageResults(pins, results, results);
                    time += TIME.StopTimer();
                }
                VI.Disconnect(pins, VI_TO_DUT);
                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
        printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");
    }

    RunTime.SetActiveSites(savedSites);
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if TRANSIENT_DETECT_ENABLE
TEST(SetTransientLimit)
{
    PrintTestName(false);

    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;

    printf("Time (ms) vs number of pins and number of sites.\n");
    printf("%20s,", "pins/sites");
    for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        printf("%20d,", siteNo);
    }
    printf("\n");

    PinML pins;

    for (int pinNo = 0; pinNo < numPins; pinNo++)
    {
        Sites sites;
        pins += testPins[pinNo];
        printf("%20d,", pins.GetNumPins());

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            sites += it.GetValue();
            RunTime.SetActiveSites(sites);
            double time = 0;
            int maxLoops = 32;
            for (int loopNo = 0; loopNo < maxLoops; loopNo++)
            {
                TIME.WaitForAllDelays();
                TIME.StartTimer();
                VI.SetTransientLimits(pins, VI_MEASURE_V, VI_TRANSIENT_TRIP_HIGH, 6.0, 0.0);
                time += TIME.StopTimer();
            }
            printf("%20g,", time / maxLoops * 1e3);
        }
        printf("\n");
    }
    printf("\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n\n");

    RunTime.SetActiveSites(savedSites);
}
#endif


TEST(End)
{
    printf("################ Benchmark Test End  ###############################\n");
}
