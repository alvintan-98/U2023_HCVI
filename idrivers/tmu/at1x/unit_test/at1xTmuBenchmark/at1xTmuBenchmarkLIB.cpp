#include <algorithm>
#include <map>
#include <ctime>
#include <limits.h>
#include <unistd.h>
#include <sys/utsname.h>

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
#include <ExternalVarSupport.h>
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
// Loads sine waveform
void loadSineWaveform(PinML pins, double offset, double magnitude, double phase, double numSamplesPerPeriod, int numSamples)
{
    uint32_t numPins = pins.GetNumPins();
    utl_IPinML ipins = UTL_GetInternalPinML(pins);
    Register &reg = TesterBusIf().getThreadInfo().getHWContext().getRegister();

    vector<int> waveform;
    waveform.resize(numSamples);

    for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
    {
        double sample = offset + magnitude * sin(phase + sampleNo * 2 * M_PI / numSamplesPerPeriod);
        waveform[sampleNo] = (((uint32_t) round(sample / WF_SAMP_MEM_VAL_LSB)) << WF_SAMP_MEM_VAL_OFFSET) & WF_SAMP_MEM_VAL;
    }

    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr)
    {
        SITE siteNo = *siteItr;

        for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
        {
            const utl_PinSRec& srec = ipins.GetPinRec(siteNo, pinNo);
            ArrayOfInt dmaBuffer((int*) waveform.data(), numSamples, false);
            if (srec.Valid())
            {
                reg.setRegisterBus(srec.GetTesterBusResourceItem().getRegisterBus());
                reg.write(WF_SAMP_MEM_P, 0);
                reg.setResource(srec.GetTesterBusResourceItem());
                reg.dmaWrite(WF_SAMP_MEM, dmaBuffer);
            }
        }
    }
}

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
        displayPins(adapterBoardPins, DISPLAY_FORMAT_COMMA_SEPARATED);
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

    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;

    TMU.Initialize(testPins);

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
            int maxLoops = 64;
            for (int loopNo = 0; loopNo < maxLoops; loopNo++)
            {
                TIME.WaitForAllDelays();  // let the posted delay expire
                TIME.StartTimer();
                TMU.Connect(pins, TMU_DIRECT_TO_DUT);
                time += TIME.StopTimer();
                TIME.WaitForAllDelays();  // let the posted delay expire
                TMU.Disconnect(pins);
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

    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;

    TMU.Initialize(testPins);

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
            int maxLoops = 64;
            for (int loopNo = 0; loopNo < maxLoops; loopNo++)
            {
                TMU.Connect(pins, TMU_DIRECT_TO_DUT);
                TIME.WaitForAllDelays();  // let the posted delay expire
                TIME.StartTimer();
                TMU.Disconnect(pins);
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

////////////////////////////////////////////////////////////////////////////////
//
#if 1
TEST(SetTrigger)
{
    PrintTestName();

    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;

    TMU.Initialize(testPins);

    printf("Time (ms) vs number of pins and number of sites.\n");
    printf("%20s,", "pins/sites");
    for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        printf("%20d,", siteNo);
    }
    printf("\n");

    PinML pins;
    UnitTestSetupObjects setupObjects("SyncTable1");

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
                TIME.WaitForAllDelays();  // let the posted delay expire
                TIME.StartTimer();
                TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, "SyncRef1");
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

////////////////////////////////////////////////////////////////////////////////
//
#if 1
TEST(GetTriggerType)
{
    PrintTestName();

    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;

    TMU.Initialize(testPins);

    printf("Time (ms) vs number of pins and number of sites.\n");
    printf("%20s,", "pins/sites");
    for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        printf("%20d,", siteNo);
    }
    printf("\n");

    PinML pins;
    UnitTestSetupObjects setupObjects("SyncTable1");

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
            TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, "SyncRef1");
            for (int loopNo = 0; loopNo < maxLoops; loopNo++)
            {
                TIME.WaitForAllDelays();  // let the posted delay expire
                TIME.StartTimer();
                TMU.GetTriggerType(pins);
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

////////////////////////////////////////////////////////////////////////////////
//
#if 1
TEST(GetTriggerSyncRef)
{
    PrintTestName();

    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;

    TMU.Initialize(testPins);

    printf("Time (ms) vs number of pins and number of sites.\n");
    printf("%20s,", "pins/sites");
    for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        printf("%20d,", siteNo);
    }
    printf("\n");

    PinML pins;
    UnitTestSetupObjects setupObjects("SyncTable1");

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
            TMU.SetTrigger(pins, TMU_TRIGGER_ON_SYNCREF, "SyncRef1");
            for (int loopNo = 0; loopNo < maxLoops; loopNo++)
            {
                TIME.WaitForAllDelays();  // let the posted delay expire
                TIME.StartTimer();
                TMU.GetTriggerSyncRef(pins);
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

////////////////////////////////////////////////////////////////////////////////
//
#if 1
TEST(SetupWaveformMeasure)
{
    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;

    {
        PrintTestName();
        TMU.Initialize(testPins);

        printf("Time (ms) vs number of pins and number of sites. Non scalar values.\n");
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
            //FloatM1D levels = makeM1D<FloatM1D, double>(pins.GetNumPins(), (vector<double> ) { 3, 2, 1, 1.5, 4.2 , 0.0, 3.0, 2.2 });
            FloatM1D levels = makeM1D<FloatM1D, double>(pins.GetNumPins(), (vector<double> ) { 3 });
            printf("%20d,", pins.GetNumPins());

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);

                TMU.SetTimeout(2);
                TMU.Connect(pins, TMU_DIRECT_TO_DUT);
                TIME.WaitForAllDelays();  // let the posted delay expire

                double time = 0;
                int maxLoops = 128;

                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.StartTimer();
//                TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.500, 2.500, 1.500), TMULevelStruct(numPins, 3.000, 2.000, 1.000), 20e-9 * 100, 20e-9, TMU_WAVEFORM_REPETITIVE, 1);
                    TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, TMULevelStruct(levels, levels, levels), TMULevelStruct(levels, levels, levels), 20e-9 * 100, 20e-9, TMU_WAVEFORM_REPETITIVE, 1);
                    time += TIME.StopTimer();
                }
                TMU.Start(pins);
                TMU.Wait(pins);
                TMU.Disconnect(pins);
                TIME.WaitForAllDelays();  // let the posted delay expire
                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
        printf("\n");
    }

    {
        TMU.Initialize(testPins);
        PrintTestName();
        printf("Time (ms) vs number of pins and number of sites. Scalar values.\n");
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
            FloatM1D levelsL = FloatM1D(pins.GetNumPins(), 1);
            FloatM1D levelsM = FloatM1D(pins.GetNumPins(), 2);
            FloatM1D levelsH = FloatM1D(pins.GetNumPins(), 3);
            printf("%20d,", pins.GetNumPins());

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);

                TMU.SetTimeout(2);
                TMU.Connect(pins, TMU_DIRECT_TO_DUT);
                TIME.WaitForAllDelays();  // let the posted delay expire

                double time = 0;
                int maxLoops = 128;

                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.StartTimer();
                    TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, TMULevelStruct(levelsH, levelsM, levelsL), TMULevelStruct(levelsH, levelsM, levelsL), 20e-9 * 100, 20e-9, TMU_WAVEFORM_REPETITIVE, 1);
//                    TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.500, 2.500, 1.500), TMULevelStruct(numPins, 3.000, 2.000, 1.000), 20e-9 * 100, 20e-9, TMU_WAVEFORM_REPETITIVE, 1);
                    time += TIME.StopTimer();
                }
                TMU.Start(pins);
                TMU.Wait(pins);
                TMU.Disconnect(pins);
                TIME.WaitForAllDelays();  // let the posted delay expire
                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
        printf("\n");
    }

    RunTime.SetActiveSites(savedSites);
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if 1
TEST(Start)
{
    PrintTestName();

    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;

    TMU.Initialize(testPins);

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

            TMU.SetTimeout(2);
            TMU.Connect(pins, TMU_DIRECT_TO_DUT);
            TIME.WaitForAllDelays();  // let the posted delay expire
            TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.500, 2.500, 1.500), TMULevelStruct(numPins, 3.000, 2.000, 1.000), 20e-9 * 100, 20e-9, TMU_WAVEFORM_REPETITIVE, 1);

            double time = 0;
            int maxLoops = 128;
            for (int loopNo = 0; loopNo < maxLoops; loopNo++)
            {
                TIME.StartTimer();
                TMU.Start(pins);
                time += TIME.StopTimer();
            }
            TMU.Wait(pins);
            TMU.Disconnect(pins);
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
TEST(ReadMeasureRiseTime)
{
    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;

    TMU.Initialize(testPins);

    int numSamples = 500;
    int duration = 8000;

    vector<int> numMeasurements = { intVar("NumberOfMeasurements") };

    TMU.SetTimeout(2);
    TMU.Connect(testPins, TMU_DIRECT_TO_DUT);
    TIME.WaitForAllDelays();  // let the posted delay expire

    /////////////////////////////////////////////////////////////////////////////////////////////////
    //
    for (vector<int>::iterator it = numMeasurements.begin(); it != numMeasurements.end(); it++)
    {
        int numMeasurements = *it;
        PrintTestName();
        printf("Time (ms) vs number of pins and number of sites. Number of samples = %d. First Call. Multi-threaded.\n", numMeasurements);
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

                TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.500, 2.500, 1.500), TMULevelStruct(numPins, 3.000, 2.000, 1.000), 20e-9 * duration, 20e-9, TMU_WAVEFORM_REPETITIVE, 1);

                double time = 0;
                int maxLoops = 128;
                FloatM2D samples(numPins, numSamples, 0);
                UTL_SV_Helpers::ClearScalarValue(samples);

                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TMU.Start(pins);
                    TMU.Wait(pins);
                    TIME.StartTimer();
                    TMU.ReadMeasureRiseTimeSamples(pins, TMU_CMP_LOW, TMU_CMP_HIGH, samples, UTL_VOID);
                    time += TIME.StopTimer();
                }

                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
        printf("\n");
    }

    /////////////////////////////////////////////////////////////////////////////////////////////////
    //
    for (vector<int>::iterator it = numMeasurements.begin(); it != numMeasurements.end(); it++)
    {
        int numMeasurements = *it;

        PrintTestName();
        printf("Time (ms) vs number of pins and number of sites. Number of samples = %d. First Call with changed levels. Multi-threaded.\n", numMeasurements);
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

                TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.500, 2.500, 1.500), TMULevelStruct(numPins, 3.000, 2.000, 1.000), 20e-9 * duration, 20e-9, TMU_WAVEFORM_REPETITIVE, 1);

                double time = 0;
                int maxLoops = 128;
                FloatM2D samples(numPins, numSamples, 0);
                UTL_SV_Helpers::ClearScalarValue(samples);

                TMU.Start(pins);
                TMU.Wait(pins);
                loadSineWaveform(pins, 4, 11.0, 3.0, numSamples, duration);

                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.500, 2.500, 1.500), TMULevelStruct(numPins, 3.000, 2.000, 1.000), 20e-9 * duration, 20e-9, TMU_WAVEFORM_REPETITIVE, numMeasurements);
                    TIME.StartTimer();
                    TMU.ReadMeasureRiseTimeSamples(pins, TMU_CMP_LOW, TMU_CMP_HIGH, samples, UTL_VOID);
                    time += TIME.StopTimer();
                }
                BREAKPOINT("AfterTest",1);
                TMU.Disconnect(pins);
                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
        printf("\n");
    }
    /////////////////////////////////////////////////////////////////////////////////////////////////
    //
    for (vector<int>::iterator it = numMeasurements.begin(); it != numMeasurements.end(); it++)
    {
        int numMeasurements = *it;

        PrintTestName();
        printf("Time (ms) vs number of pins and number of sites. Number of samples = %d. Second Call. Multi-threaded.\n", numMeasurements);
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

                TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.500, 2.500, 1.500), TMULevelStruct(numPins, 3.000, 2.000, 1.000), 20e-9 * duration, 20e-9, TMU_WAVEFORM_REPETITIVE, 1);

                double time = 0;
                int maxLoops = 128;
                FloatM2D samples(numPins, numSamples, 0);
                UTL_SV_Helpers::ClearScalarValue(samples);

                TMU.Start(pins);
                TMU.Wait(pins);
                loadSineWaveform(pins, 4, 11.0, 3.0, numSamples, duration);
                TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.500, 2.500, 1.500), TMULevelStruct(numPins, 3.000, 2.000, 1.000), 20e-9 * duration, 20e-9, TMU_WAVEFORM_REPETITIVE, numMeasurements);
                TMU.ReadMeasureRiseTimeSamples(pins, TMU_CMP_LOW, TMU_CMP_HIGH, samples, UTL_VOID);

                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.StartTimer();
                    TMU.ReadMeasureRiseTimeSamples(pins, TMU_CMP_LOW, TMU_CMP_HIGH, samples, UTL_VOID);
                    time += TIME.StopTimer();
                }

                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
        printf("\n");
    }

    TMU.Disconnect(testPins);
    RunTime.SetActiveSites(savedSites);
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if 1
TEST(ReadMeasureFallTime)
{
    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;

    TMU.Initialize(testPins);

    int numSamples = 500;
    int duration = 8000;

    vector<int> numMeasurements = { intVar("NumberOfMeasurements") };

    TMU.SetTimeout(2);
    TMU.Connect(testPins, TMU_DIRECT_TO_DUT);
    TIME.WaitForAllDelays();  // let the posted delay expire

    /////////////////////////////////////////////////////////////////////////////////////////////////
    //
    for (vector<int>::iterator it = numMeasurements.begin(); it != numMeasurements.end(); it++)
    {
        int numMeasurements = *it;
        PrintTestName();
        printf("Time (ms) vs number of pins and number of sites. Number of samples = %d. First Call. Multi-threaded.\n", numMeasurements);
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

                TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.500, 2.500, 1.500), TMULevelStruct(numPins, 3.000, 2.000, 1.000), 20e-9 * duration, 20e-9, TMU_WAVEFORM_REPETITIVE, 1);

                double time = 0;
                int maxLoops = 128;
                FloatM2D samples(numPins, numSamples, 0);
                UTL_SV_Helpers::ClearScalarValue(samples);

                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TMU.Start(pins);
                    TMU.Wait(pins);
                    TIME.StartTimer();
                    TMU.ReadMeasureFallTimeSamples(pins, TMU_CMP_HIGH, TMU_CMP_LOW, samples, UTL_VOID);
                    time += TIME.StopTimer();
                }

                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
        printf("\n");
    }

    /////////////////////////////////////////////////////////////////////////////////////////////////
    //
    for (vector<int>::iterator it = numMeasurements.begin(); it != numMeasurements.end(); it++)
    {
        int numMeasurements = *it;

        PrintTestName();
        printf("Time (ms) vs number of pins and number of sites. Number of samples = %d. First Call with changed levels. Multi-threaded.\n", numMeasurements);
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

                TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.500, 2.500, 1.500), TMULevelStruct(numPins, 3.000, 2.000, 1.000), 20e-9 * duration, 20e-9, TMU_WAVEFORM_REPETITIVE, 1);

                double time = 0;
                int maxLoops = 128;
                FloatM2D samples(numPins, numSamples, 0);
                UTL_SV_Helpers::ClearScalarValue(samples);

                TMU.Start(pins);
                TMU.Wait(pins);
                loadSineWaveform(pins, 4, 11.0, 3.0, numSamples, duration);

                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.500, 2.500, 1.500), TMULevelStruct(numPins, 3.000, 2.000, 1.000), 20e-9 * duration, 20e-9, TMU_WAVEFORM_REPETITIVE, numMeasurements);

                    TIME.StartTimer();
                    TMU.ReadMeasureFallTimeSamples(pins, TMU_CMP_HIGH, TMU_CMP_LOW, samples, UTL_VOID);
                    time += TIME.StopTimer();
                }
                BREAKPOINT("AfterTest",1);
                TMU.Disconnect(pins);
                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
        printf("\n");
    }
    /////////////////////////////////////////////////////////////////////////////////////////////////
    //
    for (vector<int>::iterator it = numMeasurements.begin(); it != numMeasurements.end(); it++)
    {
        int numMeasurements = *it;

        PrintTestName();
        printf("Time (ms) vs number of pins and number of sites. Number of samples = %d. Second Call. Multi-threaded.\n", numMeasurements);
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

                TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.500, 2.500, 1.500), TMULevelStruct(numPins, 3.000, 2.000, 1.000), 20e-9 * duration, 20e-9, TMU_WAVEFORM_REPETITIVE, 1);

                double time = 0;
                int maxLoops = 128;
                FloatM2D samples(numPins, numSamples, 0);
                UTL_SV_Helpers::ClearScalarValue(samples);

                TMU.Start(pins);
                TMU.Wait(pins);
                loadSineWaveform(pins, 4, 11.0, 3.0, numSamples, duration);
                TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.500, 2.500, 1.500), TMULevelStruct(numPins, 3.000, 2.000, 1.000), 20e-9 * duration, 20e-9, TMU_WAVEFORM_REPETITIVE, numMeasurements);
                TMU.ReadMeasureRiseTimeSamples(pins, TMU_CMP_LOW, TMU_CMP_HIGH, samples, UTL_VOID);

                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.StartTimer();
                    TMU.ReadMeasureFallTimeSamples(pins, TMU_CMP_HIGH, TMU_CMP_LOW, samples, UTL_VOID);
                    time += TIME.StopTimer();
                }

                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
        printf("\n");
    }

    TMU.Disconnect(testPins);
    RunTime.SetActiveSites(savedSites);
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if 1
TEST(ReadMeasurePulseWidth)
{
    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;

    TMU.Initialize(testPins);

    int numSamples = 500;
    int duration = 8000;

    vector<int> numMeasurements = { intVar("NumberOfMeasurements") };

    TMU.SetTimeout(2);
    TMU.Connect(testPins, TMU_DIRECT_TO_DUT);
    TIME.WaitForAllDelays();  // let the posted delay expire

    /////////////////////////////////////////////////////////////////////////////////////////////////
    //
    for (vector<int>::iterator it = numMeasurements.begin(); it != numMeasurements.end(); it++)
    {
        int numMeasurements = *it;
        PrintTestName();
        printf("Time (ms) vs number of pins and number of sites. Number of samples = %d. First Call. Multi-threaded.\n", numMeasurements);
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

                TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.500, 2.500, 1.500), TMULevelStruct(numPins, 3.000, 2.000, 1.000), 20e-9 * duration, 20e-9, TMU_WAVEFORM_REPETITIVE, 1);

                double time = 0;
                int maxLoops = 128;
                FloatM2D samples(numPins, numSamples, 0);
                UTL_SV_Helpers::ClearScalarValue(samples);

                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TMU.Start(pins);
                    TMU.Wait(pins);
                    TIME.StartTimer();
                    TMU.ReadMeasurePulseWidthSamples(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, samples, UTL_VOID);
                    time += TIME.StopTimer();
                }

                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
        printf("\n");
    }

    /////////////////////////////////////////////////////////////////////////////////////////////////
    //
    for (vector<int>::iterator it = numMeasurements.begin(); it != numMeasurements.end(); it++)
    {
        int numMeasurements = *it;

        PrintTestName();
        printf("Time (ms) vs number of pins and number of sites. Number of samples = %d. First Call with changed levels. Multi-threaded.\n", numMeasurements);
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

                TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.500, 2.500, 1.500), TMULevelStruct(numPins, 3.000, 2.000, 1.000), 20e-9 * duration, 20e-9, TMU_WAVEFORM_REPETITIVE, 1);

                double time = 0;
                int maxLoops = 128;
                FloatM2D samples(numPins, numSamples, 0);
                UTL_SV_Helpers::ClearScalarValue(samples);

                TMU.Start(pins);
                TMU.Wait(pins);
                loadSineWaveform(pins, 4, 11.0, 3.0, numSamples, duration);

                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.500, 2.500, 1.500), TMULevelStruct(numPins, 3.000, 2.000, 1.000), 20e-9 * duration, 20e-9, TMU_WAVEFORM_REPETITIVE, numMeasurements);

                    TIME.StartTimer();
                    TMU.ReadMeasurePulseWidthSamples(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, samples, UTL_VOID);
                    time += TIME.StopTimer();
                }
                BREAKPOINT("AfterTest",1);
                TMU.Disconnect(pins);
                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
        printf("\n");
    }
    /////////////////////////////////////////////////////////////////////////////////////////////////
    //
    for (vector<int>::iterator it = numMeasurements.begin(); it != numMeasurements.end(); it++)
    {
        int numMeasurements = *it;

        PrintTestName();
        printf("Time (ms) vs number of pins and number of sites. Number of samples = %d. Second Call. Multi-threaded.\n", numMeasurements);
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

                TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.500, 2.500, 1.500), TMULevelStruct(numPins, 3.000, 2.000, 1.000), 20e-9 * duration, 20e-9, TMU_WAVEFORM_REPETITIVE, 1);

                double time = 0;
                int maxLoops = 128;
                FloatM2D samples(numPins, numSamples, 0);
                UTL_SV_Helpers::ClearScalarValue(samples);

                TMU.Start(pins);
                TMU.Wait(pins);
                loadSineWaveform(pins, 4, 11.0, 3.0, numSamples, duration);
                TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.500, 2.500, 1.500), TMULevelStruct(numPins, 3.000, 2.000, 1.000), 20e-9 * duration, 20e-9, TMU_WAVEFORM_REPETITIVE, numMeasurements);
                TMU.ReadMeasureRiseTimeSamples(pins, TMU_CMP_LOW, TMU_CMP_HIGH, samples, UTL_VOID);

                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.StartTimer();
                    TMU.ReadMeasurePulseWidthSamples(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_CMP_LOW, samples, UTL_VOID);
                    time += TIME.StopTimer();
                }

                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
        printf("\n");
    }

    TMU.Disconnect(testPins);
    RunTime.SetActiveSites(savedSites);
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if 1
TEST(ReadMeasureDutyCycle)
{
    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;

    TMU.Initialize(testPins);

    int numSamples = 500;
    int duration = 8000;

    vector<int> numMeasurements = { intVar("NumberOfMeasurements") };

    TMU.SetTimeout(2);
    TMU.Connect(testPins, TMU_DIRECT_TO_DUT);
    TIME.WaitForAllDelays();  // let the posted delay expire

    /////////////////////////////////////////////////////////////////////////////////////////////////
    //
    for (vector<int>::iterator it = numMeasurements.begin(); it != numMeasurements.end(); it++)
    {
        int numMeasurements = *it;
        PrintTestName();
        printf("Time (ms) vs number of pins and number of sites. Number of samples = %d. First Call. Multi-threaded.\n", numMeasurements);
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

                TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.500, 2.500, 1.500), TMULevelStruct(numPins, 3.000, 2.000, 1.000), 20e-9 * duration, 20e-9, TMU_WAVEFORM_REPETITIVE, 1);

                double time = 0;
                int maxLoops = 128;
                FloatM2D samples(numPins, numSamples, 0);
                UTL_SV_Helpers::ClearScalarValue(samples);

                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TMU.Start(pins);
                    TMU.Wait(pins);
                    TIME.StartTimer();
                    TMU.ReadMeasureDutyCycleSamples(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, samples, UTL_VOID);
                    time += TIME.StopTimer();
                }

                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
        printf("\n");
    }

    /////////////////////////////////////////////////////////////////////////////////////////////////
    //
    for (vector<int>::iterator it = numMeasurements.begin(); it != numMeasurements.end(); it++)
    {
        int numMeasurements = *it;

        PrintTestName();
        printf("Time (ms) vs number of pins and number of sites. Number of samples = %d. First Call with changed levels. Multi-threaded.\n", numMeasurements);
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

                TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.500, 2.500, 1.500), TMULevelStruct(numPins, 3.000, 2.000, 1.000), 20e-9 * duration, 20e-9, TMU_WAVEFORM_REPETITIVE, 1);

                double time = 0;
                int maxLoops = 128;
                FloatM2D samples(numPins, numSamples, 0);
                UTL_SV_Helpers::ClearScalarValue(samples);

                TMU.Start(pins);
                TMU.Wait(pins);
                loadSineWaveform(pins, 4, 11.0, 3.0, numSamples, duration);

                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.500, 2.500, 1.500), TMULevelStruct(numPins, 3.000, 2.000, 1.000), 20e-9 * duration, 20e-9, TMU_WAVEFORM_REPETITIVE, numMeasurements);

                    TIME.StartTimer();
                    TMU.ReadMeasureDutyCycleSamples(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, samples, UTL_VOID);
                    time += TIME.StopTimer();
                }
                BREAKPOINT("AfterTest",1);
                TMU.Disconnect(pins);
                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
        printf("\n");
    }
    /////////////////////////////////////////////////////////////////////////////////////////////////
    //
    for (vector<int>::iterator it = numMeasurements.begin(); it != numMeasurements.end(); it++)
    {
        int numMeasurements = *it;

        PrintTestName();
        printf("Time (ms) vs number of pins and number of sites. Number of samples = %d. Second Call. Multi-threaded.\n", numMeasurements);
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

                TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.500, 2.500, 1.500), TMULevelStruct(numPins, 3.000, 2.000, 1.000), 20e-9 * duration, 20e-9, TMU_WAVEFORM_REPETITIVE, 1);

                double time = 0;
                int maxLoops = 128;
                FloatM2D samples(numPins, numSamples, 0);
                UTL_SV_Helpers::ClearScalarValue(samples);

                TMU.Start(pins);
                TMU.Wait(pins);
                loadSineWaveform(pins, 4, 11.0, 3.0, numSamples, duration);
                TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.500, 2.500, 1.500), TMULevelStruct(numPins, 3.000, 2.000, 1.000), 20e-9 * duration, 20e-9, TMU_WAVEFORM_REPETITIVE, numMeasurements);
                TMU.ReadMeasureRiseTimeSamples(pins, TMU_CMP_LOW, TMU_CMP_HIGH, samples, UTL_VOID);

                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.StartTimer();
                    TMU.ReadMeasureDutyCycleSamples(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, samples, UTL_VOID);
                    time += TIME.StopTimer();
                }

                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
        printf("\n");
    }

    TMU.Disconnect(testPins);
    RunTime.SetActiveSites(savedSites);
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if 1
TEST(ReadMeasureDelay)
{
    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;

    TMU.Initialize(testPins);

    int numSamples = 500;
    int duration = 8000;

    vector<int> numMeasurements = { intVar("NumberOfMeasurements") };

    TMU.SetTimeout(2);
    TMU.Connect(testPins, TMU_DIRECT_TO_DUT);
    TIME.WaitForAllDelays();  // let the posted delay expire

    /////////////////////////////////////////////////////////////////////////////////////////////////
    //
    for (vector<int>::iterator it = numMeasurements.begin(); it != numMeasurements.end(); it++)
    {
        int numMeasurements = *it;
        PrintTestName();
        printf("Time (ms) vs number of pins and number of sites. Number of samples = %d. First Call. Multi-threaded.\n", numMeasurements);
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

                TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.500, 2.500, 1.500), TMULevelStruct(numPins, 3.000, 2.000, 1.000), 20e-9 * duration, 20e-9, TMU_WAVEFORM_REPETITIVE, 1);

                double time = 0;
                int maxLoops = 128;
                FloatM2D samples(numPins, numSamples, 0);
                UTL_SV_Helpers::ClearScalarValue(samples);

                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TMU.Start(pins);
                    TMU.Wait(pins);
                    TIME.StartTimer();
                    TMU.ReadMeasureDelaySamples(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, UTL_VOID, samples, UTL_VOID);
                    time += TIME.StopTimer();
                }

                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
        printf("\n");
    }

    /////////////////////////////////////////////////////////////////////////////////////////////////
    //
    for (vector<int>::iterator it = numMeasurements.begin(); it != numMeasurements.end(); it++)
    {
        int numMeasurements = *it;

        PrintTestName();
        printf("Time (ms) vs number of pins and number of sites. Number of samples = %d. First Call with changed levels. Multi-threaded.\n", numMeasurements);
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

                TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.500, 2.500, 1.500), TMULevelStruct(numPins, 3.000, 2.000, 1.000), 20e-9 * duration, 20e-9, TMU_WAVEFORM_REPETITIVE, 1);

                double time = 0;
                int maxLoops = 128;
                FloatM2D samples(numPins, numSamples, 0);
                UTL_SV_Helpers::ClearScalarValue(samples);

                TMU.Start(pins);
                TMU.Wait(pins);
                loadSineWaveform(pins, 4, 11.0, 3.0, numSamples, duration);

                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.500, 2.500, 1.500), TMULevelStruct(numPins, 3.000, 2.000, 1.000), 20e-9 * duration, 20e-9, TMU_WAVEFORM_REPETITIVE, numMeasurements);

                    TIME.StartTimer();
                    TMU.ReadMeasureDelaySamples(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, UTL_VOID, samples, UTL_VOID);
                    time += TIME.StopTimer();
                }
                BREAKPOINT("AfterTest",1);
                TMU.Disconnect(pins);
                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
        printf("\n");
    }
    /////////////////////////////////////////////////////////////////////////////////////////////////
    //
    for (vector<int>::iterator it = numMeasurements.begin(); it != numMeasurements.end(); it++)
    {
        int numMeasurements = *it;

        PrintTestName();
        printf("Time (ms) vs number of pins and number of sites. Number of samples = %d. Second Call. Multi-threaded.\n", numMeasurements);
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

                TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.500, 2.500, 1.500), TMULevelStruct(numPins, 3.000, 2.000, 1.000), 20e-9 * duration, 20e-9, TMU_WAVEFORM_REPETITIVE, 1);

                double time = 0;
                int maxLoops = 128;
                FloatM2D samples(numPins, numSamples, 0);
                UTL_SV_Helpers::ClearScalarValue(samples);

                TMU.Start(pins);
                TMU.Wait(pins);
                loadSineWaveform(pins, 4, 11.0, 3.0, numSamples, duration);
                TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.500, 2.500, 1.500), TMULevelStruct(numPins, 3.000, 2.000, 1.000), 20e-9 * duration, 20e-9, TMU_WAVEFORM_REPETITIVE, numMeasurements);
                TMU.ReadMeasureRiseTimeSamples(pins, TMU_CMP_LOW, TMU_CMP_HIGH, samples, UTL_VOID);

                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TIME.StartTimer();
                    TMU.ReadMeasureDelaySamples(pins, TMU_RISING_EDGE, TMU_CMP_HIGH, TMU_FALLING_EDGE, TMU_CMP_LOW, UTL_VOID, samples, UTL_VOID);
                    time += TIME.StopTimer();
                }

                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
        printf("\n");
    }

    TMU.Disconnect(testPins);
    RunTime.SetActiveSites(savedSites);
}
#endif

///////////////////////////////////////////////////////////////////////////////
//
#if 1
TEST(Wait)
{

    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;
    TMU.Initialize(testPins);

    ///////////////////////////////////////////////////////////////////////////////
    //
    {
        PrintTestName();
        printf("Time (ms) vs number of samples and number of sites. TMU state busy. Number of pins =  %d. Multi-threaded.\n", numPins);
        printf("%20s,", "samples/sites");
        for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
        {
            SITE siteNo = *siteItr;
            printf("%20d,", siteNo);
        }
        printf("\n");

        PinML pins = testPins;
        vector<int> numSamples = { 10, 50, 100, 200, 300, 400, 500, 600, 700, 800, 900, 1000, 2000, 4000, 6000, 8000 };

        for (vector<int>::iterator it = numSamples.begin(); it != numSamples.end(); it++)
        {
            int numSamples = *it;

            Sites sites;
            printf("%20d,", numSamples);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);

                TMU.SetTimeout(0.5);
                TMU.Connect(pins, TMU_DIRECT_TO_DUT);
                TIME.WaitForAllDelays();  // let the posted delay expire
                TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.500, 2.500, 1.500), TMULevelStruct(numPins, 3.000, 2.000, 1.000), 20e-9 * numSamples, 20e-9, TMU_WAVEFORM_REPETITIVE, 1);

                double time = 0;
                int maxLoops = 128;

                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TMU.Start(pins);
                    TIME.StartTimer();
                    TMU.Wait(pins);
                    time += TIME.StopTimer();
                }

                TMU.Disconnect(pins);

                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
        printf("\n");
    }

    ///////////////////////////////////////////////////////////////////////////////
    //
    {
        PrintTestName();
        int numSamples = 1000;
        printf("Time (ms) vs number of pins and number of sites. TMU state busy. Number of samples =  %d. Multi-threaded.\n", numSamples);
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

                TMU.SetTimeout(0.5);
                TMU.Connect(pins, TMU_DIRECT_TO_DUT);
                TIME.WaitForAllDelays();  // let the posted delay expire
                TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.500, 2.500, 1.500), TMULevelStruct(numPins, 3.000, 2.000, 1.000), 20e-9 * numSamples, 20e-9, TMU_WAVEFORM_REPETITIVE, 1);

                double time = 0;
                int maxLoops = 128;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    TMU.Start(pins);
                    TIME.StartTimer();
                    TMU.Wait(pins);
                    time += TIME.StopTimer();
                }

                TMU.Disconnect(pins);

                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
        printf("\n");
    }

    ///////////////////////////////////////////////////////////////////////////////
    //
    {
        PrintTestName();
        int numSamples = 1000;
        printf("Time (ms) vs number of pins and number of sites. TMU state idle. Number of samples =  %d. Multi-threaded.\n", numSamples);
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

                TMU.SetTimeout(0.5);
                TMU.Connect(pins, TMU_DIRECT_TO_DUT);
                TIME.WaitForAllDelays();  // let the posted delay expire
//                TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.500, 2.500, 1.500), TMULevelStruct(numPins, 3.000, 2.000, 1.000), 20e-9 * numSamples, 20e-9, TMU_WAVEFORM_REPETITIVE, 1);

                double time = 0;
                int maxLoops = 128;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
//                    TMU.Start(pins);
                    TIME.StartTimer();
                    TMU.Wait(pins);
                    time += TIME.StopTimer();
                }

                TMU.Disconnect(pins);

                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
        printf("\n");
    }

    RunTime.SetActiveSites(savedSites);
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if 1
TEST(ReadMeasureWaveform)
{

    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;

    TMU.Initialize(testPins);

    ////////////////////////////////////////////////////////////////////////////////
    //
    {
        PrintTestName();
        printf("Time (ms) vs number of samples and number of sites. Number of pins =  %d. Multi-threaded.\n", numPins);
        printf("%20s,", "samples/sites");
        for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
        {
            SITE siteNo = *siteItr;
            printf("%20d,", siteNo);
        }
        printf("\n");

        PinML pins = testPins;
        vector<int> numSamples = { 10, 50, 100, 200, 300, 400, 500, 600, 700, 800, 900, 1000, 2000, 4000, 6000, 8000 };

        for (vector<int>::iterator it = numSamples.begin(); it != numSamples.end(); it++)
        {
            int numSamples = *it;

            Sites sites;
            printf("%20d,", numSamples);

            for (SiteIter it = ActiveSites.Begin(); !it.End(); ++it)
            {
                sites += it.GetValue();
                RunTime.SetActiveSites(sites);

                TMU.SetTimeout(0.5);
                TMU.Connect(pins, TMU_DIRECT_TO_DUT);
                TIME.WaitForAllDelays();  // let the posted delay expire
                TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.500, 2.500, 1.500), TMULevelStruct(numPins, 3.000, 2.000, 1.000), 20e-9 * numSamples, 20e-9, TMU_WAVEFORM_REPETITIVE, 1);
                TMU.Start(pins);
                TMU.Wait(pins);

                double time = 0;
                int maxLoops = 16;
                FloatM2D results;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    FloatS sampleRate;
                    TIME.StartTimer();
                    TMU.ReadMeasureWaveform(pins, sampleRate, results, UTL_VOID);
                    time += TIME.StopTimer();
                }

                TMU.Disconnect(pins);

                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
        printf("\n");
    }

    ////////////////////////////////////////////////////////////////////////////////
    //
    {
        PrintTestName();
        int numSamples = 1000;
        printf("Time (ms) vs number of pins and number of sites. Number of samples =  %d. Multi-threaded.\n", numSamples);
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

                TMU.SetTimeout(0.5);
                TMU.Connect(pins, TMU_DIRECT_TO_DUT);
                TIME.WaitForAllDelays();  // let the posted delay expire
                TMU.SetupWaveformMeasure(pins, TMU_MEASURE_SE, TMULevelStruct(numPins, 3.500, 2.500, 1.500), TMULevelStruct(numPins, 3.000, 2.000, 1.000), 20e-9 * numSamples, 20e-9, TMU_WAVEFORM_REPETITIVE, 1);
                TMU.Start(pins);
                TMU.Wait(pins);

                double time = 0;
                int maxLoops = 16;
                FloatM2D results;
                for (int loopNo = 0; loopNo < maxLoops; loopNo++)
                {
                    FloatS sampleRate;
                    TIME.StartTimer();
                    TMU.ReadMeasureWaveform(pins, sampleRate, results, UTL_VOID);
                    time += TIME.StopTimer();
                }

                TMU.Disconnect(pins);

                printf("%20g,", time / maxLoops * 1e3);
            }
            printf("\n");
        }
        printf("\n");
    }
    RunTime.SetActiveSites(savedSites);
}
#endif

////////////////////////////////////////////////////////////////////////////////
//
#if 1
TEST(SetFilter)
{
    PrintTestName();

    PinML testPins = "AllPins";
    int numPins = testPins.GetNumPins();
    Sites savedSites = ActiveSites;

    TMU.Initialize(testPins);

    printf("Time (ms) vs number of pins and number of sites.\n");
    printf("%20s,", "pins/sites");
    for (SiteIter siteItr = ActiveSites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = *siteItr;
        printf("%20d,", siteNo);
    }
    printf("\n");

    PinML pins;

    TIME.WaitForAllDelays();  // let the posted delay expire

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
            int maxLoops = 128;
            for (int loopNo = 0; loopNo < maxLoops; loopNo++)
            {
                TIME.StartTimer();
                TMU.SetFilter(pins, TMU_FILTER_BYPASS, 1e6);
                time += TIME.StopTimer();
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
