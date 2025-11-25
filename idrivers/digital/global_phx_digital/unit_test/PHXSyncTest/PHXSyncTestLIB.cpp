
////////////////////////////////////////////////////////////////////////////////
//
// Copyright (C) LTX-Credence Corporation  2009
//               ALL RIGHTS RESERVED
//
////////////////////////////////////////////////////////////////////////////////
//
// Author:      Bob Turner
// Module:      PHXSyncTestLIB.cpp
//
// Description:
//      Hardware unit test for testing Diamond SyncRef operations.
//
// Author:      Tom Lamson
// 
// Description:
//      Updated for UDIG.
//
////////////////////////////////////////////////////////////////////////////////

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
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0))); // no load board
}

//----------------------------------------------------------------------------
TEST(PHXTestSync)
{
    TestMsg tm("PHXTestSync");

    if(!IsEUT())
        return;

    // check successful SyncTable sync line allocation
    UnitTestSetupObjects setupObjects("TestGroupSync1__0", "SyncTable1");
    CHECK(setupObjects.Valid());

    // this call should be silently ignored because no connections have been made
    DIGITAL.DisconnectSyncRefs();

    DIGITAL.ConnectSyncRefTrigger("Sync1", "P000", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);

    // this call should be silently ignored because it's making the same connection as above
    DIGITAL.ConnectSyncRefTrigger("Sync1", "P000", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);

    // this call should report an error because it tries to use a different pin on the same instrument
    // without first disconnecting the first SyncRef.  It should not make a connection.
    DIGITAL.ConnectSyncRefTrigger("Sync2", "P001", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);

    DigitalSyncRefInfoStruct syncInfo = DIGITAL.GetSyncRefPinInfo("Sync1");
    CHECK(syncInfo.TriggerPin == "P000");
    CHECK(syncInfo.TriggerCmpPath == DIGITAL_CMP_VOH);
    CHECK(syncInfo.TriggerEdgeType == EDGE_RISING);
    CHECK(syncInfo.TriggerMode == DIGITAL_TRIGGER_PULSE);
    CHECK(!syncInfo.ClockPin.Valid());
    syncInfo = DIGITAL.GetSyncRefPinInfo("Sync2");
    CHECK(!syncInfo.TriggerPin.Valid());
    CHECK(!syncInfo.ClockPin.Valid());
    syncInfo = DIGITAL.GetSyncRefPinInfo("Sync3");
    CHECK(!syncInfo.TriggerPin.Valid());
    CHECK(!syncInfo.ClockPin.Valid());

    DIGITAL.DisconnectSyncRef("Sync1");

    // a disconnect of an already disconnected SyncRef should be silently ignored
    DIGITAL.DisconnectSyncRef("Sync1");

    syncInfo = DIGITAL.GetSyncRefPinInfo("Sync1");
    CHECK(!syncInfo.TriggerPin.Valid());
    CHECK(!syncInfo.ClockPin.Valid());

    Breakpoint("TestSync: Sync1");

    DIGITAL.ConnectSyncRefTrigger("Sync2", "P001", DIGITAL_CMP_VOH, EDGE_FALLING, DIGITAL_TRIGGER_PULSE);

    // this call should be allowed because it uses the same source pin to drive more destination pins
    DIGITAL.ConnectSyncRefTrigger("Sync3", "P001", DIGITAL_CMP_VOH, EDGE_FALLING, DIGITAL_TRIGGER_PULSE);

    syncInfo = DIGITAL.GetSyncRefPinInfo("Sync1");
    CHECK(!syncInfo.TriggerPin.Valid());
    CHECK(!syncInfo.ClockPin.Valid());
    syncInfo = DIGITAL.GetSyncRefPinInfo("Sync2");
    CHECK(syncInfo.TriggerPin == "P001");
    CHECK(syncInfo.TriggerCmpPath == DIGITAL_CMP_VOH);
    CHECK(syncInfo.TriggerEdgeType == EDGE_FALLING);
    CHECK(syncInfo.TriggerMode == DIGITAL_TRIGGER_PULSE);
    CHECK(!syncInfo.ClockPin.Valid());
    syncInfo = DIGITAL.GetSyncRefPinInfo("Sync3");
    CHECK(syncInfo.TriggerPin == "P001");
    CHECK(syncInfo.TriggerCmpPath == DIGITAL_CMP_VOH);
    CHECK(syncInfo.TriggerEdgeType == EDGE_FALLING);
    CHECK(syncInfo.TriggerMode == DIGITAL_TRIGGER_PULSE);
    CHECK(!syncInfo.ClockPin.Valid());

    Breakpoint("TestSync: Sync2");

    DIGITAL.DisconnectSyncRefs();

    syncInfo = DIGITAL.GetSyncRefPinInfo("Sync1");
    CHECK(!syncInfo.TriggerPin.Valid());
    CHECK(!syncInfo.ClockPin.Valid());
    syncInfo = DIGITAL.GetSyncRefPinInfo("Sync2");
    CHECK(!syncInfo.TriggerPin.Valid());
    CHECK(!syncInfo.ClockPin.Valid());
    syncInfo = DIGITAL.GetSyncRefPinInfo("Sync3");
    CHECK(!syncInfo.TriggerPin.Valid());
    CHECK(!syncInfo.ClockPin.Valid());

    Breakpoint("TestSync: Disconnect");

    DIGITAL.DisconnectSyncRefs(); // A second disconnect request should be silently ignored.
}

//------------------------------------------------------------------------------
TEST(PHXTestSyncPatBurst)
{
    TestMsg tm("PHXTestSyncPatBurst");
    DisplayEvents("Test entry");

    UnitTestSetupObjects setupObjects("TestGroupSyncPatToDsp__0", "MaskTiming", "MaskLevels", "Levels1", "PatternSetupPatToDsp", "SyncTablePatToDsp");
    CHECK(setupObjects.Valid());

    // Constants
    StringS const BurstName("PatternBurstPatToDsp");
    StringS const sinehf("sinehfPatBurst");
    StringS const capturehf("capturehfPatBurst");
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
    DSP.ConnectTrigger(awgPins, DSP_TRIGGER_START, sync1, DSP_TRIGGER_FALLING);
    DSP.ConnectTrigger(digPins, DSP_TRIGGER_START, sync2, DSP_TRIGGER_FALLING);

    // Connect
    DIGITAL.Connect("PinGroupSyncSrc", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveState("PinGroupSyncSrc", DIGITAL_DRV_STATE_LOW);

    // Start DSP without executing the pattern
    DisplayEvents("Before DSP.Start - expect timeout");
    Breakpoint("BPSyncPatBurst_01");
    DSP.Start(dspPins);
    Breakpoint("BPSyncPatBurst_02");

    // Verify that it times out.
    DSP.SetTimeout(2.0);
    CHECK_EQUAL(!IsSim(), DSP.Wait(digPins));
    DSP.Stop(dspPins);

    // Start DSP with executing the pattern
    DisplayEvents("Before DSP.Start - expect no timeout");
    DSP.Start(dspPins);
    Breakpoint("BPSyncPatBurst_03");

    // Execute pattern with sync1 to awg and sync2 to dig
    DIGITAL.SetTimeout(2.0);
    DisplayEvents("Before DIGITAL.TestPattern");
    CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(BurstName, false, TM_PASS));
    DisplayEvents("After DIGITAL.TestPattern");
    Breakpoint("BPSyncPatBurst_04");

    // Verify that it does not time out.
    CHECK_EQUAL(false, DSP.Wait(digPins));
    DSP.Stop(dspPins);
    Breakpoint("BPSyncPatBurst_05");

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
    CHECK_EQUAL(false, DSP.Wait(digPins));
    Breakpoint("BPSyncPatBurst_06");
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
    Breakpoint("BPSyncPatBurst_07");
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
    Breakpoint("BPSyncPatBurst_08");
    CHECK_EQUAL(false, DSP.Wait(digPins));
    DSP.Stop(dspPins);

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
    CHECK_EQUAL(BurstSyncRefs[0], "SyncRowDspPat1");
    CHECK_EQUAL(BurstSyncRefs[1], "SyncRowDspPat2");
    
    // Disconnect SyncRefs
    DisplayEvents("Before DIGITAL.DisconnectSyncRefs");
    DIGITAL.DisconnectSyncRefs();
    DisplayEvents("After DIGITAL.DisconnectSyncRefs");

    DisplayEvents("Before DIGITAL.DisconnectSyncRefs");
    DIGITAL.DisconnectSyncRefs(); // A second disconnect request should be silently ignored.
    DisplayEvents("After DIGITAL.DisconnectSyncRefs");

    // Disconnect DSP
    DSP.Disconnect(dspPins, (IsLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT);
    DSP.DisconnectTrigger(dspPins, DSP_TRIGGER_START);
    DSP.DeleteAllWaveforms();
    DisplayEvents("Test exit");
}

//------------------------------------------------------------------------------
TEST(PHXTestSyncPattern)
{
    TestMsg tm("PHXTestSyncPattern");
    DisplayEvents("Test entry");

    UnitTestSetupObjects setupObjects("TestGroupSyncPatToDsp__0", "MaskTiming", "MaskLevels", "Levels1", "PatternSetupPatToDsp", "SyncTablePatToDsp");
    CHECK(setupObjects.Valid());

    // Constants
    StringS const PatternName("PatternPatToDsp"); // Use Pattern instead of PatternBurst

    StringS const sinehf("sinehfPattern");
    StringS const capturehf("capturehfPattern");
    StringS const sync1("SyncRowDspPat1");
    StringS const sync2("SyncRowDspPat2");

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
    Breakpoint("BPSyncPattern_01");

    // Verify that it does not time out.
    CHECK_EQUAL(false, DSP.Wait(digPins));
    DSP.Stop(dspPins);
    
    // Disconnect SyncRefs
    DisplayEvents("Before DIGITAL.DisconnectSyncRefs");
    DIGITAL.DisconnectSyncRefs();
    DisplayEvents("After DIGITAL.DisconnectSyncRefs");

    // Disconnect DSP
    DSP.Disconnect(dspPins, (IsLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT);
    DSP.DisconnectTrigger(dspPins, DSP_TRIGGER_START);
    DSP.DeleteAllWaveforms();
    DisplayEvents("Test exit");
}

//------------------------------------------------------------------------------
TEST(PHXTestSyncPin)
{
    TestMsg tm("PHXTestSyncPin");
    DisplayEvents("Test entry");

    UnitTestSetupObjects setupObjects("TestGroupSyncPinToDsp__0", "MaskTiming", "MaskLevels", "Levels1", "PatternSetupPinToDsp", "SyncTablePinToDsp");
    CHECK(setupObjects.Valid());

    // Constants
    StringS const BurstName("PatternBurstPinToDsp");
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

    // It should be safe to ConnectSyncRefs on a burst without syncrefs.
    DIGITAL.ConnectSyncRefs(BurstName);

    // Connect src triggers
    DIGITAL.ConnectSyncRefTrigger(sync1, "P030", DIGITAL_CMP_VOH, EDGE_FALLING/*EDGE_RISING*/, DIGITAL_TRIGGER_PULSE);
    DIGITAL.ConnectSyncRefTrigger(sync2, "P096", DIGITAL_CMP_VOH, EDGE_FALLING/*EDGE_RISING*/, DIGITAL_TRIGGER_PULSE);

    // Connect dest triggers
    DSP.ConnectTrigger(awgPins, DSP_TRIGGER_START, sync1, DSP_TRIGGER_FALLING);
    DSP.ConnectTrigger(digPins, DSP_TRIGGER_START, sync2, DSP_TRIGGER_FALLING);

    // Connect
    DIGITAL.Connect("PinGroupSyncSrc", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveState("PinGroupSyncSrc", DIGITAL_DRV_STATE_LOW);

    // Start DSP without executing the pattern
    DisplayEvents("Before DSP.Start - expect timeout");
    Breakpoint("BPSyncPin_01");
    DSP.Start(dspPins);
    Breakpoint("BPSyncPin_02");

    // Verify that it times out.
    DSP.SetTimeout(2.0);
    CHECK_EQUAL(!IsSim(), DSP.Wait(digPins));
    DSP.Stop(dspPins);

    // Start DSP with executing the pattern
    DisplayEvents("Before DSP.Start - expect no timeout");
    DSP.Start(dspPins);
    Breakpoint("BPSyncPin_03");

    // Execute pattern with sync1 to awg and sync2 to dig
    DIGITAL.SetTimeout(2.0);
    DisplayEvents("Before DIGITAL.TestPattern");
    CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(BurstName, false, TM_PASS));
    DisplayEvents("After DIGITAL.TestPattern");
    Breakpoint("BPSyncPin_04");

    // Verify that it does not time out.
    CHECK_EQUAL(false, DSP.Wait(digPins));
    DSP.Stop(dspPins);
    Breakpoint("BPSyncPin_05");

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
    Breakpoint("BPSyncPin_06");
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
    Breakpoint("BPSyncPin_07");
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
    Breakpoint("BPSyncPin_08");
    CHECK_EQUAL(false, DSP.Wait(digPins));
    DSP.Stop(dspPins);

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
    CHECK(BurstSyncRefs.GetSize() == 0);

    DigitalSyncRefInfoStruct syncInfo;
    syncInfo = DIGITAL.GetSyncRefPinInfo(sync1);
    CHECK(syncInfo.TriggerPin      == "P030");
    CHECK(syncInfo.TriggerCmpPath  == DIGITAL_CMP_VOH);
    CHECK(syncInfo.TriggerEdgeType == EDGE_FALLING);
    CHECK(syncInfo.TriggerMode     == DIGITAL_TRIGGER_PULSE);
    CHECK(syncInfo.ClockPin        == UTL_VOID);
    CHECK(syncInfo.ClockEdgeType   == EDGE_RISING);

    syncInfo = DIGITAL.GetSyncRefPinInfo(sync2);
    CHECK(syncInfo.TriggerPin      == "P096");
    CHECK(syncInfo.TriggerCmpPath  == DIGITAL_CMP_VOH);
    CHECK(syncInfo.TriggerEdgeType == EDGE_FALLING);
    CHECK(syncInfo.TriggerMode     == DIGITAL_TRIGGER_PULSE);
    CHECK(syncInfo.ClockPin        == UTL_VOID);
    CHECK(syncInfo.ClockEdgeType   == EDGE_RISING);

    // Disconnect SyncRefs
    DIGITAL.DisconnectSyncRef(sync1);
    DIGITAL.DisconnectSyncRef(sync2);
    DIGITAL.DisconnectSyncRef(sync2); // A second disconnect request should be silently ignored.

    // Disconnect DSP
    DSP.Disconnect(dspPins, (IsLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT);
    DSP.DisconnectTrigger(dspPins, DSP_TRIGGER_START);
    DSP.DeleteAllWaveforms();

    DisplayEvents("Test exit");
}

#if 0
// Disabled test. See SPR153568 "D96 Pin trigger and pattern trigger from one instrument does not work"
//------------------------------------------------------------------------------
TEST(PHXTestSyncPinPat)
{
    TestMsg tm("PHXTestSyncPinPat");
    DisplayEvents("Test entry");

    UnitTestSetupObjects setupObjects("TestGroupSyncPinPatToDsp__0", "MaskTiming", "MaskLevels", "Levels1", "PatternSetupPinPatToDsp", "SyncTablePinPatToDsp");
    CHECK(setupObjects.Valid());

    // Constants
    StringS const PatternName("PatternPinPatToDsp");

    StringS const sinehf("sinehfPinPat");
    StringS const capturehf("capturehfPinPat");
    StringS const sync1("SyncRowDspPin");
    StringS const sync2("SyncRowDspPat");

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
    DIGITAL.ConnectSyncRefTrigger(sync1, "P030", DIGITAL_CMP_VOH, EDGE_FALLING/*EDGE_RISING*/, DIGITAL_TRIGGER_PULSE);
    DIGITAL.ConnectSyncRefs(PatternName); // connects sync2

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
    Breakpoint("BPSyncPinPat_01");

    // Verify that it does not time out.
    CHECK_EQUAL(false, DSP.Wait(digPins));
    DSP.Stop(dspPins);
    
    // Disconnect SyncRefs
    DisplayEvents("Before DIGITAL.DisconnectSyncRef");
    DIGITAL.DisconnectSyncRef(sync1);
    DisplayEvents("After DIGITAL.DisconnectSyncRef");

    DisplayEvents("Before DIGITAL.DisconnectSyncRefs");
    DIGITAL.DisconnectSyncRefs();
    DisplayEvents("After DIGITAL.DisconnectSyncRefs");

    // Disconnect DSP
    DSP.Disconnect(dspPins, (IsLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT);
    DSP.DisconnectTrigger(dspPins, DSP_TRIGGER_START);
    DSP.DeleteAllWaveforms();

    // Connect src triggers in other order
    DIGITAL.ConnectSyncRefs(PatternName); // connects sync2
    DIGITAL.ConnectSyncRefTrigger(sync1, "P030", DIGITAL_CMP_VOH, EDGE_FALLING/*EDGE_RISING*/, DIGITAL_TRIGGER_PULSE);

    DIGITAL.DisconnectSyncRefs();

    DisplayEvents("Test exit");
}
#endif

//------------------------------------------------------------------------------
TEST(PHXTestSyncNegativePinPat)
{
    TestMsg tm("PHXTestSyncNegativePinPat");

    if(!IsEUT())
        return;

    UnitTestSetupObjects setupObjects("TestGroupSyncPinPatToDsp__0", "MaskTiming", "MaskLevels", "Levels1", "PatternSetupPinPatToDsp", "SyncTablePinPatToDsp");
    CHECK(setupObjects.Valid());

    // Constants
    StringS const PatternName("PatternPinPatToDsp");

    StringS const syncPin("SyncRowDspPin");
    StringS const syncPat("SyncRowDspPat");

    PinML const awgPins("PinGroupAwgPins");
    PinML const digPins("PinGroupDigPins");
    PinML const dspPins("PinGroupDspPins");

    //--------------------------------------------------------------------------
    // Connect DSP without DIGITAL connect
    DSP.ConnectTrigger(awgPins, DSP_TRIGGER_START, syncPin, DSP_TRIGGER_FALLING); // OK
    DSP.ConnectTrigger(digPins, DSP_TRIGGER_START, syncPat, DSP_TRIGGER_FALLING); // expect error

    //--------------------------------------------------------------------------
    // Connect pin trigger followed by failing pattern trigger
    DIGITAL.ConnectSyncRefTrigger(syncPin, "P030", DIGITAL_CMP_VOH, EDGE_FALLING, DIGITAL_TRIGGER_PULSE); // OK
    DIGITAL.ConnectSyncRefs(PatternName); // expect error

    // Connect dest triggers
    DSP.ConnectTrigger(awgPins, DSP_TRIGGER_START, syncPin, DSP_TRIGGER_FALLING); // OK
    DSP.ConnectTrigger(digPins, DSP_TRIGGER_START, syncPat, DSP_TRIGGER_FALLING); // expect error

    // Disconnect
    DSP.DisconnectTrigger(dspPins, DSP_TRIGGER_START);
    DIGITAL.DisconnectSyncRefs();

    //--------------------------------------------------------------------------
    // Connect pattern trigger followed by failing pin trigger
    DIGITAL.ConnectSyncRefs(PatternName);  // OK
    DIGITAL.ConnectSyncRefTrigger(syncPin, "P030", DIGITAL_CMP_VOH, EDGE_FALLING, DIGITAL_TRIGGER_PULSE); // expect error

    // Connect dest triggers
    DSP.ConnectTrigger(awgPins, DSP_TRIGGER_START, syncPin, DSP_TRIGGER_FALLING); // OK.
    DSP.ConnectTrigger(digPins, DSP_TRIGGER_START, syncPat, DSP_TRIGGER_FALLING); // OK

    // Disconnect
    DSP.DisconnectTrigger(dspPins, DSP_TRIGGER_START);
    DIGITAL.DisconnectSyncRefs();

    //--------------------------------------------------------------------------
    // Connect DSP after DIGITAL disconnect
    DSP.ConnectTrigger(awgPins, DSP_TRIGGER_START, syncPin, DSP_TRIGGER_FALLING); // OK
    DSP.ConnectTrigger(digPins, DSP_TRIGGER_START, syncPat, DSP_TRIGGER_FALLING); // expect error
}

//------------------------------------------------------------------------------
TEST(PHXTestSyncNegative)
{
    TestMsg tm("PHXTestSyncNegative");

    if(!IsEUT())
        return;

    // Invalid SyncTables
    {  UnitTestSetupObjects setupObjects("SyncTableIllegalGlobalFlag"); CHECK(setupObjects.Valid() == false); }
    {  UnitTestSetupObjects setupObjects("SyncTableIllegalGroupID");    CHECK(setupObjects.Valid() == false); }
    {  UnitTestSetupObjects setupObjects("SyncTableMissingSrcPin");     CHECK(setupObjects.Valid() == false); }
    {  UnitTestSetupObjects setupObjects("SyncTableTooManySrcPins");    CHECK(setupObjects.Valid() == false); }
    {  UnitTestSetupObjects setupObjects("SyncTableMissingDestPin");    CHECK(setupObjects.Valid() == false); }

    UnitTestSetupObjects setupObjects("SyncTableNoConnect");
    CHECK(setupObjects.Valid());

    // Expect "Invalid SyncType" error
    DIGITAL.ConnectSyncRefTrigger("SyncRowNoConnect", "P000", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);

    // Expect struct with invalid pins with "Invalid SyncRef" error.
    DigitalSyncRefInfoStruct syncInfo = DIGITAL.GetSyncRefPinInfo("SyncRowNoConnect");
    CHECK(!syncInfo.TriggerPin.Valid());
    CHECK(!syncInfo.ClockPin.Valid());

    // Expect "Invalid SyncRef" error
    DIGITAL.DisconnectSyncRef("SyncRowNoConnect");
}

//------------------------------------------------------------------------------
TEST(PHXTestSyncNegConnect)
{
    TestMsg tm("PHXTestSyncNegConnect");

    if(!IsEUT())
        return;

    UnitTestSetupObjects setupObjects("TestGroupSyncNegConnect__0", "MaskTiming", "MaskLevels", "Levels1", "PatternSetupNegConnect", "SyncTableNegConnect");
    CHECK(setupObjects.Valid());

    // Constants
    StringS const BurstName1("PatternBurstNegConnect1");
    StringS const BurstName2("PatternBurstNegConnect2");
    StringS const PatternName1("PatternNegConnect1");
    StringS const PatternName2("PatternNegConnect2");

    // Connect SyncRefs with burst
    DIGITAL.ConnectSyncRefs(BurstName1);

    // Connect SyncRefs with a different burst without a dssconnect. expect error.
    DIGITAL.ConnectSyncRefs(BurstName2);

    // Disconnect SyncRefs
    DIGITAL.DisconnectSyncRefs();

    // Connect SyncRefs with burst
    DIGITAL.ConnectSyncRefs(BurstName1);

    // Execute pattern with connected burst. expect pass
    DIGITAL.TestPattern(BurstName1, false, TM_PASS);

    // Use incorrect burst. expect error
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

    // Use incorrect pattern. expect error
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

    // Use SyncRow with "SyncType:Pattern" for APIs that expects "SyncType:Pin".
    DIGITAL.ConnectSyncRefTrigger("SyncRowNegConnect1", "P030", DIGITAL_CMP_VOH, EDGE_RISING, DIGITAL_TRIGGER_PULSE);
    DIGITAL.ConnectSyncRefClock  ("SyncRowNegConnect1", "P030", DIGITAL_CMP_VOL, EDGE_RISING);

    // Disconnect SyncRefs
    DIGITAL.DisconnectSyncRefs();
}

//------------------------------------------------------------------------------
TEST(PHXTestSyncIllegalCalls)
{
    TestMsg tm("PHXTestSyncIllegalCalls");

    if(!IsEUT())
        return;

    // D96 unsupported APIs
    UnitTestSetupObjects setupObjects("SyncTablePinToDsp");
    CHECK(setupObjects.Valid());

    StringS const sync1("SyncRowDspPin1");

    // Expect "Only a CmpPath of DIGITAL_CMP_VOH is allowed on ConnectSyncRefTrigger()."
    DIGITAL.ConnectSyncRefTrigger(sync1, "P030", DIGITAL_CMP_VOL, EDGE_FALLING, DIGITAL_TRIGGER_PULSE);

    // Expect "Only a TriggerMode of DIGITAL_TRIGGER_PULSE is allowed on ConnectSyncRefTrigger()."
    DIGITAL.ConnectSyncRefTrigger(sync1, "P030", DIGITAL_CMP_VOH, EDGE_FALLING, DIGITAL_TRIGGER_EDGE);
    DIGITAL.ConnectSyncRefTrigger(sync1, "P030", DIGITAL_CMP_VOH, EDGE_FALLING, DIGITAL_TRIGGER_LATCH);
}

//------------------------------------------------------------------------------
TEST(PHXTestUnsupportedAPIs)
{
    TestMsg tm("PHXTestUnsupportedAPIs");

    if(!IsEUT())
        return;

    UnitTestSetupObjects setupObjects("SyncTablePinToDsp");
    CHECK(setupObjects.Valid());

    // Constants
    StringS const SyncRef("SyncRowDspPin1");
    StringS const Pin("PinGroupSyncSrc");

    // Unsupported APIs
    DIGITAL.ConnectSyncRefClock(SyncRef, Pin, DIGITAL_CMP_VOL, 	EDGE_RISING);
    DIGITAL.ClearSyncRefTriggerLatch(SyncRef);

    DIGITAL.ConnectFlag(DIGITAL_FLAG_GF, SyncRef);
    DIGITAL.DisconnectFlag(DIGITAL_FLAG_GF);
    DIGITAL.GetFlagSyncRef(DIGITAL_FLAG_GF);
}

//------------------------------------------------------------------------------
TEST(PHXTestNoSyncRefs)
{
    TestMsg tm("PHXTestNoSyncRefs");

    UnitTestSetupObjects setupObjects("TestGroupNoSyncRefs__0", "MaskTiming", "MaskLevels", "Levels1", "PatternSetupNoSyncRefs");
    CHECK(setupObjects.Valid());

    // Constants
    StringS const BurstName("PatternBurstNoSyncRefs");
    StringS const PatternName("PatternNoSyncRefs");

    //--------------------------------------------
    // Connect SyncRefs with burst
    DIGITAL.ConnectSyncRefs(BurstName); // should be silently ignored


    // Execute pattern with not connected burst. expect pass
    DIGITAL.TestPattern(BurstName, false, TM_PASS);

    // Disconnect SyncRefs
    DIGITAL.DisconnectSyncRefs();

    // Execute pattern with not connected burst. expect pass
    DIGITAL.TestPattern(BurstName, false, TM_PASS);

    //--------------------------------------------
    // Connect SyncRefs with pattern
    DIGITAL.ConnectSyncRefs(PatternName); // should be silently ignored

    // Execute pattern with not connected pattern. expect pass
    DIGITAL.TestPattern(PatternName, false, TM_PASS);

    // Disconnect SyncRefs
    DIGITAL.DisconnectSyncRefs();

    // Execute pattern with not connected pattern. expect pass
    DIGITAL.TestPattern(PatternName, false, TM_PASS);
}
