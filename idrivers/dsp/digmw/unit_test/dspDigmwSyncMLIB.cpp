// Copyright (C) LTX-Credence Corporation 2010
//               ALL RIGHTS RESERVED
//-----------------------------------------------------------------------------
// dspDigmwSyncMLIB.cpp
//-----------------------------------------------------------------------------
// This unit tests all the sync functionality of the awgmw and digmw drivers.
// Requires a tester with at least 1 multiwave board, in order to pass.
//
// This is a 2 site program.
// P30
// P31
// digPin1P and awgPin1P are channels 1P and 2P.
// digPin2P and awgPin2P are channels 3P and 4P.
// digPin1N and awgPin1N are channels 1N and 2N.
// digPin2N and awgPin2N are channels 3N and 4N.
// awgPins = awgPin1P+awgPin2P
// digPins = digPin1P+digPin2P
// dspPins = awgPins+digPins
//-----------------------------------------------------------------------------

#ifndef RUNTIMEDATA_HXX
#include <RunTimeData.hxx>
#endif
#include "UnisonDriver.h"
#include <unit_test/LtxUtso.h>
#include "testerbus/manager/TesterBusIf.h"

//-----------------------------------------------------------------------------
// Support functions
//-----------------------------------------------------------------------------
namespace {
  UTL_DRIVER_MANAGER *dvrMgr = UTL_DRIVER_MANAGER::GetDriverManager();

  // return true is on simulator
  bool isSim() {
    static bool isSim = dvrMgr->isSimulator();
    return isSim;
  }

  // Tolerance must be unsigned value
  FloatM getTolerance(FloatM toleranceM /* make copy here */, double def) {
    for (SiteIter str(ActiveSites.Begin()); !str.End(); ++str) {
      FloatSRef tolerance(toleranceM[*str]);
      if      (tolerance <  0.0)
        tolerance = -tolerance;
      else if (tolerance == 0.0)
        tolerance = def;
    }
    return toleranceM;
  }
  // Multiwave DMD driver register dump helper to debug on tester
  // setenv DMD_DEBUG
  // dspDigmwSyncSHUT.ut |& tee dspDigmwSyncS<tester>.log
  // perl /u/dlam/bin/cleanmwlog.pl dspDigmwSyncS<tester>.log > dspDigmwSyncS<tester>c.log
  // view readable debug file dspDigmwSyncS<tester>c.log
  bool isDebug() {
    static bool debug = !!::getenv("DMD_DEBUG") || !!::getenv("MW_DEBUG");
    return debug;
  }
  bool isLoopback() {
    static bool loopback = !::getenv("MW_DEBUG_2DUT");
    return loopback;
  }
}

//----------------------------------------------------------------------------
// This must be the first test
TEST (LoadBoardCheck)
{
    if(!LTXC::Core::TesterBusIf().getSystemConfiguratorName().compare("PHX"))
        CHECK_ABORT_FAIL_UT(UT_ValidateLoadBoard(UT_LoadBoard(0, 0, 0, 0))); // no load board
}

// Test the Sync trigger Start
TEST(SyncTriggerStart)
{
  if (isSim()) // run on tester only
    return;

    // check successful SyncTable sync line allocation
    UnitTestSetupObjects setupObjects("TestGroupSync__0", "MaskTiming", "MaskLevels", "Levels1",
                                      "PatternSetup1", "SyncTable1" );
    CHECK(setupObjects.Valid());

    StringS const BurstName("PatternBurst1");

    PinML const awgPins("PinGroupAwgPins");
    PinML const digPins("PinGroupDigPins");
    PinML const dspPins("PinGroupDspPins");

    DSP.Initialize(dspPins);
    DSP.SetResolution(dspPins, DSP_RESOLUTION_HS); // must always be set 1st
    DSP.SetDUTImpedance(digPins, 0.0); // default is 50Ohm, do not use impedance here.
    DSP.Connect(dspPins, (isLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT, DSP_MODE_DIFF);

    FloatM const range(1.5);
    FloatM frequency(10e3);

    // setup AWG
    StringS const sinehf("sinehf");
    FloatM amplitude(1.0);
    FloatM offsetDc(-0.5);
    FloatM phase(0.0);
    FloatM points(1024.0);
    DSP.DefineSineWaveform(sinehf, awgPins, amplitude, offsetDc, frequency, phase, points);
    DSP.SetRange(sinehf, range);
    DSP.SetLoopCount(sinehf, 0);
    DSP.LoadWaveform(sinehf);
    DSP.SetFilter(sinehf, DSP_FILTER_LOW_PASS, frequency * 2);

    // setup DIG
    StringS const capturehf("capturehf");
    int cycles(10);
    FloatM const rate(points * frequency / cycles);
    points = 2048;
    DSP.DefineWaveform(capturehf, digPins);
    DSP.SetSampleRate(capturehf, rate);
    DSP.SetPoints(capturehf, points);
    DSP.SetRange(capturehf, range);
    DSP.SetFilter(capturehf, DSP_FILTER_BYPASS, 0.0);

    // prepare
    DSP.Select(sinehf, awgPins);
    DSP.Select(capturehf, digPins);
    DSP.Prepare();

    // Connect triggers
    StringS const sync2("Sync2");
    DIGITAL.ConnectSyncRefTrigger(sync2, "P031", DIGITAL_CMP_VOH, EDGE_FALLING/*EDGE_RISING*/, DIGITAL_TRIGGER_PULSE);
    DSP.ConnectTrigger(digPins, DSP_TRIGGER_START, sync2, DSP_TRIGGER_FALLING);

    // connect
    DIGITAL.Connect("AllPins", DIGITAL_DCL_TO_DUT);
    DIGITAL.SetDriveState("AllPins", DIGITAL_DRV_STATE_LOW);

    // ************************************************************************
    // Execute pattern with cpu sync to awg and sync2 to dig
    DSP.Start(dspPins);
    TMResultM resultM = DIGITAL.TestPattern(BurstName, false, TM_PASS);
    DSP.SetTimeout(5.0);
    CHECK_EQUAL(false, DSP.Wait(digPins));

    // read captured samples
    FloatM2D datas = UTL_VOID;
    DSP.ReadWaveform(capturehf, digPins, datas, FloatM2D(UTL_VOID));
    if (isDebug())
      std::cout << "captured data START AWG-CPU   DIG-Sync2: " << capturehf << " " << datas << std::endl;
    // fft processing
    offsetDc *= 2; // DIFF
    amplitude *= 2; // DIFF
    int const numPins(digPins.GetNumPins());
    IntS numHarms = 5;
    for (int idx = 0; idx < numPins; ++idx) {
      FloatM1D resultfft(MATH.DFTHarmonics(datas[idx], frequency, rate, numHarms));
      FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
      if (isDebug() || snr < 45.0) {
        std::cout << "fft results: pin " << digPins[idx]
                  << "\n  DC       = " << resultfft[2]
                  << "\n  RMS      = " << resultfft[0]
                  << "\n  noise    = " << resultfft[1]
                  << "\n  SNR (dB) = " << snr;
        for (int idx = numHarms; idx >= 2; --idx)
          std::cout << "\n  Harm" << idx << " = " << resultfft[idx * 3];
        std::cout << std::endl;
      }

      CHECK_CLOSE(offsetDc, resultfft[2], getTolerance(offsetDc * 0.2, 1e-2)); // 20%
      CHECK_CLOSE(amplitude, resultfft[0], getTolerance(amplitude * 0.2, 1e-2)); // 20%
      CHECK(snr >= 45.0);
      for (int ndx = numHarms; ndx >= 2; --ndx)
        CHECK(resultfft[ndx * 3] <= resultfft[1]);
      if (isDebug())
        std::cout << std::endl;
    }

    // ************************************************************************
    // Re-execute pattern with cpu sync to awg and sync2 to dig
    DSP.Start(digPins);
    DIGITAL.TestPattern(BurstName, false, TM_PASS);
    CHECK_EQUAL(false, DSP.Wait(digPins));
    DSP.Stop(dspPins);

    // read captured samples
    datas = UTL_VOID;
    DSP.ReadWaveform(capturehf, digPins, datas, FloatM2D(UTL_VOID));
    if (isDebug())
      std::cout << "captured data START AWG-CPU   DIG-Sync2: " << capturehf << " " << datas << std::endl;
    for (int idx = 0; idx < numPins; ++idx) {
      // fft processing
      FloatM1D resultfft(MATH.DFTHarmonics(datas[idx], frequency, rate, numHarms));
      FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
      if (isDebug() || snr < 45.0) {
        std::cout << "fft results: pin " << digPins[idx]
                  << "\n  DC       = " << resultfft[2]
                  << "\n  RMS      = " << resultfft[0]
                  << "\n  noise    = " << resultfft[1]
                  << "\n  SNR (dB) = " << snr;
        for (int idx = numHarms; idx >= 2; --idx)
          std::cout << "\n  Harm" << idx << " = " << resultfft[idx * 3];
        std::cout << std::endl;
      }

      CHECK_CLOSE(offsetDc, resultfft[2], getTolerance(offsetDc * 0.2, 1e-2)); // 20%
      CHECK_CLOSE(amplitude, resultfft[0], getTolerance(amplitude * 0.2, 1e-2)); // 20%
      CHECK(snr >= 45.0);
      for (int ndx = numHarms; ndx >= 2; --ndx)
        CHECK(resultfft[ndx * 3] <= resultfft[1]);
      if (isDebug())
        std::cout << std::endl;
    }

    // ************************************************************************
    // Execute without sync
    DSP.DisconnectTrigger(dspPins, DSP_TRIGGER_START);

    DSP.Start(dspPins);
    CHECK_EQUAL(false, DSP.Wait(digPins));

    // read captured samples
    datas = UTL_VOID;
    DSP.ReadWaveform(capturehf, digPins, datas, FloatM2D(UTL_VOID));
    if (isDebug())
      std::cout << "captured data START AWG-CPU   DIG-CPU  : " << capturehf << " " << datas << std::endl;
    for (int idx = 0; idx < numPins; ++idx) {
      // fft processing
      FloatM1D resultfft(MATH.DFTHarmonics(datas[idx], frequency, rate, numHarms));
      FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
      if (isDebug() || snr < 45.0) {
        std::cout << "fft results: pin " << digPins[idx]
                  << "\n  DC       = " << resultfft[2]
                  << "\n  RMS      = " << resultfft[0]
                  << "\n  noise    = " << resultfft[1]
                  << "\n  SNR (dB) = " << snr;
        for (int idx = numHarms; idx >= 2; --idx)
          std::cout << "\n  Harm" << idx << " = " << resultfft[idx * 3];
        std::cout << std::endl;
      }

      CHECK_CLOSE(offsetDc, resultfft[2], getTolerance(offsetDc * 0.2, 1e-2)); // 20%
      CHECK_CLOSE(amplitude, resultfft[0], getTolerance(amplitude * 0.2, 1e-2)); // 20%
      CHECK(snr >= 45.0);
      for (int ndx = numHarms; ndx >= 2; --ndx)
        CHECK(resultfft[ndx * 3] <= resultfft[1]);
      if (isDebug())
        std::cout << std::endl;
    }

    // ************************************************************************
    // Re-execute pattern with cpu sync to awg and sync2 to dig
    DSP.ConnectTrigger(digPins, DSP_TRIGGER_START, sync2, DSP_TRIGGER_RISING);
    DSP.Start(dspPins);
    DIGITAL.TestPattern(BurstName, false, TM_PASS);
    CHECK_EQUAL(false, DSP.Wait(digPins));
    DSP.Stop(dspPins);

    // Disconnect
    DSP.DisconnectTrigger(digPins, DSP_TRIGGER_START);
    DIGITAL.DisconnectSyncRef(sync2);

    // read captured samples
    datas = UTL_VOID;
    DSP.ReadWaveform(capturehf, digPins, datas, FloatM2D(UTL_VOID));
    if (isDebug())
      std::cout << "captured data START AWG-CPU   DIG-Sync2: " << capturehf << " " << datas << std::endl;
    for (int idx = 0; idx < numPins; ++idx) {
      // fft processing
      FloatM1D resultfft(MATH.DFTHarmonics(datas[idx], frequency, rate, numHarms));
      FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
      if (isDebug() || snr < 45.0) {
        std::cout << "fft results: pin " << digPins[idx]
                  << "\n  DC       = " << resultfft[2]
                  << "\n  RMS      = " << resultfft[0]
                  << "\n  noise    = " << resultfft[1]
                  << "\n  SNR (dB) = " << snr;
        for (int idx = numHarms; idx >= 2; --idx)
          std::cout << "\n  Harm" << idx << " = " << resultfft[idx * 3];
        std::cout << std::endl;
      }

      CHECK_CLOSE(offsetDc, resultfft[2], getTolerance(offsetDc * 0.2, 1e-2)); // 20%
      CHECK_CLOSE(amplitude, resultfft[0], getTolerance(amplitude * 0.2, 1e-2)); // 20%
      CHECK(snr >= 45.0);
      for (int ndx = numHarms; ndx >= 2; --ndx)
        CHECK(resultfft[ndx * 3] <= resultfft[1]);
      if (isDebug())
        std::cout << std::endl;
    }

    // ************************************************************************
    // Sync1 on P30 is a shared digital trigger across all sites
    // The purpose of this test is to ensure digital triggers always fire
    StringS const sync1("Sync1");
    Sites SavedSites = ActiveSites;
    // serialize sites and run trigger tests
    for (SiteIter siteItr = ActiveSites.Begin(); !siteItr.End(); ++siteItr) {
        // disable site
        RunTime.SetActiveSites(*siteItr);
        DIGITAL.ConnectSyncRefTrigger(sync1, "P030", DIGITAL_CMP_VOH, EDGE_FALLING/*EDGE_RISING*/, DIGITAL_TRIGGER_PULSE);
        DSP.ConnectTrigger(digPins, DSP_TRIGGER_START, sync1, DSP_TRIGGER_RISING);
        DSP.Start(dspPins);
        DIGITAL.TestPattern(BurstName, false, TM_PASS);
        CHECK_EQUAL(false, DSP.Wait(digPins));
        DSP.Stop(dspPins);
        // disconnect
        DSP.DisconnectTrigger(digPins, DSP_TRIGGER_START);
        DIGITAL.DisconnectSyncRef(sync1);

        // read captured samples
        datas = UTL_VOID;
		DSP.ReadWaveform(capturehf, digPins, datas, FloatM2D(UTL_VOID));
        if (isDebug())
            std::cout << "captured data START AWG-CPU   DIG-Sync1: " << capturehf << " " << datas << std::endl;
        for (int idx = 0; idx < numPins; ++idx) {
            // fft processing
            FloatM1D resultfft(MATH.DFTHarmonics(datas[idx], frequency, rate, numHarms));
            FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));
            if (isDebug() || snr < 45.0) {
                std::cout << "fft results: pin " << digPins[idx]
                          << "\n  DC       = " << resultfft[2]
                          << "\n  RMS      = " << resultfft[0]
                          << "\n  noise    = " << resultfft[1]
                          << "\n  SNR (dB) = " << snr;
                for (int idx = numHarms; idx >= 2; --idx)
                    std::cout << "\n  Harm" << idx << " = " << resultfft[idx * 3];
                std::cout << std::endl;
            }

            CHECK_CLOSE(offsetDc, resultfft[2], getTolerance(offsetDc * 0.2, 1e-2)); // 20%
            CHECK_CLOSE(amplitude, resultfft[0], getTolerance(amplitude * 0.2, 1e-2)); // 20%
            CHECK(snr >= 45.0);
            for (int ndx = numHarms; ndx >= 2; --ndx)
                CHECK(resultfft[ndx * 3] <= resultfft[1]);
            if (isDebug())
                std::cout << std::endl;
        }
    }
    
    // restore sites
    RunTime.SetActiveSites(SavedSites);
    
    // Disconnect
    DSP.Disconnect(dspPins, (isLoopback()) ? DSP_LOOPBACK : DSP_TO_DUT);
    DSP.DeleteAllWaveforms();
}
