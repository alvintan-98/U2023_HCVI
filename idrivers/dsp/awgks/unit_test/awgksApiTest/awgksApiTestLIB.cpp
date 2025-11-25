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

#include <support_lib/scpi/SCPI.h>

#include "awgksApiTest.h"

using namespace LTXC;
using namespace Core;
using namespace UTL;

void LoadWaveformFromFile(const StringS& Waveform, const StringS& Filename)
{
    UTL_DSP_WAVEFORM* waveform = (UTL_DSP_WAVEFORM*) (UTL_WAVEFORM_MANAGER::GetDSPInstance()->FindWaveform(Waveform));
    if (!waveform)
        return;
    UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("dsp")->WriteProperty(UTL_DSP_PR_WAVEFORM_LOAD, waveform->GetPins(),
                                                                                     UTL_DSP_WAVEFORM_LOAD_STRUCT(UTL_DSP_WAVEFORM_LOAD_FROM_FILE_TASK, waveform, Filename));
}

///////////////////////////////////////////////////////////////////////////////
//
FloatM2D mkSine(PinML pins, double offset, double magnitude, double phase, int numSamplesPerPeriod, int numLoops = 1)
{
    uint32_t numPins = pins.GetNumPins();
    uint32_t numSamples = numSamplesPerPeriod * numLoops;
    FloatM2D waveform(numPins, numSamples, 0);

    for (SiteIter siteItr = LoadedSites.Begin(); !siteItr.End(); ++siteItr)
    {
        SITE siteNo = *siteItr;
        for (uint32_t pinNo = 0; pinNo < numPins; pinNo++)
        {
            for (uint32_t sampleNo = 0; sampleNo < numSamples; sampleNo++)
            {
                double sample = offset + magnitude * sin(phase + (sampleNo + 1) * 2 * M_PI / numSamplesPerPeriod);
                waveform[siteNo][pinNo][sampleNo] = sample;
            }
        }
    }
    return waveform;
}

///////////////////////////////////////////////////////////////////////////////
//
FloatM1D mkSine(double offset, double magnitude, double phase, double frequency, double sampleRate)
{
    uint32_t numSamples = round(sampleRate / frequency);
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

///////////////////////////////////////////////////////////////////////////////
//
FloatM2D mkRamp(PinML pins, double min, double max, int numSamples, int numLoops = 1)
{
    uint32_t numPins = pins.GetNumPins();
    FloatM2D waveform(numPins, numSamples * numLoops, 0);
    double step = (max - min) / (numSamples - 1);

    for (SiteIter siteItr = LoadedSites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = siteItr.GetValue();
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            for (int loopNo = 0; loopNo < numLoops; ++loopNo)
            {
                for (int sampleNo = 0; sampleNo < numSamples; ++sampleNo)
                {
                    double sample = min + step * ((sampleNo + pinNo + (siteNo - 1) * numPins) % numSamples);
                    waveform[siteNo][pinNo][sampleNo + numSamples * loopNo] = sample;
                }
            }
        }
    }
    return waveform;
}

///////////////////////////////////////////////////////////////////////////////
//
FloatM2D mkTriangle(PinML pins, double min, double max, int numSamples, int numLoops = 1)
{
    uint32_t numPins = pins.GetNumPins();
    FloatM2D waveform(numPins, numSamples * numLoops, 0);
    double step = (max - min) / (numSamples / 2 - 1);

    for (SiteIter siteItr = LoadedSites.Begin(); (!siteItr.End()); ++siteItr)
    {
        SITE siteNo = siteItr.GetValue();

        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            for (int loopNo = 0; loopNo < numLoops; ++loopNo)
            {
                int sampleNo = 0;
                for (; sampleNo < numSamples / 2; ++sampleNo)
                {
                    double sample = min + step * ((sampleNo + 0) % numSamples);
                    waveform[siteNo][pinNo][sampleNo + numSamples * loopNo] = sample;
                }
                for (; sampleNo < numSamples; ++sampleNo)
                {
                    double sample = max - step * (((sampleNo + 0 - numSamples / 2) % numSamples));
                    waveform[siteNo][pinNo][sampleNo + numSamples * loopNo] = sample;
                }
            }
        }
    }
    return waveform;
}

///////////////////////////////////////////////////////////////////////////////
// Checks if PXI instrument is connected
UnsignedM1D isConnected(PinML pins)
{
    UnsignedM1D isConnected(pins.GetNumPins(), false);
    Core::TesterBus::InstrumentTable &itbl(Core::TesterBus::InstrumentTable::getInstrumentTable());

    utl_IPinML ipins = UTL_GetInternalPinML(pins);

    for (utl_IPinMLIter piter = ipins.Begin(); !piter.End(); piter++)
    {
        int slotNo = piter->GetBoardSlot();
        const Core::Instrument* instrument = itbl.getInstrument(slotNo);
        if (instrument and instrument->getInstrInfo().getId().comment().size())
        {
            isConnected[piter->GetSite()][piter->GetPinIndex()] = SCPI::GetSocket(piter->GetBoardSlot()) != NULL;
        }

    }
    return isConnected;
}

////////////////////////////////////////////////////////////////////////////////
//
UnsignedM2D markerDataToMarkers(PinML pins, int numSamples, UnsignedM2D data1, UnsignedM2D data2)
{
    int numPins = pins.GetNumPins();
    UnsignedM2D markers(numPins, numSamples, 0);
    UnsignedM1D connected(isConnected(pins));
    if (data1 != UTL_VOID)
    {
        int numMarkers = data1.GetSize(1);
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            for (SiteIter siteItr = LoadedSites.Begin(); (!siteItr.End()); ++siteItr)
            {
                SITE siteNo = siteItr.GetValue();

                for (uint32_t markerNo = 0; markerNo < numMarkers; markerNo++)
                {
                    int sampleNo = data1[siteNo][pinNo][markerNo];
                    if (sampleNo < numSamples)
                    {
                        markers[siteNo][pinNo][sampleNo] |= 1 * connected[siteNo][pinNo];
                    }
                }
            }
        }
    }

    if (data2 != UTL_VOID)
    {
        int numMarkers = data2.GetSize(1);
        for (int pinNo = 0; pinNo < numPins; pinNo++)
        {
            for (SiteIter siteItr = LoadedSites.Begin(); (!siteItr.End()); ++siteItr)
            {
                SITE siteNo = siteItr.GetValue();

                for (uint32_t markerNo = 0; markerNo < numMarkers; markerNo++)
                {
                    int sampleNo = data2[siteNo][pinNo][markerNo];
                    if (sampleNo < numSamples)
                    {
                        markers[siteNo][pinNo][sampleNo] |= 2 * connected[siteNo][pinNo];
                    }
                }
            }
        }
    }
    return markers;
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
//
TEST(ConstraintsTest)
{
    PrintTestName();

    PinML pins1 = "awg1";
    PinML pins2 = "awg2";
    PinML pins = pins1 + pins2;

    if (1)
    {
        UnsignedS1D maxConstraint;
        UnsignedS1D minConstraint;
        VERBOSE(DSP.GetConstraints(pins, DSP_CONSTR_LOOP_COUNT, maxConstraint, minConstraint));
        CHECK_EQUAL(1022, maxConstraint); //QQQ
        CHECK_EQUAL(0, minConstraint); //QQQ
    }

    if (1)
    {
        UnsignedS1D maxConstraint;
        UnsignedS1D minConstraint;
        VERBOSE(DSP.GetConstraints(pins, DSP_CONSTR_POINTS, maxConstraint, minConstraint));
        CHECK_EQUAL(2145370112, maxConstraint);
        CHECK_EQUAL(0, minConstraint);
    }

    if (1)
    {
        FloatS1D maxConstraint;
        FloatS1D minConstraint;
        VERBOSE(DSP.GetConstraints(pins, DSP_CONSTR_SAMPLE_RATE, maxConstraint, minConstraint));
        CHECK_CLOSE(1.28e9, maxConstraint, 1e-6);
        CHECK_CLOSE(1.0, minConstraint, 1e-6);
    }
}

///////////////////////////////////////////////////////////////////////////////
//
TEST(Negative)
{
    if (isEUT())
    {
        PrintTestName();

        if (1) //awg
        {
            PinML pins1 = "awg1";
            PinML pins2 = "awg2";
            PinML pins = pins1 + pins2;

            ///////////////////////////////////////////////////////////////////////////
            // Triggers
            if (1)
            {
//                UnitTestSetupObjects setupObjects("SyncTable1");
//                CHECK(setupObjects.Valid());

//                NEGATIVE(DSP.ConnectTrigger(pins, DSP_TRIGGER_START, "SyncRef1", DSP_TRIGGER_HIGH));
//                NEGATIVE(DSP.ConnectTrigger(pins, DSP_TRIGGER_NEXT, 3, 0.0));

//            NEGATIVE(DSP.ConnectDUTTrigger(pins1, DSP_TRIGGER_START, DSP_TRIGGER_RISING));
                NEGATIVE(DSP.ConnectDUTTrigger(pins1, DSP_TRIGGER_STEP, DSP_TRIGGER_RISING));
                NEGATIVE(DSP.ConnectDUTTrigger(pins1, DSP_TRIGGER_STOP, DSP_TRIGGER_RISING));
                NEGATIVE(DSP.ConnectDUTTrigger(pins1, DSP_TRIGGER_GATE, DSP_TRIGGER_RISING));
                NEGATIVE(DSP.ConnectDUTTrigger(pins1, DSP_TRIGGER_NEXT, DSP_TRIGGER_RISING));
//            NEGATIVE(DSP.ConnectDUTTrigger(pins1, DSP_TRIGGER_MARKER_1, DSP_TRIGGER_RISING));
//            NEGATIVE(DSP.ConnectDUTTrigger(pins1, DSP_TRIGGER_MARKER_2, DSP_TRIGGER_RISING));
                NEGATIVE(DSP.ConnectDUTTrigger(pins1, DSP_TRIGGER_LOOP, DSP_TRIGGER_RISING));
                NEGATIVE(DSP.ConnectDUTTrigger(pins1, DSP_TRIGGER_ENVELOPE_DETECTOR, DSP_TRIGGER_RISING));
                NEGATIVE(DSP.ConnectDUTTrigger(pins1, DSP_TRIGGER_START_TOGETHER, DSP_TRIGGER_RISING));
                NEGATIVE(DSP.ConnectDUTTrigger(pins1, DSP_TRIGGER_AWG_START, DSP_TRIGGER_RISING));
            }

            ///////////////////////////////////////////////////////////////////////////
            // Connect
            if (1)
            {
                NEGATIVE(DSP.Connect(pins, DSP_TO_DUT, DSP_MODE_SE));
                NEGATIVE(DSP.Connect(pins, DSP_TO_ABUS, DSP_MODE_SE));
//                NEGATIVE(DSP.Connect(pins, DSP_TO_COAX1, DSP_MODE_SE));
//                NEGATIVE(DSP.Connect(pins, DSP_TO_COAX4, DSP_MODE_SE));
//                NEGATIVE(DSP.Connect(pins, DSP_TO_COAX3, DSP_MODE_SE));
//                NEGATIVE(DSP.Connect(pins, DSP_TO_COAX4, DSP_MODE_SE));
                NEGATIVE(DSP.Connect(pins, DSP_ABUS_TO_DUT, DSP_MODE_SE));
                NEGATIVE(DSP.Connect(pins, DSP_LOOPBACK, DSP_MODE_SE));
                NEGATIVE(DSP.Connect(pins, DSP_TO_IF, DSP_MODE_SE));

                //Modes
//            NEGATIVE(DSP.Connect(pins, DSP_TO_COAX1, DSP_MODE_SE));
                NEGATIVE(DSP.Connect(pins, DSP_TO_COAX1, DSP_MODE_SE_REMOTE));
                NEGATIVE(DSP.Connect(pins, DSP_TO_COAX1, DSP_MODE_SE_SHORTED));
//            NEGATIVE(DSP.Connect(pins, DSP_TO_COAX1, DSP_MODE_DIFF));
                NEGATIVE(DSP.Connect(pins, DSP_TO_COAX1, DSP_MODE_DIFF_REMOTE));
                NEGATIVE(DSP.Connect(pins, DSP_TO_COAX1, DSP_MODE_DIFF_SHORTED));
                NEGATIVE(DSP.Connect(pins, DSP_TO_COAX1, DSP_MODE_DIFF_AC));
                NEGATIVE(DSP.Connect(pins, DSP_TO_COAX1, DSP_MODE_PSEUDO_DIFF));
            }

            ///////////////////////////////////////////////////////////////////////////
            // Disconnect
            if (1)
            {
                NEGATIVE(DSP.Disconnect(pins, DSP_TO_DUT));
                NEGATIVE(DSP.Disconnect(pins, DSP_TO_ABUS));
//            NEGATIVE(DSP.Disconnect(pins, DSP_TO_COAX1));
//                NEGATIVE(DSP.Disconnect(pins, DSP_TO_COAX4));
//                NEGATIVE(DSP.Disconnect(pins, DSP_TO_COAX3));
//                NEGATIVE(DSP.Disconnect(pins, DSP_TO_COAX4));
                NEGATIVE(DSP.Disconnect(pins, DSP_ABUS_TO_DUT));
                NEGATIVE(DSP.Disconnect(pins, DSP_LOOPBACK));
                NEGATIVE(DSP.Disconnect(pins, DSP_TO_IF));
            }

            ///////////////////////////////////////////////////////////////////////////
            // Sine waveform sample rate
            if (1)
            {
                StringS waveName = "sine";

                VERBOSE(DSP.DefineSineWaveform(waveName, pins, 1, 0, 1e9, 0, 1024));
                VERBOSE(DSP.LoadWaveform(waveName));
                VERBOSE(DSP.Select(waveName, pins));
                NEGATIVE(DSP.Prepare());
                VERBOSE(DSP.DeleteAllWaveforms());
            }

            if (1)
            {
                PinML pins = "p1";
                RF.Initialize(RF_INITIALIZE_FULL);

                FloatM1D iarray, qarray;

                FloatS Fs = 1.0e+9;
                StringS RfSetup = "Setup1";

                VERBOSE(RF.DefineSetup(RfSetup, pins, RF_SOURCE_MOD, RF_EXTERNAL));
                VERBOSE(RF.ResolveSetup(RfSetup));
                VERBOSE(RF.SelectSetup(RfSetup));

                VERBOSE(RF.DefineSineWaveform("RF2", pins, Fs, 500e6, 0, RF_MODULATION_I));
                VERBOSE(RF.DefineSineWaveform("RF2", pins, Fs, 500e6, M_PI/2, RF_MODULATION_Q));
                VERBOSE(RF.LoadWaveform("RF2", RF_TONE_1));

                VERBOSE(RF.SelectWaveform("RF2", pins, RF_MODULATION_I_Q, RF_TONE_1));
                VERBOSE(RF.SetSource(pins, 0.0, 8e9));
                VERBOSE(RF.ConnectAWG(pins, RF_MODULATION_I_Q, RF_TONE_1));
                NEGATIVE(RF.Prepare());
                VERBOSE(RF.StartAWG(pins, RF_MODULATION_I_Q));
                VERBOSE(RF.StopAWG(pins, RF_MODULATION_I_Q));
                VERBOSE(RF.DeleteSetup(RfSetup));

                BREAKPOINT("AfterTest", 1);
            }
        }
    }
}

///////////////////////////////////////////////////////////////////////////////
//
TEST(InitializeTest)
{
    PrintTestName();

    PinML pins = "awg";

    for (int i = 0; i < 2; i++)
    {
        VERBOSE(DSP.Initialize(pins));
        ///////////////////////////////////////////////////////////////////////////
        if (1)
        {
            VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, DSP.GetConnectState(pins, DSP_TO_COAX1));
            VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_START));

            VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_MARKER_1));
            VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_MARKER_2));
            VERBOSE_CHECK_EQUAL(pins, false, DSP.GetMarkerState(pins, DSP_MARKER_1));
            VERBOSE_CHECK_EQUAL(pins, false, DSP.GetMarkerState(pins, DSP_MARKER_2));

            VERBOSE_CHECK_CLOSE(pins, 1.0, DSP.GetTimeout(), 1e-6);

            ////////////////////////////////////////////////////////////////////////////////////////////
            VERBOSE(DSP.Connect(pins, DSP_TO_COAX1, DSP_MODE_SE));
            VERBOSE(DSP.ConnectDUTTrigger(pins, DSP_TRIGGER_START, DSP_TRIGGER_RISING));

            VERBOSE(DSP.ConnectDUTTrigger(pins, DSP_TRIGGER_MARKER_1, DSP_TRIGGER_RISING));
            VERBOSE(DSP.ConnectDUTTrigger(pins, DSP_TRIGGER_MARKER_2, DSP_TRIGGER_RISING));
            VERBOSE(DSP.EnableMarker(pins, DSP_MARKER_1));
            VERBOSE(DSP.EnableMarker(pins, DSP_MARKER_2));

            VERBOSE(DSP.SetTimeout(10.0));

            VERBOSE_CHECK_EQUAL(pins, CONNECT_ON, DSP.GetConnectState(pins, DSP_TO_COAX1));
            VERBOSE_CHECK_EQUAL(pins, CONNECT_ON, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_START));

            VERBOSE_CHECK_EQUAL(pins, CONNECT_ON, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_MARKER_1));
            VERBOSE_CHECK_EQUAL(pins, CONNECT_ON, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_MARKER_2));
            VERBOSE_CHECK_EQUAL(pins, true, DSP.GetMarkerState(pins, DSP_MARKER_1));
            VERBOSE_CHECK_EQUAL(pins, true, DSP.GetMarkerState(pins, DSP_MARKER_2));

            VERBOSE_CHECK_CLOSE(pins, 10.0, DSP.GetTimeout(), 1e-6);

        }
    }
    VERBOSE(DSP.Initialize(pins));
}


///////////////////////////////////////////////////////////////////////////////
//
TEST(ConnectTest)
{
    PrintTestName();

    PinML pins1 = "awg1+awg2";
    PinML pins2 = "awg3";
    PinML pins = pins1 + pins2;

    //DSP_TO_COAX1
    if (1)
    {
        VERBOSE(DSP.Connect(pins, DSP_TO_COAX1, DSP_MODE_SE));
        VERBOSE_CHECK_EQUAL(pins, CONNECT_ON, DSP.GetConnectState(pins, DSP_TO_COAX1));
        VERBOSE_CHECK_EQUAL(pins, DSP_MODE_SE, DSP.GetConnectMode(pins, DSP_TO_COAX1));
        VERBOSE(DSP.Disconnect(pins, DSP_TO_COAX1));
        VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, DSP.GetConnectState(pins, DSP_TO_COAX1));
        VERBOSE_CHECK_EQUAL(pins, DSP_MODE_SE, DSP.GetConnectMode(pins, DSP_TO_COAX1));

        VERBOSE(DSP.Connect(pins, DSP_TO_COAX1, DSP_MODE_DIFF));
        VERBOSE_CHECK_EQUAL(pins, CONNECT_ON, DSP.GetConnectState(pins, DSP_TO_COAX1));
        VERBOSE_CHECK_EQUAL(pins, DSP_MODE_DIFF, DSP.GetConnectMode(pins, DSP_TO_COAX1));
        VERBOSE(DSP.Disconnect(pins, DSP_TO_COAX1));
        VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, DSP.GetConnectState(pins, DSP_TO_COAX1));
        VERBOSE_CHECK_EQUAL(pins, DSP_MODE_DIFF, DSP.GetConnectMode(pins, DSP_TO_COAX1));
    }

    //DSP_TO_COAX2
    if (1)
    {
        VERBOSE(DSP.Connect(pins, DSP_TO_COAX2, DSP_MODE_SE));
        VERBOSE_CHECK_EQUAL(pins, CONNECT_ON, DSP.GetConnectState(pins, DSP_TO_COAX2));
        VERBOSE_CHECK_EQUAL(pins, DSP_MODE_SE, DSP.GetConnectMode(pins, DSP_TO_COAX2));
        VERBOSE(DSP.Disconnect(pins, DSP_TO_COAX2));
        VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, DSP.GetConnectState(pins, DSP_TO_COAX2));
        VERBOSE_CHECK_EQUAL(pins, DSP_MODE_SE, DSP.GetConnectMode(pins, DSP_TO_COAX2));

        VERBOSE(DSP.Connect(pins, DSP_TO_COAX2, DSP_MODE_DIFF));
        VERBOSE_CHECK_EQUAL(pins, CONNECT_ON, DSP.GetConnectState(pins, DSP_TO_COAX2));
        VERBOSE_CHECK_EQUAL(pins, DSP_MODE_DIFF, DSP.GetConnectMode(pins, DSP_TO_COAX2));
        VERBOSE(DSP.Disconnect(pins, DSP_TO_COAX2));
        VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, DSP.GetConnectState(pins, DSP_TO_COAX2));
        VERBOSE_CHECK_EQUAL(pins, DSP_MODE_DIFF, DSP.GetConnectMode(pins, DSP_TO_COAX2));
    }

    //DSP_TO_COAX3
    if (1)
    {
        VERBOSE(DSP.Connect(pins, DSP_TO_COAX3, DSP_MODE_SE));
        VERBOSE_CHECK_EQUAL(pins, CONNECT_ON, DSP.GetConnectState(pins, DSP_TO_COAX3));
        VERBOSE_CHECK_EQUAL(pins, DSP_MODE_SE, DSP.GetConnectMode(pins, DSP_TO_COAX3));
        VERBOSE(DSP.Disconnect(pins, DSP_TO_COAX3));
        VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, DSP.GetConnectState(pins, DSP_TO_COAX3));
        VERBOSE_CHECK_EQUAL(pins, DSP_MODE_SE, DSP.GetConnectMode(pins, DSP_TO_COAX3));

        VERBOSE(DSP.Connect(pins, DSP_TO_COAX3, DSP_MODE_DIFF));
        VERBOSE_CHECK_EQUAL(pins, CONNECT_ON, DSP.GetConnectState(pins, DSP_TO_COAX3));
        VERBOSE_CHECK_EQUAL(pins, DSP_MODE_DIFF, DSP.GetConnectMode(pins, DSP_TO_COAX3));
        VERBOSE(DSP.Disconnect(pins, DSP_TO_COAX3));
        VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, DSP.GetConnectState(pins, DSP_TO_COAX3));
        VERBOSE_CHECK_EQUAL(pins, DSP_MODE_DIFF, DSP.GetConnectMode(pins, DSP_TO_COAX3));
    }

    //DSP_TO_COAX4
    if (1)
    {
        VERBOSE(DSP.Connect(pins, DSP_TO_COAX4, DSP_MODE_SE));
        VERBOSE_CHECK_EQUAL(pins, CONNECT_ON, DSP.GetConnectState(pins, DSP_TO_COAX4));
        VERBOSE_CHECK_EQUAL(pins, DSP_MODE_SE, DSP.GetConnectMode(pins, DSP_TO_COAX4));
        VERBOSE(DSP.Disconnect(pins, DSP_TO_COAX4));
        VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, DSP.GetConnectState(pins, DSP_TO_COAX4));
        VERBOSE_CHECK_EQUAL(pins, DSP_MODE_SE, DSP.GetConnectMode(pins, DSP_TO_COAX4));

        VERBOSE(DSP.Connect(pins, DSP_TO_COAX4, DSP_MODE_DIFF));
        VERBOSE_CHECK_EQUAL(pins, CONNECT_ON, DSP.GetConnectState(pins, DSP_TO_COAX4));
        VERBOSE_CHECK_EQUAL(pins, DSP_MODE_DIFF, DSP.GetConnectMode(pins, DSP_TO_COAX4));
        VERBOSE(DSP.Disconnect(pins, DSP_TO_COAX4));
        VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, DSP.GetConnectState(pins, DSP_TO_COAX4));
        VERBOSE_CHECK_EQUAL(pins, DSP_MODE_DIFF, DSP.GetConnectMode(pins, DSP_TO_COAX4));
    }

}

///////////////////////////////////////////////////////////////////////////////
//
TEST(TriggerTest)
{
    PrintTestName();

    PinML pins1 = "awg1";
    PinML pins2 = "awg2";
    PinML pins = pins1 + pins2;
    PinML rfPin = "p1";

    UnitTestSetupObjects setupObjects("SyncTable2");    
    CHECK(setupObjects.Valid());

    StringS srcSetup = "srcSetup";
    StringS msrSetup = "msrSetup";
    VERBOSE(RF.DefineSetup(srcSetup, rfPin, RF_SOURCE_MOD, (RF_RESOURCE_MODE ) (RF_DEFAULT_MODE | RF_EXTERNAL | RF_GEN_SHARED)));
    VERBOSE(RF.DefineSetup(msrSetup, rfPin, RF_MEASURE));
    VERBOSE(RF.ResolveSetup(srcSetup));
    VERBOSE(RF.ResolveSetup(msrSetup));
    VERBOSE(RF.SelectSetup(srcSetup));
    VERBOSE(RF.SelectSetup(msrSetup));

    FloatM rF = 1.0e9;
    FloatS iF = 288e6;
    double IchannelFrequency = 100e3;
    double QchannelFrequency = 200e3;
    double IchannelGain = 0.5;
    double QchannelGain = 0.5;
    FloatM genLevel = -30;

    int waveformSamples = 100;
    double IchannelRate = waveformSamples * IchannelFrequency;
    double QchannelRate = waveformSamples * QchannelFrequency;
    FloatM1D IchannlelWaveform(100, 0);
    FloatM1D QchannlelWaveform(100, 0);
    StringS IQwave = "waveform";

    VERBOSE(RF.DefineWaveform(IQwave, rfPin, IchannelRate, 10e9, RF_MODULATION_I_Q));
    VERBOSE(RF.LoadWaveform(IQwave, IchannlelWaveform, QchannlelWaveform, false, RF_TONE_1));
    VERBOSE(RF.SetWaveformSampleRate(IQwave, IchannelRate, RF_MODULATION_I, RF_TONE_1));
    VERBOSE(RF.SetWaveformSampleRate(IQwave, QchannelRate, RF_MODULATION_Q, RF_TONE_1));
    VERBOSE(RF.SetSource(rfPin, genLevel, rF));
    VERBOSE(RF.SelectWaveform(IQwave, rfPin, RF_MODULATION_I_Q));
    VERBOSE(RF.Prepare());

    ///////////////////////////////////////////////////////////////////////////
    // DSP.ConnectDUTTrigger()
    // DSP_TRIGGER_START
    if (1)
    {
        VERBOSE(DSP.DisconnectTrigger(pins, DSP_TRIGGER_START));
        VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_START));

        VERBOSE(DSP.ConnectDUTTrigger(pins1, DSP_TRIGGER_START, DSP_TRIGGER_RISING));
        VERBOSE_CHECK_EQUAL(pins1, CONNECT_ON, DSP.GetTriggerConnectState(pins1, DSP_TRIGGER_START));
        VERBOSE_CHECK_EQUAL(pins2, CONNECT_OFF, DSP.GetTriggerConnectState(pins2, DSP_TRIGGER_START));

        VERBOSE(DSP.ConnectDUTTrigger(pins2, DSP_TRIGGER_START, DSP_TRIGGER_RISING));
        VERBOSE_CHECK_EQUAL(pins, CONNECT_ON, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_START));

        VERBOSE(DSP.DisconnectTrigger(pins, DSP_TRIGGER_START));
        VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_START));
    }

    ///////////////////////////////////////////////////////////////////////////
    // DSP_TRIGGER_MARKER_1
    if (1)
    {
        VERBOSE(DSP.DisconnectTrigger(pins, DSP_TRIGGER_MARKER_1));
        VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_MARKER_1));

        VERBOSE(DSP.ConnectDUTTrigger(pins1, DSP_TRIGGER_MARKER_1, DSP_TRIGGER_RISING));
        VERBOSE_CHECK_EQUAL(pins1, CONNECT_ON, DSP.GetTriggerConnectState(pins1, DSP_TRIGGER_MARKER_1));
        VERBOSE_CHECK_EQUAL(pins2, CONNECT_OFF, DSP.GetTriggerConnectState(pins2, DSP_TRIGGER_MARKER_1));

        VERBOSE(DSP.ConnectDUTTrigger(pins2, DSP_TRIGGER_MARKER_1, DSP_TRIGGER_RISING));
        VERBOSE_CHECK_EQUAL(pins, CONNECT_ON, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_MARKER_1));

        VERBOSE(DSP.DisconnectTrigger(pins, DSP_TRIGGER_MARKER_1));
        VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_MARKER_1));
    }

    ///////////////////////////////////////////////////////////////////////////
    // DSP_TRIGGER_MARKER_2
    if (1)
    {
        VERBOSE(DSP.DisconnectTrigger(pins, DSP_TRIGGER_MARKER_2));
        VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_MARKER_2));

        VERBOSE(DSP.ConnectDUTTrigger(pins1, DSP_TRIGGER_MARKER_2, DSP_TRIGGER_RISING));
        VERBOSE_CHECK_EQUAL(pins1, CONNECT_ON, DSP.GetTriggerConnectState(pins1, DSP_TRIGGER_MARKER_2));
        VERBOSE_CHECK_EQUAL(pins2, CONNECT_OFF, DSP.GetTriggerConnectState(pins2, DSP_TRIGGER_MARKER_2));

        VERBOSE(DSP.ConnectDUTTrigger(pins2, DSP_TRIGGER_MARKER_2, DSP_TRIGGER_RISING));
        VERBOSE_CHECK_EQUAL(pins, CONNECT_ON, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_MARKER_2));

        VERBOSE(DSP.DisconnectTrigger(pins, DSP_TRIGGER_MARKER_2));
        VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_MARKER_2));
    }

    ///////////////////////////////////////////////////////////////////////////
    // RF.ConnectTrigger()
    // DSP_TRIGGER_START
    if (1)
    {
        VERBOSE(RF.DisconnectTrigger(rfPin, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1)); // Adding ModulationMode and Tone uses DSP
        VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_START));

        VERBOSE(RF.ConnectTrigger(rfPin, DSP_TRIGGER_START, "SyncRef2_1", RF_MODULATION_I_Q, RF_TONE_1));
        VERBOSE(RF.Prepare());
        VERBOSE(RF.StartAWG(rfPin, RF_MODULATION_I_Q)); // Calls the DSP.ConnectTrigger() method and sets caches
        VERBOSE_CHECK_EQUAL(pins, CONNECT_ON, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_START));
        VERBOSE(RF.StopAWG(rfPin, RF_MODULATION_I_Q));

        VERBOSE(RF.DisconnectTrigger(rfPin, DSP_TRIGGER_START, RF_MODULATION_I_Q, RF_TONE_1));
        VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_START));
    }

    ///////////////////////////////////////////////////////////////////////////
    // DSP_TRIGGER_MARKER_1
    // The rfPin is connected as a DSP_TRIGGER_MARKER_1 on either the I or Q channel, which will
    // connect to the DSP pin defined in the RfConnectionMap in the unison_config after RF.StartAWG()
    // is called. AWG_1_P for I channel, and AWG_2_P for Q channel.
    if (1)
    {
        VERBOSE(RF.DisconnectTrigger(rfPin, DSP_TRIGGER_MARKER_1, RF_MODULATION_I, RF_TONE_1));
        VERBOSE(RF.DisconnectTrigger(rfPin, DSP_TRIGGER_MARKER_1, RF_MODULATION_Q, RF_TONE_1));
        VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_MARKER_1));

        VERBOSE(RF.ConnectTrigger(rfPin, DSP_TRIGGER_MARKER_1, "SyncRef2_2", RF_MODULATION_I, RF_TONE_1));
        VERBOSE(RF.Prepare());
        VERBOSE(RF.StartAWG(rfPin, RF_MODULATION_I_Q));
        VERBOSE_CHECK_EQUAL(pins1, CONNECT_ON,  DSP.GetTriggerConnectState(pins1, DSP_TRIGGER_MARKER_1));
        VERBOSE_CHECK_EQUAL(pins2, CONNECT_OFF, DSP.GetTriggerConnectState(pins2, DSP_TRIGGER_MARKER_1));
        VERBOSE(RF.StopAWG(rfPin, RF_MODULATION_I_Q));
        VERBOSE(RF.DisconnectTrigger(rfPin, DSP_TRIGGER_MARKER_1, RF_MODULATION_I, RF_TONE_1));

        VERBOSE(RF.ConnectTrigger(rfPin, DSP_TRIGGER_MARKER_1, "SyncRef2_2", RF_MODULATION_Q, RF_TONE_1));
        VERBOSE(RF.Prepare());
        VERBOSE(RF.StartAWG(rfPin, RF_MODULATION_I_Q));
        VERBOSE_CHECK_EQUAL(pins1, CONNECT_OFF,  DSP.GetTriggerConnectState(pins1, DSP_TRIGGER_MARKER_1));
        VERBOSE_CHECK_EQUAL(pins2, CONNECT_ON, DSP.GetTriggerConnectState(pins2, DSP_TRIGGER_MARKER_1));
        VERBOSE(RF.StopAWG(rfPin, RF_MODULATION_I_Q));
        VERBOSE(RF.DisconnectTrigger(rfPin, DSP_TRIGGER_MARKER_1, RF_MODULATION_Q, RF_TONE_1));

        VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_MARKER_1));
    }

    ///////////////////////////////////////////////////////////////////////////
    // DSP_TRIGGER_MARKER_2
    if (1)
    {
        VERBOSE(RF.DisconnectTrigger(rfPin, DSP_TRIGGER_MARKER_2, RF_MODULATION_I, RF_TONE_1));
        VERBOSE(RF.DisconnectTrigger(rfPin, DSP_TRIGGER_MARKER_2, RF_MODULATION_Q, RF_TONE_1));
        VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_MARKER_2));

        VERBOSE(RF.ConnectTrigger(rfPin, DSP_TRIGGER_MARKER_2, "SyncRef2_2", RF_MODULATION_I, RF_TONE_1));
        VERBOSE(RF.Prepare());
        VERBOSE(RF.StartAWG(rfPin, RF_MODULATION_I_Q));
        VERBOSE_CHECK_EQUAL(pins1, CONNECT_ON,  DSP.GetTriggerConnectState(pins1, DSP_TRIGGER_MARKER_2));
        VERBOSE_CHECK_EQUAL(pins2, CONNECT_OFF, DSP.GetTriggerConnectState(pins2, DSP_TRIGGER_MARKER_2));
        VERBOSE(RF.StopAWG(rfPin, RF_MODULATION_I_Q));
        VERBOSE(RF.DisconnectTrigger(rfPin, DSP_TRIGGER_MARKER_2, RF_MODULATION_I, RF_TONE_1));

        VERBOSE(RF.ConnectTrigger(rfPin, DSP_TRIGGER_MARKER_2, "SyncRef2_2", RF_MODULATION_Q, RF_TONE_1));
        VERBOSE(RF.Prepare());
        VERBOSE(RF.StartAWG(rfPin, RF_MODULATION_I_Q));
        VERBOSE_CHECK_EQUAL(pins1, CONNECT_OFF,  DSP.GetTriggerConnectState(pins1, DSP_TRIGGER_MARKER_2));
        VERBOSE_CHECK_EQUAL(pins2, CONNECT_ON, DSP.GetTriggerConnectState(pins2, DSP_TRIGGER_MARKER_2));
        VERBOSE(RF.StopAWG(rfPin, RF_MODULATION_I_Q));
        VERBOSE(RF.DisconnectTrigger(rfPin, DSP_TRIGGER_MARKER_2, RF_MODULATION_Q, RF_TONE_1));

        VERBOSE_CHECK_EQUAL(pins, CONNECT_OFF, DSP.GetTriggerConnectState(pins, DSP_TRIGGER_MARKER_2));
    }
}

///////////////////////////////////////////////////////////////////////////////
//
#if 1
TEST(MarkerTest)
{

    PrintTestName();

    PinML pins1 = "awg1";
    PinML pins2 = "awg2";
    PinML pins = pins1 + pins2;

    if (1)
    {
        DSP.Initialize(pins);

        VERBOSE(DSP.EnableMarker(pins1, DSP_MARKER_1));
        VERBOSE_CHECK_EQUAL(pins1, true, DSP.GetMarkerState(pins, DSP_MARKER_1));
        VERBOSE_CHECK_EQUAL(pins2, false, DSP.GetMarkerState(pins, DSP_MARKER_2));

        VERBOSE(DSP.EnableMarker(pins1, DSP_MARKER_2));
        VERBOSE_CHECK_EQUAL(pins1, true, DSP.GetMarkerState(pins, DSP_MARKER_1));
        VERBOSE_CHECK_EQUAL(pins2, true, DSP.GetMarkerState(pins, DSP_MARKER_2));

        VERBOSE(DSP.DisableMarker(pins1, DSP_MARKER_1));
        VERBOSE_CHECK_EQUAL(pins1, false, DSP.GetMarkerState(pins, DSP_MARKER_1));
        VERBOSE_CHECK_EQUAL(pins2, true, DSP.GetMarkerState(pins, DSP_MARKER_2));

        VERBOSE(DSP.DisableMarker(pins1, DSP_MARKER_2));
        VERBOSE_CHECK_EQUAL(pins1, false, DSP.GetMarkerState(pins, DSP_MARKER_1));
        VERBOSE_CHECK_EQUAL(pins2, false, DSP.GetMarkerState(pins, DSP_MARKER_2));

        DSP.EnableMarker(pins, DSP_MARKER_ALL);
        VERBOSE_CHECK_EQUAL(pins, true, DSP.GetMarkerState(pins, DSP_MARKER_1));

        DSP.DisableMarker(pins, DSP_MARKER_ALL);
        VERBOSE_CHECK_EQUAL(pins, false, DSP.GetMarkerState(pins, DSP_MARKER_1));

    }

    if (1)
    {
        PinML pins1 = "awg1";
        PinML pins2 = "awg2";
        PinML pins = pins1 + pins2;

        DSP.Initialize(pins);

        StringS waveName = "SourceWave";
        int numPoints = 100;

        FloatM1D wavedata(numPoints);
        for (int i = 0; i < numPoints; i++)
            wavedata[SITE_1][i] = (2 * (double) i / numPoints) - 1.0;  // ramp from -1 to 1

        VERBOSE(DSP.Connect(pins, DSP_TO_COAX1, DSP_MODE_SE));
        VERBOSE(DSP.SetTimeout(1.0));
        VERBOSE(DSP.DefineWaveform(waveName, pins));
        VERBOSE(DSP.SetSampleRate(waveName, 0.64e9));
        VERBOSE(DSP.SetLoopCount(waveName, 0));
        VERBOSE(DSP.SetRange(waveName, 1.0));
        VERBOSE(DSP.SetFilter(waveName, DSP_FILTER_BYPASS, 0.0));
        VERBOSE(DSP.LoadNormalizedWaveform(waveName, wavedata));

        UnsignedM2D markerData1 = makeM2D<UnsignedM2D, unsigned int>(pins.GetNumPins(), { 1, 11, 21, 33 });
        UnsignedM2D markerData2 = makeM2D<UnsignedM2D, unsigned int>(pins.GetNumPins(), { 2, 11, 23, 35, 37, 55 });

        VERBOSE_CHECK_EQUAL(pins, false, DSP.GetMarkerState(pins, DSP_MARKER_1));
        VERBOSE_CHECK_EQUAL(pins, false, DSP.GetMarkerState(pins, DSP_MARKER_2));

        VERBOSE(DSP.LoadMarkers(waveName, pins, DSP_MARKER_1, markerData1));
        VERBOSE(DSP.LoadMarkers(waveName, pins, DSP_MARKER_2, markerData2));

        VERBOSE(DSP.DeleteAllWaveforms());
    }
}
#endif

///////////////////////////////////////////////////////////////////////////////
//
TEST(GainTest)
{
    PrintTestName();
    PinML pins1 = "awg1";
    PinML pins2 = "awg2";
    PinML pins = pins1 + pins2;

    VERBOSE(DSP.SetGain(pins, 0.5, DSP_DIGITAL_GAIN));
    VERBOSE_CHECK_CLOSE(pins, 0.5, DSP.GetGain(pins, DSP_DIGITAL_GAIN), 0.001);

    VERBOSE(DSP.SetGain(pins, 0.4, DSP_ANALOG_GAIN));
    VERBOSE_CHECK_CLOSE(pins, 0.4, DSP.GetGain(pins, DSP_ANALOG_GAIN), 0.001);

    VERBOSE(DSP.SetGain(pins, 0.3, DSP_AUTO_GAIN));
    VERBOSE_CHECK_CLOSE(pins, 0.3, DSP.GetGain(pins, DSP_AUTO_GAIN), 0.001);

    VERBOSE(DSP.SetGain(pins, 0.5, DSP_DIGITAL_GAIN));
    VERBOSE_CHECK_CLOSE(pins, 0.0, DSP.GetGain(pins, DSP_AUTO_GAIN), 0.001);

    VERBOSE(DSP.SetGain(pins, 0.3, DSP_AUTO_GAIN));
    VERBOSE_CHECK_CLOSE(pins, 0.3, DSP.GetGain(pins, DSP_AUTO_GAIN), 0.001);

    VERBOSE(DSP.SetGain(pins, 0.4, DSP_ANALOG_GAIN));
    VERBOSE_CHECK_CLOSE(pins, 0.0, DSP.GetGain(pins, DSP_AUTO_GAIN), 0.001);

    VERBOSE(DSP.SetCommonModeOffset(pins, 0.5));
    VERBOSE_CHECK_CLOSE(pins, 0.5, DSP.GetCommonModeOffset(pins), 0.001);

}

///////////////////////////////////////////////////////////////////////////////
//
//| | void DefineComplexWaveform(const StringS &Waveform, const PinML &Pins);
//| | void DefineNullWaveform(const StringS &Waveform, const PinML &Pins, const FloatM &Frequency, const FloatM &Amplitude = 0.0, const FloatM &Phase = 0.0, const FloatM &Offset = 0.0);
//|*| void DefineRampWaveform(const StringS &Waveform, const PinML &Pins, const FloatM &StartLevel, const FloatM &StopLevel, const UnsignedM &Points);
//|*| void DefineSineWaveform(const StringS &Waveform, const PinML &Pins, const FloatM &Amplitude, const FloatM &Offset, const FloatM &Frequency, const FloatM &Phase, const UnsignedM &Points);
//|*| void DefineTriangleWaveform(const StringS &Waveform, const PinML &Pins, const FloatM &StartLevel, const FloatM &PeakLevel, const UnsignedM &Points);
//|*| void DefineWaveform(const StringS &Waveform, const PinML &Pins);
//|*| void DeleteAllWaveforms();
//|*| void DeleteWaveform(const StringS &Waveform);
//| | UnsignedM GetLoopCount(const StringS &Waveform);
//| | UnsignedM GetPoints(const StringS &Waveform);
//| | FloatM GetRampStartLevel(const StringS &Waveform);
//| | FloatM GetRampStopLevel(const StringS &Waveform);
//| | FloatM GetSineAmplitude(const StringS &Waveform);
//| | FloatM GetSineFrequency(const StringS &Waveform);
//| | FloatM GetSineOffset(const StringS &Waveform);
//| | FloatM GetSinePhase(const StringS &Waveform);
//| | FloatM GetTrianglePeakLevel(const StringS &Waveform);
//| | FloatM GetTriangleStartLevel(const StringS &Waveform);
//| | StringS1D GetWaveformNames(const PinM &Pin);
//| | DSPWaveformTypeS GetWaveformType(const StringS &Waveform);
//| | void LoadNormalizedWaveform(const StringS &Waveform, const FloatM1D &Data);
//| | void LoadNormalizedWaveform(const StringS &Waveform, const PinM &Pin, const FloatM1D &Data, const BoolS &Scaling = false);
//| | void LoadNormalizedWaveform(const StringS &Waveform, const PinML &Pin, const FloatM2D &Data, const BoolS &Scaling = false);
//| | void LoadNormalizedWaveform(const StringS &Waveform, const FloatM1D &Data, const BoolS &Scaling);
//| | void LoadWaveform(const StringS &Waveform);
//| | void LoadWaveform(const StringS &Waveform, const BoolS &Scaling);
//| | void LoadWaveform(const StringS &Waveform, const FloatM1D &Data);
//| | void LoadWaveform(const StringS &Waveform, const PinM &Pin, const FloatM1D &Data, const BoolS &Scaling = false);
//| | void LoadWaveform(const StringS &Waveform, const PinML &Pin, const FloatM2D &Data, const BoolS &Scaling = false);
//| | void LoadWaveform(const StringS &Waveform, const FloatM1D &Data, const BoolS &Scaling);
//| | void LoadWaveformFromFile(const StringS &Waveform, const StringS &Filename);
//| | void SetLoopCount(const StringS &Waveform, const UnsignedM &Count);
//| | void SetPoints(const StringS &Waveform, const UnsignedM &Samples);
//| | void SetStaticDCOutput(const PinML &Pins, const FloatM &Voltage);
//| | void SetStaticDCOutput(const PinML &Pins, const FloatM1D &Voltage);
//| | void SetStaticDCOutputOnStop(const PinML &Pins, const FloatM &Voltage);
//| | void SetStaticDCOutputOnStop(const PinML &Pins, const FloatM1D &Voltage);
//
TEST(WaveformTest)
{
    PrintTestName();
    PinML pins1 = "awg1";
    PinML pins2 = "awg2";
    PinML pins = pins1 + pins2;

    int numPoints = 32;

    VERBOSE(DSP.Connect(pins, DSP_TO_COAX1, DSP_MODE_SE));
    VERBOSE(DSP.SetTimeout(1.0));
    VERBOSE(DSP.SetGain(pins, 0.5, DSP_DIGITAL_GAIN));
    VERBOSE(DSP.SetGain(pins, 0.5, DSP_ANALOG_GAIN));
    VERBOSE(DSP.SetOffsetMode(pins, DSP_OFFSET_INTERNAL));
    VERBOSE(DSP.SetCommonModeOffset(pins, 0.1));
    VERBOSE(DSP.SetDUTImpedance(pins, 50.0));

    // Sine waveform
    if (1)
    {
        StringS waveName = "sine";

        VERBOSE(DSP.DefineSineWaveform(waveName, pins, 1, 0, 1e9, 0, numPoints));
        VERBOSE(DSP.SetSampleRate(waveName, 0.64e9));
        VERBOSE(DSP.SetLoopCount(waveName, 0));
        VERBOSE(DSP.SetRange(waveName, 1.0));
        VERBOSE(DSP.SetFilter(waveName, DSP_FILTER_BYPASS, 0.0));
        VERBOSE(DSP.LoadWaveform(waveName));
        VERBOSE(DSP.LoadWaveform(waveName,true));
        VERBOSE(DSP.DeleteWaveform(waveName));
    }

    // Triangle waveform
    if (1)
    {
        StringS waveName = "triangle";
        VERBOSE(DSP.DefineTriangleWaveform(waveName, pins, 0, 0.5, numPoints));
        VERBOSE(DSP.SetSampleRate(waveName, 0.64e9));
        VERBOSE(DSP.SetLoopCount(waveName, 0));
        VERBOSE(DSP.SetRange(waveName, 1.0));
        VERBOSE(DSP.SetFilter(waveName, DSP_FILTER_BYPASS, 0.0));
        VERBOSE(DSP.LoadWaveform(waveName));
        VERBOSE(DSP.LoadWaveform(waveName,true));
        VERBOSE(DSP.DeleteWaveform(waveName));
    }

    // Ramp waveform
    if (1)
    {
        StringS waveName = "ramp";

        VERBOSE(DSP.DefineRampWaveform(waveName, pins, -2, 2, numPoints));
        VERBOSE(DSP.SetSampleRate(waveName, 0.64e9));
        VERBOSE(DSP.SetLoopCount(waveName, 0));
        VERBOSE(DSP.SetRange(waveName, 1.0));
        VERBOSE(DSP.SetFilter(waveName, DSP_FILTER_BYPASS, 0.0));
        VERBOSE(DSP.LoadWaveform(waveName));
        VERBOSE(DSP.LoadWaveform(waveName,true));
        VERBOSE(DSP.DeleteWaveform(waveName));
    }
    // Arbitrary waveform
    if (1)
    {
        StringS waveName = "ramp";
        const FloatM2D waveData = mkRamp(pins, -0.9, 0.9, numPoints);

        VERBOSE(DSP.DefineWaveform(waveName, pins));
        VERBOSE(DSP.SetSampleRate(waveName, 0.64e9));
        VERBOSE(DSP.SetLoopCount(waveName, 0));
        VERBOSE(DSP.SetRange(waveName, 1.0));
        VERBOSE(DSP.SetFilter(waveName, DSP_FILTER_BYPASS, 0.0));
        VERBOSE(DSP.LoadNormalizedWaveform(waveName, waveData[0]));
        VERBOSE(DSP.LoadNormalizedWaveform(waveName, waveData[0], true));
        VERBOSE(DSP.DeleteWaveform(waveName));
    }

    // Arbitrary waveform
    if (1)
    {
        StringS waveName = "ramp";
        const FloatM2D waveData = mkRamp(pins, -0.9, 0.9, numPoints);

        VERBOSE(DSP.DefineWaveform(waveName, pins));
        VERBOSE(DSP.SetSampleRate(waveName, 0.64e9));
        VERBOSE(DSP.SetLoopCount(waveName, 0));
        VERBOSE(DSP.SetRange(waveName, 1.0));
        VERBOSE(DSP.SetFilter(waveName, DSP_FILTER_BYPASS, 0.0));
        VERBOSE(DSP.LoadNormalizedWaveform(waveName, pins, waveData));
        VERBOSE(DSP.LoadNormalizedWaveform(waveName, pins, waveData, true));
        VERBOSE(DSP.DeleteWaveform(waveName));
    }

    // Arbitrary waveform
    if (1)
    {
        StringS waveName = "ramp";
        const FloatM2D waveData = mkRamp(pins, -2.9, 2.9, numPoints);

        VERBOSE(DSP.DefineWaveform(waveName, pins));
        VERBOSE(DSP.SetSampleRate(waveName, 0.64e9));
        VERBOSE(DSP.SetLoopCount(waveName, 0));
        //VERBOSE(DSP.SetRange(waveName, 1.0));
        VERBOSE(DSP.SetFilter(waveName, DSP_FILTER_BYPASS, 0.0));
        VERBOSE(DSP.LoadWaveform(waveName, pins, waveData));
        VERBOSE(DSP.LoadWaveform(waveName, pins, waveData, true));
        VERBOSE(DSP.DeleteWaveform(waveName));
    }

    if (1)
    {
        PinML pins = "p1";
        RF.Initialize(RF_INITIALIZE_FULL);

        FloatM1D iarray, qarray;

        FloatS Fs = 8.0e+08;
        int numPoints = 32;
        iarray = mkSine(pins, 0, 1.0, 0.0, numPoints)[0];
        qarray = mkTriangle(pins, -1, 1, numPoints)[0];

        StringS RfSetup = "Setup1";

        VERBOSE(RF.DefineSetup(RfSetup, pins, RF_SOURCE_MOD, RF_EXTERNAL));
        VERBOSE(RF.ResolveSetup(RfSetup));
        VERBOSE(RF.SelectSetup(RfSetup));

        VERBOSE(RF.DefineWaveform("RF1", pins, Fs, 500e6, RF_MODULATION_I_Q, RF_TONE_1));
        VERBOSE(RF.LoadWaveform("RF1", iarray, qarray, false, RF_TONE_1));
        VERBOSE(RF.SelectWaveform("RF1", pins, RF_MODULATION_I_Q, RF_TONE_1));
        VERBOSE(RF.SetSource(pins, 0.0, 8e9));
        VERBOSE(RF.ConnectAWG(pins, RF_MODULATION_I_Q, RF_TONE_1));
        VERBOSE(RF.Prepare());
        VERBOSE(RF.StartAWG(pins, RF_MODULATION_I_Q));
        VERBOSE(RF.StopAWG(pins, RF_MODULATION_I_Q));
        VERBOSE(RF.DeleteSetup(RfSetup));

        BREAKPOINT("AfterTest", 1);
    }

    if (1)
    {
        PinML pins = "p1";
        RF.Initialize(RF_INITIALIZE_FULL);

        FloatM1D iarray, qarray;

        FloatS Fs = 8.0e+08;
        int numPoints = 32;
        iarray = mkSine(pins, 0, 1.0, 0.0, numPoints)[0];
        qarray = mkTriangle(pins, -1, 1, numPoints)[0];

        StringS RfSetup = "Setup1";

        VERBOSE(RF.DefineSetup(RfSetup, pins, RF_SOURCE_MOD, RF_EXTERNAL));
        VERBOSE(RF.ResolveSetup(RfSetup));
        VERBOSE(RF.SelectSetup(RfSetup));

        VERBOSE(RF.DefineSineWaveform("RF2", pins, Fs, 1e3, 0, RF_MODULATION_I));
        VERBOSE(RF.DefineSineWaveform("RF2", pins, Fs, 1e3, M_PI/2, RF_MODULATION_Q));
        VERBOSE(RF.LoadWaveform("RF2", RF_TONE_1));

        VERBOSE(RF.SelectWaveform("RF2", pins, RF_MODULATION_I_Q, RF_TONE_1));
        VERBOSE(RF.SetSource(pins, 0.0, 8e9));
        VERBOSE(RF.ConnectAWG(pins, RF_MODULATION_I_Q, RF_TONE_1));
        VERBOSE(RF.Prepare());
        VERBOSE(RF.StartAWG(pins, RF_MODULATION_I_Q));
        VERBOSE(RF.StopAWG(pins, RF_MODULATION_I_Q));
        VERBOSE(RF.DeleteSetup(RfSetup));

        BREAKPOINT("AfterTest", 1);
    }

    // Delete All waveforms
    if (1)
    {

        int numPoints = 32;
        vector<StringS> waveNames = { "wave1", "wave2", "wave3" };
        const FloatM2D waveData = mkRamp(pins, -0.9, 0.9, numPoints);
        for (auto it = waveNames.begin(); it != waveNames.end(); ++it)
        {
            auto waveName = *it;
            VERBOSE(DSP.DefineWaveform(waveName, pins));
            VERBOSE(DSP.SetSampleRate(waveName, 0.64e9));
            VERBOSE(DSP.LoadNormalizedWaveform(waveName, pins, waveData));
            VERBOSE(DSP.Select(waveName, pins));
            VERBOSE(DSP.Prepare());
        }
        VERBOSE(DSP.DeleteAllWaveforms());
    }
}

///////////////////////////////////////////////////////////////////////////////
//
TEST(BasicTest)
{
    PrintTestName();

    PinML pins1 = "awg1";
    PinML pins2 = "awg2";
    PinML pins3 = "awg3";
    PinML pins = pins1 + pins2;


    if (1)
    {
        int numPoints = 128;

        StringS waveName = "ramp";
        const FloatM2D waveData = mkRamp(pins, -1, 2, numPoints);

        VERBOSE(DSP.Initialize(pins));
        VERBOSE(DSP.Connect(pins, DSP_TO_COAX1, DSP_MODE_SE));
        VERBOSE(DSP.DefineWaveform(waveName, pins));
        VERBOSE(DSP.SetSampleRate(waveName, 0.64e9));
        VERBOSE(DSP.LoadNormalizedWaveform(waveName, pins, waveData));
        VERBOSE(DSP.Select(waveName, pins));

        VERBOSE(DSP.SetGain(pins, 0.2, DSP_AUTO_GAIN));
        VERBOSE(DSP.Prepare());

        VERBOSE(DSP.SetGain(pins, 1.0, DSP_DIGITAL_GAIN));
        VERBOSE(DSP.Select(waveName, pins));
        VERBOSE(DSP.Prepare());

        VERBOSE(DSP.Start(pins));
        VERBOSE(DSP.Stop(pins));
        VERBOSE(DSP.Disconnect(pins, DSP_TO_COAX1));
        VERBOSE(DSP.DeleteWaveform(waveName));


    }


    if (1)
    {
        int numPoints = 128;

        StringS waveName = "ramp";
        const FloatM2D waveData = mkRamp(pins, -2, 2, numPoints);

        VERBOSE(DSP.Initialize(pins));
        VERBOSE(DSP.Connect(pins, DSP_TO_COAX1, DSP_MODE_SE));

        VERBOSE(DSP.DefineWaveform(waveName, pins));
        VERBOSE(DSP.SetSampleRate(waveName, 0.64e9));
        VERBOSE(DSP.SetLoopCount(waveName, 0));
        VERBOSE(DSP.SetRange(waveName, 1.0));
        VERBOSE(DSP.SetFilter(waveName, DSP_FILTER_BYPASS, 0.0));
        VERBOSE(DSP.LoadNormalizedWaveform(waveName, pins, waveData));

        VERBOSE(DSP.ConnectDUTTrigger(pins1, DSP_TRIGGER_MARKER_1, DSP_TRIGGER_RISING));
        VERBOSE(DSP.ConnectDUTTrigger(pins2, DSP_TRIGGER_MARKER_2, DSP_TRIGGER_RISING));
        VERBOSE(DSP.SetSampleRate(waveName, 10e6));
        VERBOSE(DSP.SetLoopCount(waveName, 0));  // continuous
        VERBOSE(DSP.SetRange(waveName, 1.0));  // ignored
        VERBOSE(DSP.SetGain(pins, 0.4, DSP_ANALOG_GAIN));
        VERBOSE(DSP.SetGain(pins, 1.0, DSP_DIGITAL_GAIN));
        VERBOSE(DSP.SetCommonModeOffset(pins, 0.3));
        VERBOSE(DSP.SetFilter("IWaveform", DSP_FILTER_BYPASS, 0.0));  // should pass through
        VERBOSE(DSP.SetDUTImpedance(pins, 50.0));  // should pass through
        VERBOSE(DSP.Select(waveName, pins));

        UnsignedM2D markerData1 = makeM2D<UnsignedM2D, unsigned int>(pins.GetNumPins(), { 1, 11, 21, 33 });
        UnsignedM2D markerData2 = makeM2D<UnsignedM2D, unsigned int>(pins.GetNumPins(), { 2, 11, 23, 35, 37, 55 });

        VERBOSE(DSP.LoadMarkers(waveName, pins, DSP_MARKER_1, markerData1));
        VERBOSE(DSP.LoadMarkers(waveName, pins, DSP_MARKER_2, markerData2));

        VERBOSE(DSP.Prepare());
        VERBOSE(DSP.Start(pins));
        VERBOSE(DSP.Stop(pins));
        VERBOSE(DSP.Disconnect(pins, DSP_TO_COAX1));
        VERBOSE(DSP.DeleteWaveform(waveName));
    }

    if (1)
    {
        PinML pins= "awg1";
        StringS waveName = "ramp";
        int points = 1024;

        FloatM2D waveData = mkRamp(pins, -1, 1, points); // ramp from -1 to 1
        VERBOSE(DSP.Connect(pins, DSP_TO_COAX1, DSP_MODE_SE));
        VERBOSE(DSP.SetTimeout(1.0));
        VERBOSE(DSP.DefineWaveform(waveName, pins));
        VERBOSE(DSP.SetSampleRate(waveName, 0.64e9));
        VERBOSE(DSP.SetLoopCount(waveName, 0));
        VERBOSE(DSP.SetRange(waveName, 1.0));
        VERBOSE(DSP.SetGain(pins, 0.5, DSP_DIGITAL_GAIN));
        VERBOSE(DSP.SetGain(pins, 0.4, DSP_ANALOG_GAIN));
        VERBOSE(DSP.SetOffsetMode(pins, DSP_OFFSET_INTERNAL));
        VERBOSE(DSP.SetCommonModeOffset(pins, 0.1));
        VERBOSE(DSP.SetFilter(waveName, DSP_FILTER_BYPASS, 0.0));
        VERBOSE(DSP.SetDUTImpedance(pins, 50.0));
        VERBOSE(DSP.LoadNormalizedWaveform(waveName, waveData[0]));
        VERBOSE(DSP.Select(waveName, pins));
        VERBOSE(DSP.Prepare());
        VERBOSE(DSP.Start(pins));
        VERBOSE(DSP.Stop(pins));
        VERBOSE(DSP.Disconnect(pins, DSP_TO_COAX1));
        VERBOSE(DSP.DeleteWaveform(waveName));
    }
}

///////////////////////////////////////////////////////////////////////////////
//  Tests the maximum number of SyncLines for the K/S AWG connected to MMW_SLOT 
//  (8 lines) in the PAx/DMDx testers.
TEST(SyncLineTestPositive)
{
    PrintTestName();

    UnitTestSetupObjects setupObjects("SyncTable1");
}

///////////////////////////////////////////////////////////////////////////////
// APIs that used in GDT
TEST(Miscellaneous)
{
    PrintTestName();

    if (1)
    {
        PinML pins1 = "awg1";
        PinML pins2 = "awg2";
        PinML pins3 = "awg3";
        PinML pins = pins1 + pins2;

        DSPFilterTypeM1D filterType(pins.GetNumPins());
        UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("dsp")->GetProperty(UTL_DSP_PR_FILTER, pins, filterType);
        VERBOSE_CHECK_EQUAL(pins, DSP_FILTER_LOW_PASS, filterType);

        FloatM1D filterFreq(pins.GetNumPins());
        UTL_DRIVER_MANAGER::GetDriverManager()->GetPropertyManager("dsp")->GetProperty(UTL_DSP_PR_FILTER_FREQUENCY, pins, filterFreq);
        VERBOSE_CHECK_CLOSE(pins, 5.04e8, filterFreq, 1e-12);
    }

    if (1)
    {
        PinML pins = "p1";
        RF.Initialize(RF_INITIALIZE_FULL);

        FloatM1D iarray, qarray;

        FloatS Fs = 8.0e+08;
        int numPoints = 32;
        iarray = mkSine(pins, 0, 1.0, 0.0, numPoints)[0];
        qarray = mkTriangle(pins, -1, 1, numPoints)[0];

        StringS waveName = "2%$0RF1";
        StringS RfSetup = "Setup1";

        VERBOSE(RF.DefineSetup(RfSetup, pins, RF_SOURCE_MOD, RF_EXTERNAL));
        VERBOSE(RF.ResolveSetup(RfSetup));
        VERBOSE(RF.SelectSetup(RfSetup));

        VERBOSE(RF.DefineWaveform(waveName, pins, Fs, 500e6, RF_MODULATION_I_Q, RF_TONE_1));
        VERBOSE(RF.LoadWaveform(waveName, iarray, qarray, false, RF_TONE_1));
        VERBOSE(RF.SelectWaveform(waveName, pins, RF_MODULATION_I_Q, RF_TONE_1));
        VERBOSE(RF.SetSource(pins, 0.0, 8e9));
        VERBOSE(RF.ConnectAWG(pins, RF_MODULATION_I_Q, RF_TONE_1));
        VERBOSE(RF.Prepare());

        VERBOSE_CHECK_CLOSE(pins, 0, RF.GetAWGCarrier(pins, RF_MODULATION_I_Q, RF_TONE_1), 1e-12);
        VERBOSE_CHECK_EQUAL(pins, 1, RF.GetAWGInterpolationRatio(pins, RF_MODULATION_I_Q, RF_TONE_1, RF_HW_INTERPOLATION));
        VERBOSE_CHECK_EQUAL(pins, 1, RF.GetAWGInterpolationRatio(pins, RF_MODULATION_I_Q, RF_TONE_1, RF_SW_INTERPOLATION));
        VERBOSE_CHECK_CLOSE(pins, 1.08e9, RF.GetAWGConverterRate(pins, RF_MODULATION_I_Q, RF_TONE_1), 1e-12);

        VERBOSE(RF.StartAWG(pins, RF_MODULATION_I_Q));
        VERBOSE(RF.StopAWG(pins, RF_MODULATION_I_Q));
        VERBOSE(RF.DeleteWaveform(waveName));
        VERBOSE(RF.DeleteSetup(RfSetup));

        BREAKPOINT("AfterTest", 1);
    }
}

///////////////////////////////////////////////////////////////////////////////
//
TEST(Cleanup)
{
}
