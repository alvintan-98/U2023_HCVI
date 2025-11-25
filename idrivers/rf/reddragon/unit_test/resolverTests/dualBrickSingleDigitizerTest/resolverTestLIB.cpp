#include <math.h>
#include <sys/utsname.h>

#include <RunTimeData.hxx>
#include <Unison.h>
#include <UTLDigitalSupport.h>
#include <TestProg.hxx>
#include <EVO_SyncReference.hxx>
#include <unit_test/LtxUtso.h>

#include <testerbus/manager/TesterBusIf.h>
#include <testerbus/manager/ThreadInfo.h>
#include <testerbus/hwaccess/HWContext.h>
#include "testerbus/manager/InstrumentTable.h"
#include "instrument_generic/generic/Instrument.h"
#include "testerbus/resource/SlotRsrcIter.h"
#include <testerbus/resource/ResourceManager.h>
#include <testerbus/resource/ResourceItem.h>
#include <testerbus/resource/SitelessHwResource.h>

#include "../dualBrickSingleDigitizerTest/resolverTest.h"

using namespace LTXC;
using namespace Core;
using namespace UTL;

#define setupManager UTL_RF_SETUP_MANAGER::GetRFSetupManager()

namespace
{
    bool isWDSP = false;
}

////////////////////////////////////////////////////////////////////////////////
//
void displaySetup(int level = 5)
{
    if (verboseLevel() >= level)
    {
        setupManager->Dump();
    }
}

StringM1D digResource()
{
    PinML pins = setupManager->GetDIGPins();
    int numPins = pins.GetNumPins();
    StringM1D resource(numPins);

    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
    {
        SITE siteNo = it.GetValue();

        for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
        {

            resource[siteNo][pinNo] = UTL_GetInternalPinML(pins[pinNo]).GetPinRec(siteNo, 0).GetResourceName();
        }
    }
    return resource;
}

////////////////////////////////////////////////////////////////////////////////
//
bool checkEqual(PinM pin, StringM expected, StringM actual)
{
    bool pass = expected == actual;

    ////////////////////////////////////////////////////////////////////////////
    if (!pass || verboseLevel() >= 4)
    {
        dprintf("   %14s%14s%6s\n", "actual", "expected", "P/F");
        dprintf("   %14s%14s%6s\n", "------", "--------", "---");
        //dprintf("   %14s%14s%6s\n",  actual.c_str(), expected.c_str(), passFail[pass]);
        dprintf("\n");
    }
    return pass;
}

////////////////////////////////////////////////////////////////////////////////
// The test  tests nothing. Instead, it selects appropriate adapter board, checks if appropriate load board installed, and prints some useful information
TEST(Init)
{
    static int loopNo = 1;

    dprintf("###################### Loop %3d ################################\n", loopNo);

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

        StringS adapterBoardName = TestProg.GetActiveAdapterboard().GetName();
        PinML adapterBoardPins = TestProg.GetActiveAdapterboard().GetPinList();
        cout << endl;

        cout << "Adapter Board = \"" << adapterBoardName << "\"" << endl;
        displayPins(adapterBoardPins);
        cout << endl;

        const char* falseTrue[] = { "false", "true" };

        printf("Verbose Level  = %d\n", (int) verboseLevel());
        printf("Simulator      = %s\n", falseTrue[isSim()]);
        printf("\n");

        BoardInfoStruct boardInfoStruct = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);
        printf("Mounted load board : %04d-%02d %02d %2s %-30s\n", (int) boardInfoStruct.Prefix, (int) boardInfoStruct.PartNumber, (int) boardInfoStruct.Variation, (const char*) boardInfoStruct.Revision, "");  //(const char*) boardInfoStruct.PartName);

        Core::Resource wdspRsrc("WDSP", &isWDSP);
        printf("isWDSP: %s\n", isWDSP ? "true" : "false");
    }

    if (isTester())
    {
    }

    loopNo++;
}

///////////////////////////////////////////////////////////////////////////////
//
TEST(NegativeMeasureResolverTest)
{
    PrintTestName();
    StringS setup;

    if (1) //
    {
        /////////////////////////////////////////////////////////////////////////////
        //
        if (1)
        {
            PinML pins = "p1+p2";

            VERBOSE(setup = "RF_MEASURE(p1+p2)");

            VERBOSE(RF.DefineSetup(setup, pins, RF_MEASURE));
            NEGATIVE(RF.ResolveSetup(setup));
            VERBOSE(RF.SelectSetup(setup));
            VERBOSE(displaySetup());
            VERBOSE(RF.DeleteSetup(setup));
        }
        /////////////////////////////////////////////////////////////////////////////
        //
        if (1)
        {
            PinML pins = "p1+p9";

            VERBOSE(setup = "RF_MEASURE(p1+p9)");

            VERBOSE(RF.DefineSetup(setup, pins, RF_MEASURE));
            NEGATIVE(RF.ResolveSetup(setup));
            VERBOSE(RF.SelectSetup(setup));
            VERBOSE(displaySetup());
            VERBOSE(RF.DeleteSetup(setup));
        }

        /////////////////////////////////////////////////////////////////////////////
        //
        if (1)
        {
            PinML pins = "p2+p10";

            VERBOSE(setup = "RF_MEASURE(p2+p10)");

            VERBOSE(RF.DefineSetup(setup, pins, RF_MEASURE));
            NEGATIVE(RF.ResolveSetup(setup));
            VERBOSE(RF.SelectSetup(setup));
            VERBOSE(displaySetup());
            VERBOSE(RF.DeleteSetup(setup));
        }

        /////////////////////////////////////////////////////////////////////////////
        //
        if (1)
        {
            PinML pins1 = "p1+p4";
            PinML pins2 = "p2+p5";

            PinML pins = pins1 + pins2;

            VERBOSE(setup = "RF_MEASURE(p1+p4+p2+p5)");

            VERBOSE(RF.DefineSetup(setup, pins, RF_MEASURE));

            NEGATIVE(RF.ResolveSetup(setup));
            VERBOSE(RF.SelectSetup(setup));
            VERBOSE(displaySetup());
            VERBOSE(RF.DeleteSetup(setup));

        }

    }
}

///////////////////////////////////////////////////////////////////////////////
//
/*
 RF_MEASURE
 RF_MEASURE_LOG_AMP
 RF_MEASURE_VECTOR
 RF_MEASURE_SWEPT
 RF_MEASURE_EXTENDED
 */
TEST(MeasureResolverTest)
{
    PrintTestName();
    StringS setup;
    RFGeneratorM1D generator;

    if (1) //
    {
        if (1)
        {
            PinML pins = "p1";

            VERBOSE(setup = "RF_MEASURE(p1)");

            VERBOSE(RF.DefineSetup(setup, pins, RF_MEASURE));
            VERBOSE(RF.ResolveSetup(setup));

            VERBOSE(RF.SelectSetup(setup));
            VERBOSE(displaySetup());

            VERBOSE_CHECK_EQUAL((isWDSP ? false : true),  setupManager->GetDIGSystemCoax()[SITE_1][0]);
            VERBOSE_CHECK_EQUAL((isWDSP ? "Slot11.DIG_1_A" : "Slot11.DIG_1"), digResource()[SITE_1][0]);
            VERBOSE(RF.DeleteSetup(setup));
        }

        if (1)
        {
            PinML pins = "p1+p4";

            VERBOSE(setup = "RF_MEASURE(p1+p4)");

            VERBOSE(RF.DefineSetup(setup, pins, RF_MEASURE));
            VERBOSE(RF.ResolveSetup(setup));

            VERBOSE(RF.SelectSetup(setup));
            VERBOSE(displaySetup());

            VERBOSE_CHECK_EQUAL((isWDSP ? false :  true), setupManager->GetDIGSystemCoax()[SITE_1][0]);
            VERBOSE_CHECK_EQUAL((isWDSP ? false : false), setupManager->GetDIGSystemCoax()[SITE_1][1]);

            VERBOSE_CHECK_EQUAL((isWDSP ? "Slot11.DIG_1_A" : "Slot11.DIG_1"), digResource()[SITE_1][0]);
            VERBOSE_CHECK_EQUAL((isWDSP ? "Slot11.DIG_2_B" : "Slot11.DIG_2"), digResource()[SITE_1][1]);

            VERBOSE(RF.DeleteSetup(setup));
        }

        if (1)
        {
            PinML pins = "p4+p1";

            VERBOSE(setup = "RF_MEASURE(p4+p1)");

            VERBOSE(RF.DefineSetup(setup, pins, RF_MEASURE));
            VERBOSE(RF.ResolveSetup(setup));

            VERBOSE(RF.SelectSetup(setup));
            VERBOSE(displaySetup());

            VERBOSE_CHECK_EQUAL((isWDSP ? false : false), setupManager->GetDIGSystemCoax()[SITE_1][0]);
            VERBOSE_CHECK_EQUAL((isWDSP ? false :  true), setupManager->GetDIGSystemCoax()[SITE_1][1]);

            VERBOSE_CHECK_EQUAL((isWDSP ? "Slot11.DIG_2_B" : "Slot11.DIG_2"), digResource()[SITE_1][0]);
            VERBOSE_CHECK_EQUAL((isWDSP ? "Slot11.DIG_1_A" : "Slot11.DIG_1"), digResource()[SITE_1][1]);

            VERBOSE(RF.DeleteSetup(setup));
        }

        if (1)
        {
            PinML pins1 = "p1+p4";
            PinML pins2 = "p2+p5";

            PinML pins = pins1+pins2;

            VERBOSE(setup = "RF_MEASURE(p1+p4+p2+p5), SerPinMap");

            VERBOSE(RF.DefineSetup(setup, pins, RF_MEASURE));

            VERBOSE(RF.ResolveSetup(setup, "SerPinMap"));
            VERBOSE(RF.SelectSetup(setup));
            VERBOSE(displaySetup());
            VERBOSE(RF.DeleteSetup(setup));

        }
    }
}

///////////////////////////////////////////////////////////////////////////////
//
TEST(Cleanup)
{
}
