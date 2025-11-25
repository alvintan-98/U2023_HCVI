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

#include "resolverTest.h"

using namespace LTXC;
using namespace Core;
using namespace UTL;

#define setupManager UTL_RF_SETUP_MANAGER::GetRFSetupManager()

namespace
{
    bool isWDSP(false);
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

RFGeneratorM1D generatorCache(PinML pins, RF_TONE tone)
{

    RFGeneratorM1D generator(pins.GetNumPins());

    switch (tone)
    {
        case RF_TONE_1:
            UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("rf")->GetProperty(UTL_RF_PR_GENERATOR_ID_TONE_1, pins, generator);
            break;
        case RF_TONE_2:
            UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("rf")->GetProperty(UTL_RF_PR_GENERATOR_ID_TONE_2, pins, generator);
            break;
    }
    return generator;
}

StringM1D awgResource(RF_MODULATION_MODE mode, RF_TONE tone)
{
    PinML pins = setupManager->GetAWGPins(mode, tone);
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
// The test  tests nothing. Instead, it prints some useful information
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
TEST(NegativeSourceResolverTest)
{
    PrintTestName();
    StringS setup;

    if (1) //
    {
        /////////////////////////////////////////////////////////////////////////////
        // RF_SOURCE_CW
        if (1)
        {
            if (1)
            {
                PinML pins = "p1+p5";

                VERBOSE(setup = "p1+p5");
                VERBOSE(RF.DefineSetup(setup, pins, RF_SOURCE_CW));
                NEGATIVE(RF.ResolveSetup(setup));
                VERBOSE(RF.DeleteSetup(setup));
            }

            if (1)
            {
                PinML pins = "p1+p2+p3+p4";

                VERBOSE(setup = "p1+p2+p3+p4");
                VERBOSE(RF.DefineSetup(setup, pins, RF_SOURCE_CW, RF_GEN_PER_PORT));
                NEGATIVE(RF.ResolveSetup(setup));
                VERBOSE(RF.DeleteSetup(setup));
            }


            if (1)
            {
                PinML pins1 = "p1";
                PinML pins2 = "p2";
                PinML pins3 = "p3";
                PinML pins4 = "p4";

                VERBOSE(setup = "p1,p2,p3,p4");
                VERBOSE(RF.DefineSetup(setup, pins1, RF_SOURCE_CW, RF_GEN_PER_PORT));
                VERBOSE(RF.DefineSetup(setup, pins2, RF_SOURCE_CW, RF_GEN_PER_PORT));
                VERBOSE(RF.DefineSetup(setup, pins3, RF_SOURCE_CW, RF_GEN_PER_PORT));
                VERBOSE(RF.DefineSetup(setup, pins4, RF_SOURCE_CW, RF_GEN_PER_PORT));
                NEGATIVE(RF.ResolveSetup(setup));
                VERBOSE(RF.DeleteSetup(setup));
            }
        }
    }
}

///////////////////////////////////////////////////////////////////////////////
//
TEST(SourceResolverTest)
{
    PrintTestName();
    StringS setup;

    /////////////////////////////////////////////////////////////////////////////
    // RF_SOURCE_CW
    if (1)
    {
        if (1)
        {
            PinML pins = "p1";

            VERBOSE(setup = "RF_SOURCE_CW");
            VERBOSE(RF.DefineSetup(setup, pins, RF_SOURCE_CW, RF_GEN_PER_PORT));
            VERBOSE(RF.ResolveSetup(setup));
            VERBOSE(RF.SelectSetup(setup));

            VERBOSE(displaySetup());

            setupManager->FindPin(pins, true, true);
            VERBOSE_CHECK_EQUAL(RF_GENERATOR_1, setupManager->GetGenerator(RF_PORT_1, RF_TONE_1));
            VERBOSE_CHECK_EQUAL(RF_GENERATOR_1, generatorCache(pins, RF_TONE_1)[SITE_1][0]);

            VERBOSE(RF.DeleteSetup(setup));
        }

        if (1)
        {
            PinML pins = "p1+p2";

            VERBOSE(setup = "RF_SOURCE_CW");
            VERBOSE(RF.DefineSetup(setup, pins, RF_SOURCE_CW, RF_GEN_PER_PORT));
            VERBOSE(RF.ResolveSetup(setup));
            VERBOSE(RF.SelectSetup(setup));

            VERBOSE(displaySetup());

            setupManager->FindPin(pins, true, true);
            VERBOSE_CHECK_EQUAL(RF_GENERATOR_1, setupManager->GetGenerator(RF_PORT_1, RF_TONE_1));
            VERBOSE_CHECK_EQUAL(RF_GENERATOR_3, setupManager->GetGenerator(RF_PORT_3, RF_TONE_1));
            VERBOSE_CHECK_EQUAL(RF_GENERATOR_1, generatorCache(pins, RF_TONE_1)[SITE_1][0]);
            VERBOSE_CHECK_EQUAL(RF_GENERATOR_3, generatorCache(pins, RF_TONE_1)[SITE_1][1]);

            VERBOSE(RF.DeleteSetup(setup));
        }

        if (1)
        {
            PinML pins = "p1+p2";

            VERBOSE(setup = "RF_SOURCE_CW");
            VERBOSE(RF.DefineSetup(setup, pins, RF_SOURCE_CW, RF_GEN_SPLIT));
            VERBOSE(RF.ResolveSetup(setup));
            VERBOSE(RF.SelectSetup(setup));

            VERBOSE(displaySetup());

            setupManager->FindPin(pins, true, true);
            VERBOSE_CHECK_EQUAL(RF_GENERATOR_1, setupManager->GetGenerator(RF_PORT_1, RF_TONE_1));
            VERBOSE_CHECK_EQUAL(RF_GENERATOR_1, setupManager->GetGenerator(RF_PORT_3, RF_TONE_1));
            VERBOSE_CHECK_EQUAL(RF_GENERATOR_1, generatorCache(pins, RF_TONE_1)[SITE_1][0]);
            VERBOSE_CHECK_EQUAL(RF_GENERATOR_1, generatorCache(pins, RF_TONE_1)[SITE_1][1]);

            VERBOSE(RF.DeleteSetup(setup));
        }

        if (1)
        {
            PinML pins1 = "p1+p2";
            PinML pins2 = "p3";

            VERBOSE(setup = "RF_SOURCE_CW");
            VERBOSE(RF.DefineSetup(setup, pins1, RF_SOURCE_CW, RF_GEN_SPLIT));
            VERBOSE(RF.DefineSetup(setup, pins2, RF_SOURCE_CW, RF_GEN_PER_PORT));
            VERBOSE(RF.ResolveSetup(setup));
            VERBOSE(RF.SelectSetup(setup));

            VERBOSE(displaySetup());

            setupManager->FindPin(pins1, true, true);
            VERBOSE_CHECK_EQUAL(RF_GENERATOR_1, setupManager->GetGenerator(RF_PORT_1, RF_TONE_1));
            VERBOSE_CHECK_EQUAL(RF_GENERATOR_1, setupManager->GetGenerator(RF_PORT_3, RF_TONE_1));

            setupManager->FindPin(pins2, true, true);
            VERBOSE_CHECK_EQUAL(RF_GENERATOR_3, setupManager->GetGenerator(RF_PORT_5, RF_TONE_1));
            VERBOSE_CHECK_EQUAL(RF_GENERATOR_1, generatorCache(pins1, RF_TONE_1)[SITE_1][0]);
            VERBOSE_CHECK_EQUAL(RF_GENERATOR_1, generatorCache(pins1, RF_TONE_1)[SITE_1][1]);
            VERBOSE_CHECK_EQUAL(RF_GENERATOR_3, generatorCache(pins2, RF_TONE_1)[SITE_1][0]);

            VERBOSE(RF.DeleteSetup(setup));
        }

        if (1)
        {
            PinML pins1 = "p1+p2";
            PinML pins2 = "p3";

            VERBOSE(setup = "RF_SOURCE_CW");
            VERBOSE(RF.DefineSetup(setup, pins1, RF_SOURCE_CW, RF_GEN_SPLIT));
            VERBOSE(RF.DefineSetup(setup, pins2, RF_SOURCE_CW, RF_GEN_SPLIT));
            VERBOSE(RF.ResolveSetup(setup));
            VERBOSE(RF.SelectSetup(setup));

            VERBOSE(displaySetup());

            setupManager->FindPin(pins1, true, true);
            VERBOSE_CHECK_EQUAL(RF_GENERATOR_1, setupManager->GetGenerator(RF_PORT_1, RF_TONE_1));
            VERBOSE_CHECK_EQUAL(RF_GENERATOR_1, setupManager->GetGenerator(RF_PORT_3, RF_TONE_1));

            setupManager->FindPin(pins2, true, true);
            VERBOSE_CHECK_EQUAL(RF_GENERATOR_3, setupManager->GetGenerator(RF_PORT_5, RF_TONE_1));

            VERBOSE_CHECK_EQUAL(RF_GENERATOR_1, generatorCache(pins1, RF_TONE_1)[SITE_1][0]);
            VERBOSE_CHECK_EQUAL(RF_GENERATOR_1, generatorCache(pins1, RF_TONE_1)[SITE_1][1]);
            VERBOSE_CHECK_EQUAL(RF_GENERATOR_3, generatorCache(pins2, RF_TONE_1)[SITE_1][0]);

            VERBOSE(RF.DeleteSetup(setup));
        }

        if (1)
        {
            PinML pins1 = "p1+p2";
            PinML pins2 = "p3";

            VERBOSE(setup = "RF_SOURCE_CW");
            VERBOSE(RF.DefineSetup(setup, pins1, RF_SOURCE_CW, RF_GEN_SPLIT));
            VERBOSE(RF.DefineSetup(setup, pins2, RF_SOURCE_CW, RF_GEN_SPLIT_RESERVED));
            VERBOSE(RF.ResolveSetup(setup));
            VERBOSE(RF.SelectSetup(setup));

            VERBOSE(displaySetup());

            setupManager->FindPin(pins1, true, true);
            VERBOSE_CHECK_EQUAL(RF_GENERATOR_3, setupManager->GetGenerator(RF_PORT_1, RF_TONE_1));
            VERBOSE_CHECK_EQUAL(RF_GENERATOR_3, setupManager->GetGenerator(RF_PORT_3, RF_TONE_1));

            setupManager->FindPin(pins2, true, true);

            VERBOSE_CHECK_EQUAL(RF_GENERATOR_1, setupManager->GetGenerator(RF_PORT_5, RF_TONE_1));
            VERBOSE_CHECK_EQUAL(RF_GENERATOR_3, generatorCache(pins1, RF_TONE_1)[SITE_1][0]);
            VERBOSE_CHECK_EQUAL(RF_GENERATOR_3, generatorCache(pins1, RF_TONE_1)[SITE_1][1]);
            VERBOSE_CHECK_EQUAL(RF_GENERATOR_1, generatorCache(pins2, RF_TONE_1)[SITE_1][0]);

            VERBOSE(RF.DeleteSetup(setup));
        }

        ///////////////////////////////////////////////////////////////////////
        // DCV version
        if (1)
        {
            if (1)
            {
                PinML pins = "p1";
                VERBOSE(setup = "CW_OPTION_1");
                VERBOSE(setupManager->DefineSetup(setup, pins, RF_SOURCE_CW, RF_GEN_PER_PORT, UTL_VOID, UTL_VOID, 1));
                VERBOSE(RF.ResolveSetup(setup));
                VERBOSE(RF.SelectSetup(setup));

                VERBOSE(displaySetup());

                setupManager->FindPin(pins, true, true);
                VERBOSE_CHECK_EQUAL(RF_GENERATOR_1, setupManager->GetGenerator(RF_PORT_1, RF_TONE_1));
                VERBOSE_CHECK_EQUAL(RF_GENERATOR_1, generatorCache(pins, RF_TONE_1)[SITE_1][0]);
                VERBOSE(RF.DeleteSetup(setup));
            }

            if (1)
            {
                PinML pins = "p1";
                VERBOSE(setup = "CW_OPTION_2");
                VERBOSE(setupManager->DefineSetup(setup, pins, RF_SOURCE_CW, RF_GEN_PER_PORT, UTL_VOID, UTL_VOID, 2));
                VERBOSE(RF.ResolveSetup(setup));
                VERBOSE(RF.SelectSetup(setup));

                VERBOSE(displaySetup());

                setupManager->FindPin(pins, true, true);
                VERBOSE_CHECK_EQUAL(RF_GENERATOR_3, setupManager->GetGenerator(RF_PORT_1, RF_TONE_1));
                VERBOSE_CHECK_EQUAL(RF_GENERATOR_3, generatorCache(pins, RF_TONE_1)[SITE_1][0]);
                VERBOSE(RF.DeleteSetup(setup));
            }

        }
    }

    /////////////////////////////////////////////////////////////////////////////
    // RF_SOURCE_MOD
    if (1)
    {
        /////////////////////////////////////////////////////////////////////////////
        //
        if (1)
        {
            PinML pins = "p1";

            VERBOSE(setup = "RF_SOURCE_MOD");
            VERBOSE(RF.DefineSetup(setup, pins, RF_SOURCE_MOD));
            VERBOSE(RF.ResolveSetup(setup));
            VERBOSE(RF.SelectSetup(setup));

            VERBOSE(displaySetup());

            setupManager->FindPin(pins, true, true);
            VERBOSE_CHECK_EQUAL(RF_GENERATOR_1, setupManager->GetGenerator(RF_PORT_1, RF_TONE_1));
            VERBOSE_CHECK_EQUAL(RF_GENERATOR_1, generatorCache(pins, RF_TONE_1)[SITE_1][0]);
            VERBOSE_CHECK_EQUAL("Slot8.AWG_1_AP", awgResource(RF_MODULATION_I_Q, RF_TONE_1)[SITE_1][0]);
            VERBOSE(RF.DeleteSetup(setup));
        }

        /////////////////////////////////////////////////////////////////////////////
        //
        if (1)
        {
            PinML pins = "p1";
            VERBOSE(setup = "RF_SOURCE_MOD, RF_EXTERNAL");
            VERBOSE(RF.DefineSetup(setup, pins, RF_SOURCE_MOD, RF_EXTERNAL));
            VERBOSE(RF.ResolveSetup(setup));
            VERBOSE(RF.SelectSetup(setup));

            VERBOSE(displaySetup());

            setupManager->FindPin(pins, true, true);
            VERBOSE_CHECK_EQUAL(RF_GENERATOR_1, setupManager->GetGenerator(RF_PORT_1, RF_TONE_1));
            VERBOSE_CHECK_EQUAL("Slot131.AWG_1_P", awgResource(RF_MODULATION_I_Q, RF_TONE_1)[SITE_1][0]);
            VERBOSE(RF.DeleteSetup(setup));
        }
    }

    /////////////////////////////////////////////////////////////////////////////
    // RF_SOURCE_2TONE
    if (1)
    {
        /////////////////////////////////////////////////////////////////////////////
        //
        if (1)
        {
            PinML pins = "p1";
            VERBOSE(setup = "RF_SOURCE_2TONE");
            VERBOSE(RF.DefineSetup(setup, pins, RF_SOURCE_2TONE));
            VERBOSE(RF.ResolveSetup(setup));
            VERBOSE(RF.SelectSetup(setup));

            VERBOSE(displaySetup());

            setupManager->FindPin(pins, true, true);
            VERBOSE_CHECK_EQUAL(RF_GENERATOR_1, setupManager->GetGenerator(RF_PORT_1, RF_TONE_1));
            VERBOSE_CHECK_EQUAL(RF_GENERATOR_3, setupManager->GetGenerator(RF_PORT_1, RF_TONE_2));
            VERBOSE(RF.DeleteSetup(setup));
        }

        /////////////////////////////////////////////////////////////////////////////
        //
        if (1)
        {
            PinML pins = "p1";
            VERBOSE(setup = "RF_SOURCE_2TONE_MOD");
            VERBOSE(RF.DefineSetup(setup, pins, RF_SOURCE_2TONE_MOD));
            VERBOSE(RF.ResolveSetup(setup));
            VERBOSE(RF.SelectSetup(setup));

            VERBOSE(displaySetup());

            setupManager->FindPin(pins, true, true);
            VERBOSE_CHECK_EQUAL(RF_GENERATOR_1, setupManager->GetGenerator(RF_PORT_1, RF_TONE_1));
            VERBOSE_CHECK_EQUAL(RF_GENERATOR_3, setupManager->GetGenerator(RF_PORT_1, RF_TONE_2));
            VERBOSE_CHECK_EQUAL("Slot8.AWG_1_AP", awgResource(RF_MODULATION_I_Q, RF_TONE_1)[SITE_1][0]);
            VERBOSE_CHECK_EQUAL("Slot9.AWG_1_AP", awgResource(RF_MODULATION_I_Q, RF_TONE_2)[SITE_1][0]);
            VERBOSE(RF.DeleteSetup(setup));
        }

        /////////////////////////////////////////////////////////////////////////////
        //
        if (1)
        {
            PinML pins = "p1";
            VERBOSE(setup = "RF_SOURCE_2TONE_MOD, RF_EXTERNAL");
            VERBOSE(RF.DefineSetup(setup, pins, RF_SOURCE_2TONE_MOD, RF_EXTERNAL));
            VERBOSE(RF.ResolveSetup(setup));
            VERBOSE(RF.SelectSetup(setup));

            VERBOSE(displaySetup());

            setupManager->FindPin(pins, true, true);
            VERBOSE_CHECK_EQUAL(RF_GENERATOR_1, setupManager->GetGenerator(RF_PORT_1, RF_TONE_1));
            VERBOSE_CHECK_EQUAL(RF_GENERATOR_3, setupManager->GetGenerator(RF_PORT_1, RF_TONE_2));
            VERBOSE_CHECK_EQUAL("Slot131.AWG_1_P", awgResource(RF_MODULATION_I_Q, RF_TONE_1)[SITE_1][0]);
            VERBOSE_CHECK_EQUAL("Slot132.AWG_1_P", awgResource(RF_MODULATION_I_Q, RF_TONE_2)[SITE_1][0]);
            VERBOSE(RF.DeleteSetup(setup));
        }

        /////////////////////////////////////////////////////////////////////////////
        //
        if (1)
        {
            PinML pins = "p1+p2";
            VERBOSE(setup = "RF_SOURCE_2TONE | RF_GEN_SPLIT");
            VERBOSE(RF.DefineSetup(setup, pins, RF_SOURCE_2TONE, RF_GEN_SPLIT));
            VERBOSE(RF.ResolveSetup(setup));
            VERBOSE(RF.SelectSetup(setup));

            VERBOSE(displaySetup());

            setupManager->FindPin(pins, true, true);
            VERBOSE_CHECK_EQUAL(RF_GENERATOR_1, setupManager->GetGenerator(RF_PORT_1, RF_TONE_1));
            VERBOSE_CHECK_EQUAL(RF_GENERATOR_3, setupManager->GetGenerator(RF_PORT_1, RF_TONE_2));
            VERBOSE(RF.DeleteSetup(setup));
        }
    }

    /////////////////////////////////////////////////////////////////////////////
    // RF_SOURCE_2TONE_CW_MOD
    if (1)
    {
        /////////////////////////////////////////////////////////////////////////////
        //
        if (1)
        {
            PinML pins = "p1";
            VERBOSE(setup = "RF_SOURCE_2TONE_CW_MOD");
            VERBOSE(RF.DefineSetup(setup, pins, RF_SOURCE_2TONE_CW_MOD));
            VERBOSE(RF.ResolveSetup(setup));
            VERBOSE(RF.SelectSetup(setup));

            VERBOSE(displaySetup());

            setupManager->FindPin(pins, true, true);
            VERBOSE_CHECK_EQUAL(RF_GENERATOR_1, setupManager->GetGenerator(RF_PORT_1, RF_TONE_1));
            VERBOSE_CHECK_EQUAL(RF_GENERATOR_3, setupManager->GetGenerator(RF_PORT_1, RF_TONE_2));

            VERBOSE_CHECK_EQUAL("Slot8.AWG_1_AP", awgResource(RF_MODULATION_I_Q, RF_TONE_1)[SITE_1][0]);
            VERBOSE(RF.DeleteSetup(setup));
        }

        /////////////////////////////////////////////////////////////////////////////
        //
        if (1)
        {
            PinML pins = "p1";

            VERBOSE(setup = "RF_SOURCE_2TONE_CW_MOD, RF_EXTERNAL");
            VERBOSE(RF.DefineSetup(setup, pins, RF_SOURCE_2TONE_CW_MOD, RF_EXTERNAL));
            VERBOSE(RF.ResolveSetup(setup));
            VERBOSE(RF.SelectSetup(setup));

            VERBOSE(displaySetup());

            setupManager->FindPin(pins, true, true);
            VERBOSE_CHECK_EQUAL(RF_GENERATOR_1, setupManager->GetGenerator(RF_PORT_1, RF_TONE_1));
            VERBOSE_CHECK_EQUAL(RF_GENERATOR_3, setupManager->GetGenerator(RF_PORT_1, RF_TONE_2));

            VERBOSE_CHECK_EQUAL("Slot131.AWG_1_P", awgResource(RF_MODULATION_I_Q, RF_TONE_1)[SITE_1][0]);
            VERBOSE(RF.DeleteSetup(setup));
        }
    }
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
            PinML pins = "p1+p2+p5+p6";

            VERBOSE(setup = "RF_MEASURE(p1+p2+p5+p6)");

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
            PinML pins = "p1+p2+p3+p4";

            VERBOSE(setup = "RF_MEASURE(p1+p2+p5+p6)");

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

            VERBOSE_CHECK_EQUAL(pins, (isWDSP ? false : true), setupManager->GetDIGSystemCoax());
            VERBOSE_CHECK_EQUAL((isWDSP ? "Slot11.DIG_1_A" : "Slot11.DIG_1"), digResource()[SITE_1][0]);
            VERBOSE(RF.DeleteSetup(setup));
        }

        if (1)
        {
            PinML pins = "p1+p2+p3+p4";

            VERBOSE(setup = "RF_MEASURE(p1+p2+p3+p4)");

            VERBOSE(RF.DefineSetup(setup, pins, RF_MEASURE));
            VERBOSE(RF.ResolveSetup(setup));

            VERBOSE(RF.SelectSetup(setup));
            VERBOSE(displaySetup());

            VERBOSE_CHECK_EQUAL(pins, (isWDSP ? false : true), setupManager->GetDIGSystemCoax());
            VERBOSE_CHECK_EQUAL((isWDSP ? "Slot11.DIG_1_A" : "Slot11.DIG_1"), digResource()[SITE_1][0]);
            VERBOSE_CHECK_EQUAL((isWDSP ? "Slot11.DIG_2_A" : "Slot11.DIG_2"), digResource()[SITE_1][1]);
            VERBOSE_CHECK_EQUAL((isWDSP ? "Slot11.DIG_3_A" : "Slot11.DIG_3"), digResource()[SITE_1][2]);
            VERBOSE_CHECK_EQUAL((isWDSP ? "Slot11.DIG_4_A" : "Slot11.DIG_4"), digResource()[SITE_1][3]);
            VERBOSE(RF.DeleteSetup(setup));
        }

        if (1)
        {
            PinML pins = "p4+p3+p2+p1";

            VERBOSE(setup = "RF_MEASURE(p4+p3+p2+p1)");

            VERBOSE(RF.DefineSetup(setup, pins, RF_MEASURE));
            VERBOSE(RF.ResolveSetup(setup));

            VERBOSE(RF.SelectSetup(setup));
            VERBOSE(displaySetup());

            VERBOSE_CHECK_EQUAL(pins, (isWDSP ? false : true), setupManager->GetDIGSystemCoax());
            VERBOSE_CHECK_EQUAL((isWDSP ? "Slot11.DIG_4_A" : "Slot11.DIG_4"), digResource()[SITE_1][0]);
            VERBOSE_CHECK_EQUAL((isWDSP ? "Slot11.DIG_3_A" : "Slot11.DIG_3"), digResource()[SITE_1][1]);
            VERBOSE_CHECK_EQUAL((isWDSP ? "Slot11.DIG_2_A" : "Slot11.DIG_2"), digResource()[SITE_1][2]);
            VERBOSE_CHECK_EQUAL((isWDSP ? "Slot11.DIG_1_A" : "Slot11.DIG_1"), digResource()[SITE_1][3]);
            VERBOSE(RF.DeleteSetup(setup));
        }

        if (1) //
        {
            if (1)
            {
                PinML pins1 = "p1+p2+p3+p4";
                PinML pins2 = "p5+p6+p7+p8";

                PinML pins = pins1+pins2;

                VERBOSE(setup = "RF_MEASURE(p1+p2+p3+p4+p5+p6+p7+p8), SerPinMap");

                VERBOSE(RF.DefineSetup(setup, pins, RF_MEASURE));

                VERBOSE(RF.ResolveSetup(setup, "SerPinMap"));
                VERBOSE(RF.SelectSetup(setup));
                VERBOSE(displaySetup());

                VERBOSE(setupManager->FirstPin()->SetMaps(0));
                VERBOSE_CHECK_EQUAL(pins[0], (isWDSP ? false :  true), setupManager->GetDIGSystemCoax()[0]);
                VERBOSE_CHECK_EQUAL(pins[1], (isWDSP ? false :  true), setupManager->GetDIGSystemCoax()[1]);
                VERBOSE_CHECK_EQUAL(pins[2], (isWDSP ? false :  true), setupManager->GetDIGSystemCoax()[2]);
                VERBOSE_CHECK_EQUAL(pins[3], (isWDSP ? false :  true), setupManager->GetDIGSystemCoax()[3]);
                VERBOSE_CHECK_EQUAL(pins[4], (isWDSP ? false : false), setupManager->GetDIGSystemCoax()[4]);
                VERBOSE_CHECK_EQUAL(pins[5], (isWDSP ? false : false), setupManager->GetDIGSystemCoax()[5]);
                VERBOSE_CHECK_EQUAL(pins[6], (isWDSP ? false : false), setupManager->GetDIGSystemCoax()[6]);
                VERBOSE_CHECK_EQUAL(pins[7], (isWDSP ? false : false), setupManager->GetDIGSystemCoax()[7]);

                VERBOSE(setupManager->FirstPin()->SetMaps(1));
                VERBOSE_CHECK_EQUAL(pins[0], (isWDSP ? false : false), setupManager->GetDIGSystemCoax()[0]);
                VERBOSE_CHECK_EQUAL(pins[1], (isWDSP ? false : false), setupManager->GetDIGSystemCoax()[1]);
                VERBOSE_CHECK_EQUAL(pins[2], (isWDSP ? false : false), setupManager->GetDIGSystemCoax()[2]);
                VERBOSE_CHECK_EQUAL(pins[3], (isWDSP ? false : false), setupManager->GetDIGSystemCoax()[3]);
                VERBOSE_CHECK_EQUAL(pins[4], (isWDSP ? false :  true), setupManager->GetDIGSystemCoax()[4]);
                VERBOSE_CHECK_EQUAL(pins[5], (isWDSP ? false :  true), setupManager->GetDIGSystemCoax()[5]);
                VERBOSE_CHECK_EQUAL(pins[6], (isWDSP ? false :  true), setupManager->GetDIGSystemCoax()[6]);
                VERBOSE_CHECK_EQUAL(pins[7], (isWDSP ? false :  true), setupManager->GetDIGSystemCoax()[7]);

                VERBOSE(RF.DeleteSetup(setup));

            }
        }
    }
}

///////////////////////////////////////////////////////////////////////////////
//
TEST(Cleanup)
{
}
