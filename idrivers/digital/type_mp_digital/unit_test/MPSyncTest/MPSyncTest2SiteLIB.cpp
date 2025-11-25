// Copyright (C) LTX-Credence Corporation 2013-2015
//               ALL RIGHTS RESERVED

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif
#include <Unison.h>
#include <dev/UTLDigitalSupport.h>
#include <testerbus/manager/TesterBusIf.h>
#include <unit_test/LtxUtso.h>
#include <time.h> 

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

//--------------------------------------------------------------------------
void DumpCapture(FloatM snr, int idx, const PinML &digPins, const FloatM2D &datas, int line)
{
    bool snrFailed(false);
    SiteIter sitr;
    for (sitr = ActiveSites.Begin(); !sitr.End(); ++sitr) {
        if(snr[*sitr] < 45.0) {
            snrFailed = true;
            break;
        }
    }
    if(!snrFailed)
        return;

    std::string str(__FILE__);
    std::size_t found_last_slash (str.find_last_of('/'));
    std::size_t found_last_dot   (str.find_last_of('.'));
    std::string file(str.substr(found_last_slash+1, found_last_dot-found_last_slash-1));

    time_t rawtime;
    struct tm *timeinfo;
    char time_buffer [80];
    time (&rawtime);
    timeinfo = localtime (&rawtime);
    strftime (time_buffer, 80, "%Y%m%d_%H%M%S", timeinfo);

    std::stringstream filename;
    filename << "/tmp/DumpCapture_" 
             << file 
             << "_line_" << std::setfill('0') << std::setw(4) << line 
             << "_" << time_buffer
             << ".csv";

    std::cout << filename.str() << std::endl;

    std::ofstream ofs;
    ofs.open(filename.str().c_str());
    if (ofs.is_open()) {
        for (sitr = ActiveSites.Begin(); !sitr.End(); ++sitr) {
            ofs << "Pin " << digPins[idx] << ", Site " << *sitr << ", snr = " << snr[*sitr] << std::endl;
            int numData(datas[*sitr][idx].GetSize());
            for (int i=0; i<numData; ++i) {
                ofs << datas[*sitr][idx][i];
                if(i<numData-1)
                    ofs << ",";
                else
                    ofs << std::endl;
            }
        }
        ofs.close();
    }
    else {
        std::cout << "Error opening file: \"" << filename.str().c_str() << "\"" << std::endl;
    }
}

//------------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0))); // no load board
}

//------------------------------------------------------------------------------
TEST(MPTestSync_MP1ToDsp)
{
    TestMsg tm("MPTestSync_MP1ToDsp");
    DisplayEvents("Test entry");

    UnitTestSetupObjects setupObjects("TestGroupSync_MP1ToDsp__0", "MaskTiming", "MaskLevels", "Levels0", "PatternSetup_MP1ToDsp", "SyncTable_MP1ToDsp");
    CHECK(setupObjects.Valid());

    // Constants
    StringS const BurstName("PatternBurst_MP1ToDsp");
    StringS const sinehf("sinehfPatBurst");
    StringS const capturehf("capturehfPatBurst");
    StringS const sync1("SyncRow_MP1ToDsp_1");

    UnsignedM ExpectedCycleCount(48048);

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

    // Connect src trigger
    DIGITAL.ConnectSyncRefs(BurstName);    
    DIGITAL.ConnectSyncRefs(BurstName); // A second connect for same burst should be silently ignored.

    // Since we do not call ConnectTrigger for the awgPins they will arm and "cpu trigger" at DSP.Start(dspPins)
    // Connect dest trigger to digPins only. They will arm at DSP.Start(dspPins) and trigger at DIGITAL.TestPattern.
    DSP.ConnectTrigger(digPins, DSP_TRIGGER_START, sync1, DSP_TRIGGER_FALLING);

    // Connect
    DIGITAL.Connect("PinGroupSyncSrc", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveState("PinGroupSyncSrc", DIGITAL_DRV_STATE_LOW);

    // Start DSP without executing the pattern
    DisplayEvents("Before DSP.Start - expect timeout");
    Breakpoint("BPSyncPat_01");
    DSP.Start(dspPins); // Start AWG and DIG, Leave AWG running for the rest of the test
    Breakpoint("BPSyncPat_02");

    // Verify that it times out.
    DSP.SetTimeout(2.0);
    CHECK_EQUAL(!IsSim(), DSP.Wait(digPins));
    DSP.Stop(digPins);

    // Start DIG with executing a pattern with triggers
    DisplayEvents("Before DSP.Start - expect no timeout");
    DSP.Start(digPins);
    Breakpoint("BPSyncPat_03");

    DIGITAL.SetTimeout(2.0);

    // Execute pattern with cpu sync to awg and sync1 to dig
    DisplayEvents("Before DIGITAL.TestPattern");
    CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(BurstName, false, TM_PASS));
    DisplayEvents("After DIGITAL.TestPattern");
    Breakpoint("BPSyncPat_04");

    // Verify that it does not time out.
    CHECK_EQUAL(false, DSP.Wait(digPins));
    DSP.Stop(digPins);
    Breakpoint("BPSyncPat_05");

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    CHECK_EQUAL(ExpectedCycleCount, CycleCount);

    // Read captured samples
    FloatM2D datas = UTL_VOID;
    DSP.ReadWaveform(capturehf, digPins, datas, FloatM2D(UTL_VOID));
    if (IsDebug())
        std::cout << "captured data START AWG-CPU DIG-Sync1: " << capturehf << " " << datas << std::endl;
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
            if(IsDebug())
                DumpCapture(snr, idx, digPins, datas, __LINE__);
            for (int ndx = numHarms; ndx >= 2; --ndx)
                CHECK(resultfft[ndx * 3] <= resultfft[1]);
        }
    }

    // Re-execute pattern with cpu sync to awg and sync1 to dig
    DSP.Start(digPins);
    DisplayEvents("Before DIGITAL.TestPattern");
    CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(BurstName, false, TM_PASS));
    DisplayEvents("After DIGITAL.TestPattern");

    CHECK_EQUAL(false, DSP.Wait(digPins));
    Breakpoint("BPSyncPat_06");
    DSP.Stop(digPins);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    CHECK_EQUAL(ExpectedCycleCount, CycleCount);

    // Read captured samples
    datas = UTL_VOID;
    DSP.ReadWaveform(capturehf, digPins, datas, FloatM2D(UTL_VOID));
    if (IsDebug())
        std::cout << "captured data START AWG-CPU DIG-Sync1: " << capturehf << " " << datas << std::endl;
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
            if(IsDebug())
                DumpCapture(snr, idx, digPins, datas, __LINE__);
            for (int ndx = numHarms; ndx >= 2; --ndx)
                CHECK(resultfft[ndx * 3] <= resultfft[1]);
        }
    }

    // Execute without sync
    DSP.DisconnectTrigger(digPins, DSP_TRIGGER_START);
    DSP.Start(digPins);
    Breakpoint("BPSyncPat_07");
    CHECK_EQUAL(false, DSP.Wait(digPins));
    DSP.Stop(digPins);

    // Read captured samples
    datas = UTL_VOID;
    DSP.ReadWaveform(capturehf, digPins, datas, FloatM2D(UTL_VOID));
    if (IsDebug())
        std::cout << "captured data START AWG-CPU DIG-CPU  : " << capturehf << " " << datas << std::endl;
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
            if(IsDebug())
                DumpCapture(snr, idx, digPins, datas, __LINE__);
            for (int ndx = numHarms; ndx >= 2; --ndx)
                CHECK(resultfft[ndx * 3] <= resultfft[1]);
        }
    }

    // Re-execute pattern with cpu sync to awg and sync1 to dig
    DSP.ConnectTrigger(digPins, DSP_TRIGGER_START, sync1, DSP_TRIGGER_RISING);
    DSP.Start(digPins);

    DisplayEvents("Before DIGITAL.TestPattern");
    CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(BurstName, false, TM_PASS));
    DisplayEvents("After DIGITAL.TestPattern");
    Breakpoint("BPSyncPat_08");

    CHECK_EQUAL(false, DSP.Wait(digPins));
    DSP.Stop(digPins);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    CHECK_EQUAL(ExpectedCycleCount, CycleCount);

    // Read captured samples
    datas = UTL_VOID;
    DSP.ReadWaveform(capturehf, digPins, datas, FloatM2D(UTL_VOID));
    if (IsDebug())
        std::cout << "captured data START AWG-CPU DIG-Sync1: " << capturehf << " " << datas << std::endl;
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
            if(IsDebug())
                DumpCapture(snr, idx, digPins, datas, __LINE__);
            for (int ndx = numHarms; ndx >= 2; --ndx)
                CHECK(resultfft[ndx * 3] <= resultfft[1]);
        }
    }
    DSP.Stop(dspPins); // Stop AWG and DIG

    // DIGITAL.GetSyncRefs
    StringS1D BurstSyncRefs = DIGITAL.GetSyncRefs (BurstName);
    CHECK(BurstSyncRefs.GetSize() == 1);
    CHECK_EQUAL(BurstSyncRefs[0], "SyncRow_MP1ToDsp_1");
    
    // Disconnect SyncRefs
    DSP.DisconnectTrigger(digPins, DSP_TRIGGER_START);
    DIGITAL.DisconnectSyncRefs();
    DIGITAL.DisconnectSyncRefs(); // A second disconnect request should be silently ignored.

    // Disconnect DSP
    DSP.Disconnect(dspPins, (IsLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT);
    DSP.DeleteAllWaveforms();

    DisplayEvents("Test exit");
}

//------------------------------------------------------------------------------
TEST(MPTestSync_NoTriggers)
{
    TestMsg tm("MPTestSync_NoTriggers");
    DisplayEvents("Test entry");

    UnitTestSetupObjects setupObjects("TestGroupSync_NoTriggers__0", "MaskTiming", "MaskLevels", "Levels0", "PatternSetup_NoTriggers", "SyncTable_MP1ToDsp");
    CHECK(setupObjects.Valid());

    // Constants
    StringS const BurstNameNoTriggers("PatternBurst_NoTriggers");
    StringS const sinehf("sinehfPatBurst");
    StringS const capturehf("capturehfPatBurst");
    StringS const sync1("SyncRow_MP1ToDsp_1");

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
    DIGITAL.ConnectSyncRefs(BurstNameNoTriggers);   

    if(IsEUT()) {
        // This should generate an error. We don't need to see that in the HUT
        DSP.ConnectTrigger(digPins, DSP_TRIGGER_START, sync1, DSP_TRIGGER_FALLING);
    }

    // Connect
    DIGITAL.Connect("PinGroupSyncSrc", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveState("PinGroupSyncSrc", DIGITAL_DRV_STATE_LOW);

    // Start DSP with executing a pattern with no triggers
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

    UnsignedM ExpectedCycleCount(48048);
    UnsignedM CycleCount;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    CHECK_EQUAL(ExpectedCycleCount, CycleCount);

    // Disconnect SyncRefs
    DSP.DisconnectTrigger(digPins, DSP_TRIGGER_START);
    DIGITAL.DisconnectSyncRefs();

    // Disconnect DSP
    DSP.Disconnect(dspPins, (IsLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT);
    DSP.DeleteAllWaveforms();

    DisplayEvents("Test exit");
}
