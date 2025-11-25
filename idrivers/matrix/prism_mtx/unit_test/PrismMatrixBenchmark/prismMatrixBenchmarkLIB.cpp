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
    const double unitsFactor(1e6);
    int maxLoops(64);
}

// -----------------------------------------------------------------------------------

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

        printf("\n");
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
    if (intVar("NumLoopsToAverage")) 
        maxLoops = intVar("NumLoopsToAverage");
    std::cout << "Number of data points to average = " << maxLoops << std::endl;

    printf("The following is comma separated spreadsheet.\n");
    printf("################ Benchmark Test Begin ##############################\n");
    printf("\n");

    // Hot switch protection
    DSP.Stop("allPins");
    DSP.SetCommonModeOffset("allPins", 0.0);
    DSP.SetStaticDCOutput("allAwgPins", 0.0);

    loopNo++;
}

// -----------------------------------------------------------------------------------

TEST(Test_Connect)
{
    PrintTestName();
    {
        PinML pinsAP = "awgAP";
        PinML pinsBN = "awgBN";
        PinML pinsALTP = "awgALTP";
        PinML pinsALTN = "awgALTN";

        int numPins = pinsAP.GetNumPins();
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites. AWG Pins.\n");
        printf("%20s,", "pins/sites");
        for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
        {
            SITE siteNo = *siteItr;
            printf("%20d,", siteNo);
        }
        printf("\n");

        PinML pins;
        PinML altPins;

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            for (int pdx = 0; pdx < 2; pdx++) // to test ALTP+ALTN
            {
                Sites sites;
                if (pdx == 0)
                {
                    pins += pinsAP[pinNo];
                    altPins += pinsALTP[pinNo];
                }
                else
                {
                    pins += pinsBN[pinNo];
                    altPins += pinsALTN[pinNo];
                }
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
                        MATRIX.Connect(pins, altPins, false);
                        time += TIME.StopTimer();
                        TIME.WaitForAllDelays();  // let the posted delay expire
                        MATRIX.Disconnect(altPins);
                    }
                    printf("%20g,", time / maxLoops * unitsFactor);
                }
                printf("\n");
            }
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }

    {
        PinML pinsAP = "digAP";
        PinML pinsBN = "digBN";
        PinML pinsALTP = "digALTP";
        PinML pinsALTN = "digALTN";

        int numPins = pinsAP.GetNumPins();
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites. DIG Pins.\n");
        printf("%20s,", "pins/sites");
        for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
        {
            SITE siteNo = *siteItr;
            printf("%20d,", siteNo);
        }
        printf("\n");

        PinML pins;
        PinML altPins;

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            for (int pdx = 0; pdx < 2; pdx++) // to test ALTP+ALTN
            {
                Sites sites;
                if (pdx == 0)
                {
                    pins += pinsAP[pinNo];
                    altPins += pinsALTP[pinNo];
                }
                else
                {
                    pins += pinsBN[pinNo];
                    altPins += pinsALTN[pinNo];
                }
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
                        MATRIX.Connect(pins, altPins, false);
                        time += TIME.StopTimer();
                        TIME.WaitForAllDelays();  // let the posted delay expire
                        MATRIX.Disconnect(altPins);
                    }
                    printf("%20g,", time / maxLoops * unitsFactor);
                }
                printf("\n");
            }
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_ConnectVCM)
{
    PrintTestName();
    {
        PinML pinsVCM1 = "awgVCM1";
        PinML pinsVCM2 = "awgVCM2";

        int numPins = pinsVCM1.GetNumPins();
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites. AWG Pins.\n");
        printf("%20s,", "pins/sites");
        for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
        {
            SITE siteNo = *siteItr;
            printf("%20d,", siteNo);
        }
        printf("\n");

        PinML vcm1Pins;
        PinML vcm2Pins;

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            Sites sites;
            vcm1Pins += pinsVCM1[pinNo];
            vcm2Pins += pinsVCM2[pinNo];
            printf("%20d,", vcm1Pins.GetNumPins());
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                double time = 0;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    MATRIX.Connect(vcm1Pins);
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    MATRIX.Connect(vcm2Pins);
                    time += TIME.StopTimer();
                }
                printf("%20g,", time / maxLoops * unitsFactor);
            }
            printf("\n");
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }

    {
        PinML pinsVCM1 = "digVCM1";
        PinML pinsVCM2 = "digVCM2";

        int numPins = pinsVCM1.GetNumPins();
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites. DIG Pins.\n");
        printf("%20s,", "pins/sites");
        for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
        {
            SITE siteNo = *siteItr;
            printf("%20d,", siteNo);
        }
        printf("\n");

        PinML vcm1Pins;
        PinML vcm2Pins;

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            Sites sites;
            vcm1Pins += pinsVCM1[pinNo];
            vcm2Pins += pinsVCM2[pinNo];
            printf("%20d,", vcm1Pins.GetNumPins());
            TIME.Wait(1e-3);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);
                double time = 0;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    MATRIX.Connect(vcm1Pins);
                    TIME.WaitForAllDelays();  // let the posted delay expire
                    TIME.StartTimer();
                    MATRIX.Connect(vcm2Pins);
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

TEST(Test_Disconnect)
{
    PrintTestName();
    {
        PinML pinsAP = "awgAP";
        PinML pinsBN = "awgBN";
        PinML pinsALTP = "awgALTP";
        PinML pinsALTN = "awgALTN";

        int numPins = pinsAP.GetNumPins();
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites. AWG Pins.\n");
        printf("%20s,", "pins/sites");
        for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
        {
            SITE siteNo = *siteItr;
            printf("%20d,", siteNo);
        }
        printf("\n");

        PinML pins;
        PinML altPins;

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            for (int pdx = 0; pdx < 2; pdx++)
            {
                Sites sites;
                if (pdx == 0)
                {
                    pins += pinsAP[pinNo];
                    altPins += pinsALTP[pinNo];
                }
                else
                {
                    pins += pinsBN[pinNo];
                    altPins += pinsALTN[pinNo];
                }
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
                        MATRIX.Connect(pins, altPins, false);
                        TIME.WaitForAllDelays();  // let the posted delay expire
                        TIME.StartTimer();
                        MATRIX.Disconnect(altPins);
                        time += TIME.StopTimer();
                    }
                    printf("%20g,", time / maxLoops * unitsFactor);
                }
                printf("\n");
            }
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }

    {
        PinML pinsAP = "digAP";
        PinML pinsBN = "digBN";
        PinML pinsALTP = "digALTP";
        PinML pinsALTN = "digALTN";

        int numPins = pinsAP.GetNumPins();
        Sites savedSites = ActiveSites;

        printf("Time (us) vs number of pins and number of sites. DIG Pins.\n");
        printf("%20s,", "pins/sites");
        for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
        {
            SITE siteNo = *siteItr;
            printf("%20d,", siteNo);
        }
        printf("\n");

        PinML pins;
        PinML altPins;

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            for (int pdx = 0; pdx < 2; pdx++)
            {
                Sites sites;
                if (pdx == 0)
                {
                    pins += pinsAP[pinNo];
                    altPins += pinsALTP[pinNo];
                }
                else
                {
                    pins += pinsBN[pinNo];
                    altPins += pinsALTN[pinNo];
                }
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
                        MATRIX.Connect(pins, altPins, false);
                        TIME.WaitForAllDelays();  // let the posted delay expire
                        TIME.StartTimer();
                        MATRIX.Disconnect(altPins);
                        time += TIME.StopTimer();
                    }
                    printf("%20g,", time / maxLoops * unitsFactor);
                }
                printf("\n");
            }
        }
        printf("\n");

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(Test_GetConnectState)
{
    PrintTestName();
    {
        PinML pinsAP = "awgAP";
        PinML pinsBN = "awgBN";
        PinML pinsALTP = "awgALTP";
        PinML pinsALTN = "awgALTN";

        int numPins = pinsAP.GetNumPins();
        Sites savedSites = ActiveSites;

        // GetConnectState(AP, ALTP)
        {
            printf("Time (us) vs number of pins and number of sites. GetConnectState(AP, ALTP). AWG Pins.\n");
            printf("%20s,", "pins/sites");
            for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
            {
                SITE siteNo = *siteItr;
                printf("%20d,", siteNo);
            }
            printf("\n");

            PinML pins;
            PinML altPins;

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                for (int pdx = 0; pdx < 2; pdx++)
                {
                    Sites sites;
                    if (pdx == 0)
                    {
                        pins += pinsAP[pinNo];
                        altPins += pinsALTP[pinNo];
                    }
                    else
                    {
                        pins += pinsBN[pinNo];
                        altPins += pinsALTN[pinNo];
                    }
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
                            MATRIX.Connect(pins, altPins, false);
                            TIME.WaitForAllDelays();  // let the posted delay expire
                            TIME.StartTimer();
                            MATRIX.GetConnectState(pins, altPins);
                            time += TIME.StopTimer();
                            MATRIX.Disconnect(altPins);
                        }
                        printf("%20g,", time / maxLoops * unitsFactor);
                    }
                    printf("\n");
                }
            }
            printf("\n");
        }
        // GetConnectState(ALTP, AP)
        {
            printf("Time (us) vs number of pins and number of sites. GetConnectState(ALTP, AP). AWG Pins.\n");
            printf("%20s,", "pins/sites");
            for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
            {
                SITE siteNo = *siteItr;
                printf("%20d,", siteNo);
            }
            printf("\n");

            PinML pins;
            PinML altPins;

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                for (int pdx = 0; pdx < 2; pdx++)
                {
                    Sites sites;
                    if (pdx == 0)
                    {
                        pins += pinsAP[pinNo];
                        altPins += pinsALTP[pinNo];
                    }
                    else
                    {
                        pins += pinsBN[pinNo];
                        altPins += pinsALTN[pinNo];
                    }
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
                            MATRIX.Connect(pins, altPins, false);
                            TIME.WaitForAllDelays();  // let the posted delay expire
                            TIME.StartTimer();
                            MATRIX.GetConnectState(altPins, pins);
                            time += TIME.StopTimer();
                            MATRIX.Disconnect(altPins);
                        }
                        printf("%20g,", time / maxLoops * unitsFactor);
                    }
                    printf("\n");
                }
            }
            printf("\n");
        }
        // GetConnectState(ALTP)
        {
            printf("Time (us) vs number of pins and number of sites. GetConnectState(ALTP). AWG Pins.\n");
            printf("%20s,", "pins/sites");
            for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
            {
                SITE siteNo = *siteItr;
                printf("%20d,", siteNo);
            }
            printf("\n");

            PinML pins;
            PinML altPins;

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                for (int pdx = 0; pdx < 2; pdx++)
                {
                    Sites sites;
                    if (pdx == 0)
                    {
                        pins += pinsAP[pinNo];
                        altPins += pinsALTP[pinNo];
                    }
                    else
                    {
                        pins += pinsBN[pinNo];
                        altPins += pinsALTN[pinNo];
                    }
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
                            MATRIX.Connect(pins, altPins, false);
                            TIME.WaitForAllDelays();  // let the posted delay expire
                            TIME.StartTimer();
                            MATRIX.GetConnectState(altPins);
                            time += TIME.StopTimer();
                            MATRIX.Disconnect(altPins);
                        }
                        printf("%20g,", time / maxLoops * unitsFactor);
                    }
                    printf("\n");
                }
            }
            printf("\n");
        }
        // GetConnectState(AP)
        {
            printf("Time (us) vs number of pins and number of sites. GetConnectState(AP). AWG Pins.\n");
            printf("%20s,", "pins/sites");
            for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
            {
                SITE siteNo = *siteItr;
                printf("%20d,", siteNo);
            }
            printf("\n");

            PinML pins;
            PinML altPins;

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                for (int pdx = 0; pdx < 2; pdx++)
                {
                    Sites sites;
                    if (pdx == 0)
                    {
                        pins += pinsAP[pinNo];
                        altPins += pinsALTP[pinNo];
                    }
                    else
                    {
                        pins += pinsBN[pinNo];
                        altPins += pinsALTN[pinNo];
                    }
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
                            MATRIX.Connect(pins, altPins, false);
                            TIME.WaitForAllDelays();  // let the posted delay expire
                            TIME.StartTimer();
                            MATRIX.GetConnectState(pins);
                            time += TIME.StopTimer();
                            MATRIX.Disconnect(altPins);
                        }
                        printf("%20g,", time / maxLoops * unitsFactor);
                    }
                    printf("\n");
                }
            }
            printf("\n");
        }

        RunTime.SetActiveSites(savedSites);
    }

    {
        PinML pinsAP = "digAP";
        PinML pinsBN = "digBN";
        PinML pinsALTP = "digALTP";
        PinML pinsALTN = "digALTN";

        int numPins = pinsAP.GetNumPins();
        Sites savedSites = ActiveSites;

        // GetConnectState(AP, ALTP)
        {
            printf("Time (us) vs number of pins and number of sites. GetConnectState(AP, ALTP). DIG Pins.\n");
            printf("%20s,", "pins/sites");
            for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
            {
                SITE siteNo = *siteItr;
                printf("%20d,", siteNo);
            }
            printf("\n");

            PinML pins;
            PinML altPins;

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                for (int pdx = 0; pdx < 2; pdx++)
                {
                    Sites sites;
                    if (pdx == 0)
                    {
                        pins += pinsAP[pinNo];
                        altPins += pinsALTP[pinNo];
                    }
                    else
                    {
                        pins += pinsBN[pinNo];
                        altPins += pinsALTN[pinNo];
                    }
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
                            MATRIX.Connect(pins, altPins, false);
                            TIME.WaitForAllDelays();  // let the posted delay expire
                            TIME.StartTimer();
                            MATRIX.GetConnectState(pins, altPins);
                            time += TIME.StopTimer();
                            MATRIX.Disconnect(altPins);
                        }
                        printf("%20g,", time / maxLoops * unitsFactor);
                    }
                    printf("\n");
                }
            }
            printf("\n");
        }
        // GetConnectState(ALTP, AP)
        {
            printf("Time (us) vs number of pins and number of sites. GetConnectState(ALTP, AP). DIG Pins.\n");
            printf("%20s,", "pins/sites");
            for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
            {
                SITE siteNo = *siteItr;
                printf("%20d,", siteNo);
            }
            printf("\n");

            PinML pins;
            PinML altPins;

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                for (int pdx = 0; pdx < 2; pdx++)
                {
                    Sites sites;
                    if (pdx == 0)
                    {
                        pins += pinsAP[pinNo];
                        altPins += pinsALTP[pinNo];
                    }
                    else
                    {
                        pins += pinsBN[pinNo];
                        altPins += pinsALTN[pinNo];
                    }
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
                            MATRIX.Connect(pins, altPins, false);
                            TIME.WaitForAllDelays();  // let the posted delay expire
                            TIME.StartTimer();
                            MATRIX.GetConnectState(altPins, pins);
                            time += TIME.StopTimer();
                            MATRIX.Disconnect(altPins);
                        }
                        printf("%20g,", time / maxLoops * unitsFactor);
                    }
                    printf("\n");
                }
            }
            printf("\n");
        }
        // GetConnectState(ALTP)
        {
            printf("Time (us) vs number of pins and number of sites. GetConnectState(ALTP). DIG Pins.\n");
            printf("%20s,", "pins/sites");
            for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
            {
                SITE siteNo = *siteItr;
                printf("%20d,", siteNo);
            }
            printf("\n");

            PinML pins;
            PinML altPins;

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                for (int pdx = 0; pdx < 2; pdx++)
                {
                    Sites sites;
                    if (pdx == 0)
                    {
                        pins += pinsAP[pinNo];
                        altPins += pinsALTP[pinNo];
                    }
                    else
                    {
                        pins += pinsBN[pinNo];
                        altPins += pinsALTN[pinNo];
                    }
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
                            MATRIX.Connect(pins, altPins, false);
                            TIME.WaitForAllDelays();  // let the posted delay expire
                            TIME.StartTimer();
                            MATRIX.GetConnectState(altPins);
                            time += TIME.StopTimer();
                            MATRIX.Disconnect(altPins);
                        }
                        printf("%20g,", time / maxLoops * unitsFactor);
                    }
                    printf("\n");
                }
            }
            printf("\n");
        }
        // GetConnectState(AP)
        {
            printf("Time (us) vs number of pins and number of sites. GetConnectState(AP). DIG Pins.\n");
            printf("%20s,", "pins/sites");
            for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
            {
                SITE siteNo = *siteItr;
                printf("%20d,", siteNo);
            }
            printf("\n");

            PinML pins;
            PinML altPins;

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                for (int pdx = 0; pdx < 2; pdx++)
                {
                    Sites sites;
                    if (pdx == 0)
                    {
                        pins += pinsAP[pinNo];
                        altPins += pinsALTP[pinNo];
                    }
                    else
                    {
                        pins += pinsBN[pinNo];
                        altPins += pinsALTN[pinNo];
                    }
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
                            MATRIX.Connect(pins, altPins, false);
                            TIME.WaitForAllDelays();  // let the posted delay expire
                            TIME.StartTimer();
                            MATRIX.GetConnectState(pins);
                            time += TIME.StopTimer();
                            MATRIX.Disconnect(altPins);
                        }
                        printf("%20g,", time / maxLoops * unitsFactor);
                    }
                    printf("\n");
                }
            }
            printf("\n");
        }

        RunTime.SetActiveSites(savedSites);
    }
}

// -----------------------------------------------------------------------------------

TEST(End)
{
    printf("################ Benchmark Test End  ###############################\n");
}
