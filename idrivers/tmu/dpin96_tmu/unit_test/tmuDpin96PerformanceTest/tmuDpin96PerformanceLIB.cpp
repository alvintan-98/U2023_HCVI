/*****************************************************************
 **                                                              **
 **        LTX-Credence 2017                                     **
 **        HUT for the DPIN96 TMU driver                         **
 **        This HUT is valid both for DMDx and DMD testers       **
 **                                                              **
 *****************************************************************/
#include "tmuDpin96PerformanceLIB.h"

#include <math.h>
#include <vector>
#include <map>
#include <unistd.h>
#include <sys/utsname.h>
#include <tuple>
#include <string>

using namespace std;

//#undef VERBOSE_CHECK_CLOSE
//#define VERBOSE_CHECK_CLOSE
//#undef VERBOSE_CHECK
//#define VERBOSE_CHECK

#define CHECK_ACTUAL_PULSE_COUNTER 1
double  tolerance = 0.10;

#define MEASURE_FREQUENCY           (boolVar("MeasureFrequencyTest"))
#define MEASURE_PERIOD              (boolVar("MeasurePeriodTest"))
#define MEASURE_PULSE_WIDTH         (boolVar("MeasurePulseWidthTest"))
#define MEASURE_DELAY               (boolVar("MeasureDelayTest"))
#define MEASURE_FREQUENCY_BY_COUNT  (boolVar("MeasureFrequencyByCountTest"))
#define MEASURE_ATOMIC              (boolVar("MeasureAtomic"))
#define MEASURE_NON_ATOMIC          (boolVar("MeasureNonAtomic"))

////////////////////////////////////////////////////////////////////////////////
// The test  tests nothing. Instead, it selects appropriate adapter board, checks if appropriate load board installed, and prints some useful information
// Depending on auto selection of adapter board and loadboad presence some of test may be skipped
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
        displayPins(adapterBoardPins, DISPLAY_FORMAT_COMMA_SEPARATED);
        cout << endl;

        const char* falseTrue[] = { "false", "true" };
        printf("Simulator      = %s\n", falseTrue[isSim()]);
        printf("\n");

        if (ActiveSites.GetNumSites() < intVar("MinSites"))
        {
            cout << "The number of DPIN96 instruments (" << ActiveSites.GetNumSites() << ") is less than it is required by operator variable \"MinSites\" (" << intVar("MinSites") << ")." << endl;
            CHECK(false);
        }

        if (isTester())
        {
            if (boardInfoStruct.Prefix != 0 || boardInfoStruct.PartNumber != 0)
            {
                printf("The test requires load board to be removed.\n");
                CHECK(false);
            }
        }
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
TEST(MeasureFrequencyByCountTest)
{
    PrintTestName();

    PinML tmuPins("TmuPins");
    PinML patternPins("AllPins");

    int numPins = tmuPins.GetNumPins();

    ///////////////////////////////////////////////////////////////////////
    //
    TMU.Initialize(tmuPins);
    TMU.SetInvalidMeasureValue(tmuPins, NAN);
    TMU.SetTimeout(2.0);
    TMU.SetTrigger(tmuPins, tmuPins, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE);
    TMU.Connect(tmuPins, TMU_DIGITAL_TO_DUT);
    DIGITAL.Connect(patternPins, DIGITAL_DCL_TO_DUT);

    if (1)
    {
        UnitTestSetupObjects setupObjects("Test1", "Levels1", "PatternSetup1");

        CHECK(setupObjects.Valid());

        if (setupObjects.Valid())
        {

            VERBOSE(DIGITAL.StartPattern("Burst2"));
            ///////////////////////////////////////////////////////////////////////
            //
            double patternFrequency = 6e6;
            double signalFrequency = patternFrequency / 100;
            double expectedFrequency = signalFrequency;

            FloatM1D expectedResults(numPins, 0);

            if (MEASURE_NON_ATOMIC)
            {
                DLOG.Text("");
                printf("    Measure frequency by count ...\n");

                int numPulses = 1000;
                for (int pinNo = 0; pinNo < numPins; ++pinNo)
                {
                    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                    {
                        SITE siteNo = it.GetValue();
                        expectedResults[siteNo][pinNo] = signalFrequency * (pinNo + 2);
                    }
                }

                {
                    FloatM1D results;
                    VERBOSE(TMU.MeasureFrequencyByCount(tmuPins, numPulses, expectedFrequency, results, expectedResults));
                    VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * tolerance, "Hz", "Frequency");
                }

                {
                    UnsignedM1D results;
                    UnsignedM1D expectedResults(numPins, numPulses);
#if CHECK_ACTUAL_PULSE_COUNTER
                    for (int pinNo = 0; pinNo < numPins; ++pinNo)
                    {
                        for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                        {
                            SITE siteNo = it.GetValue();
                            expectedResults[siteNo][pinNo] = (signalFrequency * (pinNo + 2)) * numPulses / expectedFrequency;
                        }
                    }
#endif
                    TMU.ReadPulseCount(tmuPins, results, expectedResults);
                    VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults  * tolerance, "", "Number of pulses" );
                }

                {
                    FloatM1D results;
                    expectedResults = FloatM1D(numPins, numPulses / expectedFrequency);
                    TMU.ReadGateTime(tmuPins, results, expectedResults);
                    VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * tolerance, "s", "Gate Time");
                }
                {

                    FloatM1D results;
                    expectedResults = FloatM1D(numPins, expectedFrequency / numPulses);
                    TMU.ReadResolution(tmuPins, results, expectedResults);
                    VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * tolerance, "Hz", "Resolution");
                }

                BREAKPOINT("AfterMeasure", 1);
            }

            ///////////////////////////////////////////////////////////////////////
            //
            DIGITAL.AbortPattern();
            DIGITAL.StartPattern("Burst2d");
            BREAKPOINT("AfterTest", 1);
            DIGITAL.AbortPattern();
        }

    }
    TMU.Disconnect(tmuPins);
    DIGITAL.Disconnect(patternPins, DIGITAL_ALL_PATHS);
}

///////////////////////////////////////////////////////////////////////////////
//
TEST(MeasureFrequencyTest)
{
    PrintTestName();
    PinML tmuPins("TmuPins");
    PinML patternPins("AllPins");

    int numPins = tmuPins.GetNumPins();
    double  tolerance = 0.20;

    ///////////////////////////////////////////////////////////////////////
    //
    TMU.Initialize(tmuPins);
    TMU.SetInvalidMeasureValue(tmuPins, NAN);
    TMU.SetTimeout(2.0);
    TMU.SetTrigger(tmuPins, tmuPins, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE);
    TMU.Connect(tmuPins, TMU_DIGITAL_TO_DUT);
    DIGITAL.Connect(patternPins, DIGITAL_DCL_TO_DUT);

    ///////////////////////////////////////////////////////////////////////////
    //
    if (1)
    {
        UnitTestSetupObjects setupObjects("Test1", "Levels1", "PatternSetup1");

        CHECK(setupObjects.Valid());

        if (setupObjects.Valid())
        {

            VERBOSE(DIGITAL.StartPattern("Burst5"));

            ///////////////////////////////////////////////////////////////////////
            //
            double patternFrequency = 6e6;
            double signalFrequency = patternFrequency;
            double expectedFrequency = signalFrequency;

            FloatM1D results;
            FloatM1D expectedResults(numPins, expectedFrequency);

            printf("    Measure frequency ( same data per pin, TMU_RISING_EDGE )...\n");
            if (MEASURE_ATOMIC)
            {
                DLOG.Text("");
                printf("    Measure frequency ( same data per pin, TMU_RISING_EDGE, atomic )...\n");
                VERBOSE(TMU.SetFrequencyMeasure(tmuPins, expectedFrequency, TMU_RISING_EDGE));
                VERBOSE(TMU.Start(tmuPins));
                VERBOSE_CHECK(checkEqual(tmuPins, false, TMU.Wait(tmuPins)));
                VERBOSE(TMU.ReadMeasureAverage(tmuPins, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * tolerance, "Hz", "Frequency  (atomic)");
                BREAKPOINT("AfterMeasure", 1);
            }

            if (MEASURE_NON_ATOMIC)
            {
                DLOG.Text("");
                printf("    Measure frequency ( same data per pin, TMU_RISING_EDGE, non )...\n");
                VERBOSE(TMU.MeasureFrequency(tmuPins, expectedFrequency, TMU_RISING_EDGE, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * tolerance, "Hz", "Frequency");
                BREAKPOINT("AfterMeasure", 1);
            }

            ///////////////////////////////////////////////////////////////////////
            //
            DIGITAL.AbortPattern();
            DIGITAL.StartPattern("Burst5d");
            BREAKPOINT("AfterTest", 1);
            DIGITAL.AbortPattern();
        }
    }

    ///////////////////////////////////////////////////////////////////////////
    //
    if (1)
    {
        UnitTestSetupObjects setupObjects("Test1", "Levels1", "PatternSetup1");

        CHECK(setupObjects.Valid());

        if (setupObjects.Valid())
        {

            VERBOSE(DIGITAL.StartPattern("Burst5"));

            ///////////////////////////////////////////////////////////////////////
            //
            double patternFrequency = 6e6;
            double signalFrequency = patternFrequency;
            double expectedFrequency = signalFrequency;

            FloatM1D results;
            FloatM1D expectedResults(numPins, expectedFrequency);


            if (MEASURE_ATOMIC)
            {
                DLOG.Text("");
                printf("    Measure frequency ( same data per pin, TMU_FALLING_EDGE, atomic )...\n");
                VERBOSE(TMU.SetFrequencyMeasure(tmuPins, expectedFrequency, TMU_FALLING_EDGE));
                VERBOSE(TMU.Start(tmuPins));
                VERBOSE_CHECK(checkEqual(tmuPins, false, TMU.Wait(tmuPins)));
                VERBOSE(TMU.ReadMeasureAverage(tmuPins, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * tolerance, "Hz", "Frequency  (atomic)");
                BREAKPOINT("AfterMeasure", 1);
            }

            if (MEASURE_NON_ATOMIC)
            {
                DLOG.Text("");
                printf("    Measure frequency ( same data per pin, TMU_FALLING_EDGE, non atomic )...\n");
                VERBOSE(TMU.MeasureFrequency(tmuPins, expectedFrequency, TMU_FALLING_EDGE, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * tolerance, "Hz", "Frequency");
                BREAKPOINT("AfterMeasure", 1);
            }

            ///////////////////////////////////////////////////////////////////////
            //
            DIGITAL.AbortPattern();
            DIGITAL.StartPattern("Burst5d");
            BREAKPOINT("AfterTest", 1);
            DIGITAL.AbortPattern();
        }
    }

    ///////////////////////////////////////////////////////////////////////////
    //
    if (1)
    {
        UnitTestSetupObjects setupObjects("Test1", "Levels1", "PatternSetup1");

        CHECK(setupObjects.Valid());

        if (setupObjects.Valid())
        {

            VERBOSE(DIGITAL.StartPattern("Burst2"));

            ///////////////////////////////////////////////////////////////////////
            //
            double patternFrequency = 6e6;
            double signalFrequency = patternFrequency / 100;
            double expectedFrequency = signalFrequency;

            FloatM1D results;
            FloatM1D expectedResults(numPins, 0);

            for (int pinNo = 0; pinNo < numPins; ++pinNo)
            {
                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    SITE siteNo = it.GetValue();
                    expectedResults[siteNo][pinNo] = signalFrequency * (pinNo + 2);
                }
            }

            if (MEASURE_ATOMIC)
            {
                DLOG.Text("");
                printf("    Measure frequency ( different data per pin, TMU_FALLING_EDGE , atomic )...\n");
                VERBOSE(TMU.SetFrequencyMeasure(tmuPins, expectedFrequency / 10, TMU_FALLING_EDGE));
                VERBOSE(TMU.Start(tmuPins));
                VERBOSE_CHECK(checkEqual(tmuPins, false, TMU.Wait(tmuPins)));
                VERBOSE(TMU.ReadMeasureAverage(tmuPins, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * tolerance, "Hz", "Frequency  (atomic)");
                BREAKPOINT("AfterMeasure", 1);
            }

            if (MEASURE_NON_ATOMIC)
            {
                DLOG.Text("");
                printf("    Measure frequency ( different data per pin, TMU_FALLING_EDGE , non atomic )...\n");
                VERBOSE(TMU.MeasureFrequency(tmuPins, expectedFrequency / 10, TMU_FALLING_EDGE, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * tolerance, "Hz", "Frequency");
                BREAKPOINT("AfterMeasure", 1);
            }

            ///////////////////////////////////////////////////////////////////////
            //
            DIGITAL.AbortPattern();
            DIGITAL.StartPattern("Burst2d");
            BREAKPOINT("AfterTest", 1);
            DIGITAL.AbortPattern();
        }
    }
    TMU.Disconnect(tmuPins);
    DIGITAL.Disconnect(patternPins, DIGITAL_ALL_PATHS);
}

//////////////////////////////////////////////////////////////////////////////
//
TEST(MeasurePeriodTest)
{
    PrintTestName();

    PinML tmuPins("TmuPins");
    PinML patternPins("AllPins");

    int numPins = tmuPins.GetNumPins();

    //////////////////////////////////////////////////////////////////////////
    //
    TMU.Initialize(tmuPins);
    TMU.SetInvalidMeasureValue(tmuPins, NAN);
    TMU.SetTimeout(2.0);
    TMU.SetTrigger(tmuPins, tmuPins, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE);
    TMU.Connect(tmuPins, TMU_DIGITAL_TO_DUT);
    DIGITAL.Connect(patternPins, DIGITAL_DCL_TO_DUT);

    ///////////////////////////////////////////////////////////////////////////
    //
    if (1)
    {
        UnitTestSetupObjects setupObjects("Test1", "Levels1", "PatternSetup1");

        CHECK(setupObjects.Valid());

        if (setupObjects.Valid())
        {
            VERBOSE(DIGITAL.StartPattern("Burst5"));

            ///////////////////////////////////////////////////////////////////
            //
            double patternFrequency = 6e6;
            double signalFrequency = patternFrequency;
            double expectedFrequency = signalFrequency;

            FloatM1D results;
            FloatM1D expectedResults(numPins, 1. / signalFrequency);

            if (MEASURE_ATOMIC)
            {
                DLOG.Text("");
                printf("    Measure period ( same data per pin, TMU_RISING_EDGE, atomic )...\n");
                VERBOSE(TMU.SetPeriodMeasure(tmuPins, expectedFrequency, TMU_RISING_EDGE));
                VERBOSE(TMU.Start(tmuPins));
                VERBOSE_CHECK(checkEqual(tmuPins, false, TMU.Wait(tmuPins)));
                VERBOSE(TMU.ReadMeasureAverage(tmuPins, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * tolerance, "s", "Period  (atomic)");
                BREAKPOINT("AfterMeasure", 1);
            }

            if (MEASURE_NON_ATOMIC)
            {
                DLOG.Text("");
                printf("    Measure period ( same data per pin, TMU_RISING_EDGE, non atomic )...\n");
                VERBOSE(TMU.MeasurePeriod(tmuPins, expectedFrequency, TMU_RISING_EDGE, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * tolerance, "s", "Period");
                BREAKPOINT("AfterMeasure", 1);
            }

            ///////////////////////////////////////////////////////////////////////
            //
            DIGITAL.AbortPattern();
            VERBOSE(DIGITAL.StartPattern("Burst5d"));
            BREAKPOINT("AfterTest", 1);
            DIGITAL.AbortPattern();
        }
    }

    ///////////////////////////////////////////////////////////////////////////
    //
    if (1)
    {
        UnitTestSetupObjects setupObjects("Test1", "Levels1", "PatternSetup1");

        CHECK(setupObjects.Valid());

        if (setupObjects.Valid())
        {
            VERBOSE(DIGITAL.StartPattern("Burst5"));

            ///////////////////////////////////////////////////////////////////
            //
            double patternFrequency = 6e6;
            double signalFrequency = patternFrequency;
            double expectedFrequency = signalFrequency;

            FloatM1D results;
            FloatM1D expectedResults(numPins, 1. / signalFrequency);

            if (MEASURE_ATOMIC)
            {
                DLOG.Text("");
                printf("    Measure period ( same data per pin, TMU_FALLING_EDGE, atomic )...\n");
                VERBOSE(TMU.SetPeriodMeasure(tmuPins, expectedFrequency, TMU_FALLING_EDGE));
                VERBOSE(TMU.Start(tmuPins));
                VERBOSE_CHECK(checkEqual(tmuPins, false, TMU.Wait(tmuPins)));
                VERBOSE(TMU.ReadMeasureAverage(tmuPins, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * tolerance, "s", "Period  (atomic)");
                BREAKPOINT("AfterMeasure", 1);
            }

            if (MEASURE_NON_ATOMIC)
            {
                DLOG.Text("");
                printf("    Measure period ( same data per pin, TMU_FALLING_EDGE, non atomic )...\n");
                VERBOSE(TMU.MeasurePeriod(tmuPins, expectedFrequency, TMU_FALLING_EDGE, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * tolerance, "s", "Period");
                BREAKPOINT("AfterMeasure", 1);
            }

            ///////////////////////////////////////////////////////////////////////
            //
            DIGITAL.AbortPattern();
            VERBOSE(DIGITAL.StartPattern("Burst5d"));
            BREAKPOINT("AfterTest", 1);
            DIGITAL.AbortPattern();
        }
    }

    ///////////////////////////////////////////////////////////////////////////
    //
    if (1)
    {
        UnitTestSetupObjects setupObjects("Test1", "Levels1", "PatternSetup1");

        CHECK(setupObjects.Valid());

        if (setupObjects.Valid())
        {
            VERBOSE(DIGITAL.StartPattern("Burst4"));

            ///////////////////////////////////////////////////////////////////////
            //
            double patternFrequency = 6e6;
            double signalFrequency = patternFrequency / 100;
            double expectedFrequency = signalFrequency;

            FloatM1D results;
            FloatM1D expectedResults(numPins, 1. / signalFrequency);

            for (int pinNo = 0; pinNo < numPins; ++pinNo)
            {
                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    SITE siteNo = it.GetValue();
                    expectedResults[siteNo][pinNo] = (1 << (pinNo % 12)) / patternFrequency * 2;
                }
            }

            if (MEASURE_ATOMIC)
            {
                DLOG.Text("");
                printf("    Measure period ( different data per pin, TMU_FALLING_EDGE, atomic )...\n");
                VERBOSE(TMU.SetPeriodMeasure(tmuPins, expectedFrequency, TMU_FALLING_EDGE));
                VERBOSE(TMU.Start(tmuPins));
                VERBOSE_CHECK(checkEqual(tmuPins, false, TMU.Wait(tmuPins)));
                VERBOSE(TMU.ReadMeasureAverage(tmuPins, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * tolerance, "s", "Period  (atomic)");
                BREAKPOINT("AfterMeasure", 1);
            }

            if (MEASURE_NON_ATOMIC)
            {
                DLOG.Text("");
                printf("    Measure period ( different data per pin, TMU_FALLING_EDGE, non atomic )...\n");
                VERBOSE(TMU.MeasurePeriod(tmuPins, expectedFrequency, TMU_FALLING_EDGE, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * tolerance, "s", "Period");
                BREAKPOINT("AfterMeasure", 1);
            }

            ///////////////////////////////////////////////////////////////////////
            //
            DIGITAL.AbortPattern();
            VERBOSE(DIGITAL.StartPattern("Burst4d"));
            BREAKPOINT("AfterTest", 1);
            DIGITAL.AbortPattern();
        }
    }
    TMU.Disconnect(tmuPins);
    DIGITAL.Disconnect(patternPins, DIGITAL_ALL_PATHS);
}

///////////////////////////////////////////////////////////////////////////////
//
TEST(MeasurePulseWidthTest)
{
    PrintTestName();

    PinML tmuPins("TmuPins");
    PinML patternPins("AllPins");

    int numPins = tmuPins.GetNumPins();
    double  tolerance = 0.20;


    ///////////////////////////////////////////////////////////////////////
    //
    TMU.Initialize(tmuPins);
    TMU.SetInvalidMeasureValue(tmuPins, NAN);
    TMU.SetTimeout(2.0);
    TMU.SetTrigger(tmuPins, tmuPins, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE);
    TMU.Connect(tmuPins, TMU_DIGITAL_TO_DUT);
    DIGITAL.Connect(patternPins, DIGITAL_DCL_TO_DUT);

    ///////////////////////////////////////////////////////////////////////////
    //
    if (1)
    {

        UnitTestSetupObjects setupObjects("Test1", "Levels1", "PatternSetup1");

        CHECK(setupObjects.Valid());

        if (setupObjects.Valid())
        {

            VERBOSE(DIGITAL.StartPattern("Burst5"));
            ///////////////////////////////////////////////////////////////////////
            //
            double patternFrequency = 6e6;
            double signalFrequency = patternFrequency;
            double expectedFrequency = signalFrequency;

            FloatM1D results;
            FloatM1D expectedResults(numPins, 1. / expectedFrequency * 0.7);

            if (MEASURE_ATOMIC)
            {
                DLOG.Text("");
                printf("    Measure pulse width ( same data per pin, TMU_RISING_EDGE, atomic )...\n");
                VERBOSE(TMU.SetPulseWidthMeasure(tmuPins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH));
                VERBOSE(TMU.Start(tmuPins));
                VERBOSE_CHECK(checkEqual(tmuPins, false, TMU.Wait(tmuPins)));
                VERBOSE(TMU.ReadMeasureAverage(tmuPins, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * tolerance, "s", "Pulse Width  (atomic)");
                BREAKPOINT("AfterMeasure", 1);
            }

            if (MEASURE_NON_ATOMIC)
            {
                DLOG.Text("");
                printf("    Measure pulse width ( same data per pin, TMU_RISING_EDGE, non atomic )...\n");
                VERBOSE(TMU.MeasurePulseWidth(tmuPins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * tolerance, "s", "Pulse Width");
                BREAKPOINT("AfterMeasure", 1);
            }

            ///////////////////////////////////////////////////////////////////////
            //
            DIGITAL.AbortPattern();
            VERBOSE(DIGITAL.StartPattern("Burst5d"));
            BREAKPOINT("AfterTest", 1);
            DIGITAL.AbortPattern();
        }
    }

    ///////////////////////////////////////////////////////////////////////////
    //
    if (1)
    {

        UnitTestSetupObjects setupObjects("Test1", "Levels1", "PatternSetup1");

        CHECK(setupObjects.Valid());

        if (setupObjects.Valid())
        {

            VERBOSE(DIGITAL.StartPattern("Burst5"));
            ///////////////////////////////////////////////////////////////////////
            //
            double  tolerance = 0.28;
            double patternFrequency = 6e6;
            double signalFrequency = patternFrequency;
            double expectedFrequency = signalFrequency;

            FloatM1D results;
            FloatM1D expectedResults(numPins, 1. / expectedFrequency * 0.3);

            if (MEASURE_ATOMIC)
            {
                DLOG.Text("");
                printf("    Measure pulse width ( same data per pin, TMU_FALLING_EDGE, atomic )...\n");
                VERBOSE(TMU.SetPulseWidthMeasure(tmuPins, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH));
                VERBOSE(TMU.Start(tmuPins));
                VERBOSE_CHECK(checkEqual(tmuPins, false, TMU.Wait(tmuPins)));
                VERBOSE(TMU.ReadMeasureAverage(tmuPins, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * tolerance, "s", "Pulse Width  (atomic)");
                BREAKPOINT("AfterMeasure", 1);
            }

            if (MEASURE_NON_ATOMIC)
            {
                DLOG.Text("");
                printf("    Measure pulse width ( same data per pin, TMU_FALLING_EDGE, non atomic )...\n");
                VERBOSE(TMU.MeasurePulseWidth(tmuPins, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * tolerance, "s", "Pulse Width");
                BREAKPOINT("AfterMeasure", 1);
            }

            ///////////////////////////////////////////////////////////////////////
            //
            DIGITAL.AbortPattern();
            VERBOSE(DIGITAL.StartPattern("Burst5d"));
            BREAKPOINT("AfterTest", 1);
            DIGITAL.AbortPattern();
        }
    }

    ///////////////////////////////////////////////////////////////////////////
    //
    if (1)
    {

        UnitTestSetupObjects setupObjects("Test1", "Levels1", "PatternSetup1");

        CHECK(setupObjects.Valid());

        if (setupObjects.Valid())
        {

            VERBOSE(DIGITAL.StartPattern("Burst1"));
            ///////////////////////////////////////////////////////////////////////
            //
            double patternFrequency = 6e6;
            double signalFrequency = patternFrequency / 100;
            double expectedFrequency = signalFrequency;

            FloatM1D results;
            FloatM1D expectedResults(numPins, 0);

            for (int pinNo = 0; pinNo < numPins; ++pinNo)
            {
                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    SITE siteNo = it.GetValue();
                    expectedResults[siteNo][pinNo] = (1. / patternFrequency) * (pinNo + 2);
                }
            }

            if (MEASURE_ATOMIC)
            {
                DLOG.Text("");
                printf("    Measure pulse width ( different data per pin, TMU_RISING_EDGE, atomic )...\n");
                VERBOSE(TMU.SetPulseWidthMeasure(tmuPins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH));
                VERBOSE(TMU.Start(tmuPins));
                VERBOSE_CHECK(checkEqual(tmuPins, false, TMU.Wait(tmuPins)));
                VERBOSE(TMU.ReadMeasureAverage(tmuPins, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * tolerance, "s", "Pulse Width  (atomic)");
                BREAKPOINT("AfterMeasure", 1);
            }

            if (MEASURE_NON_ATOMIC)
            {
                DLOG.Text("");
                printf("    Measure pulse width ( different data per pin, TMU_RISING_EDGE, non atomic )...\n");
                VERBOSE(TMU.MeasurePulseWidth(tmuPins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * tolerance, "s", "Pulse Width");
                BREAKPOINT("AfterMeasure", 1);
            }

            ///////////////////////////////////////////////////////////////////////
            //
            DIGITAL.AbortPattern();
            VERBOSE(DIGITAL.StartPattern("Burst1d"));
            BREAKPOINT("AfterTest", 1);
            DIGITAL.AbortPattern();
        }
    }
    TMU.Disconnect(tmuPins);
    DIGITAL.Disconnect(patternPins, DIGITAL_ALL_PATHS);
}

///////////////////////////////////////////////////////////////////////////////
//
TEST(MeasureDelayTest)
{
    PrintTestName();

    PinML tmuPins("TmuPins");
    PinML patternPins("AllPins");
    PinML refPins("RefPins");

    int numPins = tmuPins.GetNumPins();
    double  tolerance = 0.20;


    ///////////////////////////////////////////////////////////////////////
    //
    TMU.Initialize(tmuPins);
    TMU.SetInvalidMeasureValue(tmuPins, NAN);
    TMU.SetTimeout(2.0);
    TMU.SetTrigger(tmuPins, tmuPins, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE);
    TMU.Connect(tmuPins, TMU_DIGITAL_TO_DUT);
    DIGITAL.Connect(patternPins, DIGITAL_DCL_TO_DUT);

    //////////////////////////////////////////////////////////////////////
    //
    if (1)  // measurement pins == reference pins
    {
        UnitTestSetupObjects setupObjects("Test1", "Levels1", "PatternSetup1");

        CHECK(setupObjects.Valid());

        if (setupObjects.Valid())
        {
            VERBOSE(DIGITAL.StartPattern("Burst5"));
            ///////////////////////////////////////////////////////////////////////
            //
            double patternFrequency = 6e6;
            double signalFrequency = patternFrequency;
            double expectedFrequency = signalFrequency;

            FloatM1D results;
            FloatM1D expectedResults(numPins, 1. / expectedFrequency * 0.7);

            if (MEASURE_ATOMIC)
            {
                DLOG.Text("");
                printf("    Measure delay (same data per pin, TMU_RISING_EDGE, TMU_FALLING_EDGE,  atomic )...\n");
                VERBOSE(TMU.SetDelayMeasure(tmuPins, tmuPins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH));
                VERBOSE(TMU.Start(tmuPins));
                VERBOSE_CHECK(checkEqual(tmuPins, false, TMU.Wait(tmuPins)));
                VERBOSE(TMU.ReadMeasureAverage(tmuPins, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * tolerance, "s", "Delay  (atomic). pins == refpins");
                BREAKPOINT("AfterMeasure", 1);
            }

            if (MEASURE_NON_ATOMIC)
            {
                DLOG.Text("");
                printf("    Measure delay (same data per pin, TMU_RISING_EDGE, TMU_FALLING_EDGE,  non atomic )...\n");
                VERBOSE(TMU.MeasureDelay(tmuPins, tmuPins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * tolerance, "s", "Delay. pins == refpins");
                BREAKPOINT("AfterMeasure", 1);
            }

            ///////////////////////////////////////////////////////////////////////
            //
            DIGITAL.AbortPattern();
            VERBOSE(DIGITAL.StartPattern("Burst5d"));
            BREAKPOINT("AfterTest", 1);
            DIGITAL.AbortPattern();
        }
    }

    //////////////////////////////////////////////////////////////////////
    //
    if (1)  // measurement pins == reference pins
    {
        UnitTestSetupObjects setupObjects("Test1", "Levels1", "PatternSetup1");

        CHECK(setupObjects.Valid());

        if (setupObjects.Valid())
        {
            VERBOSE(DIGITAL.StartPattern("Burst5"));
            ///////////////////////////////////////////////////////////////////////
            //
            double  tolerance = 0.28;
            double patternFrequency = 6e6;
            double signalFrequency = patternFrequency;
            double expectedFrequency = signalFrequency;

            FloatM1D results;
            FloatM1D expectedResults(numPins, 1. / expectedFrequency * 0.3);

            if (MEASURE_ATOMIC)
            {
                DLOG.Text("");
                printf("    Measure delay (same data per pin, TMU_FALLING_EDGE, TMU_RISING_EDGE, atomic )...\n");
                VERBOSE(TMU.SetDelayMeasure(tmuPins, tmuPins, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH));
                VERBOSE(TMU.Start(tmuPins));
                VERBOSE_CHECK(checkEqual(tmuPins, false, TMU.Wait(tmuPins)));
                VERBOSE(TMU.ReadMeasureAverage(tmuPins, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * tolerance, "s", "Delay  (atomic). pins == refpins");
                BREAKPOINT("AfterMeasure", 1);
            }

            if (MEASURE_NON_ATOMIC)
            {
                DLOG.Text("");
                printf("    Measure delay (same data per pin, TMU_FALLING_EDGE, TMU_RISING_EDGE, atomic )...\n");
                VERBOSE(TMU.MeasureDelay(tmuPins, tmuPins, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * tolerance, "s", "Delay. pins == refpins");
                BREAKPOINT("AfterMeasure", 1);
            }

            ///////////////////////////////////////////////////////////////////////
            //
            DIGITAL.AbortPattern();
            VERBOSE(DIGITAL.StartPattern("Burst5d"));
            BREAKPOINT("AfterTest", 1);
            DIGITAL.AbortPattern();
        }
    }

    //////////////////////////////////////////////////////////////////////
    //
    if (1)  // measurement pins == reference pins
    {
        UnitTestSetupObjects setupObjects("Test1", "Levels1", "PatternSetup1");

        CHECK(setupObjects.Valid());

        if (setupObjects.Valid())
        {
            VERBOSE(DIGITAL.StartPattern("Burst5"));
            ///////////////////////////////////////////////////////////////////////
            //
            double patternFrequency = 6e6;
            double signalFrequency = patternFrequency;
            double expectedFrequency = signalFrequency;

            FloatM1D results;
            FloatM1D expectedResults(numPins, 1. / expectedFrequency);

            if (MEASURE_ATOMIC)
            {
                DLOG.Text("");
                printf("    Measure delay (same data per pin, TMU_RISING_EDGE, TMU_RISING_EDGE, atomic )...\n");
                VERBOSE(TMU.SetDelayMeasure(tmuPins, tmuPins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH));
                VERBOSE(TMU.Start(tmuPins));
                VERBOSE_CHECK(checkEqual(tmuPins, false, TMU.Wait(tmuPins)));
                VERBOSE(TMU.ReadMeasureAverage(tmuPins, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * tolerance, "s", "Delay  (atomic). pins == refpins");
                BREAKPOINT("AfterMeasure", 1);
            }

            if (MEASURE_NON_ATOMIC)
            {
                DLOG.Text("");
                printf("    Measure delay (same data per pin, TMU_RISING_EDGE, TMU_RISING_EDGE, non atomic )...\n");
                VERBOSE(TMU.MeasureDelay(tmuPins, tmuPins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * tolerance, "s", "Delay. pins == refpins");
                BREAKPOINT("AfterMeasure", 1);
            }

            ///////////////////////////////////////////////////////////////////////
            //
            DIGITAL.AbortPattern();
            VERBOSE(DIGITAL.StartPattern("Burst5d"));
            BREAKPOINT("AfterTest", 1);
            DIGITAL.AbortPattern();
        }
    }

    //////////////////////////////////////////////////////////////////////
    //
    if (1)  // measurement pins == reference pins
    {
        UnitTestSetupObjects setupObjects("Test1", "Levels1", "PatternSetup1");

        CHECK(setupObjects.Valid());

        if (setupObjects.Valid())
        {
            VERBOSE(DIGITAL.StartPattern("Burst5"));
            ///////////////////////////////////////////////////////////////////////
            //
            double patternFrequency = 6e6;
            double signalFrequency = patternFrequency;
            double expectedFrequency = signalFrequency;

            FloatM1D results;
            FloatM1D expectedResults(numPins, 1. / expectedFrequency);

            if (MEASURE_ATOMIC)
            {
                DLOG.Text("");
                printf("    Measure delay (same data per pin, TMU_FALLING_EDGE, TMU_FALLING_EDGE,  atomic )...\n");
                VERBOSE(TMU.SetDelayMeasure(tmuPins, tmuPins, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH));
                VERBOSE(TMU.Start(tmuPins));
                VERBOSE_CHECK(checkEqual(tmuPins, false, TMU.Wait(tmuPins)));
                VERBOSE(TMU.ReadMeasureAverage(tmuPins, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * tolerance, "s", "Delay  (atomic). pins == refpins");
                BREAKPOINT("AfterMeasure", 1);
            }

            if (MEASURE_NON_ATOMIC)
            {
                DLOG.Text("");
                printf("    Measure delay (same data per pin, TMU_FALLING_EDGE, TMU_FALLING_EDGE,  non atomic )...\n");
                VERBOSE(TMU.MeasureDelay(tmuPins, tmuPins, TMU_FALLING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * tolerance, "s", "Delay. pins == refpins");
                BREAKPOINT("AfterMeasure", 1);
            }

            ///////////////////////////////////////////////////////////////////////
            //
            DIGITAL.AbortPattern();
            VERBOSE(DIGITAL.StartPattern("Burst5d"));
            BREAKPOINT("AfterTest", 1);
            DIGITAL.AbortPattern();
        }
    }

    //////////////////////////////////////////////////////////////////////
    //
    if (1)  // measurement pins == reference pins
    {
        UnitTestSetupObjects setupObjects("Test1", "Levels1", "PatternSetup1");

        CHECK(setupObjects.Valid());

        if (setupObjects.Valid())
        {
            VERBOSE(DIGITAL.StartPattern("Burst1"));
            ///////////////////////////////////////////////////////////////////////
            //
            double patternFrequency = 6e6;
            double signalFrequency = patternFrequency / 100;
            double expectedFrequency = signalFrequency;

            FloatM1D results;
            FloatM1D expectedResults(numPins, 0);

            for (int pinNo = 0; pinNo < numPins; ++pinNo)
            {
                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    SITE siteNo = it.GetValue();
                    expectedResults[siteNo][pinNo] = (1. / patternFrequency) * (pinNo + 2);
                }
            }

            if (MEASURE_ATOMIC)
            {
                DLOG.Text("");
                printf("    Measure delay (different data per pin, TMU_RISING_EDGE, TMU_FALLING_EDGE, atomic )...\n");
                VERBOSE(TMU.SetDelayMeasure(tmuPins, tmuPins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH));
                VERBOSE(TMU.Start(tmuPins));
                VERBOSE_CHECK(checkEqual(tmuPins, false, TMU.Wait(tmuPins)));
                VERBOSE(TMU.ReadMeasureAverage(tmuPins, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * tolerance, "s", "Delay  (atomic). pins == refpins");
                BREAKPOINT("AfterMeasure", 1);
            }

            if (MEASURE_NON_ATOMIC)
            {
                DLOG.Text("");
                printf("    Measure delay (different data per pin, TMU_RISING_EDGE, TMU_FALLING_EDGE, non atomic )...\n");
                VERBOSE(TMU.MeasureDelay(tmuPins, tmuPins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * tolerance, "s", "Delay. pins == refpins");
                BREAKPOINT("AfterMeasure", 1);
            }

            ///////////////////////////////////////////////////////////////////////
            //
            DIGITAL.AbortPattern();
            VERBOSE(DIGITAL.StartPattern("Burst1d"));
            BREAKPOINT("AfterTest", 1);
            DIGITAL.AbortPattern();
        }
    }

    if (1)  // measurement pins != reference pins
    {
        UnitTestSetupObjects setupObjects("Test1", "Levels1", "PatternSetup1");

        CHECK(setupObjects.Valid());

        if (setupObjects.Valid())
        {
            VERBOSE(DIGITAL.StartPattern("Burst3"));

            ///////////////////////////////////////////////////////////////////////
            //
            double patternFrequency = 6e6;
            double signalFrequency = patternFrequency / 100;
            double expectedFrequency = signalFrequency;

            FloatM1D results;
            FloatM1D expectedResults(numPins, 1. / patternFrequency * 6 / 10);

            for (int pinNo = 0; pinNo < tmuPins.GetNumPins(); ++pinNo)
            {
                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    SITE siteNo = it.GetValue();
                    int delta = (tmuPins.GetNumPins() - 1) - pinNo * 2;
                    if (delta < 0) delta += tmuPins.GetNumPins();
                    expectedResults[siteNo][pinNo] = delta / patternFrequency;
                }
            }

            if (MEASURE_ATOMIC)
            {
                DLOG.Text("");
                printf("    Measure delay (different data per pin, TMU_RISING_EDGE, TMU_RISING_EDGE, atomic )...\n");
                VERBOSE(TMU.SetDelayMeasure(tmuPins, refPins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH));
                VERBOSE(TMU.Start(tmuPins));
                VERBOSE_CHECK(checkEqual(tmuPins, false, TMU.Wait(tmuPins)));
                VERBOSE(TMU.ReadMeasureAverage(tmuPins, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * tolerance, "s", "Delay  (atomic)");
                BREAKPOINT("AfterMeasure", 1);
            }

            if (MEASURE_NON_ATOMIC)
            {
                DLOG.Text("");
                printf("    Measure delay (different data per pin, TMU_RISING_EDGE, TMU_RISING_EDGE, non atomic )...\n");
                VERBOSE(TMU.MeasureDelay(tmuPins, refPins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH, results, expectedResults));
                VERBOSE_CHECK_CLOSE(tmuPins, expectedResults, results, expectedResults * tolerance, "s", "Delay");
                BREAKPOINT("AfterMeasure", 1);
            }

            ///////////////////////////////////////////////////////////////////////
            //
            DIGITAL.AbortPattern();
            VERBOSE(DIGITAL.StartPattern("Burst3d"));
            BREAKPOINT("AfterTest", 1);
            DIGITAL.AbortPattern();
        }

    }
    TMU.Disconnect(tmuPins);
    DIGITAL.Disconnect(patternPins, DIGITAL_ALL_PATHS);
}

///////////////////////////////////////////////////////////////////////////////
//
TEST(MiscellaneousTest)
{
    PrintTestName();

    PinML tmuPins = PinML("TmuPins")[0];
    PinML patternPins("AllPins");

    int numPins = tmuPins.GetNumPins();

    ///////////////////////////////////////////////////////////////////////
    //
    TMU.Initialize(tmuPins);
    TMU.SetInvalidMeasureValue(tmuPins, NAN);
    TMU.SetTimeout(0.1);
    TMU.SetTrigger(tmuPins, tmuPins, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE);
    TMU.Connect(tmuPins, TMU_DIGITAL_TO_DUT);

    if (1)
    {
        TMUStatusM1D tmuStatus;
        VERBOSE(TMU.ReadStatus(tmuPins, tmuStatus, TMU_STATUS_IDLE));
        VERBOSE_CHECK_EQUAL(tmuPins, TMUStatusM1D(numPins, TMU_STATUS_IDLE), tmuStatus);
        if (!isSim()) VERBOSE_CHECK(checkEqual(tmuPins, false, TMU.Wait(tmuPins)));
        VERBOSE(TMU.SetDelayMeasure(tmuPins, tmuPins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_RISING_EDGE, TMU_CMP_HIGH));
        VERBOSE(TMU.Start(tmuPins));
        VERBOSE(TMU.ReadStatus(tmuPins, tmuStatus, TMU_STATUS_BUSY));
        VERBOSE_CHECK_EQUAL(tmuPins, TMUStatusM1D(numPins, TMU_STATUS_BUSY), tmuStatus);
        if (!isSim()) VERBOSE_CHECK(checkEqual(tmuPins, true, TMU.Wait(tmuPins)));
    }

    TMU.Disconnect(tmuPins);
}

////////////////////////////////////////////////////////////////////////////////
//
#if 1

#define PERFORMANCE_DATA            (boolVar("PerformanceData"))
#define SET_MEASURE                 (boolVar("SetMeasure"))
#define START_MEASURE               (boolVar("Start"))
#define WAIT                        (boolVar("Wait"))
#define READ_MEASURE_AVERAGE        (boolVar("ReadMeasureAverage"))
#define MAX_PINS                    (intVar("MaxPins",1))

TEST(PerformanceData)
{
    if (PERFORMANCE_DATA)
    {
        PrintTestName();

        UnitTestSetupObjects setupObjects("Test1", "Levels1", "PatternSetup1");
        PinML patternPins("AllPins");
        PinML tmuPins = "TmuPins";
        int numPins = min(MAX_PINS, tmuPins.GetNumPins());

        printf("The following is comma separated spreadsheet.\n");
        printf("################ Benchmark Test Begin ##############################\n");
        printf("\n");

        TMU.SetInvalidMeasureValue(tmuPins, NAN);
        TMU.SetTimeout(2.0);

        TMU.Connect(tmuPins, TMU_DIGITAL_TO_DUT);

        DIGITAL.Connect(patternPins, DIGITAL_DCL_TO_DUT);

        double patternFrequency = 6e6;
        double signalFrequency = patternFrequency / 100;
        double expectedFrequency = signalFrequency;

        TMU.SetTrigger(tmuPins, tmuPins, TMU_TRIGGER_IMMEDIATE, TMU_RISING_EDGE);
        VERBOSE(DIGITAL.StartPattern("Burst2"));

        ///////////////////////////////////////////////////////////////////////////////////
        //
        if (MEASURE_FREQUENCY_BY_COUNT)
        {
            DLOG.Text("");
            printf("TMU.MeasureFrequencyByCount()\n");
            printf("Time (ms) vs number of pins and number of sites.\n");
            printf("%20s,", "pins/sites");
            for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
            {
                SITE siteNo = *siteItr;
                printf("%20d,", siteNo);
            }
            printf("\n");

            PinML pins;
            Sites savedSites = ActiveSites;

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                Sites sites;
                pins += tmuPins[pinNo];
                printf("%20d,", pins.GetNumPins());

                FloatM1D expectedResults(pins.GetNumPins(), 0);

                RunTime.SetActiveSites(savedSites);

                for (int pinNo = 0; pinNo < pins.GetNumPins(); ++pinNo)
                {
                    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                    {
                        SITE siteNo = it.GetValue();
                        expectedResults[siteNo][pinNo] = signalFrequency * (pinNo + 2);
                    }
                }

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    sites += it.GetValue();
                    RunTime.SetActiveSites(sites);
                    double time = 0;
                    int maxLoops = 64;
                    for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                    {
                        FloatM1D results;
                        TIME.WaitForAllDelays();  // let the posted delay expire
                        TIME.StartTimer();
                        TMU.MeasureFrequencyByCount(pins, 1000, patternFrequency, results, expectedResults);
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

        ///////////////////////////////////////////////////////////////////////////////////
        //
        if (MEASURE_FREQUENCY)
        {
            DLOG.Text("");
            printf("TMU.MeasureFrequency()\n");
            printf("Time (ms) vs number of pins and number of sites.\n");
            printf("%20s,", "pins/sites");
            for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
            {
                SITE siteNo = *siteItr;
                printf("%20d,", siteNo);
            }
            printf("\n");

            PinML pins;
            Sites savedSites = ActiveSites;

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                Sites sites;
                pins += tmuPins[pinNo];
                printf("%20d,", pins.GetNumPins());

                FloatM1D expectedResults(pins.GetNumPins(), 0);

                RunTime.SetActiveSites(savedSites);

                for (int pinNo = 0; pinNo < pins.GetNumPins(); ++pinNo)
                {
                    for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                    {
                        SITE siteNo = it.GetValue();
                        expectedResults[siteNo][pinNo] = signalFrequency * (pinNo + 2);
                    }
                }

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    sites += it.GetValue();
                    RunTime.SetActiveSites(sites);
                    double time = 0;
                    int maxLoops = 64;
                    for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                    {
                        FloatM1D results;
                        TIME.WaitForAllDelays();  // let the posted delay expire
                        TIME.StartTimer();
                        TMU.MeasureFrequency(pins, expectedFrequency / 10, TMU_FALLING_EDGE, results, expectedResults);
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

        ///////////////////////////////////////////////////////////////////////////////////
        //
        if (MEASURE_PERIOD)
        {
            DLOG.Text("");
            printf("TMU.MeasurePeriod()\n");
            printf("Time (ms) vs number of pins and number of sites.\n");
            printf("%20s,", "pins/sites");
            for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
            {
                SITE siteNo = *siteItr;
                printf("%20d,", siteNo);
            }
            printf("\n");

            PinML pins;
            Sites savedSites = ActiveSites;

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                Sites sites;
                pins += tmuPins[pinNo];
                printf("%20d,", pins.GetNumPins());

                FloatM1D expectedResults(pins.GetNumPins(), 1. / patternFrequency);

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    sites += it.GetValue();
                    RunTime.SetActiveSites(sites);
                    double time = 0;
                    int maxLoops = 64;
                    for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                    {
                        FloatM1D results;
                        TIME.WaitForAllDelays();  // let the posted delay expire
                        TIME.StartTimer();
                        TMU.MeasurePeriod(pins, expectedFrequency / 10, TMU_RISING_EDGE, results, expectedResults);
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

        ///////////////////////////////////////////////////////////////////////////////////
        //
        if (MEASURE_PULSE_WIDTH)
        {
            DLOG.Text("");
            printf("TMU.MeasurePulseWdth()\n");
            printf("Time (ms) vs number of pins and number of sites.\n");
            printf("%20s,", "pins/sites");
            for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
            {
                SITE siteNo = *siteItr;
                printf("%20d,", siteNo);
            }
            printf("\n");

            PinML pins;
            Sites savedSites = ActiveSites;

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                Sites sites;
                pins += tmuPins[pinNo];
                printf("%20d,", pins.GetNumPins());

                FloatM1D expectedResults(numPins, 1. / patternFrequency * 6 / 10);

                RunTime.SetActiveSites(savedSites);

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    sites += it.GetValue();
                    RunTime.SetActiveSites(sites);
                    double time = 0;
                    int maxLoops = 64;
                    for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                    {
                        FloatM1D results;
                        TIME.WaitForAllDelays();  // let the posted delay expire
                        TIME.StartTimer();
                        TMU.MeasurePulseWidth(pins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_CMP_HIGH, results, expectedResults);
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

        ///////////////////////////////////////////////////////////////////////////////////
        //
        if (MEASURE_DELAY)
        {
            DLOG.Text("");
            printf("TMU.MeasureDelay()\n");
            printf("Time (ms) vs number of pins and number of sites.\n");
            printf("%20s,", "pins/sites");
            for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
            {
                SITE siteNo = *siteItr;
                printf("%20d,", siteNo);
            }
            printf("\n");

            PinML pins;
            Sites savedSites = ActiveSites;

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                Sites sites;
                pins += tmuPins[pinNo];
                printf("%20d,", pins.GetNumPins());

                FloatM1D expectedResults(numPins, 1. / patternFrequency * 6 / 10);

                RunTime.SetActiveSites(savedSites);

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    sites += it.GetValue();
                    RunTime.SetActiveSites(sites);
                    double time = 0;
                    int maxLoops = 64;
                    for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                    {
                        FloatM1D results;
                        TIME.WaitForAllDelays();  // let the posted delay expire
                        TIME.StartTimer();
                        TMU.MeasureDelay(pins, pins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH, results, expectedResults);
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

        ///////////////////////////////////////////////////////////////////////////////////
        //
        if (SET_MEASURE)
        {
            DLOG.Text("");
            printf("TMU.SetMeasure()\n");
            printf("Time (ms) vs number of pins and number of sites.\n");
            printf("%20s,", "pins/sites");
            for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
            {
                SITE siteNo = *siteItr;
                printf("%20d,", siteNo);
            }
            printf("\n");

            PinML pins;
            Sites savedSites = ActiveSites;

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                Sites sites;
                pins += tmuPins[pinNo];
                printf("%20d,", pins.GetNumPins());

                FloatM1D expectedResults(numPins, 1. / patternFrequency * 6 / 10);

                RunTime.SetActiveSites(savedSites);

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    sites += it.GetValue();
                    RunTime.SetActiveSites(sites);
                    double time = 0;
                    int maxLoops = 64;
                    for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                    {
                        FloatM1D results;
                        TIME.WaitForAllDelays();  // let the posted delay expire
                        TIME.StartTimer();
                        TMU.SetDelayMeasure(pins, pins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH);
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

        ///////////////////////////////////////////////////////////////////////////////////
        //
        if (START_MEASURE)
        {
            DLOG.Text("");
            printf("TMU.Start()\n");
            printf("Time (ms) vs number of pins and number of sites.\n");
            printf("%20s,", "pins/sites");
            for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
            {
                SITE siteNo = *siteItr;
                printf("%20d,", siteNo);
            }
            printf("\n");

            PinML pins;
            Sites savedSites = ActiveSites;

            TMU.SetDelayMeasure(pins, pins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH);

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                Sites sites;
                pins += tmuPins[pinNo];
                printf("%20d,", pins.GetNumPins());

                FloatM1D expectedResults(numPins, 1. / patternFrequency * 6 / 10);

                RunTime.SetActiveSites(savedSites);

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    sites += it.GetValue();
                    RunTime.SetActiveSites(sites);
                    double time = 0;
                    int maxLoops = 64;
                    for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                    {
                        FloatM1D results;
                        TIME.WaitForAllDelays();  // let the posted delay expire
                        TIME.StartTimer();
                        TMU.Start(pins);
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

        ///////////////////////////////////////////////////////////////////////////////////
        //
        if (WAIT)
        {
            DLOG.Text("");
            printf("TMU.Wait()\n");
            printf("Time (ms) vs number of pins and number of sites.\n");
            printf("%20s,", "pins/sites");
            for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
            {
                SITE siteNo = *siteItr;
                printf("%20d,", siteNo);
            }
            printf("\n");

            PinML pins;
            Sites savedSites = ActiveSites;

            TMU.SetDelayMeasure(pins, pins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH);
            TMU.Start(pins);

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                Sites sites;
                pins += tmuPins[pinNo];
                printf("%20d,", pins.GetNumPins());

                FloatM1D expectedResults(numPins, 1. / patternFrequency * 6 / 10);

                RunTime.SetActiveSites(savedSites);

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    sites += it.GetValue();
                    RunTime.SetActiveSites(sites);
                    double time = 0;
                    int maxLoops = 64;
                    for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                    {
                        FloatM1D results;
                        TIME.WaitForAllDelays();  // let the posted delay expire
                        TIME.StartTimer();
                        TMU.Wait(pins);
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

        ///////////////////////////////////////////////////////////////////////////////////
        //
        if (READ_MEASURE_AVERAGE)
        {
            DLOG.Text("");
            printf("TMU.ReadMeasureAverage()\n");
            printf("Time (ms) vs number of pins and number of sites.\n");
            printf("%20s,", "pins/sites");
            for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
            {
                SITE siteNo = *siteItr;
                printf("%20d,", siteNo);
            }
            printf("\n");

            PinML pins;
            Sites savedSites = ActiveSites;

            TMU.SetDelayMeasure(pins, pins, TMU_RISING_EDGE, TMU_CMP_LOW, TMU_FALLING_EDGE, TMU_CMP_HIGH);
            TMU.Start(pins);

            for (int pinNo = 0; pinNo < numPins; pinNo++)
            {
                Sites sites;
                pins += tmuPins[pinNo];
                printf("%20d,", pins.GetNumPins());

                FloatM1D expectedResults(numPins, 1. / patternFrequency * 6 / 10);

                RunTime.SetActiveSites(savedSites);

                for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
                {
                    sites += it.GetValue();
                    RunTime.SetActiveSites(sites);
                    double time = 0;
                    int maxLoops = 64;
                    for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                    {
                        FloatM1D results;
                        TIME.WaitForAllDelays();  // let the posted delay expire
                        TIME.StartTimer();
                        TMU.ReadMeasureAverage(pins, results, expectedResults);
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

        DIGITAL.AbortPattern();
        TMU.Disconnect(tmuPins);
        DIGITAL.Disconnect(patternPins, DIGITAL_ALL_PATHS);
    }
}
#endif
