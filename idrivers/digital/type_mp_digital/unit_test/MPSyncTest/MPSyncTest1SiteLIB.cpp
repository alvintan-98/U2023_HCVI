// Copyright (C) LTX-Credence Corporation 2013-2015
//               ALL RIGHTS RESERVED

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif
#include <Unison.h>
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
        if (tolerance <  0.0) tolerance = -tolerance;
        else if (tolerance == 0.0) tolerance = def;
    }
    return toleranceM;
}

//------------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0))); // no load board
}

//------------------------------------------------------------------------------
TEST(MPTestSyncPatBurst)
{
    TestMsg tm("MPTestSyncPatBurst");
    DisplayEvents("Test entry");

    UnitTestSetupObjects setupObjects("TestGroupSync_MP1ToDsp__0", "MaskTiming", "MaskLevels", "Levels0", "PatternSetup_MP1ToDsp", "SyncTable_MP1ToDsp");
    CHECK(setupObjects.Valid());

    // Constants
    StringS const BurstName("PatternBurst_MP1ToDsp");
    StringS const sinehf("sinehfPatBurst");
    StringS const capturehf("capturehfPatBurst");
    StringS const sync1("SyncRow_MP1ToDsp_1");
    StringS const sync2("SyncRow_MP1ToDsp_2");

    UnsignedM ExpectedCycleCount(5960);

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
    int cycles(8);
    FloatM const rate(pointsAwg * frequency / cycles);
    FloatM pointsPerCycle(pointsDig / cycles + 0.5);

    // Variables
    UnsignedM CycleCount;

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

    // Connect src triggers
    DIGITAL.ConnectSyncRefs(BurstName);    
    DIGITAL.ConnectSyncRefs(BurstName); // A second connect for same burst should be silently ignored.

    // Connect dest triggers
    DSP.ConnectTrigger(awgPins, DSP_TRIGGER_START, sync1, DSP_TRIGGER_FALLING);
    DSP.ConnectTrigger(digPins, DSP_TRIGGER_START, sync2, DSP_TRIGGER_FALLING);

    // Connect
    DIGITAL.Connect("PinGroupSyncSrc", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveState("PinGroupSyncSrc", DIGITAL_DRV_STATE_LOW);

    // Start DSP without executing the pattern
    DisplayEvents("Before DSP.Start - expect timeout");
    Breakpoint("BPSyncPat_01");
    DSP.Start(dspPins);
    Breakpoint("BPSyncPat_02");

    // Verify that it times out.
    DSP.SetTimeout(2.0);
    CHECK_EQUAL(!IsSim(), DSP.Wait(digPins));
    DSP.Stop(dspPins);

    // Start DSP with executing the pattern
    DisplayEvents("Before DSP.Start - expect no timeout");
    DSP.Start(dspPins);
    Breakpoint("BPSyncPat_03");

    DIGITAL.SetTimeout(2.0);

    // Execute pattern with sync1 to awg and sync2 to dig
    DisplayEvents("Before DIGITAL.TestPattern");
    CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(BurstName, false, TM_PASS));
    DisplayEvents("After DIGITAL.TestPattern");
    Breakpoint("BPSyncPat_04");

    // Verify that it does not time out.
    CHECK_EQUAL(false, DSP.Wait(digPins));
    DSP.Stop(dspPins);
    Breakpoint("BPSyncPat_05");

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    CHECK_EQUAL(ExpectedCycleCount, CycleCount);

    // Read captured samples
    FloatM2D datas = UTL_VOID;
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

    // Re-execute pattern with sync1 to awg and sync2 to dig
    DSP.Start(dspPins);
    DisplayEvents("Before DIGITAL.TestPattern");
    CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(BurstName, false, TM_PASS));
    DisplayEvents("After DIGITAL.TestPattern");
    Breakpoint("BPSyncPat_06");

    CHECK_EQUAL(false, DSP.Wait(digPins));
    DSP.Stop(dspPins);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    CHECK_EQUAL(ExpectedCycleCount, CycleCount);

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
    Breakpoint("BPSyncPat_07");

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

    // Execute pattern with sync1 to awg and dig
    DSP.ConnectTrigger(dspPins, DSP_TRIGGER_START, sync1, DSP_TRIGGER_RISING);

    DSP.Start(dspPins);
    DisplayEvents("Before DIGITAL.TestPattern");
    CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(BurstName, false, TM_PASS));
    DisplayEvents("After DIGITAL.TestPattern");
    Breakpoint("BPSyncPat_08");

    CHECK_EQUAL(false, DSP.Wait(digPins));
    DSP.Stop(dspPins);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    CHECK_EQUAL(ExpectedCycleCount, CycleCount);

    // Read captured samples
    datas = UTL_VOID;
    DSP.ReadWaveform(capturehf, digPins, datas, FloatM2D(UTL_VOID));
    if (IsDebug())
        std::cout << "captured data START AWG-Sync1 DIG-Sync1: " << capturehf << " " << datas << std::endl;
    // fft processing on N-1 cycles
    for (int idx = 0; idx < numDigPins; ++idx) {
        // check first samples represents awg settling time
        for (int sdx = 3; sdx; --sdx)
            CHECK_CLOSE(datas[idx][0], datas[idx][sdx], getTolerance(datas[idx][0] * 0.2, 1e-2)); // 20%

        FloatM1D resultfft(MATH.DFTHarmonics(datas[idx].Slice(pointsPerCycle, pointsDig - 1), frequency, rate, numHarms));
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

    // DIGITAL.GetSyncRefs
    StringS1D BurstSyncRefs = DIGITAL.GetSyncRefs (BurstName);
    CHECK(BurstSyncRefs.GetSize() == 2);
    CHECK_EQUAL(BurstSyncRefs[0], "SyncRow_MP1ToDsp_1");
    CHECK_EQUAL(BurstSyncRefs[1], "SyncRow_MP1ToDsp_2");

    if(IsEUT()) {
        // DIGITAL.GetSyncRefPinInfo is not supported but no fault will be set.
        DigitalSyncRefInfoStruct syncInfo;

        syncInfo = DIGITAL.GetSyncRefPinInfo(sync1);
        CHECK(!syncInfo.TriggerPin.Valid());
        CHECK(!syncInfo.ClockPin.Valid());

        syncInfo = DIGITAL.GetSyncRefPinInfo(sync2);
        CHECK(!syncInfo.TriggerPin.Valid());
        CHECK(!syncInfo.ClockPin.Valid());
    }

    // Disconnect SyncRefs
    DIGITAL.DisconnectSyncRefs();
    DIGITAL.DisconnectSyncRefs(); // A second disconnect request should be silently ignored.

    // Disconnect DSP
    DSP.Disconnect(dspPins, (IsLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT);
    DSP.DisconnectTrigger(dspPins, DSP_TRIGGER_START);
    DSP.DeleteAllWaveforms();

    DisplayEvents("Test exit");
}

//------------------------------------------------------------------------------
TEST(MPTestSyncNoTriggers)
{
    TestMsg tm("MPTestSyncNoTriggers");
    DisplayEvents("Test entry");

    UnitTestSetupObjects setupObjects("TestGroupSync_NoTriggers__0", "MaskTiming", "MaskLevels", "Levels0", "PatternSetup_NoTriggers", "SyncTable_MP1ToDsp");
    CHECK(setupObjects.Valid());

    // Constants
    StringS const BurstNameNoTriggers("PatternBurst_NoTriggers");
    StringS const sinehf("sinehfPatBurst");
    StringS const capturehf("capturehfPatBurst");
    StringS const sync1("SyncRow_MP1ToDsp_1");
    StringS const sync2("SyncRow_MP1ToDsp_2");

    PinML const awgPins("PinGroupAwgPins");
    PinML const digPins("PinGroupDigPins");
    PinML const dspPins("PinGroupDspPins");

    FloatM const range(1.5);
    FloatM frequency(10e3);
    FloatM phase(0.0);
    FloatM amplitude(1.0);
    FloatM offsetDc(-0.5);
    FloatM pointsAwg(1024.0);
    FloatM pointsDig(2048.0);
    int cycles(8);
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

    // Connect src triggers
    DIGITAL.ConnectSyncRefs(BurstNameNoTriggers);    

    if(IsEUT()) {
        // This should generate an error. We don't need to see that in the HUT
        // Connect dest triggers
        DSP.ConnectTrigger(awgPins, DSP_TRIGGER_START, sync1, DSP_TRIGGER_FALLING);
        DSP.ConnectTrigger(digPins, DSP_TRIGGER_START, sync2, DSP_TRIGGER_FALLING);
    }

    // Connect
    DIGITAL.Connect("PinGroupSyncSrc", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveState("PinGroupSyncSrc", DIGITAL_DRV_STATE_LOW);

    // Start DSP with executing the pattern with no triggers
    DSP.Start(dspPins);

    // Execute pattern with no triggers
    DIGITAL.SetTimeout(2.0);
    DisplayEvents("Before DIGITAL.TestPattern");
    CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(BurstNameNoTriggers, false, TM_PASS));
    DisplayEvents("After DIGITAL.TestPattern");

    // Verify that it does not time out.
    DSP.SetTimeout(2.0);
    CHECK_EQUAL(false, DSP.Wait(digPins));

    DSP.Stop(dspPins);

    UnsignedM ExpectedCycleCount(5960);
    UnsignedM CycleCount;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    CHECK_EQUAL(ExpectedCycleCount, CycleCount);

    // Disconnect SyncRefs
    DIGITAL.DisconnectSyncRefs();

    // Disconnect DSP
    DSP.Disconnect(dspPins, (IsLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT);
    DSP.DisconnectTrigger(dspPins, DSP_TRIGGER_START);
    DSP.DeleteAllWaveforms();

    DisplayEvents("Test exit");
}

//------------------------------------------------------------------------------
TEST(MPTestSyncPattern)
{
    TestMsg tm("MPTestSyncPattern");
    DisplayEvents("Test entry");

    UnitTestSetupObjects setupObjects("TestGroupSync_MP1ToDsp__0", "MaskTiming", "MaskLevels", "Levels0", "PatternSetup_MP1ToDsp", "SyncTable_MP1ToDsp");
    CHECK(setupObjects.Valid());

    // Constants
    StringS const PatternName("Pattern_MP1ToDsp"); // Use Pattern instead of PatternBurst

    StringS const sinehf("sinehfPattern");
    StringS const capturehf("capturehfPattern");
    StringS const sync1("SyncRow_MP1ToDsp_1");
    StringS const sync2("SyncRow_MP1ToDsp_2");

    PinML const awgPins("PinGroupAwgPins");
    PinML const digPins("PinGroupDigPins");
    PinML const dspPins("PinGroupDspPins");

    FloatM const range(1.5);
    FloatM frequency(10e3);
    FloatM phase(0.0);
    FloatM amplitude(1.0);
    FloatM offsetDc(-0.5);
    FloatM pointsAwg(1024.0);
    FloatM pointsDig(2048.0);
    int cycles(8);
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

    // Connect src triggers
    DIGITAL.ConnectSyncRefs(PatternName);    

    // Connect dest triggers
    DSP.ConnectTrigger(awgPins, DSP_TRIGGER_START, sync1, DSP_TRIGGER_FALLING);
    DSP.ConnectTrigger(digPins, DSP_TRIGGER_START, sync2, DSP_TRIGGER_FALLING);

    // Connect
    DIGITAL.Connect("PinGroupSyncSrc", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveState("PinGroupSyncSrc", DIGITAL_DRV_STATE_LOW);

    // Start DSP with executing the pattern
    DSP.Start(dspPins);

    // Execute pattern with sync1 to awg and sync2 to dig
    DIGITAL.SetTimeout(2.0);
    DisplayEvents("Before DIGITAL.TestPattern");
    CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(PatternName, false, TM_PASS));
    DisplayEvents("After DIGITAL.TestPattern");

    // Verify that it does not time out.
    CHECK_EQUAL(false, DSP.Wait(digPins));
    DSP.Stop(dspPins);
    
    UnsignedM ExpectedCycleCount(5960);
    UnsignedM CycleCount;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    CHECK_EQUAL(ExpectedCycleCount, CycleCount);

    // Disconnect SyncRefs
    DIGITAL.DisconnectSyncRefs();

    // Disconnect DSP
    DSP.Disconnect(dspPins, (IsLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT);
    DSP.DisconnectTrigger(dspPins, DSP_TRIGGER_START);
    DSP.DeleteAllWaveforms();

    DisplayEvents("Test exit");
}

//------------------------------------------------------------------------------
TEST(MPTestSyncNegConnect)
{
    TestMsg tm("MPTestSyncNegConnect");

    if(!IsEUT())
        return;

    UnitTestSetupObjects setupObjects("TestGroupSyncNegConnect__0", "MaskTiming", "MaskLevels", "Levels0", "PatternSetupNegConnect", "SyncTableNegConnect");
    CHECK(setupObjects.Valid());

    // Constants
    StringS const BurstName1("PatternBurstNegConnect1");
    StringS const BurstName2("PatternBurstNegConnect2");
    StringS const PatternName1("PatternNegConnect1");
    StringS const PatternName2("PatternNegConnect2");

    // Connect SyncRefs with burst
    DIGITAL.ConnectSyncRefs(BurstName1);

    // Connect SyncRefs with a different burst without a disconnect. expect error.
    DIGITAL.ConnectSyncRefs(BurstName2);

    // Disconnect SyncRefs
    DIGITAL.DisconnectSyncRefs();

    // Connect SyncRefs with burst
    DIGITAL.ConnectSyncRefs(BurstName1);

    // Execute pattern with connected burst. expect pass
    DIGITAL.TestPattern(BurstName1, false, TM_PASS);

    // Use incorrect burst. expect error for each statement
    DIGITAL.TestPattern(BurstName2, false, TM_FAIL);
    DIGITAL.StartPattern(BurstName2);
    DIGITAL.ExecutePattern(BurstName2);
    DIGITAL.CaptureFailCycles("PinGroupSyncSrc", BurstName2, 1, DIGITAL_PACK_BY_CYCLE, 1, 10);
    DIGITAL.CaptureAllCycles ("PinGroupSyncSrc", BurstName2, 1, DIGITAL_PACK_BY_CYCLE, 1, 10);

    // Disconnect SyncRefs
    DIGITAL.DisconnectSyncRefs();

    // Should be OK after disconnect
    DIGITAL.TestPattern(BurstName2, false, TM_PASS);
    DIGITAL.StartPattern(BurstName2);
    DIGITAL.ExecutePattern(BurstName2);
    DIGITAL.CaptureFailCycles("PinGroupSyncSrc", BurstName2, 1, DIGITAL_PACK_BY_CYCLE, 1, 10);
    DIGITAL.CaptureAllCycles ("PinGroupSyncSrc", BurstName2, 1, DIGITAL_PACK_BY_CYCLE, 1, 10);

    // Connect SyncRefs with pattern
    DIGITAL.ConnectSyncRefs(PatternName1);

    // Connect SyncRefs with a different pattern without a disconnect. expect error.
    DIGITAL.ConnectSyncRefs(PatternName2);

    // Disconnect SyncRefs
    DIGITAL.DisconnectSyncRefs();

    // Connect SyncRefs with pattern
    DIGITAL.ConnectSyncRefs(PatternName1);

    // Execute pattern with connected pattern. expect pass
    DIGITAL.TestPattern(PatternName1, false, TM_PASS);

    // Use incorrect pattern. expect error for each statement
    DIGITAL.TestPattern(PatternName2, false, TM_FAIL);
    DIGITAL.StartPattern(PatternName2);
    DIGITAL.ExecutePattern(PatternName2);
    DIGITAL.CaptureFailCycles("PinGroupSyncSrc", PatternName2, 1, DIGITAL_PACK_BY_CYCLE, 1, 10);
    DIGITAL.CaptureAllCycles ("PinGroupSyncSrc", PatternName2, 1, DIGITAL_PACK_BY_CYCLE, 1, 10);

    // Disconnect SyncRefs
    DIGITAL.DisconnectSyncRefs();

    // Should be OK after disconnect
    DIGITAL.TestPattern(PatternName2, false, TM_PASS);
    DIGITAL.StartPattern(PatternName2);
    DIGITAL.ExecutePattern(PatternName2);
    DIGITAL.CaptureFailCycles("PinGroupSyncSrc", PatternName2, 1, DIGITAL_PACK_BY_CYCLE, 1, 10);
    DIGITAL.CaptureAllCycles ("PinGroupSyncSrc", PatternName2, 1, DIGITAL_PACK_BY_CYCLE, 1, 10);
}

//------------------------------------------------------------------------------
TEST(MPTestSyncIllegalCalls)
{
    TestMsg tm("MPTestSyncIllegalCalls");

    if(!IsEUT())
        return;

    // Validity checked by SysSyncReference.
    {  UnitTestSetupObjects setupObjects("SyncTableIllegalGlobalFlag"); CHECK(setupObjects.Valid() == false); }
    {  UnitTestSetupObjects setupObjects("SyncTableIllegalGroupID");    CHECK(setupObjects.Valid() == false); }
    {  UnitTestSetupObjects setupObjects("SyncTableMissingDestPin");    CHECK(setupObjects.Valid() == false); }
    {  UnitTestSetupObjects setupObjects("SyncTableMissingSrcPin");     CHECK(setupObjects.Valid() == false); }
    {  UnitTestSetupObjects setupObjects("SyncTableTooManySrcPins");    CHECK(setupObjects.Valid() == false); }

    // Validity not checked by SysSyncReference.
    UnitTestSetupObjects setupObjects("SyncTableIllegalSrcPin");
    CHECK(setupObjects.Valid());

    // Expect "Attempt made to perform unsupported ConnectSyncRefTrigger ..."
    DIGITAL.ConnectSyncRefTrigger("SyncRowIllegalSrcPin", "PinMp0", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
}
