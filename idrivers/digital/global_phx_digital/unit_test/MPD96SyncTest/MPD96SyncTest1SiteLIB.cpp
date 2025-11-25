// Copyright (C) LTX-Credence Corporation 2013-2015
//               ALL RIGHTS RESERVED

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif
#include <Unison.h>
#include <UTLErrorHandlerSA.hxx>
#include "mtplib/ev_iostream.hxx"
#include "include/UTLErrorHandlerEnum.hxx"
#include "include/statement_id.h"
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
    static bool debug = !!::getenv("MPD96_SYNC_DEBUG");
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

//------------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0))); // no load board
}

//------------------------------------------------------------------------------
TEST(MPD96TestSyncPatBurst)
{
    TestMsg tm("MPD96TestSyncPatBurst");
    DisplayEvents("Test entry");
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("TestGroupSync_MP1_D96_ToDsp", "MaskTiming", "MaskLevels", "Levels0", "PatternSetup_MP1_D96_ToDsp", "SyncTable_MP1_D96_ToDsp");
    CHECK(setupObjects.Valid());

    // Constants
    StringS const BurstName("PatternBurst_MP1_D96_ToDsp");
    StringS const sinehf("sinehfPatBurst");
    StringS const capturehf("capturehfPatBurst");
    StringS const sync1("SR01");
    StringS const sync2("SR09");

    UnsignedM ExpectedCycleCount(47640);

    PinML const awgPins("PinGroupAwg");
    PinML const digPins("PinGroupDig");
    PinML const dspPins("PinGroupDsp");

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

    // Execute pattern with sync1 to awg and sync2 to dig
    DIGITAL.SetTimeout(2.0);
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
    CHECK(BurstSyncRefs.GetSize() == 9);
    CHECK_EQUAL(BurstSyncRefs[0], "SR01");
    CHECK_EQUAL(BurstSyncRefs[1], "SR02");
    CHECK_EQUAL(BurstSyncRefs[2], "SR03");
    CHECK_EQUAL(BurstSyncRefs[3], "SR04");
    CHECK_EQUAL(BurstSyncRefs[4], "SR05");
    CHECK_EQUAL(BurstSyncRefs[5], "SR06");
    CHECK_EQUAL(BurstSyncRefs[6], "SR07");
    CHECK_EQUAL(BurstSyncRefs[7], "SR08");
    CHECK_EQUAL(BurstSyncRefs[8], "SR09");
    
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
TEST(MPD96TestSyncNoTriggers)
{
    TestMsg tm("MPD96TestSyncNoTriggers");
    DisplayEvents("Test entry");
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("TestGroupSync_MP1_D96_NoTriggers", "MaskTiming", "MaskLevels", "Levels0", "PatternSetup_MP1_D96_NoTriggers", "SyncTable_MP1_D96_NoTriggers");
    CHECK(setupObjects.Valid());

    // Constants
    StringS const BurstNameNoTriggers("PatternBurst_MP1_D96_NoTriggers");
    StringS const sinehf("sinehfPatBurst");
    StringS const capturehf("capturehfPatBurst");
    StringS const sync1("SyncRow_MP1_D96_ToDsp_1");
    StringS const sync2("SyncRow_MP1_D96_ToDsp_2");

    PinML const awgPins("PinGroupAwg");
    PinML const digPins("PinGroupDig");
    PinML const dspPins("PinGroupDsp");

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

    // Connect dest triggers
    DSP.ConnectTrigger(awgPins, DSP_TRIGGER_START, sync1, DSP_TRIGGER_FALLING);
    DSP.ConnectTrigger(digPins, DSP_TRIGGER_START, sync2, DSP_TRIGGER_FALLING);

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

    // Verify that it times out.
    DSP.SetTimeout(2.0);
    CHECK_EQUAL(!IsSim(), DSP.Wait(digPins));
    DSP.Stop(dspPins);

    UnsignedM ExpectedCycleCount(47640);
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
TEST(MPD96TestUnsupportedAPIs)
{
    TestMsg tm("MPD96TestUnsupportedAPIs");
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    if(!IsEUT())
        return;

    // Setup these objects so that we do not get the "invalid syncref" error.
    // The goal is to reach the "unsupported API" errors.
    UnitTestSetupObjects setupObjects("TestGroupSync_MP1_D96_NoTriggers", "MaskTiming", "MaskLevels", "Levels0", "PatternSetup_MP1_D96_NoTriggers", "SyncTable_MP1_D96_NoTriggers");
    CHECK(setupObjects.Valid());

    // Constants
    StringS const SyncRef("SyncRow_MP1_D96_ToDsp_1");
    StringS const Pin("PinGroupSyncSrc");

    // Unsupported APIs
    DIGITAL.ConnectSyncRefClock(SyncRef, Pin, DIGITAL_CMP_VOL, 	EDGE_RISING);
    DIGITAL.ClearSyncRefTriggerLatch(SyncRef);

    DIGITAL.ConnectFlag(DIGITAL_FLAG_GF, SyncRef);
    DIGITAL.DisconnectFlag(DIGITAL_FLAG_GF);
    DIGITAL.GetFlagSyncRef(DIGITAL_FLAG_GF);
}

//------------------------------------------------------------------------------
TEST(MTDTestSyncPatBurst)
{
    TestMsg tm("MTDTestSyncPatBurst");
    DisplayEvents("Test entry");
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("TestGroupSync_MTD", "MaskTiming", "MaskLevels", "Levels0", "PatternSetup_MTD", "SyncTable_MTD");
    CHECK(setupObjects.Valid());

    // Constants
    StringS const BurstName("PatternBurst_MTD");
    StringS const sinehf("sinehfPatBurst");
    StringS const capturehf("capturehfPatBurst");
    StringS const sync1("SRM01");
    StringS const sync2("SRM09");

    UnsignedM ExpectedCycleCount(5955); // 450+1+5500+5

    PinML const awgPins("PinGroupAwg");
    PinML const digPins("PinGroupDig");
    PinML const dspPins("PinGroupDsp");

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
    DSP.Start(dspPins);

    // Verify that it times out.
    DSP.SetTimeout(2.0);
    CHECK_EQUAL(!IsSim(), DSP.Wait(digPins));
    DSP.Stop(dspPins);

    // Start DSP with executing the pattern
    DSP.Start(dspPins);

    // Execute pattern with sync1 to awg and sync2 to dig
    DIGITAL.SetTimeout(2.0);
    DisplayEvents("Before DIGITAL.TestPattern");
    CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(BurstName, false, TM_PASS));
    DisplayEvents("After DIGITAL.TestPattern");
    Breakpoint("AfterBurst");

    // Verify that it does not time out.
    CHECK_EQUAL(false, DSP.Wait(digPins));
    DSP.Stop(dspPins);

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
TEST(MTDTestSyncPatBurst_RevDomains)
{
    TestMsg tm("MTDTestSyncPatBurst_RevDomains");
    DisplayEvents("Test entry");
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("TestGroupSync_MTD_RevDomains", "MaskTiming", "MaskLevels", "Levels0", "PatternSetup_MTD_RevDomains", "SyncTable_MTD");
    CHECK(setupObjects.Valid());

    // Constants
    StringS const BurstName("PatternBurst_MTD_RevDomains");
    StringS const sinehf("sinehfPatBurst");
    StringS const capturehf("capturehfPatBurst");
    StringS const sync1("SRM01");
    StringS const sync2("SRM09");

    UnsignedM ExpectedCycleCount(95280); // 8*(450+450+2+5500+5500+8)

    PinML const awgPins("PinGroupAwg");
    PinML const digPins("PinGroupDig");
    PinML const dspPins("PinGroupDsp");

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
    DSP.Start(dspPins);

    // Verify that it times out.
    DSP.SetTimeout(2.0);
    CHECK_EQUAL(!IsSim(), DSP.Wait(digPins));
    DSP.Stop(dspPins);

    // Start DSP with executing the pattern
    DSP.Start(dspPins);

    // Execute pattern with sync1 to awg and sync2 to dig
    DIGITAL.SetTimeout(2.0);
    DisplayEvents("Before DIGITAL.TestPattern");
    CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(BurstName, false, TM_PASS));
    DisplayEvents("After DIGITAL.TestPattern");
    Breakpoint("AfterBurst");

    // Verify that it does not time out.
    CHECK_EQUAL(false, DSP.Wait(digPins));
    DSP.Stop(dspPins);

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

    // Disconnect SyncRefs
    DIGITAL.DisconnectSyncRefs();
    DIGITAL.DisconnectSyncRefs(); // A second disconnect request should be silently ignored.

    // Disconnect DSP
    DSP.Disconnect(dspPins, (IsLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT);
    DSP.DisconnectTrigger(dspPins, DSP_TRIGGER_START);
    DSP.DeleteAllWaveforms();
    DisplayEvents("Test exit");
}
