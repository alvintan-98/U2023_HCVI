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
TEST(MPTestSyncMultTrig)
{
    TestMsg tm("MPTestSyncMultTrig");
    DisplayEvents("Test entry");

    UnitTestSetupObjects setupObjects("TestGroupSync_MultTrig__0", "MaskTiming", "MaskLevels", "Levels0", "PatternSetup_MultTrig", "SyncTable_MultTrig");
    CHECK(setupObjects.Valid());

    // Constants
    StringS const BurstName("PatternBurst_MultTrig");
    StringS const sinehf("sinehfMultTrig");
    StringS const capturehf("capturehfMultTrig");
    StringS const sync0("SyncRow0");
    StringS const sync1("SyncRow1");
    StringS const sync2("SyncRow2");
    StringS const sync3("SyncRow3");
    StringS const sync4("SyncRow4");
    StringS const sync5("SyncRow5");
    StringS const sync6("SyncRow6");
    StringS const sync7("SyncRow7");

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
    DSP.ConnectTrigger("PinAwg1P", DSP_TRIGGER_START, sync0, DSP_TRIGGER_FALLING);
    DSP.ConnectTrigger("PinDig1P", DSP_TRIGGER_START, sync1, DSP_TRIGGER_FALLING);

    DSP.ConnectTrigger("PinAwg2P", DSP_TRIGGER_START, sync2, DSP_TRIGGER_FALLING);
    DSP.ConnectTrigger("PinDig2P", DSP_TRIGGER_START, sync3, DSP_TRIGGER_FALLING);

    DSP.ConnectTrigger("PinAwg3P", DSP_TRIGGER_START, sync4, DSP_TRIGGER_FALLING);
    DSP.ConnectTrigger("PinDig3P", DSP_TRIGGER_START, sync5, DSP_TRIGGER_FALLING);

    DSP.ConnectTrigger("PinAwg4P", DSP_TRIGGER_START, sync6, DSP_TRIGGER_FALLING);
    DSP.ConnectTrigger("PinDig4P", DSP_TRIGGER_START, sync7, DSP_TRIGGER_FALLING);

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

    // Execute pattern with sync{0,2,4,6} to awg and sync{1,3,5,7} to dig
    DIGITAL.SetTimeout(2.0);
    DisplayEvents("Before DIGITAL.TestPattern");
    CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(BurstName, false, TM_PASS));
    DisplayEvents("After DIGITAL.TestPattern");
    Breakpoint("BPSyncPat_04");

    UnsignedM ExpectedCycleCount(19920);
    UnsignedM CycleCount;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    CHECK_EQUAL(ExpectedCycleCount, CycleCount);

    // Verify that it does not time out.
    CHECK_EQUAL(false, DSP.Wait(digPins));
    DSP.Stop(dspPins);
    Breakpoint("BPSyncPat_05");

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

    // DIGITAL.GetSyncRefs
    StringS1D BurstSyncRefs = DIGITAL.GetSyncRefs (BurstName);
    CHECK(BurstSyncRefs.GetSize() == 8);
    CHECK_EQUAL(BurstSyncRefs[0], "SyncRow0");
    CHECK_EQUAL(BurstSyncRefs[1], "SyncRow1");
    CHECK_EQUAL(BurstSyncRefs[2], "SyncRow2");
    CHECK_EQUAL(BurstSyncRefs[3], "SyncRow3");
    CHECK_EQUAL(BurstSyncRefs[4], "SyncRow4");
    CHECK_EQUAL(BurstSyncRefs[5], "SyncRow5");
    CHECK_EQUAL(BurstSyncRefs[6], "SyncRow6");
    CHECK_EQUAL(BurstSyncRefs[7], "SyncRow7");

    if(IsEUT()) {
        // DIGITAL.GetSyncRefPinInfo is not supported but no fault will be set.
        DigitalSyncRefInfoStruct syncInfo;

        syncInfo = DIGITAL.GetSyncRefPinInfo("Sync0");
        CHECK(!syncInfo.TriggerPin.Valid());
        CHECK(!syncInfo.ClockPin.Valid());

        syncInfo = DIGITAL.GetSyncRefPinInfo("Sync1");
        CHECK(!syncInfo.TriggerPin.Valid());
        CHECK(!syncInfo.ClockPin.Valid());

        syncInfo = DIGITAL.GetSyncRefPinInfo("Sync2");
        CHECK(!syncInfo.TriggerPin.Valid());
        CHECK(!syncInfo.ClockPin.Valid());

        syncInfo = DIGITAL.GetSyncRefPinInfo("Sync3");
        CHECK(!syncInfo.TriggerPin.Valid());
        CHECK(!syncInfo.ClockPin.Valid());

        syncInfo = DIGITAL.GetSyncRefPinInfo("Sync4");
        CHECK(!syncInfo.TriggerPin.Valid());
        CHECK(!syncInfo.ClockPin.Valid());

        syncInfo = DIGITAL.GetSyncRefPinInfo("Sync5");
        CHECK(!syncInfo.TriggerPin.Valid());
        CHECK(!syncInfo.ClockPin.Valid());

        syncInfo = DIGITAL.GetSyncRefPinInfo("Sync6");
        CHECK(!syncInfo.TriggerPin.Valid());
        CHECK(!syncInfo.ClockPin.Valid());

        syncInfo = DIGITAL.GetSyncRefPinInfo("Sync7");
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
