/*****************************************************************
 **                                                              **
 **        LTX-Credence 2017                                     **
 **        HUT for the QTMP driver                               **
 **        This HUT used for both PHX and Xseries testers        **
 **        It tests the functionality of the qtmp driver         **
 **        in the mux mode                                       **
 **                                                              **
 *****************************************************************/
#include <unit_test/LtxUtso.h>
#include <math.h>
#include "tmuQtmpDebug.h"

using namespace std;

//#undef VERBOSE_CHECK_CLOSE
//#define VERBOSE_CHECK_CLOSE
//#undef VERBOSE_CHECK
//#define VERBOSE_CHECK

////////////////////////////////////////////////////////////////////////////////
//
static void displayTmuSetup(PinML pins, Sites sites = LoadedSites)
{
    if (verboseLevel() >= 1)
    {
        uint32_t numPins = pins.GetNumPins();
        vector<pair<const char*, FloatM1D> > params;

        const char* tab = "        ";

        if (numPins)
        {
            params.push_back(make_pair("TMU.RangeMax", TMU.GetRangeMax(pins, TMU_MEASURE_VOLTAGE)));
            params.push_back(make_pair("TMU.RangeMin", TMU.GetRangeMin(pins, TMU_MEASURE_VOLTAGE)));
            params.push_back(make_pair("TMU.Voh", TMU.GetVoh(pins)));
            params.push_back(make_pair("TMU.VohHysteresis", TMU.GetVohHysteresis(pins)));
            params.push_back(make_pair("TMU.Vol", TMU.GetVol(pins)));
            params.push_back(make_pair("TMU.VolHysteresis", TMU.GetVolHysteresis(pins)));
            params.push_back(make_pair("TMU.Vtrig", TMU.GetVtrig(pins)));
            params.push_back(make_pair("TMU.VtrigHysteresis", TMU.GetVtrigHysteresis(pins)));
            params.push_back(make_pair("TMU.FilterFrequency", TMU.GetFilterFrequency(pins)));
            params.push_back(make_pair("TMU.TiggerTimeDelay", TMU.GetTriggerTimeDelay(pins)));

            ////////////////////////////////////////////////////////////////////////
            // Row title, Pin, Site
            {
                printf("\n%s%-22s", tab, "Parameter");
                for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
                {
                    for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
                    {
                        stringstream s;
                        PinM pin = pins[pinNo];
                        utl_IPinML iPin = UTL_GetInternalPinML(pin);

                        SITE siteNo = *siteItr;
                        printf("%11s,SITE_%-3d", (const char*) pin.GetName(), siteNo);
                    }
                }
                printf("\n");
            }

#if 1
            ////////////////////////////////////////////////////////////////////////
            // Resource name
            {
                printf("%s%20s", tab, "");
                for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
                {
                    for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
                    {
                        stringstream s;
                        PinM pin = pins[pinNo];
                        utl_IPinML iPin = UTL_GetInternalPinML(pin);

                        SITE siteNo = *siteItr;
                        printf("%20s", (const char*) iPin.GetPinRec(siteNo, 0).GetResourceName());
                    }
                }
                printf("\n");
            }
#endif
            ////////////////////////////////////////////////////////////////////////
            // Lines
            {
                printf("%s%-20s", tab, "------------------");
                for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
                {
                    for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
                    {
                        printf("%20s", "------------------");
                    }
                }
                printf("\n");
            }

            ////////////////////////////////////////////////////////////////////////
            // Filter type
            {
                printf("%s%-20s", tab, "TMU.FilterType");
                for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
                {
                    SITE siteNo = *siteItr;
                    for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
                    {

                        printf("%20s", (const char*[]
                                )
                                { "BYPASS", "LOWPASS" } [TMU.GetFilterType(pins)[siteNo][pinNo]]);
                    }
                }
                printf("\n");
            }

            ////////////////////////////////////////////////////////////////////////
            // Trigger Event Delay
            {
                printf("%s%-20s", tab, "TMU.TriggerEventDelay");
                for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
                {
                    SITE siteNo = *siteItr;
                    for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
                    {
                        printf("%19d", TMU.GetTriggerEventDelay(pins)[siteNo][pinNo]);
                    }
                }
                printf("\n");
            }

            ////////////////////////////////////////////////////////////////////////
            // Tmu other parameters
            for (vector<pair<const char*, FloatM1D> >::iterator it = params.begin(); it != params.end(); ++it)
            {
                const char* name = it->first;
                const FloatM1D& value = it->second;

                printf("%s%-20s", tab, name);
                for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
                {
                    SITE siteNo = *siteItr;
                    for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
                    {

                        printf("%20g", value[siteNo][pinNo]);
                    }
                }
                printf("\n");
            }
            printf("\n");
        }
    }
}

////////////////////////////////////////////////////////////////////////////////
static void displayDigitalSetup(PinML pins, Sites sites = LoadedSites)
{
    if (verboseLevel() >= 1)
    {
        const char* tab = "        ";

        uint32_t numPins = pins.GetNumPins();
        vector<pair<const char*, FloatM1D> > params;

        if (numPins)
        {
            params.push_back(make_pair("DIGITAL.Vih", DIGITAL.GetVih(pins)));
            params.push_back(make_pair("DIGITAL.Vil", DIGITAL.GetVil(pins)));
            params.push_back(make_pair("DIGITAL.Voh", DIGITAL.GetVoh(pins)));
            params.push_back(make_pair("DIGITAL.Vol", DIGITAL.GetVol(pins)));

            ////////////////////////////////////////////////////////////////////
            // Row title, Pin, Site
            {
                printf("\n%s%-22s", tab, "Parameter");
                for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
                {
                    for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
                    {
                        stringstream s;
                        PinM pin = pins[pinNo];
                        utl_IPinML iPin = UTL_GetInternalPinML(pin);

                        SITE siteNo = *siteItr;
                        printf("%11s,SITE_%-3d", (const char*) pin.GetName(), siteNo);
                    }
                }
                printf("\n");
            }

#if 1
            ////////////////////////////////////////////////////////////////////
            // Resource name
            {
                printf("%s%20s", tab, "");

                for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
                {
                    for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
                    {
                        stringstream s;
                        PinM pin = pins[pinNo];
                        utl_IPinML iPin = UTL_GetInternalPinML(pin);

                        SITE siteNo = *siteItr;
                        printf("%20s", (const char*) iPin.GetPinRec(siteNo, 0).GetResourceName());
                    }
                }
                printf("\n");
            }
#endif
            ////////////////////////////////////////////////////////////////////
            // Lines
            {
                printf("%s%-20s", tab, "------------------");
                for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
                {
                    for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
                    {
                        printf("%20s", "------------------");
                    }
                }
                printf("\n");
            }

            ////////////////////////////////////////////////////////////////////
            // Digital parameters
            for (vector<pair<const char*, FloatM1D> >::iterator it = params.begin(); it != params.end(); ++it)
            {
                const char* name = it->first;
                const FloatM1D& value = it->second;

                printf("%s%-20s", tab, name);
                for (SiteIter siteItr = sites.Begin(); (!siteItr.End()); ++siteItr)
                {
                    SITE siteNo = *siteItr;
                    for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
                    {

                        printf("%20g", value[siteNo][pinNo]);
                    }
                }
                printf("\n");
            }
            printf("\n");
        }
        printf("\n");
    }
}

////////////////////////////////////////////////////////////////////////////////
//
static void displaySetup(PinML tmuPins, PinML digPins = PinML(), Sites sites = LoadedSites)
{
    if (boolVar("DisplaySetup"))
    {
        displayDigitalSetup(digPins, sites);
        displayTmuSetup(tmuPins, sites);
    }
}

////////////////////////////////////////////////////////////////////////////////
//
static bool loadBoardIsMounted = true;

////////////////////////////////////////////////////////////////////////////////
// The test  tests nothing. Instead, it selects appropriate adapter board, checks if appropriate load board installed, and prints some useful information
// Depending on auto selection of adapter board and loadboad presence some of test may be skipped
TEST(Init)
{
    static int loopNo = 1;

    BoardInfoStruct boardInfoStruct = SYS.ReadDUTBoardInfo(DUT_BOARD_MAIN);

    dprintf("###################### Loop %3d ################################\n", loopNo);

    if (loopNo == 1)
    {

        std::string const &testerType(LTXC::Core::TesterBusIf().getSystemConfiguratorName());
        StringS adapterBoardName = "lb_phx_Mima";
#if 1
        if (testerType.compare("PHX") == 0)
        {
            if (SYS.GetNumberOfIMAModules() < 1)        
                adapterBoardName = "lb_phx";
        }
        else if (testerType.compare("Xseries") == 0)
        {
            adapterBoardName = "lb_xs";
        }

        Adapterboard adapterBoard = Adapterboard::Find(adapterBoardName);
        if (adapterBoard.Valid())
        {
            BaseSymbol *symb = TR_FindSymbol((const char *) adapterBoardName);
            if (symb != NULL)
            {
                EV_CURTP->SetActiveLoadboard(symb);
            }
        }
#endif
        UnitTestSetupObjects setupObjects("Freq1", "Levels1", "PatternSetup1", "SyncTable1");

        adapterBoardName = TestProg.GetActiveAdapterboard().GetName();
        PinML adapterBoardPins = TestProg.GetActiveAdapterboard().GetPinList();
        cout << endl;

        cout << "Tester        = " << "\"" << testerType << "\"" << endl;
        cout << "Adapter Board = \"" << adapterBoardName << "\"" << endl;
        displayPins(adapterBoardPins);
        cout << endl;

        const char* falseTrue[] = { "false", "true" };

        printf("Verbose Level  = %d\n", (int) verboseLevel());
        printf("Simulator      = %s\n", falseTrue[isSim()]);
        printf("\n");

        printf("Mounted load board : %04d-%02d %02d %2s %-30s\n", (int) boardInfoStruct.Prefix, (int) boardInfoStruct.PartNumber, (int) boardInfoStruct.Variation, (const char*) boardInfoStruct.Revision, "");  //(const char*) boardInfoStruct.PartName);
    }

    if (isTester())
    {
#if 0
        loadBoardIsMounted = UT_ValidateLoadBoard(UT_LoadBoard(979, 1574, 0, 100) + UT_LoadBoard(974, 1555, 0, 100));
        CHECK(loadBoardIsMounted);
#else
        if (!((boardInfoStruct.Prefix == 979 and boardInfoStruct.PartNumber == 1574) or (boardInfoStruct.Prefix == 974 and boardInfoStruct.PartNumber == 1555)))
        {
            loadBoardIsMounted = false;
            dprintf("Required load board (979-1574 or 974-1555) is not mounted\n");
            cout << flush;
            CHECK(loadBoardIsMounted);
        }
#endif
    }

    loopNo++;
}

///////////////////////////////////////////////////////////////////////////////
//
TEST(SelfTest)
{
    PrintTestName();
    selfTest("P00");
}
///////////////////////////////////////////////////////////////////////////////
//
TEST(MeasureFrequencyTest)
{
    PrintTestName();

    UnitTestSetupObjects setupObjects("Test1", "Levels1", "PatternSetup1", "SyncTable1");

    CHECK(setupObjects.Valid());

    if (setupObjects.Valid())
    {
        DLOG.Text("Measurements of signal frequency");

        PinML tmuPins("tmuPins");
        PinML tmuTrig("tmuTrig");
        PinML digitalPins("patternPins");
        PinML trigOut1("trigOut1");

        int numPins = tmuPins.GetNumPins();
        vector<int> samplesToAverage = { 10, 100, 1000 };

        //VERBOSE(TMU.Initialize(tmuPins));
        VERBOSE(TMU.SetInvalidMeasureValue(tmuPins, NAN));
        VERBOSE(TMU.SetTimeout(2.0));
        VERBOSE(TMU.SetRange(tmuPins, 2.5, -2.5));
        VERBOSE(TMU.SetFilter(tmuPins, TMU_FILTER_BYPASS, 0.0));
        VERBOSE(TMU.SetVoh(tmuPins, 2.0, 0.10));
        VERBOSE(TMU.SetVol(tmuPins, 1.5, 0.10));
        VERBOSE(TMU.SetTriggerEventDelay(tmuPins, 2));
        VERBOSE(TMU.Connect(tmuPins, TMU_DIRECT_TO_DUT));

        VERBOSE(DIGITAL.SetVih(digitalPins, 5.0));
        VERBOSE(DIGITAL.SetVil(digitalPins, 0.0));
        VERBOSE(DIGITAL.SetVoh(digitalPins, 2.0));
        VERBOSE(DIGITAL.SetVol(digitalPins, 1.0));

        VERBOSE(DIGITAL.ConnectSyncRefs("Burst1"));
        VERBOSE(DIGITAL.Connect(digitalPins, DIGITAL_DCL_TO_DUT));
        VERBOSE(DIGITAL.StartPattern("Burst1"));

        double expectedFrequency = 25e6;
        double maxFrequncy = 25e6;

        FloatM1D results;
        FloatM1D expectedResults(numPins, expectedFrequency);

        displaySetup(tmuPins, digitalPins);

        if (boolVar("TMU_TRIGGER_ON_PIN"))
        {
            VERBOSE(TMU.SetTrigger(tmuPins, tmuPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE));

            for (int i = 0; i < samplesToAverage.size(); i++)
            {
                VERBOSE(TMU.SetFrequencyMeasure(tmuPins, maxFrequncy, TMU_RISING_EDGE, samplesToAverage[i]));
                VERBOSE(checkEqual(tmuPins, TMUMuxModeM1D(tmuPins.GetNumPins(), TMU_DUAL_MUXED), TMU.GetMuxMode(tmuPins)));
                VERBOSE(TMU.Start(tmuPins));
                VERBOSE_CHECK(checkEqual(tmuPins, false, TMU.Wait(tmuPins)));
                VERBOSE(TMU.ReadMeasureAverage(tmuPins, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * 0.20, "Hz", "Frequency/Trigger on Pin/Rising Edge");
            }

        }

        if (boolVar("TMU_TRIGGER_ON_PIN"))
        {
            VERBOSE(TMU.SetTrigger(tmuPins, tmuPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE));

            for (int i = 0; i < samplesToAverage.size(); i++)
            {
                VERBOSE(TMU.SetFrequencyMeasure(tmuPins, maxFrequncy, TMU_FALLING_EDGE, samplesToAverage[i]));
                VERBOSE(checkEqual(tmuPins, TMUMuxModeM1D(tmuPins.GetNumPins(), TMU_DUAL_MUXED), TMU.GetMuxMode(tmuPins)));
                VERBOSE(TMU.Start(tmuPins));
                VERBOSE_CHECK(checkEqual(tmuPins, false, TMU.Wait(tmuPins)));
                VERBOSE(TMU.ReadMeasureAverage(tmuPins, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * 0.20, "Hz", "Frequency/Trigger on Pin/Falling Edge");
            }
        }

        if (boolVar("TMU_TRIGGER_IMMEDIATE"))
        {
            VERBOSE(TMU.SetTrigger(tmuPins, tmuPins, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE));

            for (int i = 0; i < samplesToAverage.size(); i++)
            {
                VERBOSE(TMU.SetFrequencyMeasure(tmuPins, maxFrequncy, TMU_FALLING_EDGE, samplesToAverage[i]));
                VERBOSE(checkEqual(tmuPins, TMUMuxModeM1D(tmuPins.GetNumPins(), TMU_DUAL_MUXED), TMU.GetMuxMode(tmuPins)));
                VERBOSE(TMU.Start(tmuPins));
                VERBOSE_CHECK(checkEqual(tmuPins, false, TMU.Wait(tmuPins)));
                VERBOSE(TMU.ReadMeasureAverage(tmuPins, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * 0.20, "Hz", "Frequency/Trigger Immediate");
            }
        }

        if (boolVar("TMU_TRIGGER_ON_SYNCREF"))
        {
            VERBOSE(TMU.SetTrigger(tmuPins, TMU_TRIGGER_ON_SYNCREF, "SyncRef2"));

            for (int i = 0; i < samplesToAverage.size(); i++)
            {
                VERBOSE(TMU.SetFrequencyMeasure(tmuPins, maxFrequncy, TMU_FALLING_EDGE, samplesToAverage[i]));
                VERBOSE(checkEqual(tmuPins, TMUMuxModeM1D(tmuPins.GetNumPins(), TMU_DUAL_MUXED), TMU.GetMuxMode(tmuPins)));
                VERBOSE(TMU.Start(tmuPins));
                VERBOSE_CHECK(checkEqual(tmuPins, false, TMU.Wait(tmuPins)));
                VERBOSE(TMU.ReadMeasureAverage(tmuPins, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * 0.20, "Hz", "Frequency/Trigger on SyncRef");
            }
        }

        BREAKPOINT("BeforeAbortPattern", 1);
        DIGITAL.AbortPattern();
        DIGITAL.DisconnectSyncRefs();

        TMU.Disconnect(tmuPins);
        DIGITAL.TestPattern("Burst2", false, TM_PASS);
        BREAKPOINT("AfterTest", 1);
        DIGITAL.Disconnect(digitalPins, DIGITAL_ALL_PATHS);
    }
}

///////////////////////////////////////////////////////////////////////////////
//
TEST(MeasurePeriodTest)
{
    PrintTestName();

    UnitTestSetupObjects setupObjects("Test1", "Levels1", "PatternSetup1", "SyncTable1");
    CHECK(setupObjects.Valid());

    if (setupObjects.Valid())
    {
        DLOG.Text("Measurements of signal period");

        PinML tmuPins("tmuPins");
        PinML tmuTrig("tmuTrig");
        PinML digitalPins("patternPins");
        PinML trigOut1("trigOut1");

        int numPins = tmuPins.GetNumPins();
        vector<int> samplesToAverage = { 10, 100, 1000 };

        //VERBOSE(TMU.Initialize(tmuPins));
        VERBOSE(TMU.SetInvalidMeasureValue(tmuPins, NAN));
        VERBOSE(TMU.SetTimeout(2.0));
        VERBOSE(TMU.SetRange(tmuPins, 2.5, -2.5));
        VERBOSE(TMU.SetFilter(tmuPins, TMU_FILTER_BYPASS, 0.0));
        VERBOSE(TMU.SetVoh(tmuPins, 2.0, 0.10));
        VERBOSE(TMU.SetVol(tmuPins, 1.5, 0.10));
        VERBOSE(TMU.Connect(tmuPins, TMU_DIRECT_TO_DUT));

        VERBOSE(DIGITAL.SetVih(digitalPins, 5.0));
        VERBOSE(DIGITAL.SetVil(digitalPins, 0.0));
        VERBOSE(DIGITAL.SetVoh(digitalPins, 2.0));
        VERBOSE(DIGITAL.SetVol(digitalPins, 1.0));

        VERBOSE(DIGITAL.ConnectSyncRefs("Burst1"));
        VERBOSE(DIGITAL.Connect(digitalPins, DIGITAL_DCL_TO_DUT));
        VERBOSE(DIGITAL.StartPattern("Burst1"));

        double expectedFrequency = 25e6;
        double maxFrequncy = 25e6;

        FloatM1D results;
        FloatM1D expectedResults(numPins, 1. / expectedFrequency);

        displaySetup(tmuPins, digitalPins);

        if (boolVar("TMU_TRIGGER_ON_PIN"))
        {
            VERBOSE(TMU.SetTrigger(tmuPins, tmuPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE));

            for (int i = 0; i < samplesToAverage.size(); i++)
            {
                VERBOSE(TMU.SetPeriodMeasure(tmuPins, maxFrequncy, TMU_RISING_EDGE, samplesToAverage[i]));
                VERBOSE(checkEqual(tmuPins, TMUMuxModeM1D(tmuPins.GetNumPins(), TMU_DUAL_MUXED), TMU.GetMuxMode(tmuPins)));
                VERBOSE(TMU.Start(tmuPins));
                VERBOSE_CHECK(checkEqual(tmuPins, false, TMU.Wait(tmuPins)));
                VERBOSE(TMU.ReadMeasureAverage(tmuPins, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * 0.20, "s", "Period/Trigger on Pin/Rising Edge");
            }
        }

        if (boolVar("TMU_TRIGGER_ON_PIN"))
        {
            VERBOSE(TMU.SetTrigger(tmuPins, tmuPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE));

            for (int i = 0; i < samplesToAverage.size(); i++)
            {
                VERBOSE(TMU.SetPeriodMeasure(tmuPins, maxFrequncy, TMU_FALLING_EDGE, samplesToAverage[i]));
                VERBOSE(checkEqual(tmuPins, TMUMuxModeM1D(tmuPins.GetNumPins(), TMU_DUAL_MUXED), TMU.GetMuxMode(tmuPins)));
                VERBOSE(TMU.Start(tmuPins));
                VERBOSE_CHECK(checkEqual(tmuPins, false, TMU.Wait(tmuPins)));
                VERBOSE(TMU.ReadMeasureAverage(tmuPins, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * 0.20, "s", "Period/Trigger on Pin/Falling Edge");
            }
        }

        if (boolVar("TMU_TRIGGER_IMMEDIATE"))
        {
            VERBOSE(TMU.SetTrigger(tmuPins, tmuPins, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE));

            for (int i = 0; i < samplesToAverage.size(); i++)
            {
                VERBOSE(TMU.SetPeriodMeasure(tmuPins, maxFrequncy, TMU_FALLING_EDGE, samplesToAverage[i]));
                VERBOSE(checkEqual(tmuPins, TMUMuxModeM1D(tmuPins.GetNumPins(), TMU_DUAL_MUXED), TMU.GetMuxMode(tmuPins)));
                VERBOSE(TMU.Start(tmuPins));
                VERBOSE_CHECK(checkEqual(tmuPins, false, TMU.Wait(tmuPins)));
                VERBOSE(TMU.ReadMeasureAverage(tmuPins, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * 0.20, "s", "Period/Trigger Immediate");
            }
        }

        if (boolVar("TMU_TRIGGER_ON_SYNCREF"))
        {
            VERBOSE(TMU.SetTrigger(tmuPins, TMU_TRIGGER_ON_SYNCREF, "SyncRef2"));

            for (int i = 0; i < samplesToAverage.size(); i++)
            {
                VERBOSE(TMU.SetPeriodMeasure(tmuPins, maxFrequncy, TMU_FALLING_EDGE, samplesToAverage[i]));
                VERBOSE(checkEqual(tmuPins, TMUMuxModeM1D(tmuPins.GetNumPins(), TMU_DUAL_MUXED), TMU.GetMuxMode(tmuPins)));
                VERBOSE(TMU.Start(tmuPins));
                VERBOSE_CHECK(checkEqual(tmuPins, false, TMU.Wait(tmuPins)));
                VERBOSE(TMU.ReadMeasureAverage(tmuPins, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * 0.20, "s", "Period/Trigger on SyncRef");
            }
        }

        DIGITAL.AbortPattern();
        DIGITAL.DisconnectSyncRefs();

        TMU.Disconnect(tmuPins);
        DIGITAL.TestPattern("Burst2", false, TM_PASS);
        BREAKPOINT("AfterTest", 1);
        DIGITAL.Disconnect(digitalPins, DIGITAL_ALL_PATHS);
    }
}

///////////////////////////////////////////////////////////////////////////////
//
TEST(MeasureDutyCycleTest)
{
    PrintTestName();

    UnitTestSetupObjects setupObjects("Test1", "Levels1", "PatternSetup1", "SyncTable1");
    CHECK(setupObjects.Valid());

    if (setupObjects.Valid())
    {
        DLOG.Text("Measurements of duty cycle");

        PinML tmuPins("tmuPins");
        PinML tmuTrig("tmuTrig");
        PinML digitalPins("patternPins");
        PinML trigOut1("trigOut1");

        int numPins = tmuPins.GetNumPins();
        vector<int> samplesToAverage = { 10, 100, 1000 };

        //VERBOSE(TMU.Initialize(tmuPins));
        VERBOSE(TMU.SetInvalidMeasureValue(tmuPins, NAN));
        VERBOSE(TMU.SetTimeout(2.0));
        VERBOSE(TMU.SetRange(tmuPins, 2.5, -2.5));
        VERBOSE(TMU.SetFilter(tmuPins, TMU_FILTER_BYPASS, 0.0));
        VERBOSE(TMU.SetVoh(tmuPins, 2.0, 0.10));
        VERBOSE(TMU.SetVol(tmuPins, 1.5, 0.10));
        VERBOSE(TMU.Connect(tmuPins, TMU_DIRECT_TO_DUT));

        VERBOSE(DIGITAL.SetVih(digitalPins, 5.0));
        VERBOSE(DIGITAL.SetVil(digitalPins, 0.0));
        VERBOSE(DIGITAL.SetVoh(digitalPins, 2.0));
        VERBOSE(DIGITAL.SetVol(digitalPins, 1.0));

        VERBOSE(DIGITAL.ConnectSyncRefs("Burst1"));
        VERBOSE(DIGITAL.Connect(digitalPins, DIGITAL_DCL_TO_DUT));
        VERBOSE(DIGITAL.StartPattern("Burst1"));

        FloatM1D results;
        FloatM1D expectedResults;
        double expectedFrequency = 25e6;
        double maxFrequncy = 25e6;

        displaySetup(tmuPins, digitalPins);

        if (boolVar("TMU_TRIGGER_ON_PIN"))
        {
            if (LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX") == 0 ) expectedResults = FloatM1D(numPins, 40);
            else expectedResults = FloatM1D(numPins, 50);

            VERBOSE(TMU.SetTrigger(tmuPins, tmuPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE));

            for (int i = 0; i < samplesToAverage.size(); i++)
            {
                VERBOSE(TMU.SetDutyCycleMeasure(tmuPins, maxFrequncy, TMU_RISING_EDGE, samplesToAverage[i]));
                VERBOSE(checkEqual(tmuPins, TMUMuxModeM1D(tmuPins.GetNumPins(), TMU_DUAL_MUXED), TMU.GetMuxMode(tmuPins)));
                VERBOSE(TMU.Start(tmuPins));
                VERBOSE_CHECK(checkEqual(tmuPins, false, TMU.Wait(tmuPins)));
                VERBOSE(TMU.ReadMeasureAverage(tmuPins, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * 0.20, "%", "DutyCycle/Trigger on Pin/Rising Edge");
            }
        }

        if (boolVar("TMU_TRIGGER_ON_PIN"))
        {
            if (LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX") == 0 ) expectedResults = FloatM1D(numPins, 60);
            else expectedResults = FloatM1D(numPins, 50);

            VERBOSE(TMU.SetTrigger(tmuPins, tmuPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE));

            for (int i = 0; i < samplesToAverage.size(); i++)
            {
                VERBOSE(TMU.SetDutyCycleMeasure(tmuPins, maxFrequncy, TMU_FALLING_EDGE, samplesToAverage[i]));
                VERBOSE(checkEqual(tmuPins, TMUMuxModeM1D(tmuPins.GetNumPins(), TMU_DUAL_MUXED), TMU.GetMuxMode(tmuPins)));
                VERBOSE(TMU.Start(tmuPins));
                VERBOSE_CHECK(checkEqual(tmuPins, false, TMU.Wait(tmuPins)));
                VERBOSE(TMU.ReadMeasureAverage(tmuPins, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * 0.20, "%", "DutyCycle/Trigger on Pin/Falling Edge");
            }
        }

        if (boolVar("TMU_TRIGGER_IMMEDIATE"))
        {
            if (LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX") == 0 ) expectedResults = FloatM1D(numPins, 60);
            else expectedResults = FloatM1D(numPins, 50);

            VERBOSE(TMU.SetTrigger(tmuPins, tmuPins, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE));

            for (int i = 0; i < samplesToAverage.size(); i++)
            {
                VERBOSE(TMU.SetDutyCycleMeasure(tmuPins, maxFrequncy, TMU_FALLING_EDGE, samplesToAverage[i]));
                VERBOSE(checkEqual(tmuPins, TMUMuxModeM1D(tmuPins.GetNumPins(), TMU_DUAL_MUXED), TMU.GetMuxMode(tmuPins)));
                VERBOSE(TMU.Start(tmuPins));
                VERBOSE_CHECK(checkEqual(tmuPins, false, TMU.Wait(tmuPins)));
                VERBOSE(TMU.ReadMeasureAverage(tmuPins, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * 0.20, "%", "DutyCycle/Trigger Immediate");
            }
        }

        if (boolVar("TMU_TRIGGER_ON_SYNCREF"))
        {
            if (LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX") == 0 ) expectedResults = FloatM1D(numPins, 60);
            else expectedResults = FloatM1D(numPins, 50);

            VERBOSE(TMU.SetTrigger(tmuPins, TMU_TRIGGER_ON_SYNCREF, "SyncRef2"));

            for (int i = 0; i < samplesToAverage.size(); i++)
            {
                VERBOSE(TMU.SetDutyCycleMeasure(tmuPins, maxFrequncy, TMU_FALLING_EDGE, samplesToAverage[i]));
                VERBOSE(checkEqual(tmuPins, TMUMuxModeM1D(tmuPins.GetNumPins(), TMU_DUAL_MUXED), TMU.GetMuxMode(tmuPins)));
                VERBOSE(TMU.Start(tmuPins));
                VERBOSE_CHECK(checkEqual(tmuPins, false, TMU.Wait(tmuPins)));
                VERBOSE(TMU.ReadMeasureAverage(tmuPins, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * 0.20, "%", "DutyCycle/Trigger on SyncRef");
            }
        }

        DIGITAL.AbortPattern();
        DIGITAL.DisconnectSyncRefs();

        TMU.Disconnect(tmuPins);
        DIGITAL.TestPattern("Burst2", false, TM_PASS);
        BREAKPOINT("AfterTest", 1);
        DIGITAL.Disconnect(digitalPins, DIGITAL_ALL_PATHS);
    }
}  // TEST(DutyCycleTest)


///////////////////////////////////////////////////////////////////////////////
//
TEST(DigitizeTest)
{
    PrintTestName();

    UnitTestSetupObjects setupObjects("Test3", "Levels1", "PatternSetup1", "SyncTable1");
    CHECK(setupObjects.Valid());

    if (setupObjects.Valid())
    {
        PinML tmuPins("tmuPins");
        PinML tmuTrig("tmuTrig");
        PinML digitalPins("patternPins");
        PinML trigOut1("trigOut1");

        int numPins = tmuPins.GetNumPins();

        VERBOSE(TMU.Initialize(tmuPins)); //DN*
        VERBOSE(TMU.SetInvalidMeasureValue(tmuPins, NAN));
        VERBOSE(TMU.SetTimeout(2.0));
        VERBOSE(TMU.SetRange(tmuPins, 2.5, -2.5));
        VERBOSE(TMU.SetFilter(tmuPins, TMU_FILTER_BYPASS, 0.0));
        VERBOSE(TMU.SetVoh(tmuPins, 1.50, 0.1));
        VERBOSE(TMU.SetVol(tmuPins, 1.50, 0.1));
        VERBOSE(TMU.SetTriggerEventDelay(tmuPins, 0));
        VERBOSE(TMU.SetTriggerTimeDelay(tmuPins, 1e-6));
        VERBOSE(TMU.Connect(tmuPins, TMU_DIRECT_TO_DUT));

        VERBOSE(DIGITAL.SetVih(digitalPins, 5.0));
        VERBOSE(DIGITAL.SetVil(digitalPins, 0.0));
        VERBOSE(DIGITAL.SetVoh(digitalPins, 2.0));
        VERBOSE(DIGITAL.SetVol(digitalPins, 1.0));

        VERBOSE(DIGITAL.ConnectSyncRefs("Burst3"));
        VERBOSE(DIGITAL.Connect(digitalPins, DIGITAL_DCL_TO_DUT));
        VERBOSE(DIGITAL.StartPattern("Burst3"));

        displaySetup(tmuPins, digitalPins);

        if (1)
        {
            FloatM2D results;
            FloatM2D expectedResults = makeM2D<FloatM2D, double>(numPins, (vector<double> ) { 0, 1, 2, 3, 4, 5, 6, 7 });
            double expectedFrequency = 79e6;
            double maxFrequncy = 79e5;

            expectedResults *= 1. / expectedFrequency / 2;
            double error = 1. / expectedFrequency / 4;

            int samplesToCapture = expectedResults.GetSize();

            if (boolVar("TMU_TRIGGER_ON_PIN"))
            {
                VERBOSE(TMU.SetTrigger(tmuPins, tmuPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE));
                VERBOSE(TMU.SetDigitizeMeasure(tmuPins, maxFrequncy, samplesToCapture, TMU_RISING_EDGE, TMU_DIGITIZE_ABSOLUTE));
                VERBOSE(TMU.Start(tmuPins));
                VERBOSE_CHECK(checkEqual(tmuPins, false, TMU.Wait(tmuPins)));
                VERBOSE(TMU.ReadMeasureSamples(tmuPins, results, expectedResults));
                VERBOSE_CHECK(checkClose(tmuPins, expectedResults, results, error));
            }

            if (boolVar("TMU_TRIGGER_ON_PIN"))
            {
                VERBOSE(TMU.SetTrigger(tmuPins, tmuPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE));
                VERBOSE(TMU.SetDigitizeMeasure(tmuPins, maxFrequncy, samplesToCapture, TMU_FALLING_EDGE, TMU_DIGITIZE_ABSOLUTE));
                VERBOSE(TMU.Start(tmuPins));
                VERBOSE_CHECK(checkEqual(tmuPins, false, TMU.Wait(tmuPins)));
                VERBOSE(TMU.ReadMeasureSamples(tmuPins, results, expectedResults));
                VERBOSE_CHECK(checkClose(tmuPins, expectedResults, results, error));
            }

            if (boolVar("TMU_TRIGGER_IMMEDIATE"))
            {
                VERBOSE(TMU.SetTrigger(tmuPins, tmuPins, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE));
                VERBOSE(TMU.SetDigitizeMeasure(tmuPins, maxFrequncy, samplesToCapture, TMU_RISING_EDGE, TMU_DIGITIZE_ABSOLUTE));
                VERBOSE(TMU.Start(tmuPins));
                VERBOSE_CHECK(checkEqual(tmuPins, false, TMU.Wait(tmuPins)));
                VERBOSE(TMU.ReadMeasureSamples(tmuPins, results, expectedResults));
                VERBOSE_CHECK(checkClose(tmuPins, expectedResults, results, error));
            }

            if (boolVar("TMU_TRIGGER_ON_SYNCREF"))
            {
                VERBOSE(TMU.SetTrigger(tmuPins, TMU_TRIGGER_ON_SYNCREF, "SyncRef2"));
                VERBOSE(TMU.SetDigitizeMeasure(tmuPins, maxFrequncy, samplesToCapture, TMU_RISING_EDGE, TMU_DIGITIZE_ABSOLUTE));
                VERBOSE(TMU.Start(tmuPins));
                VERBOSE_CHECK(checkEqual(tmuPins, false, TMU.Wait(tmuPins)));
                VERBOSE(TMU.ReadMeasureSamples(tmuPins, results, expectedResults));
                VERBOSE_CHECK(checkClose(tmuPins, expectedResults, results, error));
            }
        }

        if (1)
        {
            FloatM2D results;
            FloatM2D expectedResults = makeM2D<FloatM2D, double>(numPins, (vector<double> ) { 0, 1, 1, 1, 1, 1, 1, 1 });

            double expectedFrequency = 79e6;
            double maxFrequncy = 79e5;

            expectedResults *= 1. / expectedFrequency / 2;
            double error = 1. / expectedFrequency / 4;

            int samplesToCapture = expectedResults.GetSize();

            if (boolVar("TMU_TRIGGER_ON_PIN"))
            {
                VERBOSE(TMU.SetTrigger(tmuPins, tmuPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE));
                VERBOSE(TMU.SetDigitizeMeasure(tmuPins, maxFrequncy, samplesToCapture, TMU_RISING_EDGE, TMU_DIGITIZE_RELATIVE));
                VERBOSE(TMU.Start(tmuPins));
                VERBOSE_CHECK(checkEqual(tmuPins, false, TMU.Wait(tmuPins)));
                VERBOSE(TMU.ReadMeasureSamples(tmuPins, results, expectedResults));
                VERBOSE_CHECK(checkClose(tmuPins, expectedResults, results, error));
            }

            if (boolVar("TMU_TRIGGER_ON_PIN"))
            {
                VERBOSE(TMU.SetTrigger(tmuPins, tmuPins, TMU_TRIGGER_ON_PIN, TMU_RISING_EDGE));
                VERBOSE(TMU.SetDigitizeMeasure(tmuPins, maxFrequncy, samplesToCapture, TMU_FALLING_EDGE, TMU_DIGITIZE_RELATIVE));
                VERBOSE(TMU.Start(tmuPins));
                VERBOSE_CHECK(checkEqual(tmuPins, false, TMU.Wait(tmuPins)));
                VERBOSE(TMU.ReadMeasureSamples(tmuPins, results, expectedResults));
                VERBOSE_CHECK(checkClose(tmuPins, expectedResults, results, error));
            }

            if (boolVar("TMU_TRIGGER_IMMEDIATE"))
            {
                VERBOSE(TMU.SetTrigger(tmuPins, tmuPins, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE));
                VERBOSE(TMU.SetDigitizeMeasure(tmuPins, maxFrequncy, samplesToCapture, TMU_RISING_EDGE, TMU_DIGITIZE_RELATIVE));
                VERBOSE(TMU.Start(tmuPins));
                VERBOSE_CHECK(checkEqual(tmuPins, false, TMU.Wait(tmuPins)));
                VERBOSE(TMU.ReadMeasureSamples(tmuPins, results, expectedResults));
                VERBOSE_CHECK(checkClose(tmuPins, expectedResults, results, error));
            }

            if (boolVar("TMU_TRIGGER_ON_SYNCREF"))
            {
                VERBOSE(TMU.SetTrigger(tmuPins, TMU_TRIGGER_ON_SYNCREF, "SyncRef2"));
                VERBOSE(TMU.SetDigitizeMeasure(tmuPins, maxFrequncy, samplesToCapture, TMU_RISING_EDGE, TMU_DIGITIZE_RELATIVE));
                VERBOSE(TMU.Start(tmuPins));
                VERBOSE_CHECK(checkEqual(tmuPins, false, TMU.Wait(tmuPins)));
                VERBOSE(TMU.ReadMeasureSamples(tmuPins, results, expectedResults));
                VERBOSE_CHECK(checkClose(tmuPins, expectedResults, results, error));
            }
        }

        DIGITAL.AbortPattern();
        DIGITAL.DisconnectSyncRefs();

        TMU.Disconnect(tmuPins);
        DIGITAL.TestPattern("Burst4", false, TM_PASS);
        BREAKPOINT("AfterTest", 1);
        DIGITAL.Disconnect(digitalPins, DIGITAL_ALL_PATHS);
    }
}
