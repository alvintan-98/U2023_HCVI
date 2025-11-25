/*************************************************************************\
* (c) Copyright 2019-2019, LTX-Credence Corporation                       *
*   This computer program includes Confidential, Proprietary Information  *
*   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
*   writing by LTX-Credence, you have no license to use or exploit this   *
*   program, and all use, disclosure, and/or reproduction is prohibited   *
*   unless authorized in writing by an officer of LTX-Credence.           *
*   All Rights Reserved.                                                  *
\*************************************************************************/

#include <ctime>
#include "sys/utsname.h"
#include "support_lib/prism/prismUnitTestDebug.h"

using namespace LTXC::PHX_PRISM;

namespace {
    std::string testPinsVar(stringVar("TestPins"));
    std::string connectPinsVar(stringVar("ConnectPins"));
    const PinML testPins(testPinsVar.empty() ? "allDigPins" : testPinsVar.c_str());
    const PinML connectPins(connectPinsVar.empty() ? "digAP" : connectPinsVar.c_str());
    const PinML awgConnectPins("awg1ap+awg2ap");
    int maxLoops(64);
    int numPins = testPins.GetNumPins();
    int numPinsConnect = connectPins.GetNumPins();
    const PinML pinTrigStart("trOut");
    const double unitsFactor(1e6);
}

// -----------------------------------------------------------------------------------

TEST(Init)
{
    static int loopNo = 1;
    if (intVar("NumLoopsToAverage"))
        maxLoops = intVar("NumLoopsToAverage");

    if (loopNo == 1)
    {
        time_t tm = time(NULL);
        struct utsname uts;
        uname(&uts);
        char hostName[HOST_NAME_MAX] = "Unknown";
        char userName[LOGIN_NAME_MAX] = "Unknown";
        gethostname(hostName, HOST_NAME_MAX);
        getlogin_r(userName, LOGIN_NAME_MAX);

        printf("\n");
        printf("Date          = %s", asctime(localtime(&tm)));
        printf("Build         = %s\n", getenv("TARGET_NAME"));
        printf("System        = %s %s\n", uts.sysname, uts.release);
        printf("Host          = %s\n", hostName);
        printf("User          = %s\n", userName);

        BoardInfoStruct boardInfoStruct = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);
        printf("Load board    = %04d-%02d %02d %2s %-30s\n", (int) boardInfoStruct.Prefix, (int) boardInfoStruct.PartNumber, (int) boardInfoStruct.Variation, (const char*) boardInfoStruct.Revision, "");  //(const char*) boardInfoStruct.PartName);

        std::cout << "\nTest Pins     = " << testPins << std::endl;
        std::cout << "Connect Pins  = " << connectPins << std::endl;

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
    std::cout << "Number of data points to average = " << maxLoops << std::endl;

    printf("The following is comma separated spreadsheet.\n");
    printf("################ Benchmark Test Begin ##############################\n");
    printf("\n");

    loopNo++;
}

// -----------------------------------------------------------------------------------

TEST(Test_Initialize)
{
    PrintTestName();
    {
        // Hot switch protection
        DSP.Stop(testPins);
        DSP.SetCommonModeOffset(testPins, 0.0);
        TIME.WaitForAllDelays();

        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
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
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                double time = 0;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    DSP.Initialize(pins);
                    time += TIME.StopTimer();
                }
                printf("%20g,", time / maxLoops * unitsFactor);
            }
            printf("\n");
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_Connect)
{
    PrintTestName();
    {
        // Hot switch protection
        DSP.Stop(testPins);
        DSP.SetCommonModeOffset(testPins, 0.0);
        TIME.WaitForAllDelays();

        Sites savedSites = ActiveSites;
        {
            DSP.Connect(awgConnectPins, DSP_LOOPBACK, DSP_MODE_SE);
            printf("Time (us) vs number of pins and number of sites. DSP_LOOPBACK/DSP_MODE_SE\n");
            printf("%20s,", "pins/sites");
            for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
            {
                SITE siteNo = *siteItr;
                printf("%20d,", siteNo);
            }
            printf("\n");

            PinML pins;

            for (int pinNo = 0; pinNo < numPinsConnect; pinNo++)
            {
                Sites sites;
                pins += connectPins[pinNo];
                printf("%20d,", pins.GetNumPins());
                TIME.Wait(1e-3);

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    sites += it.GetValue();
                    RunTime.SetActiveSites(sites);
                    double time = 0;
                    for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                    {
                        TIME.WaitForAllDelays();  // let the posted delay expire
                        TIME.StartTimer();
                        DSP.Connect(pins, DSP_LOOPBACK, DSP_MODE_SE);
                        time += TIME.StopTimer();
                        TIME.WaitForAllDelays();  // let the posted delay expire
                        DSP.Disconnect(pins, DSP_LOOPBACK);
                    }
                    printf("%20g,", time / maxLoops * unitsFactor);
                }
                printf("\n");
            }
            printf("\n");
            DSP.Disconnect(awgConnectPins, DSP_LOOPBACK);
        }

        {
            DSP.Connect(awgConnectPins, DSP_LOOPBACK, DSP_MODE_DIFF);
            printf("Time (us) vs number of pins and number of sites. DSP_LOOPBACK/DSP_MODE_DIFF\n");
            printf("%20s,", "pins/sites");
            for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
            {
                SITE siteNo = *siteItr;
                printf("%20d,", siteNo);
            }
            printf("\n");

            PinML pins;

            for (int pinNo = 0; pinNo < numPinsConnect; pinNo++)
            {
                Sites sites;
                pins += connectPins[pinNo];
                printf("%20d,", pins.GetNumPins());
                TIME.Wait(1e-3);

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    sites += it.GetValue();
                    RunTime.SetActiveSites(sites);
                    double time = 0;
                    for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                    {
                        TIME.WaitForAllDelays();  // let the posted delay expire
                        TIME.StartTimer();
                        DSP.Connect(pins, DSP_LOOPBACK, DSP_MODE_DIFF);
                        time += TIME.StopTimer();
                        TIME.WaitForAllDelays();  // let the posted delay expire
                        DSP.Disconnect(pins, DSP_LOOPBACK);
                    }
                    printf("%20g,", time / maxLoops * unitsFactor);
                }
                printf("\n");
            }
            printf("\n");
            DSP.Disconnect(awgConnectPins, DSP_LOOPBACK);
        }

        {
            printf("Time (us) vs number of pins and number of sites. DSP_TO_DUT/DSP_MODE_SE\n");
            printf("%20s,", "pins/sites");
            for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
            {
                SITE siteNo = *siteItr;
                printf("%20d,", siteNo);
            }
            printf("\n");

            PinML pins;

            for (int pinNo = 0; pinNo < numPinsConnect; pinNo++)
            {
                Sites sites;
                pins += connectPins[pinNo];
                printf("%20d,", pins.GetNumPins());
                TIME.Wait(1e-3);

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    sites += it.GetValue();
                    RunTime.SetActiveSites(sites);
                    double time = 0;
                    for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                    {
                        TIME.WaitForAllDelays();  // let the posted delay expire
                        TIME.StartTimer();
                        DSP.Connect(pins, DSP_TO_DUT, DSP_MODE_SE);
                        time += TIME.StopTimer();
                        TIME.WaitForAllDelays();  // let the posted delay expire
                        DSP.Disconnect(pins, DSP_TO_DUT);
                    }
                    printf("%20g,", time / maxLoops * unitsFactor);
                }
                printf("\n");
            }
            printf("\n");
        }

        {
            printf("Time (us) vs number of pins and number of sites. DSP_TO_DUT/DSP_MODE_DIFF\n");
            printf("%20s,", "pins/sites");
            for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
            {
                SITE siteNo = *siteItr;
                printf("%20d,", siteNo);
            }
            printf("\n");

            PinML pins;

            for (int pinNo = 0; pinNo < numPinsConnect; pinNo++)
            {
                Sites sites;
                pins += connectPins[pinNo];
                printf("%20d,", pins.GetNumPins());
                TIME.Wait(1e-3);

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    sites += it.GetValue();
                    RunTime.SetActiveSites(sites);
                    double time = 0;
                    for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                    {
                        TIME.WaitForAllDelays();  // let the posted delay expire
                        TIME.StartTimer();
                        DSP.Connect(pins, DSP_TO_DUT, DSP_MODE_DIFF);
                        time += TIME.StopTimer();
                        TIME.WaitForAllDelays();  // let the posted delay expire
                        DSP.Disconnect(pins, DSP_TO_DUT);
                    }
                    printf("%20g,", time / maxLoops * unitsFactor);
                }
                printf("\n");
            }
            printf("\n");
        }

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_Disconnect)
{
    PrintTestName();
    {
        // Hot switch protection
        DSP.Stop(testPins);
        DSP.SetCommonModeOffset(testPins, 0.0);
        TIME.WaitForAllDelays();

        Sites savedSites = ActiveSites;
        {
            DSP.Connect(awgConnectPins, DSP_LOOPBACK, DSP_MODE_SE);
            printf("Time (us) vs number of pins and number of sites. DSP_LOOPBACK/DSP_MODE_SE\n");
            printf("%20s,", "pins/sites");
            for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
            {
                SITE siteNo = *siteItr;
                printf("%20d,", siteNo);
            }
            printf("\n");

            PinML pins;

            for (int pinNo = 0; pinNo < numPinsConnect; pinNo++)
            {
                Sites sites;
                pins += connectPins[pinNo];
                printf("%20d,", pins.GetNumPins());
                TIME.Wait(1e-3);

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    sites += it.GetValue();
                    RunTime.SetActiveSites(sites);
                    double time = 0;
                    for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                    {
                        TIME.WaitForAllDelays();  // let the posted delay expire
                        DSP.Connect(pins, DSP_LOOPBACK, DSP_MODE_SE);
                        TIME.WaitForAllDelays();  // let the posted delay expire
                        TIME.StartTimer();
                        DSP.Disconnect(pins, DSP_LOOPBACK);
                        time += TIME.StopTimer();
                    }
                    printf("%20g,", time / maxLoops * unitsFactor);
                }
                printf("\n");
            }
            printf("\n");
            DSP.Disconnect(awgConnectPins, DSP_LOOPBACK);
        }

        {
            DSP.Connect(awgConnectPins, DSP_LOOPBACK, DSP_MODE_DIFF);
            printf("Time (us) vs number of pins and number of sites. DSP_LOOPBACK/DSP_MODE_DIFF\n");
            printf("%20s,", "pins/sites");
            for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
            {
                SITE siteNo = *siteItr;
                printf("%20d,", siteNo);
            }
            printf("\n");

            PinML pins;

            for (int pinNo = 0; pinNo < numPinsConnect; pinNo++)
            {
                Sites sites;
                pins += connectPins[pinNo];
                printf("%20d,", pins.GetNumPins());
                TIME.Wait(1e-3);

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    sites += it.GetValue();
                    RunTime.SetActiveSites(sites);
                    double time = 0;
                    for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                    {
                        TIME.WaitForAllDelays();  // let the posted delay expire
                        DSP.Connect(pins, DSP_LOOPBACK, DSP_MODE_DIFF);
                        TIME.WaitForAllDelays();  // let the posted delay expire
                        TIME.StartTimer();
                        DSP.Disconnect(pins, DSP_LOOPBACK);
                        time += TIME.StopTimer();
                    }
                    printf("%20g,", time / maxLoops * unitsFactor);
                }
                printf("\n");
            }
            printf("\n");
            DSP.Disconnect(awgConnectPins, DSP_LOOPBACK);
        }

        {
            printf("Time (us) vs number of pins and number of sites. DSP_TO_DUT/DSP_MODE_SE\n");
            printf("%20s,", "pins/sites");
            for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
            {
                SITE siteNo = *siteItr;
                printf("%20d,", siteNo);
            }
            printf("\n");

            PinML pins;

            for (int pinNo = 0; pinNo < numPinsConnect; pinNo++)
            {
                Sites sites;
                pins += connectPins[pinNo];
                printf("%20d,", pins.GetNumPins());
                TIME.Wait(1e-3);

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    sites += it.GetValue();
                    RunTime.SetActiveSites(sites);
                    double time = 0;
                    for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                    {
                        TIME.WaitForAllDelays();  // let the posted delay expire
                        DSP.Connect(pins, DSP_TO_DUT, DSP_MODE_SE);
                        TIME.WaitForAllDelays();  // let the posted delay expire
                        TIME.StartTimer();
                        DSP.Disconnect(pins, DSP_TO_DUT);
                        time += TIME.StopTimer();
                    }
                    printf("%20g,", time / maxLoops * unitsFactor);
                }
                printf("\n");
            }
            printf("\n");
        }

        {
            printf("Time (us) vs number of pins and number of sites. DSP_TO_DUT/DSP_MODE_DIFF\n");
            printf("%20s,", "pins/sites");
            for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
            {
                SITE siteNo = *siteItr;
                printf("%20d,", siteNo);
            }
            printf("\n");

            PinML pins;

            for (int pinNo = 0; pinNo < numPinsConnect; pinNo++)
            {
                Sites sites;
                pins += connectPins[pinNo];
                printf("%20d,", pins.GetNumPins());
                TIME.Wait(1e-3);

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    sites += it.GetValue();
                    RunTime.SetActiveSites(sites);
                    double time = 0;
                    for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                    {
                        TIME.WaitForAllDelays();  // let the posted delay expire
                        DSP.Connect(pins, DSP_TO_DUT, DSP_MODE_DIFF);
                        TIME.WaitForAllDelays();  // let the posted delay expire
                        TIME.StartTimer();
                        DSP.Disconnect(pins, DSP_TO_DUT);
                        time += TIME.StopTimer();
                    }
                    printf("%20g,", time / maxLoops * unitsFactor);
                }
                printf("\n");
            }
            printf("\n");
        }

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_GetConnectState)
{
    PrintTestName();
    {
        // Hot switch protection
        DSP.Stop(testPins);
        DSP.SetCommonModeOffset(testPins, 0.0);
        TIME.WaitForAllDelays();

        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
        printf("%20s,", "pins/sites");
        for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
        {
            SITE siteNo = *siteItr;
            printf("%20d,", siteNo);
        }
        printf("\n");

        PinML pins;

        for (int pinNo = 0; pinNo < numPinsConnect; pinNo++)
        {
            Sites sites;
            pins += connectPins[pinNo];
            printf("%20d,", pins.GetNumPins());
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                DSP.Connect(pins, DSP_TO_DUT, DSP_MODE_SE);
                double time = 0;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    DSP.GetConnectState(pins, DSP_TO_DUT);
                    time += TIME.StopTimer();
                }
                printf("%20g,", time / maxLoops * unitsFactor);
                DSP.Disconnect(pins, DSP_TO_DUT);
                TIME.WaitForAllDelays();  // let the posted delay expire
            }
            printf("\n");
        }
        printf("\n");
        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_GetConnectMode)
{
    PrintTestName();
    {
        // Hot switch protection
        DSP.Stop(testPins);
        DSP.SetCommonModeOffset(testPins, 0.0);
        TIME.WaitForAllDelays();

        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
        printf("%20s,", "pins/sites");
        for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
        {
            SITE siteNo = *siteItr;
            printf("%20d,", siteNo);
        }
        printf("\n");

        PinML pins;

        for (int pinNo = 0; pinNo < numPinsConnect; pinNo++)
        {
            Sites sites;
            pins += connectPins[pinNo];
            printf("%20d,", pins.GetNumPins());
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                DSP.Connect(pins, DSP_TO_DUT, DSP_MODE_SE);
                double time = 0;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    DSP.GetConnectMode(pins, DSP_TO_DUT);
                    time += TIME.StopTimer();
                }
                printf("%20g,", time / maxLoops * unitsFactor);
                DSP.Disconnect(pins, DSP_TO_DUT);
                TIME.WaitForAllDelays();  // let the posted delay expire
            }
            printf("\n");
        }
        printf("\n");
        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_SetSampleRate)
{
    PrintTestName();
    {
        StringS waveformName = "SetSampleRateWaveform";
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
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
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                DSP.DefineWaveform(waveformName, pins);
                double time = 0;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    DSP.SetSampleRate(waveformName, 1e6);
                    time += TIME.StopTimer();
                    DSP.SetSampleRate(waveformName, 1e8);
                }
                printf("%20g,", time / maxLoops * unitsFactor);
                DSP.DeleteWaveform(waveformName);
            }
            printf("\n");
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_GetSampleRate)
{
    PrintTestName();
    {
        StringS waveformName = "GetSampleRateWaveform";
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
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
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                DSP.DefineWaveform(waveformName, pins);
                DSP.SetPoints(waveformName, 1024);
                DSP.SetSampleRate(waveformName, 1e8);
                DSP.Select(waveformName, pins);
                DSP.Prepare();
                double time = 0;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    DSP.GetSampleRate(waveformName, pins);
                    time += TIME.StopTimer();
                }
                printf("%20g,", time / maxLoops * unitsFactor);
                DSP.DeleteWaveform(waveformName);
            }
            printf("\n");
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_GetDecimationRatio)
{
    PrintTestName();
    {
        StringS waveformName = "GetDecimationRatioWaveform";
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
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
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                DSP.DefineWaveform(waveformName, pins);
                DSP.SetPoints(waveformName, 1024);
                DSP.SetSampleRate(waveformName, 1e6);
                DSP.Select(waveformName, pins);
                DSP.Prepare();
                double time = 0;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    DSP.GetDecimationRatio(pins);
                    time += TIME.StopTimer();
                }
                printf("%20g,", time / maxLoops * unitsFactor);
                DSP.DeleteWaveform(waveformName);
            }
            printf("\n");
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_SetRange)
{
    PrintTestName();
    {
        StringS waveformName = "SetRangeWaveform";
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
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
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                DSP.DefineWaveform(waveformName, pins);
                double time = 0;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    DSP.SetRange(waveformName, 0.5);
                    time += TIME.StopTimer();
                    DSP.SetRange(waveformName, 0.1);
                }
                printf("%20g,", time / maxLoops * unitsFactor);
                DSP.DeleteWaveform(waveformName);
            }
            printf("\n");
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_GetRange)
{
    PrintTestName();
    {
        StringS waveformName = "GetRangeWaveform";
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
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
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                DSP.DefineWaveform(waveformName, pins);
                DSP.SetSampleRate(waveformName, 1e6);
                DSP.SetPoints(waveformName, 1024);
                DSP.Select(waveformName, pins);
                DSP.Prepare();
                double time = 0;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    DSP.GetRange(waveformName, pins);
                    time += TIME.StopTimer();
                }
                printf("%20g,", time / maxLoops * unitsFactor);
                DSP.DeleteWaveform(waveformName);
            }
            printf("\n");
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_SetCommonModeOffset)
{
    PrintTestName();
    {
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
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
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                double time = 0;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    DSP.SetCommonModeOffset(pins, 1.0);
                    time += TIME.StopTimer();
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    DSP.SetCommonModeOffset(pins, 0.0);
                }
                printf("%20g,", time / maxLoops * unitsFactor);
            }
            printf("\n");
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_GetCommonModeOffset)
{
    PrintTestName();
    {
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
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
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                double time = 0;
                DSP.SetCommonModeOffset(pins, 0.0);
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    DSP.GetCommonModeOffset(pins);
                    time += TIME.StopTimer();
                }
                printf("%20g,", time / maxLoops * unitsFactor);
            }
            printf("\n");
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_SetOffsetMode)
{
    PrintTestName();
    {
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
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
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                double time = 0;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    DSP.SetOffsetMode(pins, DSP_OFFSET_INTERNAL);
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    DSP.SetOffsetMode(pins, DSP_OFFSET_GROUND);
                    time += TIME.StopTimer();
                }
                printf("%20g,", time / maxLoops * unitsFactor);
            }
            printf("\n");
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_GetOffsetMode)
{
    PrintTestName();
    {
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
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
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                double time = 0;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    DSP.GetOffsetMode(pins);
                    time += TIME.StopTimer();
                }
                printf("%20g,", time / maxLoops * unitsFactor);
            }
            printf("\n");
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_ConnectTrigger)
{
    PrintTestName();
    {
        UnitTestSetupObjects setupObjects("SyncTable1");
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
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
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                double time = 0;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    DSP.ConnectTrigger(pins, DSP_TRIGGER_START, "mySyncRef");
                    time += TIME.StopTimer();
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    DSP.DisconnectTrigger(pins, DSP_TRIGGER_START);
                }
                printf("%20g,", time / maxLoops * unitsFactor);
            }
            printf("\n");
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_DisconnectTrigger)
{
    PrintTestName();
    {
        UnitTestSetupObjects setupObjects("SyncTable1");
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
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
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                double time = 0;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    DSP.ConnectTrigger(pins, DSP_TRIGGER_START, "mySyncRef");
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    DSP.DisconnectTrigger(pins, DSP_TRIGGER_START);
                    time += TIME.StopTimer();
                }
                printf("%20g,", time / maxLoops * unitsFactor);
            }
            printf("\n");
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_GetTriggerConnectState)
{
    PrintTestName();
    {
        UnitTestSetupObjects setupObjects("SyncTable1");
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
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
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                DSP.ConnectTrigger(pins, DSP_TRIGGER_START, "mySyncRef");
                double time = 0;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    DSP.GetTriggerConnectState(pins, DSP_TRIGGER_START);
                    time += TIME.StopTimer();
                }
                DSP.DisconnectTrigger(pins, DSP_TRIGGER_START);
                printf("%20g,", time / maxLoops * unitsFactor);
            }
            printf("\n");
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_GetTriggerSyncRef)
{
    PrintTestName();
    {
        UnitTestSetupObjects setupObjects("SyncTable1");
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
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
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                DSP.ConnectTrigger(pins, DSP_TRIGGER_START, "mySyncRef");
                double time = 0;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    DSP.GetTriggerSyncRef(pins, DSP_TRIGGER_START);
                    time += TIME.StopTimer();
                }
                DSP.DisconnectTrigger(pins, DSP_TRIGGER_START);
                printf("%20g,", time / maxLoops * unitsFactor);
            }
            printf("\n");
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_SetTriggerDelay)
{
    PrintTestName();
    {
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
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
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                double time = 0;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    DSP.SetTriggerDelay(pins, 1e-4);
                    time += TIME.StopTimer();
                    DSP.SetTriggerDelay(pins, 0.0);
                }
                printf("%20g,", time / maxLoops * unitsFactor);
            }
            printf("\n");
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_GetTriggerDelay)
{
    PrintTestName();
    {
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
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
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                double time = 0;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    DSP.SetTriggerDelay(pins, 0.0);
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    DSP.GetTriggerDelay(pins);
                    time += TIME.StopTimer();
                }
                printf("%20g,", time / maxLoops * unitsFactor);
            }
            printf("\n");
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_SetDUTImpedance)
{
    PrintTestName();
    {
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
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
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                double time = 0;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    DSP.SetDUTImpedance(pins, 50.0);
                    time += TIME.StopTimer();
                    DSP.SetDUTImpedance(pins, DBL_MAX);
                }
                printf("%20g,", time / maxLoops * unitsFactor);
            }
            printf("\n");
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_GetDUTImpedance)
{
    PrintTestName();
    {
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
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
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                double time = 0;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    DSP.GetDUTImpedance(pins);
                    time += TIME.StopTimer();
                }
                printf("%20g,", time / maxLoops * unitsFactor);
            }
            printf("\n");
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_SetInvalidMeasureValue)
{
    PrintTestName();
    {
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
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
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                double time = 0;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    DSP.SetInvalidMeasureValue(pins, 8888);
                    time += TIME.StopTimer();
                    DSP.SetInvalidMeasureValue(pins, UTL_FAIL_VALUE);
                }
                printf("%20g,", time / maxLoops * unitsFactor);
            }
            printf("\n");
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_GetInvalidMeasureValue)
{
    PrintTestName();
    {
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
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
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                DSP.SetInvalidMeasureValue(pins, 8888);
                double time = 0;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    DSP.GetInvalidMeasureValue(pins);
                    time += TIME.StopTimer();
                }
                printf("%20g,", time / maxLoops * unitsFactor);
            }
            printf("\n");
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_GetMeasureInvertFlag)
{
    PrintTestName();
    {
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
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
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                double time = 0;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    DSP.GetMeasureInvertFlag(pins);
                    time += TIME.StopTimer();
                }
                printf("%20g,", time / maxLoops * unitsFactor);
            }
            printf("\n");
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_SetUTPAveraging)
{
    PrintTestName();
    {
        StringS waveformName = "SetUTPAveragingWaveform";
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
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
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                DSP.DefineWaveform(waveformName, pins);
                DSP.SetSampleRate(waveformName, 3e6);
                DSP.SetPoints(waveformName, 1024);
                double time = 0;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    DSP.SetUTPAveraging(waveformName, 2);
                    time += TIME.StopTimer();
                    DSP.SetUTPAveraging(waveformName, 1);
                }
                printf("%20g,", time / maxLoops * unitsFactor);
                DSP.DeleteWaveform(waveformName);
            }
            printf("\n");
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_GetUTPAveraging)
{
    PrintTestName();
    {
        StringS waveformName = "GetUTPAveragingWaveform";
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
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
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                DSP.DefineWaveform(waveformName, pins);
                DSP.SetSampleRate(waveformName, 3e6);
                DSP.SetPoints(waveformName, 1024);
                DSP.SetUTPAveraging(waveformName, 2);
                double time = 0;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    DSP.GetUTPAveraging(waveformName);
                    time += TIME.StopTimer();
                }
                printf("%20g,", time / maxLoops * unitsFactor);
                DSP.DeleteWaveform(waveformName);
            }
            printf("\n");
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_ReadWaveform)
{
    PrintTestName();
    {
        StringS waveformName = "ReadWaveformWaveform";
        Sites savedSites = ActiveSites;

        for (int numPoints(1e3); numPoints < 1e7; numPoints *= 10)
        {
            printf("Time (us) vs number of pins and number of sites. %d points.\n", numPoints);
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
                TIME.Wait(1e-3);

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    sites += it.GetValue();
                    RunTime.SetActiveSites(sites);
                    DSP.DefineWaveform(waveformName, pins);
                    DSP.SetSampleRate(waveformName, 3e6);
                    DSP.SetPoints(waveformName, numPoints);
                    DSP.Select(waveformName, pins);
                    DSP.Prepare();
                    DSP.Start(pins);
                    FloatM2D dataM2D, dataSimM2D(pins.GetNumPins(), numPoints, UTL_VOID);
                    double time = 0;
                    for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                    {
                        TIME.WaitForAllDelays();  // let the posted delay expire
                        TIME.StartTimer();
                        DSP.ReadWaveform(waveformName, pins, dataM2D, dataSimM2D);
                        time += TIME.StopTimer();
                        TIME.WaitForAllDelays();  // let the posted delay expire
                    }
                    printf("%20g,", time / maxLoops * unitsFactor);
                    DSP.Stop(pins);
                    DSP.DeleteWaveform(waveformName);
                }
                printf("\n");
            }
            printf("\n");
        }
        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_Prepare)
{
    PrintTestName();
    {
        StringS waveformName = "PrepareWaveform";
        StringS sequenceName = "PrepareSequence";
        Sites savedSites = ActiveSites;

        {
            printf("Time (us) vs number of pins and number of sites. Waveform Prepare.\n");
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
                TIME.Wait(1e-3);

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    sites += it.GetValue();
                    RunTime.SetActiveSites(sites);
                    double time = 0;
                    DSP.DefineWaveform(waveformName, pins);
                    DSP.SetSampleRate(waveformName, 3e6);
                    DSP.SetPoints(waveformName, 1024);
                    DSP.SetCommonModeOffset(pins, 0.5);
                    DSP.SetDUTImpedance(pins, 50.0);
                    for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                    {
                        DSP.Select(waveformName, pins);
                        TIME.WaitForAllDelays();  // let the posted delay expire
                        TIME.StartTimer();
                        DSP.Prepare();
                        time += TIME.StopTimer();
                        TIME.WaitForAllDelays();  // let the posted delay expire
                    }
                    printf("%20g,", time / maxLoops * unitsFactor);
                    DSP.SetCommonModeOffset(pins, 0.0);
                    DSP.SetDUTImpedance(pins, DBL_MAX);
                    DSP.DeleteWaveform(waveformName);
                }
                printf("\n");
            }
            printf("\n");

            RunTime.SetActiveSites(savedSites);
        }

        vector<StringS> waveformNames;
        for (int ii(0); ii < 50; ++ii)
            waveformNames.push_back(("PrepareWavelet" + std::to_string(ii+1)).c_str());

        for (int numWfs(1); numWfs < 50; numWfs += 10)
        {
            printf("Time (us) vs number of pins and number of sites. Sequence Prepare with %d wavelets.\n", numWfs);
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
                TIME.Wait(1e-3);

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    sites += it.GetValue();
                    RunTime.SetActiveSites(sites);
                    double time = 0;
                    DSP.DefineSequence(sequenceName, pins);
                    DSP.SetSampleRate(sequenceName, 3e6);
                    for (int wfIdx(0); wfIdx < numWfs; ++wfIdx)
                    {
                        DSP.DefineWaveform(waveformNames[wfIdx], pins);
                        DSP.SetPoints(waveformNames[wfIdx], 1024);
                        DSP.AddWavelet(sequenceName, DSPSequenceSetupStruct(("Wavelet" + std::to_string(wfIdx)).c_str(), waveformNames[wfIdx]));
                    }
                    for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                    {
                        DSP.Select(sequenceName, pins);
                        TIME.WaitForAllDelays();  // let the posted delay expire
                        TIME.StartTimer();
                        DSP.Prepare();
                        time += TIME.StopTimer();
                        TIME.WaitForAllDelays();  // let the posted delay expire
                    }
                    printf("%20g,", time / maxLoops * unitsFactor);
                    DSP.SetCommonModeOffset(pins, 0.0);
                    DSP.DeleteSequence(sequenceName);
                    for (int wfIdx(0); wfIdx < numWfs; ++wfIdx)
                        DSP.DeleteWaveform(waveformNames[wfIdx]);
                }
                printf("\n");
            }
            printf("\n");

            RunTime.SetActiveSites(savedSites);
        }
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_Select)
{
    PrintTestName();
    {
        StringS waveformName = "SelectWaveform";
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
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
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                double time = 0;
                DSP.DefineWaveform(waveformName, pins);
                DSP.SetCommonModeOffset(pins, 0.5);
                DSP.SetDUTImpedance(pins, 50.0);
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    DSP.Select(waveformName, pins);
                    time += TIME.StopTimer();
                }
                printf("%20g,", time / maxLoops * unitsFactor);
                DSP.SetCommonModeOffset(pins, 0.0);
                DSP.SetDUTImpedance(pins, DBL_MAX);
                DSP.DeleteWaveform(waveformName);
            }
            printf("\n");
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_Start)
{
    PrintTestName();
    {
        StringS waveformName = "StartWaveform";
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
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
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                double time = 0;
                DSP.DefineWaveform(waveformName, pins);
                DSP.SetPoints(waveformName, 1024);
                DSP.SetSampleRate(waveformName, 1e8);
                DSP.Select(waveformName, pins);
                DSP.Prepare();
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    DSP.Start(pins);
                    time += TIME.StopTimer();
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    DSP.Stop(pins);
                }
                printf("%20g,", time / maxLoops * unitsFactor);
                DSP.DeleteWaveform(waveformName);
            }
            printf("\n");
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_Stop)
{
    PrintTestName();
    {
        StringS waveformName = "StopWaveform";
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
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
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                double time = 0;
                DSP.DefineWaveform(waveformName, pins);
                DSP.SetPoints(waveformName, 1024);
                DSP.SetSampleRate(waveformName, 1e8);
                DSP.Select(waveformName, pins);
                DSP.Prepare();
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    DSP.Start(pins);
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    DSP.Stop(pins);
                    time += TIME.StopTimer();
                }
                printf("%20g,", time / maxLoops * unitsFactor);
                DSP.DeleteWaveform(waveformName);
            }
            printf("\n");
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_ReadOverrangeFlag)
{
    PrintTestName();
    {
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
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
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                double time = 0;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    DSP.ReadOverrangeFlag(pins);
                    time += TIME.StopTimer();
                }
                printf("%20g,", time / maxLoops * unitsFactor);
            }
            printf("\n");
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_SetTimeout)
{
    PrintTestName();
    {
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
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
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                double time = 0;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    DSP.SetTimeout(1e-3);
                    time += TIME.StopTimer();
                    DSP.SetTimeout(2e-3);
                }
                printf("%20g,", time / maxLoops * unitsFactor);
            }
            printf("\n");
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_GetTimeout)
{
    PrintTestName();
    {
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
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
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                double time = 0;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    DSP.GetTimeout();
                    time += TIME.StopTimer();
                }
                printf("%20g,", time / maxLoops * unitsFactor);
            }
            printf("\n");
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_Wait)
{
    PrintTestName();
    {
        StringS waveformName = "WaitWaveform";
        UnitTestSetupObjects setupObjects("SyncTable1");
        Sites savedSites = ActiveSites;
        {
            printf("Time (us) vs number of pins and number of sites. Timeout = False.\n");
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
                TIME.Wait(1e-3);

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    sites += it.GetValue();
                    RunTime.SetActiveSites(sites);
                    DSP.DefineWaveform(waveformName, pins);
                    DSP.SetPoints(waveformName, 1024);
                    DSP.SetSampleRate(waveformName, 1e8);
                    DSP.Select(waveformName, pins);
                    DSP.Prepare();
                    DSP.ConnectTrigger(pins, DSP_TRIGGER_START, "mySyncRef");
                    SYS.ConnectSyncRef(pinTrigStart, "mySyncRef");
                    DSP.SetTimeout(12e-3); // 12 ms
                    double time = 0;
                    for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                    {
                        TIME.WaitForAllDelays();  // let the posted delay expire
                        DSP.Start(pins); // arm
                        SYS.GenerateTrigger(pinTrigStart); // start
                        TIME.WaitForAllDelays();  // let the posted delay expire
                        TIME.StartTimer();
                        DSP.Wait(pins); // no timeout (on HW)
                        time += TIME.StopTimer();
                        DSP.Stop(pins);
                    }
                    printf("%20g,", time / maxLoops * unitsFactor);
                    DSP.DeleteWaveform(waveformName);
                    DSP.DisconnectTrigger(pins, DSP_TRIGGER_START);
                    SYS.DisconnectSyncRef(pinTrigStart);
                }
                printf("\n");
            }
            printf("\n");
        }

        {
            printf("Time (us) vs number of pins and number of sites. Timeout = True.\n");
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
                TIME.Wait(1e-3);

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    sites += it.GetValue();
                    RunTime.SetActiveSites(sites);
                    DSP.DefineWaveform(waveformName, pins);
                    DSP.SetPoints(waveformName, 1024);
                    DSP.SetSampleRate(waveformName, 1e8);
                    DSP.Select(waveformName, pins);
                    DSP.Prepare();
                    DSP.ConnectTrigger(pins, DSP_TRIGGER_START, "mySyncRef");
                    SYS.ConnectSyncRef(pinTrigStart, "mySyncRef");
                    DSP.SetTimeout(12e-3); // 12 ms
                    double time = 0;
                    for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                    {
                        TIME.WaitForAllDelays();  // let the posted delay expire
                        DSP.Start(pins); // arm but don't send trigger
                        TIME.WaitForAllDelays();  // let the posted delay expire
                        TIME.StartTimer();
                        DSP.Wait(pins); // 12 ms timeout (on HW)
                        time += TIME.StopTimer();
                        DSP.Stop(pins);
                    }
                    printf("%20g,", time / maxLoops * unitsFactor);
                    DSP.DeleteWaveform(waveformName);
                    DSP.DisconnectTrigger(pins, DSP_TRIGGER_START);
                    SYS.DisconnectSyncRef(pinTrigStart);
                }
                printf("\n");
            }
            printf("\n");
        }
        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_DefineWaveform)
{
    PrintTestName();
    {
        StringS waveformName = "DefineWaveformWaveform";
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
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
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                double time = 0;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    DSP.DefineWaveform(waveformName, pins);
                    time += TIME.StopTimer();
                    DSP.DeleteWaveform(waveformName);
                }
                printf("%20g,", time / maxLoops * unitsFactor);
            }
            printf("\n");
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_DefineSequence)
{
    PrintTestName();
    {
        StringS sequenceName = "DefineSequenceSequence";
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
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
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                double time = 0;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    DSP.DefineSequence(sequenceName, pins);
                    time += TIME.StopTimer();
                    DSP.DeleteSequence(sequenceName);
                }
                printf("%20g,", time / maxLoops * unitsFactor);
            }
            printf("\n");
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_DeleteWaveform)
{
    PrintTestName();
    {
        StringS waveformName = "DeleteWaveformWaveform";
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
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
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                double time = 0;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    DSP.DefineWaveform(waveformName, pins);
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    DSP.DeleteWaveform(waveformName);
                    time += TIME.StopTimer();
                }
                printf("%20g,", time / maxLoops * unitsFactor);
            }
            printf("\n");
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_DeleteAllWaveforms)
{
    PrintTestName();
    {
        vector<StringS> waveformNames;
        for (int ii(0); ii < 50; ++ii)
            waveformNames.push_back(("deletingWF" + std::to_string(ii+1)).c_str());
        Sites savedSites = ActiveSites;

        for (int numWfs(1); numWfs < 50; numWfs += 10)
        {
            printf("Time (us) vs number of pins and number of sites. %d waveforms to delete.\n", numWfs);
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
                TIME.Wait(1e-3);

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    sites += it.GetValue();
                    RunTime.SetActiveSites(sites);
                    double time = 0;
                    for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                    {
                        TIME.WaitForAllDelays();  // let the posted delay expire
                        for (int wfIdx(0); wfIdx < numWfs; ++wfIdx)
                            DSP.DefineWaveform(waveformNames[wfIdx], pins);
                        TIME.WaitForAllDelays();  // let the posted delay expire
                        TIME.StartTimer();
                        DSP.DeleteAllWaveforms();
                        time += TIME.StopTimer();
                    }
                    printf("%20g,", time / maxLoops * unitsFactor);
                }
                printf("\n");
            }
            printf("\n");
        }
        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_DeleteSequence)
{
    PrintTestName();
    {
        StringS sequenceName = "DeleteSequenceSequence";
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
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
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                double time = 0;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    DSP.DefineSequence(sequenceName, pins);
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    DSP.DeleteSequence(sequenceName);
                    time += TIME.StopTimer();
                }
                printf("%20g,", time / maxLoops * unitsFactor);
            }
            printf("\n");
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_DeleteAllSequences)
{
    PrintTestName();
    {
        vector<StringS> sequenceNames;
        for (int ii(0); ii < 50; ++ii)
            sequenceNames.push_back(("deletingSeq" + std::to_string(ii+1)).c_str());
        Sites savedSites = ActiveSites;

        for (int numSeqs(1); numSeqs < 50; numSeqs += 10)
        {
            printf("Time (us) vs number of pins and number of sites. %d sequences to delete.\n", numSeqs);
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
                TIME.Wait(1e-3);

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    sites += it.GetValue();
                    RunTime.SetActiveSites(sites);
                    double time = 0;
                    for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                    {
                        TIME.WaitForAllDelays();  // let the posted delay expire
                        for (int seqIdx(0); seqIdx < numSeqs; ++seqIdx)
                            DSP.DefineSequence(sequenceNames[seqIdx], pins);
                        TIME.WaitForAllDelays();  // let the posted delay expire
                        TIME.StartTimer();
                        DSP.DeleteAllSequences();
                        time += TIME.StopTimer();
                    }
                    printf("%20g,", time / maxLoops * unitsFactor);
                }
                printf("\n");
            }
            printf("\n");
        }
        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_GetWaveformNames)
{
    PrintTestName();
    {
        StringS waveformName = "GetWaveformNamesWaveform"; // TODO multiple wfs
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
        printf("%20s,", "pins/sites");
        for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
        {
            SITE siteNo = *siteItr;
            printf("%20d,", siteNo);
        }
        printf("\n");

        PinM pins(testPins[0]);
        Sites sites;
        printf("%20d,", 1);
        TIME.Wait(1e-3);

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            sites += it.GetValue();
            RunTime.SetActiveSites(sites);
            DSP.DefineWaveform(waveformName, pins);
            double time = 0;
            for (int loopNo = 0; loopNo < maxLoops; loopNo++)
            {
                TIME.WaitForAllDelays();  // let the posted delay expire
                TIME.StartTimer();
                DSP.GetWaveformNames(pins);
                time += TIME.StopTimer();
            }
            printf("%20g,", time / maxLoops * unitsFactor);
            DSP.DeleteWaveform(waveformName);
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_GetWaveformType)
{
    PrintTestName();
    {
        StringS waveformName = "GetWaveformTypeWaveform";
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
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
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                DSP.DefineWaveform(waveformName, pins);
                double time = 0;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    DSP.GetWaveformType(waveformName);
                    time += TIME.StopTimer();
                }
                printf("%20g,", time / maxLoops * unitsFactor);
                DSP.DeleteWaveform(waveformName);
            }
            printf("\n");
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_GetSequenceNames)
{
    PrintTestName();
    {
        StringS sequenceName = "GetSequenceNamesSequence"; // TODO multiple seqs
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
        printf("%20s,", "pins/sites");
        for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
        {
            SITE siteNo = *siteItr;
            printf("%20d,", siteNo);
        }
        printf("\n");

        PinM pins(testPins[0]);
        Sites sites;
        printf("%20d,", 1);
        TIME.Wait(1e-3);

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            sites += it.GetValue();
            RunTime.SetActiveSites(sites);
            DSP.DefineSequence(sequenceName, pins);
            double time = 0;
            for (int loopNo = 0; loopNo < maxLoops; loopNo++)
            {
                TIME.WaitForAllDelays();  // let the posted delay expire
                TIME.StartTimer();
                DSP.GetSequenceNames(pins);
                time += TIME.StopTimer();
            }
            printf("%20g,", time / maxLoops * unitsFactor);
            DSP.DeleteSequence(sequenceName);
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_AddWavelet)
{
    PrintTestName();
    {
        const StringS sequenceName = "AddWaveletSequence";
        const StringS waveformName = "AddWaveletWaveform";
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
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
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                DSP.DefineSequence(sequenceName, pins);
                DSP.DefineWaveform(waveformName, pins);
                double time = 0;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    DSP.AddWavelet(sequenceName, DSPSequenceSetupStruct("wavelet", waveformName));
                    time += TIME.StopTimer();
                }
                printf("%20g,", time / maxLoops * unitsFactor);
                DSP.DeleteSequence(sequenceName);
                DSP.DeleteWaveform(waveformName);
            }
            printf("\n");
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_GetWaveletCount)
{
    PrintTestName();
    {
        const StringS sequenceName = "GetWaveletCountSequence";
        const StringS waveformName = "GetWaveletCountWaveform";
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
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
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                DSP.DefineSequence(sequenceName, pins);
                DSP.DefineWaveform(waveformName, pins);
                DSP.AddWavelet(sequenceName, DSPSequenceSetupStruct("wavelet", waveformName));
                double time = 0;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    DSP.GetWaveletCount(sequenceName);
                    time += TIME.StopTimer();
                }
                printf("%20g,", time / maxLoops * unitsFactor);
                DSP.DeleteSequence(sequenceName);
                DSP.DeleteWaveform(waveformName);
            }
            printf("\n");
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_GetWaveletSettings)
{
    PrintTestName();
    {
        const StringS sequenceName = "GetWaveletSettingsSequence";
        const StringS waveformName = "GetWaveletSettingsWaveform";
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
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
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                DSP.DefineSequence(sequenceName, pins);
                DSP.DefineWaveform(waveformName, pins);
                DSP.AddWavelet(sequenceName, DSPSequenceSetupStruct("wavelet", waveformName));
                double time = 0;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    DSP.GetWaveletSettings(sequenceName, 0);
                    time += TIME.StopTimer();
                }
                printf("%20g,", time / maxLoops * unitsFactor);
                DSP.DeleteSequence(sequenceName);
                DSP.DeleteWaveform(waveformName);
            }
            printf("\n");
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_SetPoints)
{
    PrintTestName();
    {
        StringS waveformName = "SetPointsWaveform";
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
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
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                DSP.DefineWaveform(waveformName, pins);
                DSP.SetSampleRate(waveformName, 1e8);
                double time = 0;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    DSP.SetPoints(waveformName, 1024);
                    time += TIME.StopTimer();
                }
                printf("%20g,", time / maxLoops * unitsFactor);
                DSP.DeleteWaveform(waveformName);
            }
            printf("\n");
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_GetPoints)
{
    PrintTestName();
    {
        StringS waveformName = "GetPointsWaveform";
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites.\n");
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
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                DSP.DefineWaveform(waveformName, pins);
                DSP.SetSampleRate(waveformName, 1e8);
                DSP.SetPoints(waveformName, 1024);
                DSP.Select(waveformName, pins);
                DSP.Prepare();
                double time = 0;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    DSP.GetPoints(waveformName);
                    time += TIME.StopTimer();
                }
                printf("%20g,", time / maxLoops * unitsFactor);
                DSP.DeleteWaveform(waveformName);
            }
            printf("\n");
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

TEST(End)
{
    printf("################ Benchmark Test End  ###############################\n");
}
