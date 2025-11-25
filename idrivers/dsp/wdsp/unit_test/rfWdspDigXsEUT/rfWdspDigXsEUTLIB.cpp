#include <math.h>
#include <sys/utsname.h>

#include <Unison.h>
#include <unit_test/LtxUtso.h>
#include "UnisonDriver.h"
#include "support_lib/wdsp_dig/wdspUnitTestDebug.h"
#include "../dspWdspDIGXsUT.h" // code shared by EUT and HUT

using namespace LTXC;
using namespace Core;
using namespace UTL;
using namespace WDSP_UT; // For EUT/HUT shared helpers

#define setupManager UTL_RF_SETUP_MANAGER::GetRFSetupManager()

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
        printf("Verbose Count  = %d\n", (int) verboseCount());
        printf("Simulator      = %s\n", falseTrue[isSim()]);
        printf("\n");

        BoardInfoStruct boardInfoStruct = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);
        printf("Mounted load board : %04d-%02d %02d %2s %-30s\n", (int) boardInfoStruct.Prefix, (int) boardInfoStruct.PartNumber, (int) boardInfoStruct.Variation, (const char*) boardInfoStruct.Revision, "");  //(const char*) boardInfoStruct.PartName);
    }

    if (isTester())
    {
    }

    loopNo++;
}

///////////////////////////////////////////////////////////////////////////////
//
TEST(ResolverTest)
{
    PrintTestName();
    StringS setup = "ResolverTestSetup";
    PinML p1 = "p1";
        
    // define setup
    VERBOSE(RF.DefineSetup(setup, p1, RF_MEASURE));
    VERBOSE(RF.ResolveSetup(setup));
    VERBOSE(RF.SelectSetup(setup));
    VERBOSE_CHECK_EQUAL(false,  setupManager->GetDIGSystemCoax()[SITE_1][0]);
    VERBOSE_CHECK_EQUAL(false, setupManager->GetDIGSystemCoax()[SITE_2][0]);
    
    PinML pins = setupManager->GetDIGPins();
    VERBOSE_CHECK_EQUAL(1, pins.GetNumPins());
    VERBOSE_CHECK_EQUAL("p1_DIG", (const char *)pins[0].GetName());
            
    VERBOSE_CHECK_EQUAL("Slot13.DIG_1_A", digResource()[SITE_1][0]);
    VERBOSE_CHECK_EQUAL("Slot14.DIG_1_A", digResource()[SITE_2][0]);

    VERBOSE(displaySetup());
    VERBOSE(RF.DeleteSetup(setup));   
}

  //----------------------------------------------------------------------------
  // Helper functions and classes
  //----------------------------------------------------------------------------

  //----------------------------------------------------------------------------
  template<typename T>
  T GetPropVal(const UTL::PinML &pins, int property_id)
  {
    utl_IPinML iPins = UTL_GetInternalPinML(pins);
    T valueT(iPins.GetNumPins());
    UTL_PROPERTY_MANAGER::StuffContext stuffer(dspPM, drvWdspDig, &pins);
    dspPM->GetProperty(property_id, iPins, valueT);
    return valueT;
  }

///////////////////////////////////////////////////////////////////////////////
//
TEST(WDSPAccessTest)
{
    PrintTestName();
    PinML p12 = "p1+p2";

    // define setup
    StringS setup = "WDSPTest";
    VERBOSE(RF.DefineSetup(setup, p12, RF_MEASURE));
    VERBOSE(RF.ResolveSetup(setup));
    VERBOSE(RF.SelectSetup(setup));

    VERBOSE_CHECK_EQUAL(false, setupManager->GetDIGSystemCoax()[SITE_1][0]);
    VERBOSE_CHECK_EQUAL(false, setupManager->GetDIGSystemCoax()[SITE_1][1]);
    VERBOSE_CHECK_EQUAL(false, setupManager->GetDIGSystemCoax()[SITE_2][0]);
    VERBOSE_CHECK_EQUAL(false, setupManager->GetDIGSystemCoax()[SITE_2][1]);
    PinML pins = setupManager->GetDIGPins();
    FloatM1D invalidVal(pins.GetNumPins(), 9999);    
    VERBOSE_CHECK_EQUAL(2, pins.GetNumPins());
    VERBOSE_CHECK_EQUAL("p1_DIG", (const char *)pins[0].GetName());
    VERBOSE_CHECK_EQUAL("p2_DIG", (const char *)pins[1].GetName());
    VERBOSE_CHECK(checkClose(pins, UTL_FAIL_VALUE, GetPropVal<FloatM1D>(pins, UTL_DSP_PR_INVALID_MEASURE_VALUE), 1e-9));
    VERBOSE(dspPM->WriteProperty(UTL_DSP_PR_INVALID_MEASURE_VALUE, pins, invalidVal));
    VERBOSE_CHECK(checkClose(pins, invalidVal, GetPropVal<FloatM1D>(pins, UTL_DSP_PR_INVALID_MEASURE_VALUE), 1e-9));    
    VERBOSE_CHECK_EQUAL("Slot13.DIG_1_A", digResource()[SITE_1][0]);
    VERBOSE_CHECK_EQUAL("Slot14.DIG_1_A", digResource()[SITE_2][0]);
    VERBOSE_CHECK_EQUAL("Slot13.DIG_2_A", digResource()[SITE_1][1]);
    VERBOSE_CHECK_EQUAL("Slot14.DIG_2_A", digResource()[SITE_2][1]);
    
    VERBOSE(displaySetup());
    VERBOSE(RF.DeleteSetup(setup));
    
}

///////////////////////////////////////////////////////////////////////////////
//
TEST(RF_Initialize)
{
    PrintTestName();
    VERBOSE(RF.Initialize());
}

///////////////////////////////////////////////////////////////////////////////
//
TEST(Cleanup)
{
}
