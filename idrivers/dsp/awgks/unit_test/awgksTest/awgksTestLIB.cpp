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
#include <chrono>

#include <support_lib/scpi/SCPI.h>

#include "awgksTest.h"

using namespace LTXC;
using namespace Core;
using namespace UTL;

namespace
{
///////////////////////////////////////////////////////////////////////////////
//
FloatM1D mkSine(double offset, double magnitude, double phase, double numSamples)
{
    FloatM1D waveform(numSamples, 0);

    for (SiteIter siteItr = LoadedSites.Begin(); !siteItr.End(); ++siteItr)
    {
        SITE siteNo = *siteItr;
        for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
        {
            double sample = offset + magnitude * sin(phase + sampleNo * 2 * M_PI / numSamples);
            waveform[siteNo][sampleNo] = sample;
        }
    }
    return waveform;
}
}

////////////////////////////////////////////////////////////////////////////////
// The test  tests nothing. Instead, it selects appropriate adapter board, checks if appropriate load board installed, and prints some useful information
// Depending on auto selection of adapter board and loadboad presence some of test may be skipped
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

        const char* falseTrue[] =
        { "false", "true" };

        printf("Verbose Level  = %d\n", (int) verboseLevel());
        printf("Simulator      = %s\n", falseTrue[isSim()]);
        printf("\n");

        printf("RF                 = %g Hz\n", floatVar("RadioFrequency", 1.0e9));
        printf("IF                 = %g Hz\n", floatVar("IntermediateFrequency", 1.101e6));
        printf("Generator Level    = %g dBm\n", floatVar("GeneratorLevel", -32));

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
TEST(ModulationTest)
{
    PrintTestName();

    PinM src = "p1";
    PinM msr = "p1";


    // The waveform names intentionally start from digit and special character.
    // Since the KS awg software does not support special characters in the waveform name,
    // as well as names that start with digit, our driver modifies the name by adding "W"
    // at the beginning and re-encoding non alpha-numerical symbols with theirs ASCII decimal representation.
    // That can be seen in the tcp dump, which can be enable by setting environment variable:
    // setenv  TCP_SOCKET_VERBOSE 1
    StringS IQwave = "999IQ?";

    StringS srcSetup = "srcSetup";
    StringS msrSetup = "msrSetup";

    FloatM rF = floatVar("RadioFrequency", 1.0e9);
    FloatS iF = floatVar("IntermediateFrequency", 288e6);
    double IchannelFrequency = floatVar("IchannelFrequency", 100e3);
    double QchannelFrequency = floatVar("QchannelFrequency", 200e3);
    double IchannelGain = floatVar("IchannelGain", 1);
    double QchannelGain = floatVar("QchannelGain", 1);
    FloatM genLevel = floatVar("GeneratorLevel", 0);

    VERBOSE(RF.Initialize(RF_INITIALIZE_PARTIAL));
    if (boolVar("UseExternalAWG", false))
    {
        VERBOSE(RF.DefineSetup(srcSetup, src, RF_SOURCE_MOD, (RF_RESOURCE_MODE ) (RF_DEFAULT_MODE | RF_EXTERNAL | RF_GEN_SHARED)));
    }
    else
    {
        VERBOSE(RF.DefineSetup(srcSetup, src, RF_SOURCE_MOD, (RF_RESOURCE_MODE ) (RF_DEFAULT_MODE | RF_GEN_SHARED)));
    }

    VERBOSE(RF.DefineSetup(msrSetup, msr, RF_MEASURE));
    VERBOSE(RF.ResolveSetup(srcSetup));
    VERBOSE(RF.ResolveSetup(msrSetup));
    VERBOSE(RF.SelectSetup(srcSetup));
    VERBOSE(RF.SelectSetup(msrSetup));

    int waveformSamples = 100;
    double IchannelRate = waveformSamples * IchannelFrequency;
    double QchannelRate = waveformSamples * QchannelFrequency;

    FloatM1D IchannlelWaveform = mkSine(0, 1, 0.0, waveformSamples);
    FloatM1D QchannlelWaveform = mkSine(0, 1, M_PI / 2, waveformSamples);


    VERBOSE(RF.DefineWaveform(IQwave, src, IchannelRate, 10e9, RF_MODULATION_I_Q));
    VERBOSE(RF.LoadWaveform(IQwave, IchannlelWaveform, QchannlelWaveform, false, RF_TONE_1));
    VERBOSE(RF.SetWaveformSampleRate(IQwave, IchannelRate, RF_MODULATION_I, RF_TONE_1));
    VERBOSE(RF.SetWaveformSampleRate(IQwave, QchannelRate, RF_MODULATION_Q, RF_TONE_1));
    VERBOSE(RF.SelectWaveform(IQwave, src, RF_MODULATION_I_Q));
    VERBOSE(RF.EnableModulation(src));
    VERBOSE(RF.SetSource(src, genLevel, rF));
    VERBOSE(RF.ConnectAWG(src, RF_MODULATION_I_Q, RF_TONE_1));
    VERBOSE(RF.SetDigitizer(PinML(msr), 2.048e9, 1024, 200000, DSP_FILTER_BYPASS, 300e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, iF, RF_LO_FREQUENCY, iF, false, false));
    VERBOSE(RF.SetMeasureUser(msr, RF_INCIDENT, -10, rF, iF, RF_FILTER_LOW_PASS, 1.0e9, 400e6));

    ///////////////////////////////////////////////////////////////////////////
    //
    VERBOSE(RF.Prepare());
    TIME.WaitForAllDelays();    // let the posted delay expire

    VERBOSE(RF.StartAWG(src, RF_MODULATION_I_Q));
    VERBOSE(RF.SetAWGGain(src, IchannelGain, DSP_ANALOG_GAIN, RF_MODULATION_I, RF_TONE_1));
    VERBOSE(RF.SetAWGGain(src, QchannelGain, DSP_ANALOG_GAIN, RF_MODULATION_Q, RF_TONE_1));

    xyData iWaveData, qWaveData;

    for (int sampleNo = 0; sampleNo < waveformSamples; sampleNo++)
    {
        iWaveData += complex<double>(sampleNo, (double) IchannlelWaveform[SITE_1][sampleNo]);
        qWaveData += complex<double>(sampleNo, (double) QchannlelWaveform[SITE_1][sampleNo]);
    }

    string workspace = "Modulation Test";
    figure(workspace, "Waveforms").title(tostr("")).axes("Sample", "", "Level", "dB").plot(tostr("I Wave"), iWaveData);
    figure(workspace, "Waveforms").title(tostr("")).axes("Sample", "", "Level", "dB").plot(tostr("Q Wave"), qWaveData);

    BREAKPOINT("Before Start Measure", 1);

    ///////////////////////////////////////////////////////////////////
    //
    FloatM1D samples;
    FloatM1D spectrum;
    BoolM timedOut;
    xyData captureData, spectrumData;

    VERBOSE(RF.StartMeasure(msr));


    VERBOSE(timedOut = RF.Wait(msr));
    VERBOSE_CHECK_EQUAL(msr, false, timedOut);

    if (not timedOut.AnyEqual(true))
    {

        VERBOSE(RF.ReadTimeDomain(msr, RF_DATA_RAW, samples, UTL_VOID));
        VERBOSE(RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_RAW, spectrum, UTL_VOID));

        for (int sampleNo = 0; sampleNo < min(100, (int) samples.GetSize()); sampleNo++)
        {
            captureData += complex<double>(sampleNo, (double) samples[SITE_1][sampleNo]);
        }

        for (int binNo = 0; binNo < spectrum.GetSize(); binNo++)
        {
            spectrumData += complex<double>(binNo, (double) spectrum[SITE_1][binNo]);
        }

        if (not isSim())
        {
            string workspace = "Modulation Test";
            figure(workspace, "Raw Capture").title(tostr("")).axes("Sample", "", "Level", "V").plot(tostr("p1"), captureData);
            figure(workspace, "Spectrum").title(tostr("")).axes("Bin", "", "Level", "dB").plot(tostr("p1"), spectrumData);
        }

        if (not isSim())
        {
            if (boolVar("UseExternalAWG", false))
            {
                VERBOSE_CHECK_CLOSE(genLevel - 6.6 + 20 * log10(IchannelGain / 0.5), (FloatM) spectrum[IchannelFrequency / 10.0], 3);
                VERBOSE_CHECK_CLOSE(genLevel - 6.6 + 20 * log10(QchannelGain / 0.5), (FloatM) spectrum[QchannelFrequency / 10.0], 3);
            }
            else
            {
                VERBOSE_CHECK_CLOSE(genLevel - 3.6 + 20 * log10(IchannelGain / 0.5), (FloatM) spectrum[IchannelFrequency / 10.0], 3);
            }
        }
    }

    VERBOSE(RF.StopAWG(src, RF_MODULATION_I_Q));
    VERBOSE(RF.DeleteWaveform(IQwave));
    VERBOSE(RF.DeleteSetup(srcSetup));
    VERBOSE(RF.DeleteSetup(msrSetup));
}

///////////////////////////////////////////////////////////////////////////////
//
TEST(TriggerTest)
{
    PrintTestName();

    PinM src = "p1";
    PinM msr = "p1";
    PinM trigOut = "TrigOut1";

    UnitTestSetupObjects setupObjects("SyncTable1");
    VERBOSE_CHECK(setupObjects.Valid());

    // The waveform names intentionally start from digit and special character.
    // Since the KS awg software does not support special characters in the waveform name,
    // as well as names that start with digit, our driver modifies the name by adding "W"
    // at the beginning and re-encoding non alpha-numerical symbols with theirs ASCII decimal representation.
    // That can be seen in the tcp dump, which can be enable by setting environment variable:
    // setenv  TCP_SOCKET_VERBOSE 1
    StringS IQwave = "999IQ?";

    StringS srcSetup = "srcSetup";
    StringS msrSetup = "msrSetup";

    FloatM rF = floatVar("RadioFrequency", 1.0e9);
    FloatS iF = floatVar("IntermediateFrequency", 288e6);
    double IchannelFrequency = floatVar("IchannelFrequency", 100e3);
    double QchannelFrequency = floatVar("QchannelFrequency", 200e3);
    double IchannelGain = floatVar("IchannelGain", 1);
    double QchannelGain = floatVar("QchannelGain", 1);
    FloatM genLevel = floatVar("GeneratorLevel", 0);

    VERBOSE(RF.Initialize(RF_INITIALIZE_PARTIAL));
    VERBOSE(RF.DefineSetup(srcSetup, src, RF_SOURCE_MOD, (RF_RESOURCE_MODE ) (RF_DEFAULT_MODE | RF_EXTERNAL | RF_GEN_SHARED)));
    VERBOSE(RF.DefineSetup(msrSetup, msr, RF_MEASURE));
    VERBOSE(RF.ResolveSetup(srcSetup));
    VERBOSE(RF.ResolveSetup(msrSetup));
    VERBOSE(RF.SelectSetup(srcSetup));
    VERBOSE(RF.SelectSetup(msrSetup));

    int waveformSamples = 100;
    double IchannelRate = waveformSamples * IchannelFrequency;
    double QchannelRate = waveformSamples * QchannelFrequency;

    FloatM1D IchannlelWaveform = mkSine(0, 1, 0.0, waveformSamples);
    FloatM1D QchannlelWaveform = mkSine(0, 1, M_PI / 2, waveformSamples);


    VERBOSE(RF.DefineWaveform(IQwave, src, IchannelRate, 10e9, RF_MODULATION_I_Q));
    VERBOSE(RF.LoadWaveform(IQwave, IchannlelWaveform, QchannlelWaveform, false, RF_TONE_1));
    VERBOSE(RF.SetWaveformSampleRate(IQwave, IchannelRate, RF_MODULATION_I, RF_TONE_1));
    VERBOSE(RF.SetWaveformSampleRate(IQwave, QchannelRate, RF_MODULATION_Q, RF_TONE_1));
    VERBOSE(RF.SelectWaveform(IQwave, src, RF_MODULATION_I_Q));
    VERBOSE(RF.EnableModulation(src));
    VERBOSE(RF.SetSource(src, genLevel, rF));
    VERBOSE(RF.ConnectAWG(src, RF_MODULATION_I_Q, RF_TONE_1));
    VERBOSE(RF.SetDigitizer(PinML(msr), 2.048e9, 1024, 200000, DSP_FILTER_BYPASS, 300e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, iF, RF_LO_FREQUENCY, iF, false, false));
    VERBOSE(RF.SetMeasureUser(msr, RF_INCIDENT, -10, rF, iF, RF_FILTER_LOW_PASS, 1.0e9, 400e6));
    VERBOSE(RF.SelectWaveform(IQwave, src, RF_MODULATION_I_Q));

    VERBOSE(RF.ConnectTrigger(src, DSP_TRIGGER_START, "SyncRef1", RF_MODULATION_I_Q, RF_TONE_1));
    VERBOSE(RF.Prepare());
    VERBOSE(SYS.ConnectSyncRef (trigOut, "SyncRef1"));
    VERBOSE(RF.StartAWG(src, RF_MODULATION_I_Q));
    VERBOSE(RF.SetAWGGain(src, IchannelGain, DSP_ANALOG_GAIN, RF_MODULATION_I, RF_TONE_1));
    VERBOSE(RF.SetAWGGain(src, QchannelGain, DSP_ANALOG_GAIN, RF_MODULATION_Q, RF_TONE_1));

    BREAKPOINT("Before Start Measure", 1);

    ///////////////////////////////////////////////////////////////////////////
    //  K/S AWG is not triggered, waveform is not generated, DSP captures noise
    {
        FloatM1D samples;
        FloatM1D spectrum;
        BoolM timedOut;
        xyData captureData, spectrumData;

        VERBOSE(RF.StartMeasure(msr));
        VERBOSE(timedOut = RF.Wait(msr));
        VERBOSE_CHECK_EQUAL(msr, false, timedOut);

        if (not timedOut.AnyEqual(true))
        {
             VERBOSE(RF.ReadTimeDomain(msr, RF_DATA_RAW, samples, UTL_VOID));
             VERBOSE(RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_RAW, spectrum, UTL_VOID));

             for (int sampleNo = 0; sampleNo < min(100, (int) samples.GetSize()); sampleNo++)
             {
                 captureData += complex<double>(sampleNo, (double) samples[SITE_1][sampleNo]);
             }

            for (int binNo = 0; binNo < spectrum.GetSize(); binNo++)
            {
                spectrumData += complex<double>(binNo, (double) spectrum[SITE_1][binNo]);
            }

            if (not isSim())
            {
                string workspace = "SyncRefAwgTriggerTest";
                figure(workspace, "Raw Capture, AWG is not Triggered").title(tostr("")).axes("Sample", "", "Level", "V").plot(tostr("p1"), captureData);
                figure(workspace, "Spectrum, AWG is not Triggered").title(tostr("")).axes("Bin", "", "Level", "dB").plot(tostr("p1"), spectrumData);
            }
            if (not isSim())
            {
                VERBOSE_CHECK((FloatM) spectrum[IchannelFrequency / 10.0] < -70);
                VERBOSE_CHECK((FloatM) spectrum[QchannelFrequency / 10.0] < -70);
            }
        }
    }

    ///////////////////////////////////////////////////////////////////////////
    //trigger K/S AWG
    VERBOSE(SYS.GenerateTrigger(trigOut));

    ///////////////////////////////////////////////////////////////////////////
    //  K/S AWG is triggered, waveform is generated, DSP captures waveform.
    //  Spectrum of waveform should show now 2 frequencies  in bins IchannelFrequency/10 and QchannelFrequency/10
    {
         FloatM1D samples;
         FloatM1D spectrum;
         BoolM timedOut;
         xyData captureData, spectrumData;

         VERBOSE(RF.StartMeasure(msr));
         VERBOSE(timedOut = RF.Wait(msr));
         VERBOSE_CHECK_EQUAL(msr, false, timedOut);

        VERBOSE(RF.StartMeasure(msr));
        VERBOSE(timedOut = RF.Wait(msr));
        VERBOSE_CHECK_EQUAL(msr, false, timedOut);

        if (not timedOut.AnyEqual(true))
        {
             VERBOSE(RF.ReadTimeDomain(msr, RF_DATA_RAW, samples, UTL_VOID));
             VERBOSE(RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_RAW, spectrum, UTL_VOID));

             for (int sampleNo = 0; sampleNo < min(100, (int) samples.GetSize()); sampleNo++)
             {
                 captureData += complex<double>(sampleNo, (double) samples[SITE_1][sampleNo]);
             }

            for (int binNo = 0; binNo < spectrum.GetSize()/2; binNo++)
            {
                spectrumData += complex<double>(binNo, (double) spectrum[SITE_1][binNo]);
            }

            if (not isSim())
            {
                string workspace = "SyncRefAwgTriggerTest";
                figure(workspace, "Raw Capture, AWG is Triggered").title(tostr("")).axes("Sample", "", "Level", "V").plot(tostr("p1"), captureData);
                figure(workspace, "Spectrum, AWG is Triggered").title(tostr("")).axes("Bin", "", "Level", "dB").plot(tostr("p1"), spectrumData);
            }
            if (not isSim())
            {
                VERBOSE_CHECK_CLOSE(genLevel - 6.6 + 20 * log10(IchannelGain / 0.5), (FloatM) spectrum[IchannelFrequency / 10.0], 3);
                VERBOSE_CHECK_CLOSE(genLevel - 6.6 + 20 * log10(QchannelGain / 0.5), (FloatM) spectrum[QchannelFrequency / 10.0], 3);
            }
        }
    }

    VERBOSE(RF.StopAWG(src, RF_MODULATION_I_Q));
    VERBOSE(RF.DisconnectTrigger(src, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1));
    VERBOSE(SYS.DisconnectSyncRef (trigOut));

    VERBOSE(RF.DeleteWaveform(IQwave));
    VERBOSE(RF.DeleteSetup(srcSetup));
    VERBOSE(RF.DeleteSetup(msrSetup));
}


///////////////////////////////////////////////////////////////////////////////
// Marker on I channel
TEST(IMarkerTest)
{
    PrintTestName();

    PinM src = "p1";
    PinM msr = "p1";
    PinM trigOut = "TrigOut1";


    // The waveform names intentionally start from digit and special character.
    // Since the KS awg software does not support special characters in the waveform name,
    // as well as names that start with digit, our driver modifies the name by adding "W"
    // at the beginning and re-encoding non alpha-numerical symbols with theirs ASCII decimal representation.
    // That can be seen in the tcp dump, which can be enable by setting environment variable:
    // setenv  TCP_SOCKET_VERBOSE 1
    StringS IQwave = "999IQ?";

    StringS srcSetup = "srcSetup";
    StringS msrSetup = "msrSetup";

    FloatM rF = floatVar("RadioFrequency", 1.0e9);
    FloatS iF = floatVar("IntermediateFrequency", 288e6);
    double IchannelFrequency = floatVar("IchannelFrequency", 100e3);
    double QchannelFrequency = floatVar("QchannelFrequency", 200e3);
    double IchannelGain = floatVar("IchannelGain", 1);
    double QchannelGain = floatVar("QchannelGain", 1);
    FloatM genLevel = floatVar("GeneratorLevel", 0);

    VERBOSE(RF.Initialize(RF_INITIALIZE_PARTIAL));
    VERBOSE(RF.DefineSetup(srcSetup, src, RF_SOURCE_MOD, (RF_RESOURCE_MODE ) (RF_DEFAULT_MODE | RF_EXTERNAL | RF_GEN_SHARED)));
    VERBOSE(RF.DefineSetup(msrSetup, msr, RF_MEASURE));
    VERBOSE(RF.ResolveSetup(srcSetup));
    VERBOSE(RF.ResolveSetup(msrSetup));
    VERBOSE(RF.SelectSetup(srcSetup));
    VERBOSE(RF.SelectSetup(msrSetup));

    UnitTestSetupObjects setupObjects("SyncTable1");
    VERBOSE_CHECK(setupObjects.Valid());

    int waveformSamples = 100;
    double IchannelRate = waveformSamples * IchannelFrequency;
    double QchannelRate = waveformSamples * QchannelFrequency;

    FloatM1D IchannlelWaveform = mkSine(0, 1, 0.0, waveformSamples);
    FloatM1D QchannlelWaveform = mkSine(0, 1, M_PI / 2, waveformSamples);

    VERBOSE(RF.DefineWaveform(IQwave, src, IchannelRate, 10e9, RF_MODULATION_I_Q));
    VERBOSE(RF.LoadWaveform(IQwave, IchannlelWaveform, QchannlelWaveform, false, RF_TONE_1));
    VERBOSE(RF.SetWaveformSampleRate(IQwave, IchannelRate, RF_MODULATION_I, RF_TONE_1));
    VERBOSE(RF.SetWaveformSampleRate(IQwave, QchannelRate, RF_MODULATION_Q, RF_TONE_1));
    VERBOSE(RF.EnableModulation(src));
    VERBOSE(RF.SetSource(src, genLevel, rF));
    VERBOSE(RF.ConnectAWG(src, RF_MODULATION_I_Q, RF_TONE_1));
    VERBOSE(RF.SetDigitizer(PinML(msr), 2.048e9, 1024, 200000, DSP_FILTER_BYPASS, 300e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, iF, RF_LO_FREQUENCY, iF, false, false));
    VERBOSE(RF.SetMeasureUser(msr, RF_INCIDENT, -10, rF, iF, RF_FILTER_LOW_PASS, 1.0e9, 400e6));

    ///////////////////////////////////////////////////////////////////////////
    //

    UnsignedM2D markerData = makeM2D<UnsignedM2D, unsigned int>(PinML(src).GetNumPins(), { 0 });

    ///////////////////////////////////////////////////////////////////////////
    // No markers should be loaded in this subtest, thus following line is commented.
    // VERBOSE(RF.LoadAWGMarkers(IQwave, PinML(src), DSP_MARKER_1, markerData, RF_MODULATION_I, RF_TONE_1));

    VERBOSE(RF.SelectWaveform(IQwave, src, RF_MODULATION_I_Q));
    VERBOSE(RF.DisableAWGMarker (PinML(src), DSP_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1));
    VERBOSE(RF.ConnectTrigger(src, DSP_TRIGGER_MARKER_1, "SyncRef2", RF_MODULATION_I, RF_TONE_1));
    VERBOSE(RF.EnableAWGMarker (PinML(src), DSP_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1));
    VERBOSE(RF.ConnectTrigger(msr, DSP_TRIGGER_START, "SyncRef2"));
    VERBOSE(RF.Prepare());

    VERBOSE(RF.StartAWG(src, RF_MODULATION_I_Q));
    VERBOSE(RF.SetAWGGain(src, IchannelGain, DSP_ANALOG_GAIN, RF_MODULATION_I, RF_TONE_1));
    VERBOSE(RF.SetAWGGain(src, QchannelGain, DSP_ANALOG_GAIN, RF_MODULATION_Q, RF_TONE_1));

    BREAKPOINT("Before Start Measure", 1);

    ///////////////////////////////////////////////////////////////////////////
    //  K/S AWG markers are not loaded, thus DSP cannot be triggered and capture should time out
    {
        BoolM timedOut;
        VERBOSE(RF.StartMeasure(msr));
        VERBOSE(timedOut = RF.Wait(msr));
        VERBOSE_CHECK_EQUAL(msr, true, timedOut);
    }


    ///////////////////////////////////////////////////////////////////////////
    // Now we stop AWG, load, connect markers, and restart AWG
    VERBOSE(RF.StopAWG(src, RF_MODULATION_I_Q));
    VERBOSE(RF.DisconnectTrigger(msr, DSP_TRIGGER_START));
    VERBOSE(RF.LoadAWGMarkers(IQwave, PinML(src), DSP_MARKER_1, markerData, RF_MODULATION_I, RF_TONE_1));
    VERBOSE(RF.SelectWaveform(IQwave, src, RF_MODULATION_I_Q));
    VERBOSE(RF.DisableAWGMarker (PinML(src), DSP_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1));
    VERBOSE(RF.ConnectTrigger(src, DSP_TRIGGER_MARKER_1, "SyncRef2", RF_MODULATION_I, RF_TONE_1));
    VERBOSE(RF.EnableAWGMarker (PinML(src), DSP_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1));
    VERBOSE(RF.ConnectTrigger(msr, DSP_TRIGGER_START, "SyncRef2"));
    VERBOSE(RF.Prepare());

    VERBOSE(RF.StartAWG(src, RF_MODULATION_I_Q));
    VERBOSE(RF.SetAWGGain(src, IchannelGain, DSP_ANALOG_GAIN, RF_MODULATION_I, RF_TONE_1));
    VERBOSE(RF.SetAWGGain(src, QchannelGain, DSP_ANALOG_GAIN, RF_MODULATION_Q, RF_TONE_1));


    BREAKPOINT("Before Start Measure", 1);
    ///////////////////////////////////////////////////////////////////////////
    //  Spectrum of waveform should show now 2 frequencies  in bins IchannelFrequency/10 and QchannelFrequency/10
    {
         FloatM1D samples;
         FloatM1D spectrum;
         BoolM timedOut;
         xyData captureData, spectrumData;

        VERBOSE(RF.StartMeasure(msr));
        VERBOSE(timedOut = RF.Wait(msr));
        VERBOSE_CHECK_EQUAL(msr, false, timedOut);

        if (not timedOut.AnyEqual(true))
        {
             VERBOSE(RF.ReadTimeDomain(msr, RF_DATA_RAW, samples, UTL_VOID));
             VERBOSE(RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_RAW, spectrum, UTL_VOID));

             for (int sampleNo = 0; sampleNo < min(100, (int) samples.GetSize()); sampleNo++)
             {
                 captureData += complex<double>(sampleNo, (double) samples[SITE_1][sampleNo]);
             }

            for (int binNo = 0; binNo < spectrum.GetSize()/2; binNo++)
            {
                spectrumData += complex<double>(binNo, (double) spectrum[SITE_1][binNo]);
            }

            if (not isSim())
            {
                string workspace = "SyncRef I Channel Marker";
                figure(workspace, "Raw Capture").title(tostr("")).axes("Sample", "", "Level", "V").plot(tostr("p1"), captureData);
                figure(workspace, "Spectrum").title(tostr("")).axes("Bin", "", "Level", "dB").plot(tostr("p1"), spectrumData);
            }
            if (not isSim())
            {
                VERBOSE_CHECK_CLOSE(genLevel - 6.6 + 20 * log10(IchannelGain / 0.5), (FloatM) spectrum[IchannelFrequency / 10.0], 3);
                VERBOSE_CHECK_CLOSE(genLevel - 6.6 + 20 * log10(QchannelGain / 0.5), (FloatM) spectrum[QchannelFrequency / 10.0], 3);
            }
        }
    }

    VERBOSE(RF.StopAWG(src, RF_MODULATION_I_Q));
    VERBOSE(RF.DisconnectTrigger(src, DSP_TRIGGER_MARKER_1, RF_MODULATION_I, RF_TONE_1));
    VERBOSE(RF.DisconnectTrigger(msr, DSP_TRIGGER_START));

    VERBOSE(RF.DeleteWaveform(IQwave));
    VERBOSE(RF.DeleteSetup(srcSetup));
    VERBOSE(RF.DeleteSetup(msrSetup));
}


///////////////////////////////////////////////////////////////////////////////
// Marker on Q channel
TEST(QMarkerTest)
{
    PrintTestName();

    PinM src = "p1";
    PinM msr = "p1";
    PinM trigOut = "TrigOut1";

    UnitTestSetupObjects setupObjects("SyncTable1");
    VERBOSE_CHECK(setupObjects.Valid());

    // The waveform names intentionally start from digit and special character.
    // Since the KS awg software does not support special characters in the waveform name,
    // as well as names that start with digit, our driver modifies the name by adding "W"
    // at the beginning and re-encoding non alpha-numerical symbols with theirs ASCII decimal representation.
    // That can be seen in the tcp dump, which can be enable by setting environment variable:
    // setenv  TCP_SOCKET_VERBOSE 1
    StringS IQwave = "999IQ?";

    StringS srcSetup = "srcSetup";
    StringS msrSetup = "msrSetup";

    FloatM rF = floatVar("RadioFrequency", 1.0e9);
    FloatS iF = floatVar("IntermediateFrequency", 288e6);
    double IchannelFrequency = floatVar("IchannelFrequency", 100e3);
    double QchannelFrequency = floatVar("QchannelFrequency", 200e3);
    double IchannelGain = floatVar("IchannelGain", 1);
    double QchannelGain = floatVar("QchannelGain", 1);
    FloatM genLevel = floatVar("GeneratorLevel", 0);

    VERBOSE(RF.Initialize(RF_INITIALIZE_PARTIAL));
    VERBOSE(RF.DefineSetup(srcSetup, src, RF_SOURCE_MOD, (RF_RESOURCE_MODE ) (RF_DEFAULT_MODE | RF_EXTERNAL | RF_GEN_SHARED)));
    VERBOSE(RF.DefineSetup(msrSetup, msr, RF_MEASURE));
    VERBOSE(RF.ResolveSetup(srcSetup));
    VERBOSE(RF.ResolveSetup(msrSetup));
    VERBOSE(RF.SelectSetup(srcSetup));
    VERBOSE(RF.SelectSetup(msrSetup));

    int waveformSamples = 100;
    double IchannelRate = waveformSamples * IchannelFrequency;
    double QchannelRate = waveformSamples * QchannelFrequency;

    FloatM1D IchannlelWaveform = mkSine(0, 1, 0.0, waveformSamples);
    FloatM1D QchannlelWaveform = mkSine(0, 1, M_PI / 2, waveformSamples);

    VERBOSE(RF.DefineWaveform(IQwave, src, IchannelRate, 10e9, RF_MODULATION_I_Q));
    VERBOSE(RF.LoadWaveform(IQwave, IchannlelWaveform, QchannlelWaveform, false, RF_TONE_1));
    VERBOSE(RF.SetWaveformSampleRate(IQwave, IchannelRate, RF_MODULATION_I, RF_TONE_1));
    VERBOSE(RF.SetWaveformSampleRate(IQwave, QchannelRate, RF_MODULATION_Q, RF_TONE_1));
    VERBOSE(RF.EnableModulation(src));
    VERBOSE(RF.SetSource(src, genLevel, rF));
    VERBOSE(RF.ConnectAWG(src, RF_MODULATION_I_Q, RF_TONE_1));
    VERBOSE(RF.SetDigitizer(PinML(msr), 2.048e9, 1024, 200000, DSP_FILTER_BYPASS, 300e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, iF, RF_LO_FREQUENCY, iF, false, false));
    VERBOSE(RF.SetMeasureUser(msr, RF_INCIDENT, -10, rF, iF, RF_FILTER_LOW_PASS, 1.0e9, 400e6));

    ///////////////////////////////////////////////////////////////////////////
    //

    UnsignedM2D markerData = makeM2D<UnsignedM2D, unsigned int>(PinML(src).GetNumPins(), { 0 });

    ///////////////////////////////////////////////////////////////////////////
    // Again as in previous test no markers should loaded in this subtest, thus following line is commented.
    // VERBOSE(RF.LoadAWGMarkers(IQwave, PinML(src), DSP_MARKER_1, markerData, RF_MODULATION_Q, RF_TONE_1));

    VERBOSE(RF.SelectWaveform(IQwave, src, RF_MODULATION_I_Q));
    VERBOSE(RF.DisableAWGMarker (PinML(src), DSP_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1));
    VERBOSE(RF.ConnectTrigger(src, DSP_TRIGGER_MARKER_1, "SyncRef2", RF_MODULATION_Q, RF_TONE_1));
    VERBOSE(RF.EnableAWGMarker (PinML(src), DSP_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1));
    VERBOSE(RF.ConnectTrigger(msr, DSP_TRIGGER_START, "SyncRef2"));
    VERBOSE(RF.Prepare());

    VERBOSE(RF.StartAWG(src, RF_MODULATION_I_Q));
    VERBOSE(RF.SetAWGGain(src, IchannelGain, DSP_ANALOG_GAIN, RF_MODULATION_I, RF_TONE_1));
    VERBOSE(RF.SetAWGGain(src, QchannelGain, DSP_ANALOG_GAIN, RF_MODULATION_Q, RF_TONE_1));

    BREAKPOINT("Before Start Measure", 1);

    ///////////////////////////////////////////////////////////////////////////
    //  K/S AWG markers are not loaded, thus DSP cannot be triggered and capture should time out
    {
        BoolM timedOut;
        VERBOSE(RF.StartMeasure(msr));
        VERBOSE(timedOut = RF.Wait(msr));
        VERBOSE_CHECK_EQUAL(msr, true, timedOut);
    }


    ///////////////////////////////////////////////////////////////////////////
    // Now we stop AWG, load, connect markers, and restart AWG
    VERBOSE(RF.StopAWG(src, RF_MODULATION_I_Q));
    VERBOSE(RF.DisconnectTrigger(msr, DSP_TRIGGER_START));
    VERBOSE(RF.LoadAWGMarkers(IQwave, PinML(src), DSP_MARKER_1, markerData, RF_MODULATION_Q, RF_TONE_1));
    VERBOSE(RF.SelectWaveform(IQwave, src, RF_MODULATION_I_Q));
    VERBOSE(RF.DisableAWGMarker (PinML(src), DSP_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1));
    VERBOSE(RF.ConnectTrigger(src, DSP_TRIGGER_MARKER_1, "SyncRef2", RF_MODULATION_Q, RF_TONE_1));
    VERBOSE(RF.EnableAWGMarker (PinML(src), DSP_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1));
    VERBOSE(RF.ConnectTrigger(msr, DSP_TRIGGER_START, "SyncRef2"));
    VERBOSE(RF.Prepare());

    VERBOSE(RF.StartAWG(src, RF_MODULATION_I_Q));
    VERBOSE(RF.SetAWGGain(src, IchannelGain, DSP_ANALOG_GAIN, RF_MODULATION_I, RF_TONE_1));
    VERBOSE(RF.SetAWGGain(src, QchannelGain, DSP_ANALOG_GAIN, RF_MODULATION_Q, RF_TONE_1));


    BREAKPOINT("Before Start Measure", 1);
    ///////////////////////////////////////////////////////////////////////////
    //  Spectrum of waveform should show now 2 frequencies  in bins IchannelFrequency/10 and QchannelFrequency/10
    {
         FloatM1D samples;
         FloatM1D spectrum;
         BoolM timedOut;
         xyData captureData, spectrumData;

         VERBOSE(RF.StartMeasure(msr));
         VERBOSE(timedOut = RF.Wait(msr));
         VERBOSE_CHECK_EQUAL(msr, false, timedOut);

        if (not timedOut.AnyEqual(true))
        {
             VERBOSE(RF.ReadTimeDomain(msr, RF_DATA_RAW, samples, UTL_VOID));
             VERBOSE(RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_RAW, spectrum, UTL_VOID));

             for (int sampleNo = 0; sampleNo < min(100, (int) samples.GetSize()); sampleNo++)
             {
                 captureData += complex<double>(sampleNo, (double) samples[SITE_1][sampleNo]);
             }

            for (int binNo = 0; binNo < spectrum.GetSize()/2; binNo++)
            {
                spectrumData += complex<double>(binNo, (double) spectrum[SITE_1][binNo]);
            }

            if (not isSim())
            {
                string workspace = "SyncRef Q Channel Marker";
                figure(workspace, "Raw Capture").title(tostr("")).axes("Sample", "", "Level", "V").plot(tostr("p1"), captureData);
                figure(workspace, "Spectrum").title(tostr("")).axes("Bin", "", "Level", "dB").plot(tostr("p1"), spectrumData);
            }
            if (not isSim())
            {
                VERBOSE_CHECK_CLOSE(genLevel - 6.6 + 20 * log10(IchannelGain / 0.5), (FloatM) spectrum[IchannelFrequency / 10.0], 3);
                VERBOSE_CHECK_CLOSE(genLevel - 6.6 + 20 * log10(QchannelGain / 0.5), (FloatM) spectrum[QchannelFrequency / 10.0], 3);
            }
        }
    }

    VERBOSE(RF.StopAWG(src, RF_MODULATION_I_Q));
    VERBOSE(RF.DisconnectTrigger(src, DSP_TRIGGER_MARKER_1, RF_MODULATION_Q, RF_TONE_1));
    VERBOSE(RF.DisconnectTrigger(msr, DSP_TRIGGER_START));

    VERBOSE(RF.DeleteWaveform(IQwave));
    VERBOSE(RF.DeleteSetup(srcSetup));
    VERBOSE(RF.DeleteSetup(msrSetup));
}


///////////////////////////////////////////////////////////////////////////////
// This test is combination of 2 above.
// Flow can be controlled using op variables with description "MixedTest"

TEST(MixedTest)
{
    PrintTestName();

    PinM src = "p1";
    PinM msr = "p1";
    PinM trigOut = "TrigOut1";

    UnitTestSetupObjects setupObjects("SyncTable1");
    VERBOSE_CHECK(setupObjects.Valid());

    // The waveform names intentionally start from digit and special character.
    // Since the KS awg software does not support special characters in the waveform name,
    // as well as names that start with digit, our driver modifies the name by adding "W"
    // at the beginning and re-encoding non alpha-numerical symbols with theirs ASCII decimal representation.
    // That can be seen in the tcp dump, which can be enable by setting environment variable:
    // setenv  TCP_SOCKET_VERBOSE 1
    StringS IQwave = "999IQ?";

    StringS srcSetup = "srcSetup";
    StringS msrSetup = "msrSetup";

    FloatM rF = floatVar("RadioFrequency", 1.0e9);
    FloatS iF = floatVar("IntermediateFrequency", 288e6);
    double IchannelFrequency = floatVar("IchannelFrequency", 100e3);
    double QchannelFrequency = floatVar("QchannelFrequency", 200e3);
    double IchannelGain = floatVar("IchannelGain", 1);
    double QchannelGain = floatVar("QchannelGain", 1);
    FloatM genLevel = floatVar("GeneratorLevel", 0);

    VERBOSE(RF.Initialize(RF_INITIALIZE_PARTIAL));
    if (boolVar("UseExternalAWG", false))
    {
        VERBOSE(RF.DefineSetup(srcSetup, src, RF_SOURCE_MOD, (RF_RESOURCE_MODE ) (RF_DEFAULT_MODE | RF_EXTERNAL | RF_GEN_SHARED)));
    }
    else
    {
        VERBOSE(RF.DefineSetup(srcSetup, src, RF_SOURCE_MOD, (RF_RESOURCE_MODE ) (RF_DEFAULT_MODE | RF_GEN_SHARED)));
    }
    VERBOSE(RF.DefineSetup(msrSetup, msr, RF_MEASURE));
    VERBOSE(RF.ResolveSetup(srcSetup));
    VERBOSE(RF.ResolveSetup(msrSetup));
    VERBOSE(RF.SelectSetup(srcSetup));
    VERBOSE(RF.SelectSetup(msrSetup));

    int waveformSamples = 100;
    double IchannelRate = waveformSamples * IchannelFrequency;
    double QchannelRate = waveformSamples * QchannelFrequency;

    FloatM1D IchannlelWaveform = mkSine(0, 1, 0.0, waveformSamples);
    FloatM1D QchannlelWaveform = mkSine(0, 1, M_PI / 2, waveformSamples);


    VERBOSE(RF.DefineWaveform(IQwave, src, IchannelRate, 10e9, RF_MODULATION_I_Q));
    VERBOSE(RF.LoadWaveform(IQwave, IchannlelWaveform, QchannlelWaveform, false, RF_TONE_1));
    VERBOSE(RF.SetWaveformSampleRate(IQwave, IchannelRate, RF_MODULATION_I, RF_TONE_1));
    VERBOSE(RF.SetWaveformSampleRate(IQwave, QchannelRate, RF_MODULATION_Q, RF_TONE_1));
    VERBOSE(RF.SelectWaveform(IQwave, src, RF_MODULATION_I_Q));
    VERBOSE(RF.EnableModulation(src));
    VERBOSE(RF.SetSource(src, genLevel, rF));
    VERBOSE(RF.ConnectAWG(src, RF_MODULATION_I_Q, RF_TONE_1));
    VERBOSE(RF.SetDigitizer(PinML(msr), 2.048e9, 1024, 200000, DSP_FILTER_BYPASS, 300e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, iF, RF_LO_FREQUENCY, iF, false, false));
    VERBOSE(RF.SetMeasureUser(msr, RF_INCIDENT, -10, rF, iF, RF_FILTER_LOW_PASS, 1.0e9, 400e6));

    ///////////////////////////////////////////////////////////////////////////
    //
    UnsignedM2D markerData = makeM2D<UnsignedM2D, unsigned int>(PinML(src).GetNumPins(), { 10 });

    if (boolVar("LoadMarkers", true))
        VERBOSE(RF.LoadAWGMarkers(IQwave, PinML(src), DSP_MARKER_1, markerData, RF_MODULATION_I, RF_TONE_1));


     VERBOSE(RF.SelectWaveform(IQwave, src, RF_MODULATION_I_Q));

     if (boolVar("UseTigger", true))
         VERBOSE(RF.ConnectTrigger(src, DSP_TRIGGER_START, "SyncRef1", RF_MODULATION_I_Q, RF_TONE_1));

     if (boolVar("UseMarkers", true))
     {
         VERBOSE(RF.DisableAWGMarker (PinML(src), DSP_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1));
         VERBOSE(RF.ConnectTrigger(src, DSP_TRIGGER_MARKER_1, "SyncRef2", RF_MODULATION_I, RF_TONE_1));
         VERBOSE(RF.EnableAWGMarker (PinML(src), DSP_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1));
         VERBOSE(RF.ConnectTrigger(msr, DSP_TRIGGER_START, "SyncRef2"));
     }

     VERBOSE(RF.Prepare());

     if (boolVar("UseTigger", true)) VERBOSE(SYS.ConnectSyncRef (trigOut, "SyncRef1"));

     VERBOSE(RF.StartAWG(src, RF_MODULATION_I_Q));
     VERBOSE(RF.SetAWGGain(src, IchannelGain, DSP_ANALOG_GAIN, RF_MODULATION_I, RF_TONE_1));
     VERBOSE(RF.SetAWGGain(src, QchannelGain, DSP_ANALOG_GAIN, RF_MODULATION_Q, RF_TONE_1));

     xyData iWaveData, qWaveData;
     for (int sampleNo = 0; sampleNo < waveformSamples; sampleNo++)
     {
         iWaveData += complex<double>(sampleNo, (double) IchannlelWaveform[SITE_1][sampleNo]);
         qWaveData += complex<double>(sampleNo, (double) QchannlelWaveform[SITE_1][sampleNo]);
     }

     string workspace = "SynRefCombinationTest";
     figure(workspace, "Waveforms").title(tostr("")).axes("Sample", "", "Level", "dB").plot(tostr("I Wave"), iWaveData);
     figure(workspace, "Waveforms").title(tostr("")).axes("Sample", "", "Level", "dB").plot(tostr("Q Wave"), qWaveData);

     ///////////////////////////////////////////////////////////////////
     //
     FloatM1D samples;
     FloatM1D spectrum;
     BoolM timedOut;
     xyData captureData, spectrumData;

     if (boolVar("GenerateTrigger", true))    VERBOSE(SYS.GenerateTrigger(trigOut));

     VERBOSE(RF.StartMeasure(msr));
     VERBOSE(timedOut = RF.Wait(msr));
     VERBOSE_CHECK_EQUAL(msr, false, timedOut);

     if (not timedOut.AnyEqual(true))
     {

         VERBOSE(RF.ReadTimeDomain(msr, RF_DATA_RAW, samples, UTL_VOID));
         VERBOSE(RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_RAW, spectrum, UTL_VOID));

         for (int sampleNo = 0; sampleNo < min(100, (int) samples.GetSize()); sampleNo++)
         {
             captureData += complex<double>(sampleNo, (double) samples[SITE_1][sampleNo]);
         }

         for (int binNo = 0; binNo < spectrum.GetSize(); binNo++)
         {
             spectrumData += complex<double>(binNo, (double) spectrum[SITE_1][binNo]);
         }

         if (not isSim())
         {
             string workspace = "SynRefCombinationTest";
             figure(workspace, "Raw Capture").title(tostr("")).axes("Sample", "", "Level", "V").plot(tostr("p1"), captureData);
             figure(workspace, "Spectrum").title(tostr("")).axes("Bin", "", "Level", "dB").plot(tostr("p1"), spectrumData);
         }

         if (not isSim())
         {
             if (boolVar("UseExternalAWG", false))
             {
                 VERBOSE_CHECK_CLOSE(genLevel - 6.6 + 20 * log10(IchannelGain / 0.5), (FloatM) spectrum[IchannelFrequency / 10.0], 3);
                 VERBOSE_CHECK_CLOSE(genLevel - 6.6 + 20 * log10(QchannelGain / 0.5), (FloatM) spectrum[QchannelFrequency / 10.0], 3);
             }
             else
             {
                 VERBOSE_CHECK_CLOSE(genLevel - 3.6 + 20 * log10(IchannelGain / 0.5), (FloatM) spectrum[IchannelFrequency / 10.0], 3);
             }
         }
     }


    VERBOSE(RF.StopAWG(src, RF_MODULATION_I_Q));
    VERBOSE(RF.DisconnectTrigger(src, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1));
    VERBOSE(RF.DisconnectTrigger(src, DSP_TRIGGER_MARKER_1, RF_MODULATION_I, RF_TONE_1));

    VERBOSE(RF.DisconnectTrigger(msr, DSP_TRIGGER_START));
    VERBOSE(SYS.DisconnectSyncRef (trigOut));


    VERBOSE(RF.DeleteWaveform(IQwave));
    VERBOSE(RF.DeleteSetup(srcSetup));
    VERBOSE(RF.DeleteSetup(msrSetup));
}

///////////////////////////////////////////////////////////////////////////////
//
TEST(FrequencySweepPerformanceTest)
{
    PrintTestName();

    PinM src = "p1";
    PinM msr = "p1";

    BoolM timedOut;
    PinM trigOut = "TrigOut1";

    StringS IQwave = "IQwave";
    StringS srcSetup = "srcSetup";
    StringS msrSetup = "msrSetup";

    FloatS iF = floatVar("IntermediateFrequency", 288e6);
    FloatM genLevel = floatVar("GeneratorLevel", -30);
    int numLoops = intVar("NumLoops",10);
    int waveformSamples = 100;
    double waveRate = 10e3;
    int captureSize  = intVar("CaptureSize", 200000);

    FloatM1D IchannlelWaveform = mkSine(0, 1, 0.0, waveformSamples);
    FloatM1D QchannlelWaveform = mkSine(0, 1, M_PI / 2, waveformSamples);

    VERBOSE(RF.Initialize(RF_INITIALIZE_PARTIAL));

    UnitTestSetupObjects setupObjects("SyncTable1");
    VERBOSE_CHECK(setupObjects.Valid());

    if (boolVar("UseExternalAWG", false)) VERBOSE(RF.DefineSetup(srcSetup, src, RF_SOURCE_MOD, (RF_RESOURCE_MODE ) (RF_DEFAULT_MODE | RF_EXTERNAL | RF_GEN_SHARED)));
    else  VERBOSE(RF.DefineSetup(srcSetup, src, RF_SOURCE_MOD, (RF_RESOURCE_MODE ) (RF_DEFAULT_MODE | RF_GEN_SHARED)));

    VERBOSE(RF.DefineSetup(msrSetup, msr, RF_MEASURE));
    VERBOSE(RF.ResolveSetup(srcSetup));
    VERBOSE(RF.ResolveSetup(msrSetup));
    VERBOSE(RF.SelectSetup(srcSetup));
    VERBOSE(RF.SelectSetup(msrSetup));

    VERBOSE(RF.ConnectAWG(src, RF_MODULATION_I_Q, RF_TONE_1));
    VERBOSE(RF.DefineWaveform(IQwave, src, waveRate, 10e9, RF_MODULATION_I_Q));
    VERBOSE(RF.LoadWaveform(IQwave, IchannlelWaveform, QchannlelWaveform, false, RF_TONE_1));
    VERBOSE(RF.SetWaveformSampleRate(IQwave, waveRate, RF_MODULATION_I_Q, RF_TONE_1));
    VERBOSE(RF.EnableModulation(src));

    VERBOSE(RF.SetDigitizer(PinML(msr), 2.048e9, 1024, captureSize, DSP_FILTER_BYPASS, 300e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, iF, RF_LO_FREQUENCY, iF, false, false));

    double totalAwgStartTime;
    totalAwgStartTime = 0;

    if (1)
    //////////////////////////////////////////////////////////////////////////////
    // Loops
    {
        printf("----  Immediate  --------------------------------------------------------------------\n");

        long int tag1,tag2,tag3,tag4;
        tag1 = static_cast<long int>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now().time_since_epoch()).count());
        double frequencyStep =1e9/numLoops;

        for (int loopNo = 0; loopNo < numLoops; loopNo++)
        {
            double frequency = 1e9 + frequencyStep * loopNo;

            VERBOSE(RF.SetSource(src, -30,  frequency));
            VERBOSE(RF.SelectWaveform(IQwave, src, RF_MODULATION_I_Q));
            VERBOSE(RF.SetMeasureUser(msr, RF_INCIDENT, -10, frequency, iF, RF_FILTER_LOW_PASS, 1.0e9, 400e6));
            VERBOSE(RF.Prepare());

            ///////////////////////////////////////////////////////////////////////////
            // Start AWG
            tag2 = static_cast<long int>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now().time_since_epoch()).count());
            VERBOSE(RF.StartAWG(src, RF_MODULATION_I_Q));
            tag3 = static_cast<long int>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now().time_since_epoch()).count());
            totalAwgStartTime += tag3-tag2;
            printf("RF.StartAWG time = %f\n", (tag3-tag2)/1e6);

            VERBOSE(RF.StartMeasure(msr));
            VERBOSE(timedOut = RF.Wait(msr));
            VERBOSE_CHECK_EQUAL(msr, false, timedOut);
            VERBOSE(RF.StopAWG(src, RF_MODULATION_I_Q));

            ///////////////////////////////////////////////////////////////////////////
            // Read capture
            if (not timedOut.AnyEqual(true))
            {
                FloatM1D spectrum;
                VERBOSE(RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_RAW, spectrum, UTL_VOID));
            }
        }
        tag4 = static_cast<long int>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now().time_since_epoch()).count());
        printf("Test time (immediate) %f s, Average loop time = %f ms, AverageAwgStartTime = %f ms\n", (tag4-tag1)/1e9, (tag4-tag1)/numLoops/1e6, totalAwgStartTime/numLoops/1e6);
    }

    totalAwgStartTime = 0;
    if (1)
    //////////////////////////////////////////////////////////////////////////////
    // Loops
    {
        printf("----  Trigger  ----------------------------------------------------------------------\n");
        long int tag1,tag2,tag3,tag4;
        tag1 = static_cast<long int>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now().time_since_epoch()).count());

        VERBOSE(RF.SetSource(src, -30, 1e9));
        VERBOSE(RF.SelectWaveform(IQwave, src, RF_MODULATION_I_Q));
        VERBOSE(RF.SetMeasureUser(msr, RF_INCIDENT, -10, 1e9, iF, RF_FILTER_LOW_PASS, 1.0e9, 400e6));
        VERBOSE(RF.ConnectTrigger(src, DSP_TRIGGER_START, "SyncRef1", RF_MODULATION_I_Q, RF_TONE_1));
        VERBOSE(RF.Prepare());
        VERBOSE(SYS.ConnectSyncRef (trigOut, "SyncRef1"));

        double frequencyStep =1e9/numLoops;
        for (int loopNo = 1; loopNo <= numLoops; loopNo++)
        {
            double frequency = 1e9 + frequencyStep * loopNo;

            ///////////////////////////////////////////////////////////////////////////
            // Start AWG
            tag2 = static_cast<long int>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now().time_since_epoch()).count());
            VERBOSE(RF.StartAWG(src, RF_MODULATION_I_Q));
            tag3 = static_cast<long int>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now().time_since_epoch()).count());
            totalAwgStartTime += tag3-tag2;
            printf("RF.StartAWG time = %f\n", (tag3-tag2)/1e6);

            VERBOSE(SYS.GenerateTrigger(trigOut));
            VERBOSE(RF.StartMeasure(msr));

            VERBOSE(timedOut = RF.Wait(msr));
            VERBOSE_CHECK_EQUAL(msr, false, timedOut);
            VERBOSE(RF.StopAWG(src, RF_MODULATION_I_Q));

            ///////////////////////////////////////////////////////////////////////////
            // Read capture
            if (not timedOut.AnyEqual(true))
            {
                FloatM1D spectrum;
                VERBOSE(RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_RAW, spectrum, UTL_VOID));
            }

            VERBOSE(RF.SetSource(src, -30,  frequency));
            VERBOSE(RF.SelectWaveform(IQwave, src, RF_MODULATION_I_Q));
            VERBOSE(RF.SetMeasureUser(msr, RF_INCIDENT, -10, frequency, iF, RF_FILTER_LOW_PASS, 1.0e9, 400e6));
            VERBOSE(RF.Prepare());
        }

        VERBOSE(RF.DisconnectTrigger(src, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1));
        VERBOSE(SYS.DisconnectSyncRef (trigOut));
        tag4 = static_cast<long int>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now().time_since_epoch()).count());
        printf("Test time (triggers) = %f s, Average loop time = %f ms, AverageAwgStartTime = %f ms\n", (tag4-tag1)/1e9, (tag4-tag1)/numLoops/1e6, totalAwgStartTime/numLoops/1e6);
    }

    totalAwgStartTime = 0;
    if (1)
    //////////////////////////////////////////////////////////////////////////////
    // Loops
    {
        printf("----  Trigger + Marker --------------------------------------------------------------\n");
        long int tag1,tag2,tag3,tag4;
        tag1 = static_cast<long int>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now().time_since_epoch()).count());

       ///////////////////////////////////////////////////////////////////////////
       //
       UnsignedM2D markerData = makeM2D<UnsignedM2D, unsigned int>(PinML(src).GetNumPins(), { 10 });
       VERBOSE(RF.LoadAWGMarkers(IQwave, PinML(src), DSP_MARKER_1, markerData, RF_MODULATION_I, RF_TONE_1));
       VERBOSE(RF.DisableAWGMarker (PinML(src), DSP_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1));
       VERBOSE(RF.ConnectTrigger(src, DSP_TRIGGER_MARKER_1, "SyncRef2", RF_MODULATION_I, RF_TONE_1));
       VERBOSE(RF.EnableAWGMarker (PinML(src), DSP_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1));
       VERBOSE(RF.ConnectTrigger(msr, DSP_TRIGGER_START, "SyncRef2"));

       VERBOSE(RF.SetSource(src, -30, 1e9));
       VERBOSE(RF.SelectWaveform(IQwave, src, RF_MODULATION_I_Q));
       VERBOSE(RF.SetMeasureUser(msr, RF_INCIDENT, -10, 1e9, iF, RF_FILTER_LOW_PASS, 1.0e9, 400e6));
       VERBOSE(RF.ConnectTrigger(src, DSP_TRIGGER_START, "SyncRef1", RF_MODULATION_I_Q, RF_TONE_1));
       VERBOSE(RF.Prepare());
       VERBOSE(SYS.ConnectSyncRef (trigOut, "SyncRef1"));

       double frequencyStep =1e9/numLoops;
       for (int loopNo = 1; loopNo <= numLoops; loopNo++)
       {
           double frequency = 1e9 + frequencyStep * loopNo;

            VERBOSE(RF.StartMeasure(msr));

            ///////////////////////////////////////////////////////////////////////////
            // Start AWG
            tag2 = static_cast<long int>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now().time_since_epoch()).count());
            VERBOSE(RF.StartAWG(src, RF_MODULATION_I_Q));
            tag3 = static_cast<long int>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now().time_since_epoch()).count());
            totalAwgStartTime += tag3-tag2;
            printf("RF.StartAWG time = %f\n", (tag3-tag2)/1e6);

            VERBOSE(SYS.GenerateTrigger(trigOut));
            VERBOSE(timedOut = RF.Wait(msr));
            VERBOSE_CHECK_EQUAL(msr, false, timedOut);
            VERBOSE(RF.StopAWG(src, RF_MODULATION_I_Q));

            ///////////////////////////////////////////////////////////////////////////
            // Read capture
            if (not timedOut.AnyEqual(true))
            {
                FloatM1D spectrum;
                VERBOSE(RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_RAW, spectrum, UTL_VOID));
            }
            VERBOSE(RF.SetSource(src, -30,  frequency));
            VERBOSE(RF.SelectWaveform(IQwave, src, RF_MODULATION_I_Q));
            VERBOSE(RF.SetMeasureUser(msr, RF_INCIDENT, -10, frequency, iF, RF_FILTER_LOW_PASS, 1.0e9, 400e6));
            VERBOSE(RF.Prepare());
        }

        VERBOSE(RF.DisconnectTrigger(src, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1));
        VERBOSE(RF.DisconnectTrigger(src, DSP_TRIGGER_MARKER_1, RF_MODULATION_I, RF_TONE_1));
        VERBOSE(RF.DisconnectTrigger(msr, DSP_TRIGGER_START));
        VERBOSE(SYS.DisconnectSyncRef (trigOut));

        tag4 = static_cast<long int>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now().time_since_epoch()).count());
        printf("Test time (triggers + markers) = %f s, Average loop time = %f ms, AverageAwgStartTime = %f ms\n", (tag4-tag1)/1e9, (tag4-tag1)/numLoops/1e6, totalAwgStartTime/numLoops/1e6);
    }

    VERBOSE(RF.DeleteWaveform(IQwave));
    VERBOSE(RF.DeleteSetup(srcSetup));
    VERBOSE(RF.DeleteSetup(msrSetup));
}


///////////////////////////////////////////////////////////////////////////////
//
TEST(ServoPerformanceTest)
{
    PrintTestName();

    PinM src = "p1";
    PinM msr = "p1";

    BoolM timedOut;
    PinM trigOut = "TrigOut1";

    StringS IQwave = "IQwave";
    StringS srcSetup = "srcSetup";
    StringS msrSetup = "msrSetup";

    FloatS iF = floatVar("IntermediateFrequency", 288e6);
    FloatM genLevel = floatVar("GeneratorLevel", -30);
    int numLoops = intVar("NumLoops",10);
    int waveformSamples = 10000;
    double waveRate = 100e6;
    int captureSize  = intVar("CaptureSize", 200000);

    FloatM1D IchannlelWaveform = mkSine(0, 1, 0.0, waveformSamples);
    FloatM1D QchannlelWaveform = mkSine(0, 1, M_PI / 2, waveformSamples);

    VERBOSE(RF.Initialize(RF_INITIALIZE_PARTIAL));

    UnitTestSetupObjects setupObjects("SyncTable1");
    VERBOSE_CHECK(setupObjects.Valid());

    if (boolVar("UseExternalAWG", false)) VERBOSE(RF.DefineSetup(srcSetup, src, RF_SOURCE_MOD, (RF_RESOURCE_MODE ) (RF_DEFAULT_MODE | RF_EXTERNAL | RF_GEN_SHARED)));
    else  VERBOSE(RF.DefineSetup(srcSetup, src, RF_SOURCE_MOD, (RF_RESOURCE_MODE ) (RF_DEFAULT_MODE | RF_GEN_SHARED)));

    VERBOSE(RF.DefineSetup(msrSetup, msr, RF_MEASURE));
    VERBOSE(RF.ResolveSetup(srcSetup));
    VERBOSE(RF.ResolveSetup(msrSetup));
    VERBOSE(RF.SelectSetup(srcSetup));
    VERBOSE(RF.SelectSetup(msrSetup));

    VERBOSE(RF.ConnectAWG(src, RF_MODULATION_I_Q, RF_TONE_1));
    VERBOSE(RF.DefineWaveform(IQwave, src, waveRate, 10e9, RF_MODULATION_I_Q));
    VERBOSE(RF.LoadWaveform(IQwave, IchannlelWaveform, QchannlelWaveform, false, RF_TONE_1));
    VERBOSE(RF.SetWaveformSampleRate(IQwave, waveRate, RF_MODULATION_I_Q, RF_TONE_1));
    VERBOSE(RF.EnableModulation(src));

    VERBOSE(RF.SetDigitizer(PinML(msr), 2.048e9, 1024, captureSize, DSP_FILTER_BYPASS, 300e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, iF, RF_LO_FREQUENCY, iF, false, false));
    VERBOSE(RF.SetMeasureUser(msr, RF_INCIDENT, -10, 3e9, iF, RF_FILTER_LOW_PASS, 1.0e9, 400e6));

    double totalAwgStartTime;
    totalAwgStartTime = 0;
    if (1)
    //////////////////////////////////////////////////////////////////////////////
    // Loops
    {
        printf("----  Immediate ---------------------------------------------------------------------\n");

        long int tag1,tag2,tag3,tag4;
        tag1 = static_cast<long int>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now().time_since_epoch()).count());

        double lvlStep =10.0/numLoops;
        for (int loopNo = 0; loopNo < numLoops; loopNo++)
        {
            double frequency = 3e9;
            double lvl       = -30 + loopNo * lvlStep;

            VERBOSE(RF.SetSource(src, lvl,  frequency));
            VERBOSE(RF.SelectWaveform(IQwave, src, RF_MODULATION_I_Q));
            VERBOSE(RF.Prepare());

            ///////////////////////////////////////////////////////////////////////////
            // Start AWG
            tag2 = static_cast<long int>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now().time_since_epoch()).count());
            VERBOSE(RF.StartAWG(src, RF_MODULATION_I_Q));
            tag3 = static_cast<long int>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now().time_since_epoch()).count());
            totalAwgStartTime += tag3-tag2;
            printf("RF.StartAWG time = %f\n", (tag3-tag2)/1e6);

            VERBOSE(RF.StartMeasure(msr));
            VERBOSE(timedOut = RF.Wait(msr));
            VERBOSE_CHECK_EQUAL(msr, false, timedOut);
            VERBOSE(RF.StopAWG(src, RF_MODULATION_I_Q));

            ///////////////////////////////////////////////////////////////////////////
            // Read capture
            if (not timedOut.AnyEqual(true))
            {
                FloatM1D spectrum;
                VERBOSE(RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_RAW, spectrum, UTL_VOID));
            }
        }
        tag4 = static_cast<long int>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now().time_since_epoch()).count());
        printf("Test time (immediate) %f s, Average loop time = %f ms, AverageAwgStartTime = %f ms\n", (tag4-tag1)/1e9, (tag4-tag1)/numLoops/1e6, totalAwgStartTime/numLoops/1e6);
    }

    totalAwgStartTime = 0;
    if (1)
    //////////////////////////////////////////////////////////////////////////////
    // Loops  trigger
    {
        printf("----  Trigger  ----------------------------------------------------------------------\n");
        long int tag1,tag2,tag3,tag4;
        tag1 = static_cast<long int>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now().time_since_epoch()).count());

        VERBOSE(RF.SetSource(src, -30, 3e9));
        VERBOSE(RF.SelectWaveform(IQwave, src, RF_MODULATION_I_Q));
        VERBOSE(RF.SetMeasureUser(msr, RF_INCIDENT, -10, 1e9, iF, RF_FILTER_LOW_PASS, 1.0e9, 400e6));
        VERBOSE(RF.ConnectTrigger(src, DSP_TRIGGER_START, "SyncRef1", RF_MODULATION_I_Q, RF_TONE_1));
        VERBOSE(RF.Prepare());
        VERBOSE(SYS.ConnectSyncRef (trigOut, "SyncRef1"));

        double lvlStep =10.0/numLoops;
        for (int loopNo = 1; loopNo <= numLoops; loopNo++)
        {
            double frequency = 3e9;
            double lvl       = -30 + loopNo * lvlStep;

            ///////////////////////////////////////////////////////////////////////////
            // Start AWG
            tag2 = static_cast<long int>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now().time_since_epoch()).count());
            VERBOSE(RF.StartAWG(src, RF_MODULATION_I_Q));
            tag3 = static_cast<long int>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now().time_since_epoch()).count());
            totalAwgStartTime += tag3-tag2;
            printf("RF.StartAWG time = %f\n", (tag3-tag2)/1e6);

            VERBOSE(SYS.GenerateTrigger(trigOut));
            VERBOSE(RF.StartMeasure(msr));

            VERBOSE(timedOut = RF.Wait(msr));
            VERBOSE_CHECK_EQUAL(msr, false, timedOut);
            VERBOSE(RF.StopAWG(src, RF_MODULATION_I_Q));

            ///////////////////////////////////////////////////////////////////////////
            // Read capture
            if (not timedOut.AnyEqual(true))
            {
                FloatM1D spectrum;
                VERBOSE(RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_RAW, spectrum, UTL_VOID));
            }

            VERBOSE(RF.SetSource(src, lvl,  frequency));
            VERBOSE(RF.SelectWaveform(IQwave, src, RF_MODULATION_I_Q));
            VERBOSE(RF.Prepare());
        }

        VERBOSE(RF.DisconnectTrigger(src, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1));
        VERBOSE(SYS.DisconnectSyncRef (trigOut));
        tag4 = static_cast<long int>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now().time_since_epoch()).count());
        printf("Test time (triggers) = %f s, Average loop time = %f ms, AverageAwgStartTime = %f ms\n", (tag4-tag1)/1e9, (tag4-tag1)/numLoops/1e6, totalAwgStartTime/numLoops/1e6);
    }

    totalAwgStartTime = 0;
    if (1)
    //////////////////////////////////////////////////////////////////////////////
    // Loops   trigger + marker
    {

        printf("----  Trigger + Marker --------------------------------------------------------------\n");
        long int tag1,tag2,tag3,tag4;
        tag1 = static_cast<long int>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now().time_since_epoch()).count());

       ///////////////////////////////////////////////////////////////////////////
       //
       UnsignedM2D markerData = makeM2D<UnsignedM2D, unsigned int>(PinML(src).GetNumPins(), { 10 });
       VERBOSE(RF.LoadAWGMarkers(IQwave, PinML(src), DSP_MARKER_1, markerData, RF_MODULATION_I, RF_TONE_1));
       VERBOSE(RF.DisableAWGMarker (PinML(src), DSP_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1));
       VERBOSE(RF.ConnectTrigger(src, DSP_TRIGGER_MARKER_1, "SyncRef2", RF_MODULATION_I, RF_TONE_1));
       VERBOSE(RF.EnableAWGMarker (PinML(src), DSP_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1));
       VERBOSE(RF.ConnectTrigger(msr, DSP_TRIGGER_START, "SyncRef2"));

       VERBOSE(RF.SetSource(src, -30, 3e9));
       VERBOSE(RF.SelectWaveform(IQwave, src, RF_MODULATION_I_Q));
       VERBOSE(RF.SetMeasureUser(msr, RF_INCIDENT, -10, 1e9, iF, RF_FILTER_LOW_PASS, 1.0e9, 400e6));
       VERBOSE(RF.ConnectTrigger(src, DSP_TRIGGER_START, "SyncRef1", RF_MODULATION_I_Q, RF_TONE_1));
       VERBOSE(RF.Prepare());
       VERBOSE(SYS.ConnectSyncRef (trigOut, "SyncRef1"));

       double lvlStep =10.0/numLoops;
       for (int loopNo = 1; loopNo <= numLoops; loopNo++)
       {
           double frequency = 3e9;
           double lvl       = -30 + loopNo * lvlStep;

            VERBOSE(RF.StartMeasure(msr));

            ///////////////////////////////////////////////////////////////////////////
            // Start AWG
            tag2 = static_cast<long int>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now().time_since_epoch()).count());
            VERBOSE(RF.StartAWG(src, RF_MODULATION_I_Q));
            tag3 = static_cast<long int>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now().time_since_epoch()).count());
            totalAwgStartTime += tag3-tag2;
            printf("RF.StartAWG time = %f\n", (tag3-tag2)/1e6);

            VERBOSE(SYS.GenerateTrigger(trigOut));
            VERBOSE(timedOut = RF.Wait(msr));
            VERBOSE_CHECK_EQUAL(msr, false, timedOut);
            VERBOSE(RF.StopAWG(src, RF_MODULATION_I_Q));

            ///////////////////////////////////////////////////////////////////////////
            // Read capture
            if (not timedOut.AnyEqual(true))
            {
                FloatM1D spectrum;
                VERBOSE(RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_RAW, spectrum, UTL_VOID));
            }
            VERBOSE(RF.SetSource(src, lvl,  frequency));
            VERBOSE(RF.SelectWaveform(IQwave, src, RF_MODULATION_I_Q));
            VERBOSE(RF.Prepare());
        }

        VERBOSE(RF.DisconnectTrigger(src, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1));
        VERBOSE(RF.DisconnectTrigger(src, DSP_TRIGGER_MARKER_1, RF_MODULATION_I, RF_TONE_1));
        VERBOSE(RF.DisconnectTrigger(msr, DSP_TRIGGER_START));
        VERBOSE(SYS.DisconnectSyncRef (trigOut));

        tag4 = static_cast<long int>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now().time_since_epoch()).count());
        printf("Test time (triggers + markers) = %f s, Average loop time = %f ms, AverageAwgStartTime = %f ms\n", (tag4-tag1)/1e9, (tag4-tag1)/numLoops/1e6, totalAwgStartTime/numLoops/1e6);
    }

    totalAwgStartTime = 0;
    if (1)
   //////////////////////////////////////////////////////////////////////////////
   // Loops   trigger + marker + marker walk
   {
       printf("----  Trigger + Walking Marker ------------------------------------------------------\n");
       long int tag1,tag2,tag3,tag4;
       tag1 = static_cast<long int>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now().time_since_epoch()).count());

      ///////////////////////////////////////////////////////////////////////////
      //
      UnsignedM2D markerData = makeM2D<UnsignedM2D, unsigned int>(PinML(src).GetNumPins(), { 0 });
      VERBOSE(RF.LoadAWGMarkers(IQwave, PinML(src), DSP_MARKER_1, markerData, RF_MODULATION_I, RF_TONE_1));
      VERBOSE(RF.DisableAWGMarker (PinML(src), DSP_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1));
      VERBOSE(RF.ConnectTrigger(src, DSP_TRIGGER_MARKER_1, "SyncRef2", RF_MODULATION_I, RF_TONE_1));
      VERBOSE(RF.EnableAWGMarker (PinML(src), DSP_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1));
      VERBOSE(RF.ConnectTrigger(msr, DSP_TRIGGER_START, "SyncRef2"));

      VERBOSE(RF.SetSource(src, -30, 3e9));
      VERBOSE(RF.SelectWaveform(IQwave, src, RF_MODULATION_I_Q));
      VERBOSE(RF.SetMeasureUser(msr, RF_INCIDENT, -10, 1e9, iF, RF_FILTER_LOW_PASS, 1.0e9, 400e6));
      VERBOSE(RF.ConnectTrigger(src, DSP_TRIGGER_START, "SyncRef1", RF_MODULATION_I_Q, RF_TONE_1));
      VERBOSE(RF.Prepare());
      VERBOSE(SYS.ConnectSyncRef (trigOut, "SyncRef1"));

      UnsignedM2D mrkStep  = makeM2D<UnsignedM2D, unsigned int>(PinML(src).GetNumPins(), { (unsigned int) (waveformSamples/numLoops)});
      double lvlStep = 10.0/numLoops;

      for (int loopNo = 1; loopNo <= numLoops; loopNo++)
      {
          double frequency = 3e9;
          double lvl       = -30 + loopNo * lvlStep;

           VERBOSE(RF.StartMeasure(msr));

           ///////////////////////////////////////////////////////////////////////////
           // Start AWG
           tag2 = static_cast<long int>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now().time_since_epoch()).count());
           VERBOSE(RF.StartAWG(src, RF_MODULATION_I_Q));
           tag3 = static_cast<long int>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now().time_since_epoch()).count());
           totalAwgStartTime += tag3-tag2;
           printf("RF.StartAWG time = %f\n", (tag3-tag2)/1e6);

           VERBOSE(SYS.GenerateTrigger(trigOut));
           VERBOSE(timedOut = RF.Wait(msr));
           VERBOSE_CHECK_EQUAL(msr, false, timedOut);
           VERBOSE(RF.StopAWG(src, RF_MODULATION_I_Q));

           ///////////////////////////////////////////////////////////////////////////
           // Read capture
           if (not timedOut.AnyEqual(true))
           {
               FloatM1D spectrum;
               VERBOSE(RF.ReadFrequencyDomain(msr, RF_LOG_DBM, RF_DATA_RAW, spectrum, UTL_VOID));
           }
           VERBOSE(RF.SetSource(src, lvl,  frequency));
           VERBOSE(RF.SelectWaveform(IQwave, src, RF_MODULATION_I_Q));
           markerData += mrkStep;
           VERBOSE(RF.LoadAWGMarkers(IQwave, PinML(src), DSP_MARKER_1, markerData, RF_MODULATION_I, RF_TONE_1));
           VERBOSE(RF.Prepare());
       }

       VERBOSE(RF.DisconnectTrigger(src, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1));
       VERBOSE(RF.DisconnectTrigger(src, DSP_TRIGGER_MARKER_1, RF_MODULATION_I, RF_TONE_1));
       VERBOSE(RF.DisconnectTrigger(msr, DSP_TRIGGER_START));
       VERBOSE(SYS.DisconnectSyncRef (trigOut));

       tag4 = static_cast<long int>(std::chrono::duration_cast<std::chrono::nanoseconds>(std::chrono::high_resolution_clock::now().time_since_epoch()).count());
       printf("Test time (triggers + markers) = %f s, Average loop time = %f ms, AverageAwgStartTime = %f ms\n", (tag4-tag1)/1e9, (tag4-tag1)/numLoops/1e6, totalAwgStartTime/numLoops/1e6);
   }

    VERBOSE(RF.DeleteWaveform(IQwave));
    VERBOSE(RF.DeleteSetup(srcSetup));
    VERBOSE(RF.DeleteSetup(msrSetup));
}


///////////////////////////////////////////////////////////////////////////////
//
TEST(Cleanup)
{
}



