// Copyright (C) LTX-Credence Corporation 2013
//               ALL RIGHTS RESERVED

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif
#include <UTLDMDHelpers.h>
#include <dev/UTLDigitalSupport.h>
#include <testerbus/manager/TesterBusIf.h>
#include <unit_test/LtxUtso.h>

//----------------------------------------------------------------------------
class TestMsg 
{
public:
    TestMsg(const char* msg) : _msg(msg) {
        std::cout << "-----------------------------" << std::endl;
        std::cout << "Entering TEST(" << _msg << ")" << std::endl;
    }

    ~TestMsg() {
        std::cout << "Exiting  TEST(" << _msg << ")" << std::endl;
    }
private:
    const char* _msg;
};

//----------------------------------------------------------------------------
bool IsDebug() {
    static bool debug = !!::getenv("DIGITAL_DEBUG");
    return debug;
}

//----------------------------------------------------------------------------
bool IsLoopback() {
    static bool loopback = !::getenv("MW_DEBUG_2DUT");
    return loopback;
}

//----------------------------------------------------------------------------
bool IsSim() {
    static bool isSim = LTXC::Core::TesterBusIf().isSimMode();
    return isSim;
}

//----------------------------------------------------------------------------
bool IsEUT()
{
    static bool eut(UTL::SYS.GetProgramFileName().Length() == 0);
    return eut;
}

//----------------------------------------------------------------------------
void DisplayEvents(const char *msg)
{
    if(IsDebug()) {
        std::cout << "-- displayEvents " << msg << std::endl;
        LTXC::Core::TesterBusIf().displayEvents(std::cout); // PHX only
    }
}

//----------------------------------------------------------------------------
void Breakpoint (const char* BPName)
{
    if (RunTime.BreakpointActive(BPName)) {
        StringS UserStr = "At Breakpoint: ";
        UserStr += BPName;
        RunTime.Breakpoint(BPName, UserStr);
    }
}

//--------------------------------------------------------------------------
// Tolerance must be unsigned value
FloatM getTolerance(FloatM toleranceM /* make copy here */, double def) 
{
    for (SiteIter str(ActiveSites.Begin()); !str.End(); ++str) {
        FloatSRef tolerance(toleranceM[*str]);
        if (tolerance <  0.0)
            tolerance = -tolerance;
        else if (tolerance == 0.0)
            tolerance = def;
    }
    return toleranceM;
}

//----------------------------------------------------------------------------
TEST(PHXTestSyncPinToDsp2S)
{
    TestMsg tm("PHXTestSyncPinToDsp2S");
    DisplayEvents("Test entry");

    UnitTestSetupObjects setupObjects("TestGroupSyncPinToDsp2S__0", "MaskTiming", "MaskLevels", "Levels1", "PatternSetupPinToDsp2S", "SyncTablePinToDsp2S");
    CHECK(setupObjects.Valid());

    // Constants
    StringS const BurstName("PatternBurstPinToDsp2S");
    StringS const sinehf("sinehfPin");
    StringS const capturehf("capturehfPin");
    StringS const sync1("SyncRowDspPin1");
    StringS const sync2("SyncRowDspPin2");

    PinML const awgPins("PinGroupAwgPins");
    PinML const digPins("PinGroupDigPins");
    PinML const dspPins("PinGroupDspPins");

    int numDigPins(digPins.GetNumPins());
    FloatM const range(1.5);
    FloatM frequency(10e3);
    FloatM phase(0.0);
    FloatM amplitude(1.0);
    FloatM amplitudeX2(2*amplitude);
    FloatM offsetDc(-0.5);
    FloatM offsetDcX2(2*offsetDc);
    FloatM pointsAwg(1024.0);
    FloatM pointsDig(2048.0);
    IntS numHarms(5);
    int cycles(10);
    FloatM const rate(pointsAwg * frequency / cycles);

    // Setup DSP
    DSP.Initialize(dspPins);
    DSP.SetResolution(dspPins, DSP_RESOLUTION_HS); // must always be set 1st
    DSP.SetDUTImpedance(digPins, 0.0); // default is 50Ohm, do not use impedance here.
    DSP.Connect(dspPins, (IsLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT, DSP_MODE_DIFF);

    // Setup AWG
    DSP.DefineSineWaveform(sinehf, awgPins, amplitude, offsetDc, frequency, phase, pointsAwg);
    DSP.SetRange(sinehf, range);
    DSP.SetLoopCount(sinehf, 0);
    DSP.LoadWaveform(sinehf);
    DSP.SetFilter(sinehf, DSP_FILTER_LOW_PASS, frequency * 2);

    // Setup DIG
    DSP.DefineWaveform(capturehf, digPins);
    DSP.SetSampleRate(capturehf, rate);
    DSP.SetPoints(capturehf, pointsDig);
    DSP.SetRange(capturehf, range);
    DSP.SetFilter(capturehf, DSP_FILTER_BYPASS, 0.0);

    // Prepare
    DSP.Select(sinehf, awgPins);
    DSP.Select(capturehf, digPins);
    DSP.Prepare();

    // Connect src trigger
    DIGITAL.ConnectSyncRefTrigger(sync2, "P031", DIGITAL_CMP_VOH, EDGE_FALLING/*EDGE_RISING*/, DIGITAL_TRIGGER_PULSE);

    // Connect dest trigger
    DSP.ConnectTrigger(digPins, DSP_TRIGGER_START, sync2, DSP_TRIGGER_FALLING);

    // Connect
    DIGITAL.Connect("PinGroupSyncSrc", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveState("PinGroupSyncSrc", DIGITAL_DRV_STATE_LOW);

    // Start DSP without executing the pattern
    DSP.Start(dspPins);

    // Verify that it times out.
    DSP.SetTimeout(2.0);
    CHECK_EQUAL(!IsSim(), DSP.Wait(digPins));
    DSP.Stop(dspPins);

    // Start DSP with executing the pattern
    DSP.Start(dspPins);

    // Execute pattern with cpu sync to awg and sync2 to dig
    DIGITAL.SetTimeout(2.0);
    DisplayEvents("Before DIGITAL.TestPattern");
    CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(BurstName, false, TM_PASS));
    DisplayEvents("After DIGITAL.TestPattern");
    Breakpoint("BPSyncPinToDsp2S");

    // Verify that it does not time out.
    CHECK_EQUAL(false, DSP.Wait(digPins));
    DSP.Stop(dspPins);

    // Read captured samples
    FloatM2D datas = UTL_VOID;
    DSP.ReadWaveform(capturehf, digPins, datas, FloatM2D(UTL_VOID));
    if (IsDebug())
      std::cout << "captured data START AWG-CPU   DIG-Sync2: " << capturehf << " " << datas << std::endl;
    // fft processing
    for (int idx = 0; idx < numDigPins; ++idx) {
        FloatM1D resultfft(MATH.DFTHarmonics(datas[idx], frequency, rate, numHarms));
        FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
        if (IsDebug() || snr < 45.0) {
            std::cout << "fft results: pin " << digPins[idx]
                      << "\n  DC       = " << resultfft[2]
                      << "\n  RMS      = " << resultfft[0]
                      << "\n  noise    = " << resultfft[1]
                      << "\n  SNR (dB) = " << snr;
            for (int idx = numHarms; idx >= 2; --idx)
                std::cout << "\n  Harm" << idx << " = " << resultfft[idx * 3];
            std::cout << std::endl;
        }

        if(!IsSim()) {
            CHECK_CLOSE(offsetDcX2, resultfft[2], getTolerance(offsetDcX2 * 0.2, 1e-2)); // 20%
            CHECK_CLOSE(amplitudeX2, resultfft[0], getTolerance(amplitudeX2 * 0.2, 1e-2)); // 20%
            CHECK(snr >= 45.0);
            for (int ndx = numHarms; ndx >= 2; --ndx)
                CHECK(resultfft[ndx * 3] <= resultfft[1]);
        }
    }

    // Re-execute pattern with cpu sync to awg and sync2 to dig
    DSP.Start(dspPins);
    DisplayEvents("Before DIGITAL.TestPattern");
    CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(BurstName, false, TM_PASS));
    DisplayEvents("After  DIGITAL.TestPattern");
    CHECK_EQUAL(false, DSP.Wait(digPins));
    DSP.Stop(dspPins);

    // Read captured samples
    datas = UTL_VOID;
    DSP.ReadWaveform(capturehf, digPins, datas, FloatM2D(UTL_VOID));
    if (IsDebug())
        std::cout << "captured data START AWG-Sync1 DIG-Sync2: " << capturehf << " " << datas << std::endl;
    // fft processing
    for (int idx = 0; idx < numDigPins; ++idx) {
        FloatM1D resultfft(MATH.DFTHarmonics(datas[idx], frequency, rate, numHarms));
        FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
        if (IsDebug() || snr < 45.0) {
            std::cout << "fft results: pin " << digPins[idx]
                      << "\n  DC       = " << resultfft[2]
                      << "\n  RMS      = " << resultfft[0]
                      << "\n  noise    = " << resultfft[1]
                      << "\n  SNR (dB) = " << snr;
            for (int idx = numHarms; idx >= 2; --idx)
                std::cout << "\n  Harm" << idx << " = " << resultfft[idx * 3];
            std::cout << std::endl;
        }

        if(!IsSim()) {
            CHECK_CLOSE(offsetDcX2, resultfft[2], getTolerance(offsetDcX2 * 0.2, 1e-2)); // 20%
            CHECK_CLOSE(amplitudeX2, resultfft[0], getTolerance(amplitudeX2 * 0.2, 1e-2)); // 20%
            CHECK(snr >= 45.0);
            for (int ndx = numHarms; ndx >= 2; --ndx)
                CHECK(resultfft[ndx * 3] <= resultfft[1]);
        }
    }

    // Execute without sync
    DSP.DisconnectTrigger(dspPins, DSP_TRIGGER_START);
    DSP.Start(dspPins);
    CHECK_EQUAL(false, DSP.Wait(digPins));
    DSP.Stop(dspPins);

    // Read captured samples
    datas = UTL_VOID;
    DSP.ReadWaveform(capturehf, digPins, datas, FloatM2D(UTL_VOID));
    if (IsDebug())
        std::cout << "captured data START AWG-CPU   DIG-CPU  : " << capturehf << " " << datas << std::endl;
    // fft processing
    for (int idx = 0; idx < numDigPins; ++idx) {
        FloatM1D resultfft(MATH.DFTHarmonics(datas[idx], frequency, rate, numHarms));
        FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
        if (IsDebug() || snr < 45.0) {
            std::cout << "fft results: pin " << digPins[idx]
                      << "\n  DC       = " << resultfft[2]
                      << "\n  RMS      = " << resultfft[0]
                      << "\n  noise    = " << resultfft[1]
                      << "\n  SNR (dB) = " << snr;
            for (int idx = numHarms; idx >= 2; --idx)
                std::cout << "\n  Harm" << idx << " = " << resultfft[idx * 3];
            std::cout << std::endl;
        }

        if(!IsSim()) {
            CHECK_CLOSE(offsetDcX2, resultfft[2], getTolerance(offsetDcX2 * 0.2, 1e-2)); // 20%
            CHECK_CLOSE(amplitudeX2, resultfft[0], getTolerance(amplitudeX2 * 0.2, 1e-2)); // 20%
            CHECK(snr >= 45.0);
            for (int ndx = numHarms; ndx >= 2; --ndx)
                CHECK(resultfft[ndx * 3] <= resultfft[1]);
        }
    }

    // Re-execute pattern with cpu sync to awg and sync2 to dig
    DSP.ConnectTrigger(digPins, DSP_TRIGGER_START, sync2, DSP_TRIGGER_RISING);
    DSP.Start(dspPins);
    DisplayEvents("Before DIGITAL.TestPattern");
    CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(BurstName, false, TM_PASS));
    DisplayEvents("After  DIGITAL.TestPattern");
    CHECK_EQUAL(false, DSP.Wait(digPins));
    DSP.Stop(dspPins);

    // Read captured samples
    datas = UTL_VOID;
    DSP.ReadWaveform(capturehf, digPins, datas, FloatM2D(UTL_VOID));
    if (IsDebug())
        std::cout << "captured data START AWG-CPU   DIG-Sync2: " << capturehf << " " << datas << std::endl;
    // fft processing
    for (int idx = 0; idx < numDigPins; ++idx) {
        FloatM1D resultfft(MATH.DFTHarmonics(datas[idx], frequency, rate, numHarms));
        FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
        if (IsDebug() || snr < 45.0) {
            std::cout << "fft results: pin " << digPins[idx]
                      << "\n  DC       = " << resultfft[2]
                      << "\n  RMS      = " << resultfft[0]
                      << "\n  noise    = " << resultfft[1]
                      << "\n  SNR (dB) = " << snr;
            for (int idx = numHarms; idx >= 2; --idx)
                std::cout << "\n  Harm" << idx << " = " << resultfft[idx * 3];
            std::cout << std::endl;
        }

        if(!IsSim()) {
            CHECK_CLOSE(offsetDcX2, resultfft[2], getTolerance(offsetDcX2 * 0.2, 1e-2)); // 20%
            CHECK_CLOSE(amplitudeX2, resultfft[0], getTolerance(amplitudeX2 * 0.2, 1e-2)); // 20%
            CHECK(snr >= 45.0);
            for (int ndx = numHarms; ndx >= 2; --ndx)
                CHECK(resultfft[ndx * 3] <= resultfft[1]);
        }
    }

    // Disconnect
    DSP.DisconnectTrigger(digPins, DSP_TRIGGER_START);
    DIGITAL.DisconnectSyncRef(sync2);

    // Sync1 on P030 is a shared digital trigger across all sites
    // The purpose of this test is to ensure digital triggers always fire
    Sites SavedSites = ActiveSites;
    // serialize sites and run trigger tests
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        // disable site
        RunTime.SetActiveSites(*siteItr);
        DIGITAL.ConnectSyncRefTrigger(sync1, "P030", DIGITAL_CMP_VOH, EDGE_FALLING/*EDGE_RISING*/, DIGITAL_TRIGGER_PULSE);
        DSP.ConnectTrigger(digPins, DSP_TRIGGER_START, sync1, DSP_TRIGGER_RISING);
        DSP.Start(dspPins);

        DisplayEvents("Before DIGITAL.TestPattern");
        DIGITAL.TestPattern(BurstName, false, TM_PASS);
        DisplayEvents("After DIGITAL.TestPattern");

        CHECK_EQUAL(false, DSP.Wait(digPins));
        DSP.Stop(dspPins);
        // disconnect
        DSP.DisconnectTrigger(digPins, DSP_TRIGGER_START);

        DisplayEvents("Before DIGITAL.DisconnectSyncRef");
        DIGITAL.DisconnectSyncRef(sync1);
        DisplayEvents("After DIGITAL.DisconnectSyncRef");

        // Read captured samples
        datas = UTL_VOID;
        DSP.ReadWaveform(capturehf, digPins, datas, FloatM2D(UTL_VOID));
        if (IsDebug())
            std::cout << "captured data START AWG-CPU   DIG-Sync1: " << capturehf << " " << datas << std::endl;
        for (int idx = 0; idx < numDigPins; ++idx) {
            // fft processing
            FloatM1D resultfft(MATH.DFTHarmonics(datas[idx], frequency, rate, numHarms));
            FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
            if (IsDebug() || snr < 45.0) {
                std::cout << "fft results: pin " << digPins[idx]
                          << "\n  DC       = " << resultfft[2]
                          << "\n  RMS      = " << resultfft[0]
                          << "\n  noise    = " << resultfft[1]
                          << "\n  SNR (dB) = " << snr;
                for (int idx = numHarms; idx >= 2; --idx)
                    std::cout << "\n  Harm" << idx << " = " << resultfft[idx * 3];
                std::cout << std::endl;
            }

            if(!IsSim()) {
                CHECK_CLOSE(offsetDcX2, resultfft[2], getTolerance(offsetDcX2 * 0.2, 1e-2)); // 20%
                CHECK_CLOSE(amplitudeX2, resultfft[0], getTolerance(amplitudeX2 * 0.2, 1e-2)); // 20%
                CHECK(snr >= 45.0);
                for (int ndx = numHarms; ndx >= 2; --ndx)
                    CHECK(resultfft[ndx * 3] <= resultfft[1]);
            }
        }
    }
    
    // restore sites
    RunTime.SetActiveSites(SavedSites);
    
    // Disconnect SyncRefs
    DisplayEvents("Before DIGITAL.DisconnectSyncRefs");
    DIGITAL.DisconnectSyncRefs();
    DisplayEvents("After DIGITAL.DisconnectSyncRefs");

    // Disconnect DSP
    DSP.Disconnect(dspPins, (IsLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT);
    DSP.DeleteAllWaveforms();

    DisplayEvents("Test exit");
}

//------------------------------------------------------------------------------
TEST(PHXTestSyncPatToDsp2S)
{
    TestMsg tm("PHXTestSyncPatToDsp2S");
    DisplayEvents("Test entry");

    UnitTestSetupObjects setupObjects("TestGroupSyncPatToDsp2S__0", "MaskTiming", "MaskLevels", "Levels1", "PatternSetupPatToDsp2S", "SyncTablePatToDsp2S");
    CHECK(setupObjects.Valid());

    // Constants
    StringS const BurstName("PatternBurstPatToDsp2S");
    StringS const sinehf("sinehfPin");
    StringS const capturehf("capturehfPin");
    StringS const sync1("SyncRowDspPat1");
    StringS const sync2("SyncRowDspPat2");

    PinML const awgPins("PinGroupAwgPins");
    PinML const digPins("PinGroupDigPins");
    PinML const dspPins("PinGroupDspPins");

    int numDigPins(digPins.GetNumPins());
    FloatM const range(1.5);
    FloatM frequency(10e3);
    FloatM phase(0.0);
    FloatM amplitude(1.0);
    FloatM amplitudeX2(2*amplitude);
    FloatM offsetDc(-0.5);
    FloatM offsetDcX2(2*offsetDc);
    FloatM pointsAwg(1024.0);
    FloatM pointsDig(2048.0);
    IntS numHarms(5);
    int cycles(10);
    FloatM const rate(pointsAwg * frequency / cycles);

    // Setup DSP
    DSP.Initialize(dspPins);
    DSP.SetResolution(dspPins, DSP_RESOLUTION_HS); // must always be set 1st
    DSP.SetDUTImpedance(digPins, 0.0); // default is 50Ohm, do not use impedance here.
    DSP.Connect(dspPins, (IsLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT, DSP_MODE_DIFF);

    // Setup AWG
    DSP.DefineSineWaveform(sinehf, awgPins, amplitude, offsetDc, frequency, phase, pointsAwg);
    DSP.SetRange(sinehf, range);
    DSP.SetLoopCount(sinehf, 0);
    DSP.LoadWaveform(sinehf);
    DSP.SetFilter(sinehf, DSP_FILTER_LOW_PASS, frequency * 2);

    // Setup DIG
    DSP.DefineWaveform(capturehf, digPins);
    DSP.SetSampleRate(capturehf, rate);
    DSP.SetPoints(capturehf, pointsDig);
    DSP.SetRange(capturehf, range);
    DSP.SetFilter(capturehf, DSP_FILTER_BYPASS, 0.0);

    // Prepare
    DSP.Select(sinehf, awgPins);
    DSP.Select(capturehf, digPins);
    DSP.Prepare();

    // Connect src trigger
    DIGITAL.ConnectSyncRefs(BurstName);

    // Connect dest trigger
    DSP.ConnectTrigger(digPins, DSP_TRIGGER_START, sync2, DSP_TRIGGER_FALLING);

    // Connect
    DIGITAL.Connect("PinGroupSyncSrc", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveState("PinGroupSyncSrc", DIGITAL_DRV_STATE_LOW);

    // Start DSP without executing the pattern
    DSP.Start(dspPins);

    // Verify that it times out.
    DSP.SetTimeout(2.0);
    CHECK_EQUAL(!IsSim(), DSP.Wait(digPins));
    DSP.Stop(dspPins);

    // Start DSP with executing the pattern
    DSP.Start(dspPins);

    // Execute pattern with cpu sync to awg and sync2 to dig
    DIGITAL.SetTimeout(2.0);
    DisplayEvents("Before DIGITAL.TestPattern");
    CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(BurstName, false, TM_PASS));
    DisplayEvents("After DIGITAL.TestPattern");
    Breakpoint("BPSyncPat2Dsp2S");

    // Verify that it does not time out.
    CHECK_EQUAL(false, DSP.Wait(digPins));
    DSP.Stop(dspPins);

    // Read captured samples
    FloatM2D datas = UTL_VOID;
    DSP.ReadWaveform(capturehf, digPins, datas, FloatM2D(UTL_VOID));
    if (IsDebug())
      std::cout << "captured data START AWG-CPU   DIG-Sync2: " << capturehf << " " << datas << std::endl;
    // fft processing
    for (int idx = 0; idx < numDigPins; ++idx) {
        FloatM1D resultfft(MATH.DFTHarmonics(datas[idx], frequency, rate, numHarms));
        FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
        if (IsDebug() || snr < 45.0) {
            std::cout << "fft results: pin " << digPins[idx]
                      << "\n  DC       = " << resultfft[2]
                      << "\n  RMS      = " << resultfft[0]
                      << "\n  noise    = " << resultfft[1]
                      << "\n  SNR (dB) = " << snr;
            for (int idx = numHarms; idx >= 2; --idx)
                std::cout << "\n  Harm" << idx << " = " << resultfft[idx * 3];
            std::cout << std::endl;
        }

        if(!IsSim()) {
            CHECK_CLOSE(offsetDcX2, resultfft[2], getTolerance(offsetDcX2 * 0.2, 1e-2)); // 20%
            CHECK_CLOSE(amplitudeX2, resultfft[0], getTolerance(amplitudeX2 * 0.2, 1e-2)); // 20%
            CHECK(snr >= 45.0);
            for (int ndx = numHarms; ndx >= 2; --ndx)
                CHECK(resultfft[ndx * 3] <= resultfft[1]);
        }
    }

    // Re-execute pattern with cpu sync to awg and sync2 to dig
    DSP.Start(dspPins);
    DisplayEvents("Before DIGITAL.TestPattern");
    CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(BurstName, false, TM_PASS));
    DisplayEvents("After DIGITAL.TestPattern");
    CHECK_EQUAL(false, DSP.Wait(digPins));
    DSP.Stop(dspPins);

    // Read captured samples
    datas = UTL_VOID;
    DSP.ReadWaveform(capturehf, digPins, datas, FloatM2D(UTL_VOID));
    if (IsDebug())
        std::cout << "captured data START AWG-Sync1 DIG-Sync2: " << capturehf << " " << datas << std::endl;
    // fft processing
    for (int idx = 0; idx < numDigPins; ++idx) {
        FloatM1D resultfft(MATH.DFTHarmonics(datas[idx], frequency, rate, numHarms));
        FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
        if (IsDebug() || snr < 45.0) {
            std::cout << "fft results: pin " << digPins[idx]
                      << "\n  DC       = " << resultfft[2]
                      << "\n  RMS      = " << resultfft[0]
                      << "\n  noise    = " << resultfft[1]
                      << "\n  SNR (dB) = " << snr;
            for (int idx = numHarms; idx >= 2; --idx)
                std::cout << "\n  Harm" << idx << " = " << resultfft[idx * 3];
            std::cout << std::endl;
        }

        if(!IsSim()) {
            CHECK_CLOSE(offsetDcX2, resultfft[2], getTolerance(offsetDcX2 * 0.2, 1e-2)); // 20%
            CHECK_CLOSE(amplitudeX2, resultfft[0], getTolerance(amplitudeX2 * 0.2, 1e-2)); // 20%
            CHECK(snr >= 45.0);
            for (int ndx = numHarms; ndx >= 2; --ndx)
                CHECK(resultfft[ndx * 3] <= resultfft[1]);
        }
    }

    // Execute without sync
    DSP.DisconnectTrigger(dspPins, DSP_TRIGGER_START);
    DSP.Start(dspPins);
    CHECK_EQUAL(false, DSP.Wait(digPins));
    DSP.Stop(dspPins);

    // Read captured samples
    datas = UTL_VOID;
    DSP.ReadWaveform(capturehf, digPins, datas, FloatM2D(UTL_VOID));
    if (IsDebug())
        std::cout << "captured data START AWG-CPU   DIG-CPU  : " << capturehf << " " << datas << std::endl;
    // fft processing
    for (int idx = 0; idx < numDigPins; ++idx) {
        FloatM1D resultfft(MATH.DFTHarmonics(datas[idx], frequency, rate, numHarms));
        FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
        if (IsDebug() || snr < 45.0) {
            std::cout << "fft results: pin " << digPins[idx]
                      << "\n  DC       = " << resultfft[2]
                      << "\n  RMS      = " << resultfft[0]
                      << "\n  noise    = " << resultfft[1]
                      << "\n  SNR (dB) = " << snr;
            for (int idx = numHarms; idx >= 2; --idx)
                std::cout << "\n  Harm" << idx << " = " << resultfft[idx * 3];
            std::cout << std::endl;
        }

        if(!IsSim()) {
            CHECK_CLOSE(offsetDcX2, resultfft[2], getTolerance(offsetDcX2 * 0.2, 1e-2)); // 20%
            CHECK_CLOSE(amplitudeX2, resultfft[0], getTolerance(amplitudeX2 * 0.2, 1e-2)); // 20%
            CHECK(snr >= 45.0);
            for (int ndx = numHarms; ndx >= 2; --ndx)
                CHECK(resultfft[ndx * 3] <= resultfft[1]);
        }
    }

    // Re-execute pattern with cpu sync to awg and sync2 to dig
    DSP.ConnectTrigger(digPins, DSP_TRIGGER_START, sync2, DSP_TRIGGER_RISING);
    DSP.Start(dspPins);
    DisplayEvents("Before DIGITAL.TestPattern");
    CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(BurstName, false, TM_PASS));
    DisplayEvents("After DIGITAL.TestPattern");
    CHECK_EQUAL(false, DSP.Wait(digPins));
    DSP.Stop(dspPins);

    // Read captured samples
    datas = UTL_VOID;
    DSP.ReadWaveform(capturehf, digPins, datas, FloatM2D(UTL_VOID));
    if (IsDebug())
        std::cout << "captured data START AWG-CPU   DIG-Sync2: " << capturehf << " " << datas << std::endl;
    // fft processing
    for (int idx = 0; idx < numDigPins; ++idx) {
        FloatM1D resultfft(MATH.DFTHarmonics(datas[idx], frequency, rate, numHarms));
        FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
        if (IsDebug() || snr < 45.0) {
            std::cout << "fft results: pin " << digPins[idx]
                      << "\n  DC       = " << resultfft[2]
                      << "\n  RMS      = " << resultfft[0]
                      << "\n  noise    = " << resultfft[1]
                      << "\n  SNR (dB) = " << snr;
            for (int idx = numHarms; idx >= 2; --idx)
                std::cout << "\n  Harm" << idx << " = " << resultfft[idx * 3];
            std::cout << std::endl;
        }

        if(!IsSim()) {
            CHECK_CLOSE(offsetDcX2, resultfft[2], getTolerance(offsetDcX2 * 0.2, 1e-2)); // 20%
            CHECK_CLOSE(amplitudeX2, resultfft[0], getTolerance(amplitudeX2 * 0.2, 1e-2)); // 20%
            CHECK(snr >= 45.0);
            for (int ndx = numHarms; ndx >= 2; --ndx)
                CHECK(resultfft[ndx * 3] <= resultfft[1]);
        }
    }

    // Disconnect
    DSP.DisconnectTrigger(digPins, DSP_TRIGGER_START);

    DisplayEvents("Before DIGITAL.DisconnectSyncRefs");
    DIGITAL.DisconnectSyncRefs();
    DisplayEvents("After DIGITAL.DisconnectSyncRefs");

    // Sync1 on P030 is a shared digital trigger across all sites
    // The purpose of this test is to ensure digital triggers always fire
    Sites SavedSites = ActiveSites;
    // serialize sites and run trigger tests
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        // disable site
        RunTime.SetActiveSites(*siteItr);
        DIGITAL.ConnectSyncRefs(BurstName);
        DSP.ConnectTrigger(digPins, DSP_TRIGGER_START, sync1, DSP_TRIGGER_RISING);
        DSP.Start(dspPins);
        DisplayEvents("Before DIGITAL.TestPattern");
        DIGITAL.TestPattern(BurstName, false, TM_PASS);
        DisplayEvents("After DIGITAL.TestPattern");
        CHECK_EQUAL(false, DSP.Wait(digPins));
        DSP.Stop(dspPins);
        // disconnect
        DSP.DisconnectTrigger(digPins, DSP_TRIGGER_START);
        DisplayEvents("Before DIGITAL.DisconnectSyncRefs");
        DIGITAL.DisconnectSyncRefs();
        DisplayEvents("After DIGITAL.DisconnectSyncRefs");

        // Read captured samples
        datas = UTL_VOID;
        DSP.ReadWaveform(capturehf, digPins, datas, FloatM2D(UTL_VOID));
        if (IsDebug())
            std::cout << "captured data START AWG-CPU   DIG-Sync1: " << capturehf << " " << datas << std::endl;
        for (int idx = 0; idx < numDigPins; ++idx) {
            // fft processing
            FloatM1D resultfft(MATH.DFTHarmonics(datas[idx], frequency, rate, numHarms));
            FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
            if (IsDebug() || snr < 45.0) {
                std::cout << "fft results: pin " << digPins[idx]
                          << "\n  DC       = " << resultfft[2]
                          << "\n  RMS      = " << resultfft[0]
                          << "\n  noise    = " << resultfft[1]
                          << "\n  SNR (dB) = " << snr;
                for (int idx = numHarms; idx >= 2; --idx)
                    std::cout << "\n  Harm" << idx << " = " << resultfft[idx * 3];
                std::cout << std::endl;
            }

            if(!IsSim()) {
                CHECK_CLOSE(offsetDcX2, resultfft[2], getTolerance(offsetDcX2 * 0.2, 1e-2)); // 20%
                CHECK_CLOSE(amplitudeX2, resultfft[0], getTolerance(amplitudeX2 * 0.2, 1e-2)); // 20%
                CHECK(snr >= 45.0);
                for (int ndx = numHarms; ndx >= 2; --ndx)
                    CHECK(resultfft[ndx * 3] <= resultfft[1]);
            }
        }
    }
    
    // restore sites
    RunTime.SetActiveSites(SavedSites);
    
    // Disconnect SyncRefs
    DisplayEvents("Before DIGITAL.DisconnectSyncRefs");
    DIGITAL.DisconnectSyncRefs();
    DisplayEvents("After DIGITAL.DisconnectSyncRefs");

    // Disconnect DSP
    DSP.Disconnect(dspPins, (IsLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT);
    DSP.DeleteAllWaveforms();

    DisplayEvents("Test exit");
}
