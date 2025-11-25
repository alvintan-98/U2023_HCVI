/*************************************************************************\
* (c) Copyright 2016-2016, LTX-Credence Corporation                       *
 *   This computer program includes Confidential, Proprietary Information  *
 *   and is a trade secret of LTX-Credence.  Unless otherwise agreed to in *
 *   writing by LTX-Credence, you have no license to use or exploit this   *
 *   program, and all use, disclosure, and/or reproduction is prohibited   *
 *   unless authorized in writing by an officer of LTX-Credence.           *
 *   All Rights Reserved.                                                  *
 \*************************************************************************/

#include <algorithm>
#include <map>
#include <ctime>
#include <limits.h>
#include <unistd.h>
#include <sys/utsname.h>

#include "RunTimeData.hxx"
#include <EVO_SyncReference.hxx>

#include <UnisonDriver.h>
#include <unit_test/LtxUtso.h>
#include <dev/unit_test/UTL_UnitTestUtilities.h>
#include <utl_PinML.h>

#include <testerbus/hwaccess/HWContext.h>
#include <testerbus/manager/TesterBusIf.h>
#include <testerbus/resource/Resource.h>
#include <testerbus/manager/ThreadInfo.h>
#include <XDB/Phoenix/derived/registers/PHX_AT1x.h>

#include <support_lib/at1x/include/at1xUnitTestDebug.h>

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

////////////////////////////////////////////////////////////////////////////////
template<class M1D, typename T>
class makeM1D: public M1D
{
public:
    makeM1D(int numPins, vector<T> values) :
            M1D(numPins, values[0])
    {
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            for (SiteIter siteItr = LoadedSites.Begin(); (!siteItr.End()); ++siteItr)
            {
                SITE siteNo = siteItr.GetValue();
                (*this)[siteNo][pinNo] = values[((siteNo + pinNo) % values.size())];
            }
        }
    }
};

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

    printf("The following is comma separated spreadsheet.\n");
    printf("################ Benchmark Test Begin ##############################\n");
    printf("\n");

    loopNo++;
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if 1
TEST(Connect)
{
    PrintTestName();

    PinML pxx = "PXX";
    PinML pxx_dc = "PXX_DC";
    PinML pxx_digital = "PXX_DIGITAL";

    int numPins = pxx.GetNumPins();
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
    PinML dcPins;
    PinML digitalPins;

    for (int pinNo = 0; pinNo < numPins; pinNo++)
    {
        Sites sites;
        pins += pxx[pinNo];
        dcPins += pxx_dc[pinNo];
        digitalPins += pxx_digital[pinNo];
        printf("%20d,", pins.GetNumPins());
        TIME.Wait(1e-3);

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            sites += it.GetValue();
            RunTime.SetActiveSites(sites);
            double time = 0;
            int maxLoops = 32;
            for (int loopNo = 0; loopNo < maxLoops; loopNo++)
            {
                TIME.StartTimer();
                MATRIX.Connect(pins, digitalPins, false);
                time += TIME.StopTimer();
                TIME.WaitForAllDelays();  // let the posted delay expire
                MATRIX.Disconnect(digitalPins, MATRIX_MODE_TRACKING);
                TIME.WaitForAllDelays();  // let the posted delay expire
            }
            printf("%20g,", time / maxLoops * 1e3);
        }
        printf("\n");
    }
    printf("\n");

    RunTime.SetActiveSites(savedSites);
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if 1
TEST(Disconnect)
{
    PrintTestName();

    PinML pxx = "PXX";
    PinML pxx_dc = "PXX_DC";
    PinML pxx_digital = "PXX_DIGITAL";

    int numPins = pxx.GetNumPins();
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
    PinML dcPins;
    PinML digitalPins;

    for (int pinNo = 0; pinNo < numPins; pinNo++)
    {
        Sites sites;
        pins += pxx[pinNo];
        dcPins += pxx_dc[pinNo];
        digitalPins += pxx_digital[pinNo];
        printf("%20d,", pins.GetNumPins());
        TIME.Wait(1e-3);

        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
        {
            sites += it.GetValue();
            RunTime.SetActiveSites(sites);
            double time = 0;
            int maxLoops = 32;
            for (int loopNo = 0; loopNo < maxLoops; loopNo++)
            {
                MATRIX.Connect(pins, digitalPins, false);
                TIME.WaitForAllDelays();  // let the posted delay expire
                TIME.StartTimer();
                MATRIX.Disconnect(digitalPins, MATRIX_MODE_TRACKING);
                time += TIME.StopTimer();
                TIME.WaitForAllDelays();  // let the posted delay expire
            }
            printf("%20g,", time / maxLoops * 1e3);
        }
        printf("\n");
    }
    printf("\n");

    RunTime.SetActiveSites(savedSites);
}
#endif

TEST(End)
{
    printf("################ Benchmark Test End  ###############################\n");
}
