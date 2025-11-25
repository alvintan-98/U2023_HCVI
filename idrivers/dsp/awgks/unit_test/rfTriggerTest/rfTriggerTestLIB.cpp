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
#include "../rfTriggerTest/rfTriggerTest.h"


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

        const char* falseTrue[] = { "false", "true" };

        printf("Verbose Level  = %d\n", (int) verboseLevel());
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
//  The test verifies automatic marker disconnection feature.
//  This test alters RF setups with and withoot  RF_EXTERNAL flag set.
//  When RF_EXTERNAL flag is set K/S awg is used as modulation source,
//  otherwise swg. Both test run with enabled  DSP_TRIGGER_MARKER_1 trigger.
//  Markers trigger WDSP capture. The test does not disconnect SWG and K/S awg markers before
//  altering  RF setups. Marker should be automatically disconencted by calling ConenctAWG API.
//  If automatic diconnection does not ocuur, capture will timeout becase of contention sync bus.
//  For more details see SPR186318.

TEST(MixedIntrumentsMarkerTest)
{
    PrintTestName();

    PinM src = "p1";
    PinM msr = "p1";
    PinM trigOut = "TrigOut1";

    UnitTestSetupObjects setupObjects("SyncTable1");
    VERBOSE_CHECK(setupObjects.Valid());

    StringS IQwave[2] = {"Wave1", "Wave2"};

    StringS srcSetup[2] = {"AWG","SWG"};
    StringS msrSetup = "msrSetup";

    FloatM rF = floatVar("RadioFrequency", 1.0e9);
    FloatS iF = floatVar("IntermediateFrequency", 288e6);
    double IchannelFrequency = floatVar("IchannelFrequency", 100e3);
    double QchannelFrequency = floatVar("QchannelFrequency", 200e3);
    double IchannelGain = floatVar("IchannelGain", 0.6);
    double QchannelGain = floatVar("QchannelGain", 0.3);
    FloatM genLevel = floatVar("GeneratorLevel", -30);


    int waveformSamples = 100;
    double IchannelRate = waveformSamples * IchannelFrequency;
    double QchannelRate = waveformSamples * QchannelFrequency;

    FloatM1D IchannlelWaveform = mkSine(0, 1, 0.0, waveformSamples);
    FloatM1D QchannlelWaveform = mkSine(0, 1, M_PI / 2, waveformSamples);



   VERBOSE(RF.Initialize(RF_INITIALIZE_PARTIAL));

   VERBOSE(RF.DefineSetup(srcSetup[0], src, RF_SOURCE_MOD, (RF_RESOURCE_MODE ) (RF_DEFAULT_MODE | RF_EXTERNAL | RF_GEN_SHARED)));
   VERBOSE(RF.DefineSetup(srcSetup[1], src, RF_SOURCE_MOD, (RF_RESOURCE_MODE ) (RF_DEFAULT_MODE | RF_GEN_SHARED)));

   VERBOSE(RF.ResolveSetup(srcSetup[0]));
   VERBOSE(RF.ResolveSetup(srcSetup[1]));

   for (int i = 0; i<2; i++)
   {
       VERBOSE(RF.SelectSetup(srcSetup[i]));
       VERBOSE(RF.DefineWaveform(IQwave[i], src, IchannelRate, 10e9, RF_MODULATION_I_Q));
       VERBOSE(RF.LoadWaveform(IQwave[i], IchannlelWaveform, QchannlelWaveform, false, RF_TONE_1));
       VERBOSE(RF.SetWaveformSampleRate(IQwave[i], IchannelRate, RF_MODULATION_I, RF_TONE_1));
       VERBOSE(RF.SetWaveformSampleRate(IQwave[i], QchannelRate, RF_MODULATION_Q, RF_TONE_1));

       UnsignedM2D markerData = makeM2D<UnsignedM2D, unsigned int>(PinML(src).GetNumPins(), { 10 });

       if (boolVar("LoadMarkers", true)) VERBOSE(RF.LoadAWGMarkers(IQwave[i], PinML(src), DSP_MARKER_1, markerData, RF_MODULATION_I, RF_TONE_1));
   }

   VERBOSE(RF.DefineSetup(msrSetup, msr, RF_MEASURE));
   VERBOSE(RF.ResolveSetup(msrSetup));
   VERBOSE(RF.SelectSetup(msrSetup));

    int i = 0;
    if (boolVar("SWGFirst", true)) i+=1;

    for (; i<=6;i ++)
    {
        printf("******************** %s ********************\n", (const char*) srcSetup[i % 2]);
        RF.SelectSetup(srcSetup[i % 2]);

        VERBOSE(RF.EnableModulation(src));
        VERBOSE(RF.SetSource(src, genLevel, rF));
        VERBOSE(RF.ConnectAWG(src, RF_MODULATION_I_Q, RF_TONE_1));
        VERBOSE(RF.SetDigitizer(PinML(msr), 2.048e9, 1024, 200000, DSP_FILTER_BYPASS, 300e6, RF_HIGH_PRECISION, 1, RF_AVERAGE_UTP, 1, iF, RF_LO_FREQUENCY, iF, false, false));
        VERBOSE(RF.SetMeasureUser(msr, RF_INCIDENT, -10, rF, iF, RF_FILTER_LOW_PASS, 1.0e9, 400e6));


        if (boolVar("UseTigger",  true)) VERBOSE(RF.ConnectTrigger(src, DSP_TRIGGER_START, "SyncRef1", RF_MODULATION_I_Q, RF_TONE_1));
        if (boolVar("UseMarkers", true)) VERBOSE(RF.DisableAWGMarker (PinML(src), DSP_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1));
        if (boolVar("UseMarkers", true)) VERBOSE(RF.ConnectTrigger(src, DSP_TRIGGER_MARKER_1, "SyncRef2", RF_MODULATION_I, RF_TONE_1));
        if (boolVar("UseMarkers", true)) VERBOSE(RF.EnableAWGMarker (PinML(src), DSP_MARKER_1, RF_MODULATION_I_Q, RF_TONE_1));
        if (boolVar("UseMarkers", true)) VERBOSE(RF.ConnectTrigger(msr, DSP_TRIGGER_START, "SyncRef2"));


        VERBOSE(RF.SelectWaveform(IQwave[i % 2], src, RF_MODULATION_I_Q));
        VERBOSE(RF.Prepare());

        if (boolVar("UseTigger", true)) VERBOSE(SYS.ConnectSyncRef (trigOut, "SyncRef1"));

        VERBOSE(RF.StartAWG(src, RF_MODULATION_I_Q));
        VERBOSE(RF.SetAWGGain(src, IchannelGain, DSP_ANALOG_GAIN, RF_MODULATION_I, RF_TONE_1));
        VERBOSE(RF.SetAWGGain(src, QchannelGain, DSP_ANALOG_GAIN, RF_MODULATION_Q, RF_TONE_1));

        if (boolVar("GenerateTrigger", true))  SYS.GenerateTrigger(trigOut);

        VERBOSE(RF.StartMeasure(msr));
        VERBOSE_CHECK_EQUAL(msr, false, RF.Wait(msr));

        if (boolVar("DumpTriggerBoardState",false))
        {
            VERBOSE(system("/u/ayurtsev/dumpers/udc/mmw poke PXIE12_CSR 0x8000\n"));
            VERBOSE(system("/u/ayurtsev/dumpers/udc/mmw peek BD_SB_EN PXIE12_CSR PXIE34_CSR\n"));
        }

        VERBOSE(RF.StopAWG(src, RF_MODULATION_I_Q));

//        The following line has been commented out for verification.
//        if (boolVar("UseMarkers", true)) VERBOSE(RF.DisconnectTrigger(src, DSP_TRIGGER_MARKER_1, RF_MODULATION_I, RF_TONE_1));
        if (boolVar("UseMarkers", true)) VERBOSE(RF.DisconnectTrigger(msr, DSP_TRIGGER_START));
        if (boolVar("UseTigger", true))  VERBOSE(RF.DisconnectTrigger(src, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1));
        if (boolVar("UseTigger", true)) VERBOSE(SYS.DisconnectSyncRef (trigOut));
    }

    for (int i = 0; i<2; i++)
    {
        VERBOSE(RF.SelectSetup(srcSetup[i]));
        if (boolVar("UseMarkers", true)) VERBOSE(RF.DisconnectTrigger(src, DSP_TRIGGER_MARKER_1, RF_MODULATION_I, RF_TONE_1));
    }

    VERBOSE(RF.DeleteWaveform(IQwave[0]));
    VERBOSE(RF.DeleteWaveform(IQwave[1]));
    VERBOSE(RF.DeleteSetup(srcSetup[0]));
    VERBOSE(RF.DeleteSetup(srcSetup[1]));
    VERBOSE(RF.DeleteSetup(msrSetup));
}

///////////////////////////////////////////////////////////////////////////////
//
TEST(Cleanup)
{
}
