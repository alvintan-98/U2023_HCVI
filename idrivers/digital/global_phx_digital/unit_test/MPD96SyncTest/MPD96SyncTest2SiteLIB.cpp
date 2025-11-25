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

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0))); // no load board
}

//----------------------------------------------------------------------------
TEST(MPD96TestSync1)
{
    TestMsg tm("MPD96TestSync1");
    DisplayEvents("Test entry");
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("TestGroupSync_MP1_D96_ToDsp", "MaskTiming", "MaskLevels", "Levels0", "PatternSetup_MP1_D96_ToDsp", "SyncTable_MP1_D96_ToDsp");
    CHECK(setupObjects.Valid());

    // Constants
    StringS const BurstName("PatternBurst_MP1_D96_ToDsp_01");
    StringS const sinehf("sinehf");
    StringS const capturehf("capturehf");

    // Trigger the AWG
    StringS const syncAwg1("SR01");
    StringS const syncAwg2("SR02");

    // Trigger the DIG
    StringS const syncDig1("SR10");
    StringS const syncDig2("SR11");

    PinML const awgMwPins("PinGroupAwgMw");
    PinML const digMwPins("PinGroupDigMw");
    PinML const mwPins("PinGroupMw");

    UnsignedM ExpectedCycleCount(47640);

    int numDigMwPins(digMwPins.GetNumPins());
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
    DSP.Initialize(mwPins);
    DSP.SetResolution(mwPins, DSP_RESOLUTION_HS); // must always be set 1st
    DSP.SetDUTImpedance(digMwPins, 0.0); // default is 50Ohm, do not use impedance here.
    DSP.Connect(mwPins, (IsLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT, DSP_MODE_DIFF);

    // Setup AWG
    DSP.DefineSineWaveform(sinehf, awgMwPins, amplitude, offsetDc, frequency, phase, pointsAwg);
    DSP.SetRange(sinehf, range);
    DSP.SetLoopCount(sinehf, 0);
    DSP.LoadWaveform(sinehf);
    DSP.SetFilter(sinehf, DSP_FILTER_LOW_PASS, frequency * 2);

    // Setup DIG
    DSP.DefineWaveform(capturehf, digMwPins);
    DSP.SetSampleRate(capturehf, rate);
    DSP.SetPoints(capturehf, pointsDig);
    DSP.SetRange(capturehf, range);
    DSP.SetFilter(capturehf, DSP_FILTER_BYPASS, 0.0);

    // Prepare
    DSP.Select(sinehf, awgMwPins);
    DSP.Select(capturehf, digMwPins);
    DSP.Prepare();

    // Connect src triggers
    DIGITAL.ConnectSyncRefs(BurstName);
    DIGITAL.ConnectSyncRefs(BurstName); // A second connect for same burst should be silently ignored.

    // Connect dest triggers
    DSP.ConnectTrigger("PinAwgMw1", DSP_TRIGGER_START, syncAwg1, DSP_TRIGGER_FALLING);
    DSP.ConnectTrigger("PinAwgMw2", DSP_TRIGGER_START, syncAwg2, DSP_TRIGGER_FALLING);

    DSP.ConnectTrigger("PinDigMw1", DSP_TRIGGER_START, syncDig1, DSP_TRIGGER_FALLING);
    DSP.ConnectTrigger("PinDigMw2", DSP_TRIGGER_START, syncDig2, DSP_TRIGGER_FALLING);

    // Connect
    DIGITAL.Connect("PinGroupSyncSrc", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveState("PinGroupSyncSrc", DIGITAL_DRV_STATE_LOW);

    // Start DSP without executing the pattern
    DisplayEvents("Before DSP.Start - expect timeout");
    Breakpoint("BPSyncPat_01");
    DSP.Start(mwPins);
    Breakpoint("BPSyncPat_02");

    // Verify that it times out.
    DSP.SetTimeout(2.0);
    CHECK_EQUAL(!IsSim(), DSP.Wait(digMwPins));
    DSP.Stop(mwPins);

    // Start DSP with executing the pattern
    DisplayEvents("Before DSP.Start - expect no timeout");
    DSP.Start(mwPins);
    Breakpoint("BPSyncPat_03");

    // Execute pattern with sync01 and sync02 to awg and sync10 and sync11 to dig
    DIGITAL.SetTimeout(2.0);
    DisplayEvents("Before DIGITAL.TestPattern");
    CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(BurstName, false, TM_PASS));
    DisplayEvents("After DIGITAL.TestPattern");
    Breakpoint("BPSyncPat_04");

    // Verify that it does not time out.
    CHECK_EQUAL(false, DSP.Wait(digMwPins));
    DSP.Stop(mwPins);
    Breakpoint("BPSyncPat_05");

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    CHECK_EQUAL(ExpectedCycleCount, CycleCount);

    // Read captured samples
    FloatM2D datas = UTL_VOID;
    DSP.ReadWaveform(capturehf, digMwPins, datas, FloatM2D(UTL_VOID));
    if (IsDebug())
        std::cout << "captured data START AWG-Sync01,Sync02 DIG-Sync10,Sync11: " << capturehf << " " << datas << std::endl;
    // fft processing
    for (int idx = 0; idx < numDigMwPins; ++idx) {
        FloatM1D resultfft(MATH.DFTHarmonics(datas[idx], frequency, rate, numHarms));
        FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
        if (IsDebug() || snr < 45.0) {
            std::cout << "fft results: pin " << digMwPins[idx]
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
                DumpCapture(snr, idx, digMwPins, datas, __LINE__);
            for (int ndx = numHarms; ndx >= 2; --ndx)
                CHECK(resultfft[ndx * 3] <= resultfft[1]);
        }
    }

    // Re-execute pattern with sync01 and sync02 to awg and sync10 and sync11 to dig
    DSP.Start(mwPins);
    DisplayEvents("Before DIGITAL.TestPattern");
    CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(BurstName, false, TM_PASS));
    DisplayEvents("After DIGITAL.TestPattern");
    Breakpoint("BPSyncPat_06");

    CHECK_EQUAL(false, DSP.Wait(digMwPins));
    DSP.Stop(mwPins);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    CHECK_EQUAL(ExpectedCycleCount, CycleCount);

    // Read captured samples
    datas = UTL_VOID;
    DSP.ReadWaveform(capturehf, digMwPins, datas, FloatM2D(UTL_VOID));
    if (IsDebug())
        std::cout << "captured data START AWG-Sync01,Sync02 DIG-Sync10,Sync11: " << capturehf << " " << datas << std::endl;
    // fft processing
    for (int idx = 0; idx < numDigMwPins; ++idx) {
        FloatM1D resultfft(MATH.DFTHarmonics(datas[idx], frequency, rate, numHarms));
        FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
        if (IsDebug() || snr < 45.0) {
            std::cout << "fft results: pin " << digMwPins[idx]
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
                DumpCapture(snr, idx, digMwPins, datas, __LINE__);
            for (int ndx = numHarms; ndx >= 2; --ndx)
                CHECK(resultfft[ndx * 3] <= resultfft[1]);
        }
    }

    // Execute without sync
    DSP.DisconnectTrigger(mwPins, DSP_TRIGGER_START);

    DSP.Start(mwPins);
    Breakpoint("BPSyncPat_07");
    CHECK_EQUAL(false, DSP.Wait(digMwPins));
    DSP.Stop(mwPins);

    // Read captured samples
    datas = UTL_VOID;
    DSP.ReadWaveform(capturehf, digMwPins, datas, FloatM2D(UTL_VOID));
    if (IsDebug())
        std::cout << "captured data START AWG-CPU   DIG-CPU  : " << capturehf << " " << datas << std::endl;
    // fft processing
    for (int idx = 0; idx < numDigMwPins; ++idx) {
        FloatM1D resultfft(MATH.DFTHarmonics(datas[idx], frequency, rate, numHarms));
        FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
        if (IsDebug() || snr < 45.0) {
            std::cout << "fft results: pin " << digMwPins[idx]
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
                DumpCapture(snr, idx, digMwPins, datas, __LINE__);
            for (int ndx = numHarms; ndx >= 2; --ndx)
                CHECK(resultfft[ndx * 3] <= resultfft[1]);
        }
    }

    // DIGITAL.GetSyncRefs
    StringS1D BurstSyncRefs = DIGITAL.GetSyncRefs (BurstName);
    CHECK(BurstSyncRefs.GetSize() == 11);
    CHECK_EQUAL(BurstSyncRefs[0],  "SR01");
    CHECK_EQUAL(BurstSyncRefs[1],  "SR02");
    CHECK_EQUAL(BurstSyncRefs[2],  "SR03");
    CHECK_EQUAL(BurstSyncRefs[3],  "SR04");
    CHECK_EQUAL(BurstSyncRefs[4],  "SR05");
    CHECK_EQUAL(BurstSyncRefs[5],  "SR06");
    CHECK_EQUAL(BurstSyncRefs[6],  "SR07");
    CHECK_EQUAL(BurstSyncRefs[7],  "SR08");
    CHECK_EQUAL(BurstSyncRefs[8],  "SR09");
    CHECK_EQUAL(BurstSyncRefs[9],  "SR10");
    CHECK_EQUAL(BurstSyncRefs[10], "SR11");

    // Disconnect SyncRefs
    DIGITAL.DisconnectSyncRefs();
    DIGITAL.DisconnectSyncRefs(); // A second disconnect request should be silently ignored.

    // Disconnect DSP
    DSP.Disconnect(mwPins, (IsLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT);
    DSP.DisconnectTrigger(mwPins, DSP_TRIGGER_START);
    DSP.DeleteAllWaveforms();
    DisplayEvents("Test exit");
}

//------------------------------------------------------------------------------
TEST(MPD96TestSyncNoTriggers)
{
    TestMsg tm("MPD96TestSyncNoTriggers");
    DisplayEvents("Test entry");
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("TestGroupSync_MP1_D96_NoTriggers", "MaskTiming", "MaskLevels", "Levels0", "PatternSetup_MP1_D96_NoTriggers", "SyncTable_MP1_D96_ToDsp");
    CHECK(setupObjects.Valid());

    // Constants
    StringS const BurstNameNoTriggers("PatternBurst_MP1_D96_NoTriggers");
    StringS const sinehf("sinehf");
    StringS const capturehf("capturehf");

    // Trigger the AWG
    StringS const syncAwg1("SR01");
    StringS const syncAwg2("SR02");

    // Trigger the DIG
    StringS const syncDig1("SR10");
    StringS const syncDig2("SR11");

    PinML const awgMwPins("PinGroupAwgMw");
    PinML const digMwPins("PinGroupDigMw");
    PinML const mwPins("PinGroupMw");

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
    DSP.Initialize(mwPins);
    DSP.SetResolution(mwPins, DSP_RESOLUTION_HS); // must always be set 1st
    DSP.SetDUTImpedance(digMwPins, 0.0); // default is 50Ohm, do not use impedance here.
    DSP.Connect(mwPins, (IsLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT, DSP_MODE_DIFF);

    // Setup AWG
    DSP.DefineSineWaveform(sinehf, awgMwPins, amplitude, offsetDc, frequency, phase, pointsAwg);
    DSP.SetRange(sinehf, range);
    DSP.SetLoopCount(sinehf, 0);
    DSP.LoadWaveform(sinehf);
    DSP.SetFilter(sinehf, DSP_FILTER_LOW_PASS, frequency * 2);

    // Setup DIG
    DSP.DefineWaveform(capturehf, digMwPins);
    DSP.SetSampleRate(capturehf, rate);
    DSP.SetPoints(capturehf, pointsDig);
    DSP.SetRange(capturehf, range);
    DSP.SetFilter(capturehf, DSP_FILTER_BYPASS, 0.0);

    // Prepare
    DSP.Select(sinehf, awgMwPins);
    DSP.Select(capturehf, digMwPins);
    DSP.Prepare();

    // Connect src triggers
    DIGITAL.ConnectSyncRefs(BurstNameNoTriggers);    

    if(IsEUT()) {
        // This should generate an error. We don't need to see that in the HUT
        // Connect dest triggers
        DSP.ConnectTrigger("PinAwgMw1", DSP_TRIGGER_START, syncAwg1, DSP_TRIGGER_FALLING);
        DSP.ConnectTrigger("PinAwgMw2", DSP_TRIGGER_START, syncAwg2, DSP_TRIGGER_FALLING);

        DSP.ConnectTrigger("PinDigMw1", DSP_TRIGGER_START, syncDig1, DSP_TRIGGER_FALLING);
        DSP.ConnectTrigger("PinDigMw2", DSP_TRIGGER_START, syncDig2, DSP_TRIGGER_FALLING);
    }

    // Connect
    DIGITAL.Connect("PinGroupSyncSrc", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveState("PinGroupSyncSrc", DIGITAL_DRV_STATE_LOW);

    // Start DSP with executing the pattern with no triggers
    DSP.Start(mwPins);

    // Execute pattern with no triggers
    DIGITAL.SetTimeout(2.0);
    DisplayEvents("Before DIGITAL.TestPattern");
    CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(BurstNameNoTriggers, false, TM_PASS));
    DisplayEvents("After DIGITAL.TestPattern");

    // Verify that it does not time out.
    DSP.SetTimeout(2.0);
    CHECK_EQUAL(false, DSP.Wait(digMwPins));
    DSP.Stop(mwPins);

    UnsignedM ExpectedCycleCount(47640);
    UnsignedM CycleCount;
    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    CHECK_EQUAL(ExpectedCycleCount, CycleCount);

    // Disconnect SyncRefs
    DIGITAL.DisconnectSyncRefs();

    // Disconnect DSP
    DSP.Disconnect(mwPins, (IsLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT);
    DSP.DisconnectTrigger(mwPins, DSP_TRIGGER_START);
    DSP.DeleteAllWaveforms();
    DisplayEvents("Test exit");
}

//------------------------------------------------------------------------------
TEST(MPD96TestSync2)
{
    TestMsg tm("MPD96TestSync2");
    DisplayEvents("Test entry");
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("TestGroupSync_MP1_D96_ToDsp", "MaskTiming", "MaskLevels", "Levels0", "PatternSetup_MP1_D96_ToDsp", "SyncTable_MP1_D96_ToDsp");
    CHECK(setupObjects.Valid());

    // Constants
    StringS const BurstName("PatternBurst_MP1_D96_ToDsp_02");
    StringS const sinehf("sinehf");
    StringS const capturehf("capturehf");

    // Trigger the AWG
    StringS const syncAwg1("SR03");
    StringS const syncAwg2("SR04");

    // Trigger the DIG
    StringS const syncDig1("SR08");
    StringS const syncDig2("SR09");

    PinML const awgMwPins("PinGroupAwgMw");
    PinML const digMwPins("PinGroupDigMw");
    PinML const mwPins("PinGroupMw");

    UnsignedM ExpectedCycleCount(47640);

    int numDigMwPins(digMwPins.GetNumPins());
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
    DSP.Initialize(mwPins);
    DSP.SetResolution(mwPins, DSP_RESOLUTION_HS); // must always be set 1st
    DSP.SetDUTImpedance(digMwPins, 0.0); // default is 50Ohm, do not use impedance here.
    DSP.Connect(mwPins, (IsLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT, DSP_MODE_DIFF);

    // Setup AWG
    DSP.DefineSineWaveform(sinehf, awgMwPins, amplitude, offsetDc, frequency, phase, pointsAwg);
    DSP.SetRange(sinehf, range);
    DSP.SetLoopCount(sinehf, 0);
    DSP.LoadWaveform(sinehf);
    DSP.SetFilter(sinehf, DSP_FILTER_LOW_PASS, frequency * 2);

    // Setup DIG
    DSP.DefineWaveform(capturehf, digMwPins);
    DSP.SetSampleRate(capturehf, rate);
    DSP.SetPoints(capturehf, pointsDig);
    DSP.SetRange(capturehf, range);
    DSP.SetFilter(capturehf, DSP_FILTER_BYPASS, 0.0);

    // Prepare
    DSP.Select(sinehf, awgMwPins);
    DSP.Select(capturehf, digMwPins);
    DSP.Prepare();

    // Connect src triggers
    DIGITAL.ConnectSyncRefs(BurstName);
    DIGITAL.ConnectSyncRefs(BurstName); // A second connect for same burst should be silently ignored.

    // Connect dest triggers
    DSP.ConnectTrigger("PinAwgMw1", DSP_TRIGGER_START, syncAwg1, DSP_TRIGGER_FALLING);
    DSP.ConnectTrigger("PinAwgMw2", DSP_TRIGGER_START, syncAwg2, DSP_TRIGGER_FALLING);

    DSP.ConnectTrigger("PinDigMw1", DSP_TRIGGER_START, syncDig1, DSP_TRIGGER_FALLING);
    DSP.ConnectTrigger("PinDigMw2", DSP_TRIGGER_START, syncDig2, DSP_TRIGGER_FALLING);

    // Connect
    DIGITAL.Connect("PinGroupSyncSrc", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveState("PinGroupSyncSrc", DIGITAL_DRV_STATE_LOW);

    // Start DSP without executing the pattern
    DisplayEvents("Before DSP.Start - expect timeout");
    Breakpoint("BPSyncPat_01");
    DSP.Start(mwPins);
    Breakpoint("BPSyncPat_02");

    // Verify that it times out.
    DSP.SetTimeout(2.0);
    CHECK_EQUAL(!IsSim(), DSP.Wait(digMwPins));
    DSP.Stop(mwPins);

    // Start DSP with executing the pattern
    DisplayEvents("Before DSP.Start - expect no timeout");
    DSP.Start(mwPins);
    Breakpoint("BPSyncPat_03");

    // Execute pattern with sync03 and sync04 to awg and sync08 and sync09 to dig
    DIGITAL.SetTimeout(2.0);
    DisplayEvents("Before DIGITAL.TestPattern");
    CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(BurstName, false, TM_PASS));
    DisplayEvents("After DIGITAL.TestPattern");
    Breakpoint("BPSyncPat_04");

    // Verify that it does not time out.
    CHECK_EQUAL(false, DSP.Wait(digMwPins));
    DSP.Stop(mwPins);
    Breakpoint("BPSyncPat_05");

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    CHECK_EQUAL(ExpectedCycleCount, CycleCount);

    // Read captured samples
    FloatM2D datas = UTL_VOID;
    DSP.ReadWaveform(capturehf, digMwPins, datas, FloatM2D(UTL_VOID));
    if (IsDebug())
        std::cout << "captured data START AWG-Sync03,sync04 DIG-Sync08,sync09: " << capturehf << " " << datas << std::endl;
    // fft processing
    for (int idx = 0; idx < numDigMwPins; ++idx) {
        FloatM1D resultfft(MATH.DFTHarmonics(datas[idx], frequency, rate, numHarms));
        FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
        if (IsDebug() || snr < 45.0) {
            std::cout << "fft results: pin " << digMwPins[idx]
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
                DumpCapture(snr, idx, digMwPins, datas, __LINE__);
            for (int ndx = numHarms; ndx >= 2; --ndx)
                CHECK(resultfft[ndx * 3] <= resultfft[1]);
        }
    }

    // Re-execute pattern with sync03 and sync04 to awg and sync08 and 09 to dig
    DSP.Start(mwPins);
    DisplayEvents("Before DIGITAL.TestPattern");
    CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(BurstName, false, TM_PASS));
    DisplayEvents("After DIGITAL.TestPattern");
    Breakpoint("BPSyncPat_06");

    CHECK_EQUAL(false, DSP.Wait(digMwPins));
    DSP.Stop(mwPins);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    CHECK_EQUAL(ExpectedCycleCount, CycleCount);

    // Read captured samples
    datas = UTL_VOID;
    DSP.ReadWaveform(capturehf, digMwPins, datas, FloatM2D(UTL_VOID));
    if (IsDebug())
        std::cout << "captured data START AWG-Sync03,sync04 DIG-Sync08,sync09: " << capturehf << " " << datas << std::endl;
    // fft processing
    for (int idx = 0; idx < numDigMwPins; ++idx) {
        FloatM1D resultfft(MATH.DFTHarmonics(datas[idx], frequency, rate, numHarms));
        FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
        if (IsDebug() || snr < 45.0) {
            std::cout << "fft results: pin " << digMwPins[idx]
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
                DumpCapture(snr, idx, digMwPins, datas, __LINE__);
            for (int ndx = numHarms; ndx >= 2; --ndx)
                CHECK(resultfft[ndx * 3] <= resultfft[1]);
        }
    }

    // Execute without sync
    DSP.DisconnectTrigger(mwPins, DSP_TRIGGER_START);

    DSP.Start(mwPins);
    Breakpoint("BPSyncPat_07");
    CHECK_EQUAL(false, DSP.Wait(digMwPins));
    DSP.Stop(mwPins);

    // Read captured samples
    datas = UTL_VOID;
    DSP.ReadWaveform(capturehf, digMwPins, datas, FloatM2D(UTL_VOID));
    if (IsDebug())
        std::cout << "captured data START AWG-CPU   DIG-CPU  : " << capturehf << " " << datas << std::endl;
    // fft processing
    for (int idx = 0; idx < numDigMwPins; ++idx) {
        FloatM1D resultfft(MATH.DFTHarmonics(datas[idx], frequency, rate, numHarms));
        FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
        if (IsDebug() || snr < 45.0) {
            std::cout << "fft results: pin " << digMwPins[idx]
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
                DumpCapture(snr, idx, digMwPins, datas, __LINE__);
            for (int ndx = numHarms; ndx >= 2; --ndx)
                CHECK(resultfft[ndx * 3] <= resultfft[1]);
        }
    }

    // DIGITAL.GetSyncRefs
    StringS1D BurstSyncRefs = DIGITAL.GetSyncRefs (BurstName);
    CHECK(BurstSyncRefs.GetSize() == 11);
    CHECK_EQUAL(BurstSyncRefs[0],  "SR01");
    CHECK_EQUAL(BurstSyncRefs[1],  "SR02");
    CHECK_EQUAL(BurstSyncRefs[2],  "SR03");
    CHECK_EQUAL(BurstSyncRefs[3],  "SR04");
    CHECK_EQUAL(BurstSyncRefs[4],  "SR05");
    CHECK_EQUAL(BurstSyncRefs[5],  "SR06");
    CHECK_EQUAL(BurstSyncRefs[6],  "SR07");
    CHECK_EQUAL(BurstSyncRefs[7],  "SR08");
    CHECK_EQUAL(BurstSyncRefs[8],  "SR09");
    CHECK_EQUAL(BurstSyncRefs[9],  "SR10");
    CHECK_EQUAL(BurstSyncRefs[10], "SR11");

    // Disconnect SyncRefs
    DIGITAL.DisconnectSyncRefs();
    DIGITAL.DisconnectSyncRefs(); // A second disconnect request should be silently ignored.

    // Disconnect DSP
    DSP.Disconnect(mwPins, (IsLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT);
    DSP.DisconnectTrigger(mwPins, DSP_TRIGGER_START);
    DSP.DeleteAllWaveforms();
    DisplayEvents("Test exit");
}

//----------------------------------------------------------------------------
TEST(MTDMPD96TestSync_01)
{
    TestMsg tm("MTDMPD96TestSync_01");
    DisplayEvents("Test entry");
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("TestGroupSync_MTD", "MaskTiming", "MaskLevels", "Levels0", "PatternSetup_MTD", "SyncTable_MTD");
    CHECK(setupObjects.Valid());

    // Constants
    StringS const BurstName("PatternBurst_MTD_01");
    StringS const sinehf("sinehf");
    StringS const capturehf("capturehf");

    // Trigger the AWG from 2 domains
    StringS const syncAwg1("SRM01"); // D96
    StringS const syncAwg2("SRM10"); // MP1

    // Trigger the DIG from 2 domains
    StringS const syncDig1("SRM02"); // D96
    StringS const syncDig2("SRM11"); // MP1

    PinML const awgMwPins("PinGroupAwgMw");
    PinML const digMwPins("PinGroupDigMw");
    PinML const mwPins("PinGroupMw");

    UnsignedM ExpectedCycleCount(5955); // 450+1+5500+5

    int numDigMwPins(digMwPins.GetNumPins());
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
    DSP.Initialize(mwPins);
    DSP.SetResolution(mwPins, DSP_RESOLUTION_HS); // must always be set 1st
    DSP.SetDUTImpedance(digMwPins, 0.0); // default is 50Ohm, do not use impedance here.
    DSP.Connect(mwPins, (IsLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT, DSP_MODE_DIFF);

    // Setup AWG
    DSP.DefineSineWaveform(sinehf, awgMwPins, amplitude, offsetDc, frequency, phase, pointsAwg);
    DSP.SetRange(sinehf, range);
    DSP.SetLoopCount(sinehf, 0);
    DSP.LoadWaveform(sinehf);
    DSP.SetFilter(sinehf, DSP_FILTER_LOW_PASS, frequency * 2);

    // Setup DIG
    DSP.DefineWaveform(capturehf, digMwPins);
    DSP.SetSampleRate(capturehf, rate);
    DSP.SetPoints(capturehf, pointsDig);
    DSP.SetRange(capturehf, range);
    DSP.SetFilter(capturehf, DSP_FILTER_BYPASS, 0.0);

    // Prepare
    DSP.Select(sinehf, awgMwPins);
    DSP.Select(capturehf, digMwPins);
    DSP.Prepare();

    // Connect src triggers
    DIGITAL.ConnectSyncRefs(BurstName);
    DIGITAL.ConnectSyncRefs(BurstName); // A second connect for same burst should be silently ignored.

    // Connect dest triggers
    DSP.ConnectTrigger("PinAwgMw1", DSP_TRIGGER_START, syncAwg1, DSP_TRIGGER_FALLING);
    DSP.ConnectTrigger("PinAwgMw2", DSP_TRIGGER_START, syncAwg2, DSP_TRIGGER_FALLING);

    DSP.ConnectTrigger("PinDigMw1", DSP_TRIGGER_START, syncDig1, DSP_TRIGGER_FALLING);
    DSP.ConnectTrigger("PinDigMw2", DSP_TRIGGER_START, syncDig2, DSP_TRIGGER_FALLING);

    // Connect
    DIGITAL.Connect("PinGroupSyncSrc", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveState("PinGroupSyncSrc", DIGITAL_DRV_STATE_LOW);

    // Start DSP with executing the pattern
    DSP.Start(mwPins);

    // Execute pattern
    DIGITAL.SetTimeout(2.0);
    DisplayEvents("Before DIGITAL.TestPattern");
    CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(BurstName, false, TM_PASS));
    DisplayEvents("After DIGITAL.TestPattern");
    Breakpoint("AfterBurst");

    // Verify that it does not time out.
    CHECK_EQUAL(false, DSP.Wait(digMwPins));
    DSP.Stop(mwPins);
    Breakpoint("BPSyncPat_05");

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    CHECK_EQUAL(ExpectedCycleCount, CycleCount);

    // Read captured samples
    FloatM2D datas = UTL_VOID;
    DSP.ReadWaveform(capturehf, digMwPins, datas, FloatM2D(UTL_VOID));
    if (IsDebug())
        std::cout << "captured data START AWG-Sync01,Sync02 DIG-Sync10,Sync11: " << capturehf << " " << datas << std::endl;
    // fft processing
    for (int idx = 0; idx < numDigMwPins; ++idx) {
        FloatM1D resultfft(MATH.DFTHarmonics(datas[idx], frequency, rate, numHarms));
        FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
        if (IsDebug() || snr < 45.0) {
            std::cout << "fft results: pin " << digMwPins[idx]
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
                DumpCapture(snr, idx, digMwPins, datas, __LINE__);
            for (int ndx = numHarms; ndx >= 2; --ndx)
                CHECK(resultfft[ndx * 3] <= resultfft[1]);
        }
    }

    // Disconnect SyncRefs
    DIGITAL.DisconnectSyncRefs();
    DIGITAL.DisconnectSyncRefs(); // A second disconnect request should be silently ignored.

    // Disconnect DSP
    DSP.Disconnect(mwPins, (IsLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT);
    DSP.DisconnectTrigger(mwPins, DSP_TRIGGER_START);
    DSP.DeleteAllWaveforms();
    DisplayEvents("Test exit");
}

//----------------------------------------------------------------------------
TEST(MTDMPD96TestSync_02)
{
    TestMsg tm("MTDMPD96TestSync_02");
    DisplayEvents("Test entry");
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("TestGroupSync_MTD", "MaskTiming", "MaskLevels", "Levels0", "PatternSetup_MTD", "SyncTable_MTD");
    CHECK(setupObjects.Valid());

    // Constants
    StringS const BurstName("PatternBurst_MTD_02");
    StringS const sinehf("sinehf");
    StringS const capturehf("capturehf");

    // Trigger the AWG from 2 domains
    StringS const syncAwg1("SRM08"); // MP1
    StringS const syncAwg2("SRM02"); // D96

    // Trigger the DIG from 2 domains
    StringS const syncDig1("SRM01"); // D96
    StringS const syncDig2("SRM09"); // MP1

    PinML const awgMwPins("PinGroupAwgMw");
    PinML const digMwPins("PinGroupDigMw");
    PinML const mwPins("PinGroupMw");

    UnsignedM ExpectedCycleCount(5955); // 450+1+5500+5

    int numDigMwPins(digMwPins.GetNumPins());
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
    DSP.Initialize(mwPins);
    DSP.SetResolution(mwPins, DSP_RESOLUTION_HS); // must always be set 1st
    DSP.SetDUTImpedance(digMwPins, 0.0); // default is 50Ohm, do not use impedance here.
    DSP.Connect(mwPins, (IsLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT, DSP_MODE_DIFF);

    // Setup AWG
    DSP.DefineSineWaveform(sinehf, awgMwPins, amplitude, offsetDc, frequency, phase, pointsAwg);
    DSP.SetRange(sinehf, range);
    DSP.SetLoopCount(sinehf, 0);
    DSP.LoadWaveform(sinehf);
    DSP.SetFilter(sinehf, DSP_FILTER_LOW_PASS, frequency * 2);

    // Setup DIG
    DSP.DefineWaveform(capturehf, digMwPins);
    DSP.SetSampleRate(capturehf, rate);
    DSP.SetPoints(capturehf, pointsDig);
    DSP.SetRange(capturehf, range);
    DSP.SetFilter(capturehf, DSP_FILTER_BYPASS, 0.0);

    // Prepare
    DSP.Select(sinehf, awgMwPins);
    DSP.Select(capturehf, digMwPins);
    DSP.Prepare();

    // Connect src triggers
    DIGITAL.ConnectSyncRefs(BurstName);
    DIGITAL.ConnectSyncRefs(BurstName); // A second connect for same burst should be silently ignored.

    // Connect dest triggers
    DSP.ConnectTrigger("PinAwgMw1", DSP_TRIGGER_START, syncAwg1, DSP_TRIGGER_FALLING);
    DSP.ConnectTrigger("PinAwgMw2", DSP_TRIGGER_START, syncAwg2, DSP_TRIGGER_FALLING);

    DSP.ConnectTrigger("PinDigMw1", DSP_TRIGGER_START, syncDig1, DSP_TRIGGER_FALLING);
    DSP.ConnectTrigger("PinDigMw2", DSP_TRIGGER_START, syncDig2, DSP_TRIGGER_FALLING);

    // Connect
    DIGITAL.Connect("PinGroupSyncSrc", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveState("PinGroupSyncSrc", DIGITAL_DRV_STATE_LOW);

    // Start DSP with executing the pattern
    DSP.Start(mwPins);

    // Execute pattern with sync01 and sync02 to awg and sync10 and sync11 to dig
    DIGITAL.SetTimeout(2.0);
    DisplayEvents("Before DIGITAL.TestPattern");
    CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(BurstName, false, TM_PASS));
    DisplayEvents("After DIGITAL.TestPattern");
    Breakpoint("AfterBurst");

    // Verify that it does not time out.
    CHECK_EQUAL(false, DSP.Wait(digMwPins));
    DSP.Stop(mwPins);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    CHECK_EQUAL(ExpectedCycleCount, CycleCount);

    // Read captured samples
    FloatM2D datas = UTL_VOID;
    DSP.ReadWaveform(capturehf, digMwPins, datas, FloatM2D(UTL_VOID));
    if (IsDebug())
        std::cout << "captured data START AWG-Sync01,Sync02 DIG-Sync10,Sync11: " << capturehf << " " << datas << std::endl;
    // fft processing
    for (int idx = 0; idx < numDigMwPins; ++idx) {
        FloatM1D resultfft(MATH.DFTHarmonics(datas[idx], frequency, rate, numHarms));
        FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
        if (IsDebug() || snr < 45.0) {
            std::cout << "fft results: pin " << digMwPins[idx]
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
                DumpCapture(snr, idx, digMwPins, datas, __LINE__);
            for (int ndx = numHarms; ndx >= 2; --ndx)
                CHECK(resultfft[ndx * 3] <= resultfft[1]);
        }
    }

    // Disconnect SyncRefs
    DIGITAL.DisconnectSyncRefs();
    DIGITAL.DisconnectSyncRefs(); // A second disconnect request should be silently ignored.

    // Disconnect DSP
    DSP.Disconnect(mwPins, (IsLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT);
    DSP.DisconnectTrigger(mwPins, DSP_TRIGGER_START);
    DSP.DeleteAllWaveforms();
    DisplayEvents("Test exit");
}

//----------------------------------------------------------------------------
TEST(MTDMPD96TestSync_RevDomains_01)
{
    TestMsg tm("MTDMPD96TestSync_RevDomains_01");
    DisplayEvents("Test entry");
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("TestGroupSync_MTD_RevDomains", "MaskTiming", "MaskLevels", "Levels0", "PatternSetup_MTD_RevDomains", "SyncTable_MTD");
    CHECK(setupObjects.Valid());

    // Constants
    StringS const BurstName("PatternBurst_MTD_RevDomains_01");
    StringS const sinehf("sinehf");
    StringS const capturehf("capturehf");

    // Trigger the AWG from 2 domains
    StringS const syncAwg1("SRM01"); // D96
    StringS const syncAwg2("SRM10"); // MP1

    // Trigger the DIG from 2 domains
    StringS const syncDig1("SRM02"); // D96
    StringS const syncDig2("SRM11"); // MP1

    PinML const awgMwPins("PinGroupAwgMw");
    PinML const digMwPins("PinGroupDigMw");
    PinML const mwPins("PinGroupMw");

    UnsignedM ExpectedCycleCount(95280); // 8*(450+450+2+5500+5500+8)

    int numDigMwPins(digMwPins.GetNumPins());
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
    DSP.Initialize(mwPins);
    DSP.SetResolution(mwPins, DSP_RESOLUTION_HS); // must always be set 1st
    DSP.SetDUTImpedance(digMwPins, 0.0); // default is 50Ohm, do not use impedance here.
    DSP.Connect(mwPins, (IsLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT, DSP_MODE_DIFF);

    // Setup AWG
    DSP.DefineSineWaveform(sinehf, awgMwPins, amplitude, offsetDc, frequency, phase, pointsAwg);
    DSP.SetRange(sinehf, range);
    DSP.SetLoopCount(sinehf, 0);
    DSP.LoadWaveform(sinehf);
    DSP.SetFilter(sinehf, DSP_FILTER_LOW_PASS, frequency * 2);

    // Setup DIG
    DSP.DefineWaveform(capturehf, digMwPins);
    DSP.SetSampleRate(capturehf, rate);
    DSP.SetPoints(capturehf, pointsDig);
    DSP.SetRange(capturehf, range);
    DSP.SetFilter(capturehf, DSP_FILTER_BYPASS, 0.0);

    // Prepare
    DSP.Select(sinehf, awgMwPins);
    DSP.Select(capturehf, digMwPins);
    DSP.Prepare();

    // Connect src triggers
    DIGITAL.ConnectSyncRefs(BurstName);
    DIGITAL.ConnectSyncRefs(BurstName); // A second connect for same burst should be silently ignored.

    // Connect dest triggers
    DSP.ConnectTrigger("PinAwgMw1", DSP_TRIGGER_START, syncAwg1, DSP_TRIGGER_FALLING);
    DSP.ConnectTrigger("PinAwgMw2", DSP_TRIGGER_START, syncAwg2, DSP_TRIGGER_FALLING);

    DSP.ConnectTrigger("PinDigMw1", DSP_TRIGGER_START, syncDig1, DSP_TRIGGER_FALLING);
    DSP.ConnectTrigger("PinDigMw2", DSP_TRIGGER_START, syncDig2, DSP_TRIGGER_FALLING);

    // Connect
    DIGITAL.Connect("PinGroupSyncSrc", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveState("PinGroupSyncSrc", DIGITAL_DRV_STATE_LOW);

    // Start DSP with executing the pattern
    DSP.Start(mwPins);

    // Execute pattern with sync01 and sync02 to awg and sync10 and sync11 to dig
    DIGITAL.SetTimeout(2.0);
    DisplayEvents("Before DIGITAL.TestPattern");
    CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(BurstName, false, TM_PASS));
    DisplayEvents("After DIGITAL.TestPattern");
    Breakpoint("AfterBurst");

    // Verify that it does not time out.
    CHECK_EQUAL(false, DSP.Wait(digMwPins));
    DSP.Stop(mwPins);
    Breakpoint("BPSyncPat_05");

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    CHECK_EQUAL(ExpectedCycleCount, CycleCount);

    // Read captured samples
    FloatM2D datas = UTL_VOID;
    DSP.ReadWaveform(capturehf, digMwPins, datas, FloatM2D(UTL_VOID));
    if (IsDebug())
        std::cout << "captured data START AWG-Sync01,Sync02 DIG-Sync10,Sync11: " << capturehf << " " << datas << std::endl;
    // fft processing
    for (int idx = 0; idx < numDigMwPins; ++idx) {
        FloatM1D resultfft(MATH.DFTHarmonics(datas[idx], frequency, rate, numHarms));
        FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
        if (IsDebug() || snr < 45.0) {
            std::cout << "fft results: pin " << digMwPins[idx]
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
                DumpCapture(snr, idx, digMwPins, datas, __LINE__);
            for (int ndx = numHarms; ndx >= 2; --ndx)
                CHECK(resultfft[ndx * 3] <= resultfft[1]);
        }
    }

    // Disconnect SyncRefs
    DIGITAL.DisconnectSyncRefs();
    DIGITAL.DisconnectSyncRefs(); // A second disconnect request should be silently ignored.

    // Disconnect DSP
    DSP.Disconnect(mwPins, (IsLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT);
    DSP.DisconnectTrigger(mwPins, DSP_TRIGGER_START);
    DSP.DeleteAllWaveforms();
    DisplayEvents("Test exit");
}

//----------------------------------------------------------------------------
TEST(MTDMPD96TestSync_RevDomains_02)
{
    TestMsg tm("MTDMPD96TestSync_RevDomains_02");
    DisplayEvents("Test entry");
    UTL_ErrorLog::instance()->SetUnitTestCheckAdvisory(true);

    UnitTestSetupObjects setupObjects("TestGroupSync_MTD_RevDomains", "MaskTiming", "MaskLevels", "Levels0", "PatternSetup_MTD_RevDomains", "SyncTable_MTD");
    CHECK(setupObjects.Valid());

    // Constants
    StringS const BurstName("PatternBurst_MTD_RevDomains_02");
    StringS const sinehf("sinehf");
    StringS const capturehf("capturehf");

    // Trigger the AWG from 2 domains
    StringS const syncAwg1("SRM08"); // MP1
    StringS const syncAwg2("SRM02"); // D96

    // Trigger the DIG from 2 domains
    StringS const syncDig1("SRM01"); // D96
    StringS const syncDig2("SRM09"); // MP1

    PinML const awgMwPins("PinGroupAwgMw");
    PinML const digMwPins("PinGroupDigMw");
    PinML const mwPins("PinGroupMw");

    UnsignedM ExpectedCycleCount(95280); // 8*(450+450+2+5500+5500+8)

    int numDigMwPins(digMwPins.GetNumPins());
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
    DSP.Initialize(mwPins);
    DSP.SetResolution(mwPins, DSP_RESOLUTION_HS); // must always be set 1st
    DSP.SetDUTImpedance(digMwPins, 0.0); // default is 50Ohm, do not use impedance here.
    DSP.Connect(mwPins, (IsLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT, DSP_MODE_DIFF);

    // Setup AWG
    DSP.DefineSineWaveform(sinehf, awgMwPins, amplitude, offsetDc, frequency, phase, pointsAwg);
    DSP.SetRange(sinehf, range);
    DSP.SetLoopCount(sinehf, 0);
    DSP.LoadWaveform(sinehf);
    DSP.SetFilter(sinehf, DSP_FILTER_LOW_PASS, frequency * 2);

    // Setup DIG
    DSP.DefineWaveform(capturehf, digMwPins);
    DSP.SetSampleRate(capturehf, rate);
    DSP.SetPoints(capturehf, pointsDig);
    DSP.SetRange(capturehf, range);
    DSP.SetFilter(capturehf, DSP_FILTER_BYPASS, 0.0);

    // Prepare
    DSP.Select(sinehf, awgMwPins);
    DSP.Select(capturehf, digMwPins);
    DSP.Prepare();

    // Connect src triggers
    DIGITAL.ConnectSyncRefs(BurstName);
    DIGITAL.ConnectSyncRefs(BurstName); // A second connect for same burst should be silently ignored.

    // Connect dest triggers
    DSP.ConnectTrigger("PinAwgMw1", DSP_TRIGGER_START, syncAwg1, DSP_TRIGGER_FALLING);
    DSP.ConnectTrigger("PinAwgMw2", DSP_TRIGGER_START, syncAwg2, DSP_TRIGGER_FALLING);

    DSP.ConnectTrigger("PinDigMw1", DSP_TRIGGER_START, syncDig1, DSP_TRIGGER_FALLING);
    DSP.ConnectTrigger("PinDigMw2", DSP_TRIGGER_START, syncDig2, DSP_TRIGGER_FALLING);

    // Connect
    DIGITAL.Connect("PinGroupSyncSrc", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveState("PinGroupSyncSrc", DIGITAL_DRV_STATE_LOW);

    // Start DSP with executing the pattern
    DSP.Start(mwPins);

    // Execute pattern with sync01 and sync02 to awg and sync10 and sync11 to dig
    DIGITAL.SetTimeout(2.0);
    DisplayEvents("Before DIGITAL.TestPattern");
    CHECK_EQUAL(TM_PASS, DIGITAL.TestPattern(BurstName, false, TM_PASS));
    DisplayEvents("After DIGITAL.TestPattern");
    Breakpoint("AfterBurst");

    // Verify that it does not time out.
    CHECK_EQUAL(false, DSP.Wait(digMwPins));
    DSP.Stop(mwPins);

    DIGITAL.ReadCounter(DIGITAL_CYCLE_COUNTER, CycleCount, ExpectedCycleCount);
    CHECK_EQUAL(ExpectedCycleCount, CycleCount);

    // Read captured samples
    FloatM2D datas = UTL_VOID;
    DSP.ReadWaveform(capturehf, digMwPins, datas, FloatM2D(UTL_VOID));
    if (IsDebug())
        std::cout << "captured data START AWG-Sync01,Sync02 DIG-Sync10,Sync11: " << capturehf << " " << datas << std::endl;
    // fft processing
    for (int idx = 0; idx < numDigMwPins; ++idx) {
        FloatM1D resultfft(MATH.DFTHarmonics(datas[idx], frequency, rate, numHarms));
        FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
        if (IsDebug() || snr < 45.0) {
            std::cout << "fft results: pin " << digMwPins[idx]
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
                DumpCapture(snr, idx, digMwPins, datas, __LINE__);
            for (int ndx = numHarms; ndx >= 2; --ndx)
                CHECK(resultfft[ndx * 3] <= resultfft[1]);
        }
    }

    // Disconnect SyncRefs
    DIGITAL.DisconnectSyncRefs();
    DIGITAL.DisconnectSyncRefs(); // A second disconnect request should be silently ignored.

    // Disconnect DSP
    DSP.Disconnect(mwPins, (IsLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT);
    DSP.DisconnectTrigger(mwPins, DSP_TRIGGER_START);
    DSP.DeleteAllWaveforms();
    DisplayEvents("Test exit");
}
