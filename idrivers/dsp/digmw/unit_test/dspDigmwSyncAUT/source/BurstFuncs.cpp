#include <Unison.h>

#define BREAK(name) {\
  static char const BPName[] = name;\
  if (RunTime.BreakpointActive(BPName))\
    RunTime.Breakpoint(BPName, BPName);\
}

//namespace {
  static PatternBurst ActiveBurst;

  // Tolerance must be unsigned value
  FloatM getTolerance(FloatM toleranceM /* make copy here */, double def) {
    for (SiteIter str(ActiveSites.Begin()); !str.End(); ++str) {
      FloatS &tolerance(toleranceM[*str]);
      if      (tolerance <  0.0)
        tolerance = -tolerance;
      else if (tolerance == 0.0)
        tolerance = def;
    }
    return toleranceM;
  }

  void CHECK_CLOSE(FloatM const &ref, FloatM const &val, FloatM const &tolerance) {
    if (val < (ref - tolerance) || val > (ref + tolerance))
      std::cout << "Error: " << ref << " != " << val << ", ~" << tolerance << std::endl;
  }
//}

TMResultM ExecBurst()
{
    return DIGITAL.TestPattern(ActiveBurst.GetName());
}

TMResultM BasicBurst(const StringS &BurstName, const StringS &SyncRefAwg, const StringS &SyncRefDig, const DSPTriggerTypeS TriggerType, const BoolS IsLoopback, FloatM2D &Datas)
{
  bool isLoopback(IsLoopback == true);
  Datas = UTL_VOID;

  ActiveBurst = BurstName;
  //UTL_DELAY_MANAGER* delayMgr(UTL_DELAY_MANAGER::GetDelayManager());

  if (ActiveBurst.Valid()) {
    PinML const awgPins("awgPins");
    PinML const digPins("digPins");
    PinML const dspPins("dspPins");

    CallbackFunction CB(ExecBurst);		// Queue callback into system

    // Init all to default
    DSP.Initialize(dspPins);

    DSP.SetResolution(dspPins, DSP_RESOLUTION_HS); // must always be set 1st
    DSP.SetCommonModeOffset(awgPins, 0.0);

    // Connect
    DSP.Connect(dspPins, (isLoopback) ? DSP_LOOPBACK : DSP_TO_DUT, DSP_MODE_DIFF);
    DSP.SetDUTImpedance(dspPins, 0.0);

    FloatM const range(1.5V);
    FloatM frequency(10kHz);

    // setup AWG
    StringS const sinehf("sinehf");
    FloatM amplitude(1.0V);
    FloatM offsetDc(-0.5V);
    FloatM phase(0.0);
    FloatM points(1024.0);
    DSP.DefineSineWaveform(sinehf, awgPins, amplitude, offsetDc, frequency, phase, points);
    DSP.SetRange(sinehf, range);
    DSP.SetLoopCount(sinehf, 0);
    DSP.LoadWaveform(sinehf);
    DSP.SetFilter(sinehf, DSP_FILTER_LOW_PASS, frequency * 2);

    // setup DIG
    struct Captures {
      StringS const name;
      PinML pin;
      FloatM const rate;
      int decimation;
    };
    points = 2048;
    enum { NumCaptures = 1 };
    Captures capture[NumCaptures] = {
    {"capturehf", digPins, points * frequency / 10, 1}, // HF: 10 periods
    /*{"capturelf", dig2, points * frequency / 20, 4}*/}; // HA: 40 = 20 * decimation periods, with decimation = 8 * (1024 / 2048) periods
    for (int cdx = 0; cdx < NumCaptures; ++cdx) {
      DSP.DefineWaveform(capture[cdx].name, capture[cdx].pin);
      DSP.SetSampleRate(capture[cdx].name, capture[cdx].rate);
      DSP.SetPoints(capture[cdx].name, points);
      DSP.SetRange(capture[cdx].name, range);
      DSP.SetFilter(capture[cdx].name, DSP_FILTER_BYPASS, 0.0);
    }

    // prepare
    DSP.Select(sinehf, awgPins);
    for (int cdx = 0; cdx < NumCaptures; ++cdx)
      DSP.Select(capture[cdx].name, capture[cdx].pin);
    DSP.Prepare();

    StringS const sync1("Sync1"), sync2("Sync2");
    bool isTrigAwg(SyncRefAwg == sync1 || SyncRefAwg == sync2);
    bool isTrigDig(SyncRefDig == sync1 || SyncRefDig == sync2);
    bool isSync1(SyncRefAwg == sync1 || SyncRefDig == sync1);
    bool isSync2(SyncRefAwg == sync2 || SyncRefDig == sync2);
    DSPTriggerTypeS trigType((TriggerType == DSP_TRIGGER_STEP) ? DSP_TRIGGER_STEP : DSP_TRIGGER_START);
    if (isTrigAwg || isTrigDig) {
      if (isSync1)
        DIGITAL.ConnectSyncRefTrigger(sync1, "P30", DIGITAL_CMP_VOH, EDGE_FALLING/*EDGE_RISING*/, DIGITAL_TRIGGER_PULSE);
      if (isSync2)
        DIGITAL.ConnectSyncRefTrigger(sync2, "P31", DIGITAL_CMP_VOH, EDGE_FALLING/*EDGE_RISING*/, DIGITAL_TRIGGER_PULSE);

      if (isTrigAwg)
        DSP.ConnectTrigger(awgPins, trigType, SyncRefAwg, DSP_TRIGGER_RISING);
      if (isTrigDig)
        DSP.ConnectTrigger(digPins, trigType, SyncRefDig, DSP_TRIGGER_RISING);

      if (isSync1 || isSync2) {
        DIGITAL.Connect("DataPins", DIGITAL_DCL_TO_DUT);
        DIGITAL.SetDriveState("AllPins", DIGITAL_DRV_STATE_LOW);
      }
    }

   // start and trigger
BREAK("BeforeStart");
    DSP.Start(dspPins);
BREAK("AfterStartBeforePattern");

    TMResultM Result = DIGITAL.TestPattern(BurstName);
BREAK("AfterPatternBeforeWait");

    // wait
    DSP.SetTimeout(10.0);
    BoolM1D status(DSP.Wait(digPins));

    // stop
    DSP.Stop(dspPins);

    // Disconnect
    DSP.Disconnect(dspPins, (isLoopback) ? DSP_LOOPBACK : DSP_TO_DUT);


    if (isTrigAwg || isTrigDig) {
      DSP.DisconnectTrigger(dspPins, trigType);
      if (isSync1)
        DIGITAL.DisconnectSyncRef(sync1);
      if (isSync2)
        DIGITAL.DisconnectSyncRef(sync2);
    }

    if (status != false) {
     std::cout << "Error: wait: " << status << std::endl;
      for (SiteIter str = ActiveSites.Begin(); !str.End(); ++str)
        if (status[*str] == true)
          Result[*str] = TM_FAIL;
    }
    else {
    offsetDc *= 2; // DIFF
    amplitude *= 2; // DIFF

    IntS numHarms = 5;
    // read captured samples
    for (int cdx = 0; cdx < NumCaptures; ++cdx) {
      std::string msg("DSP.ReadWaveform(");
      msg += capture[cdx].name + ", " + capture[cdx].pin + ", UTL_VOID)";
      DSP.ReadWaveform(capture[cdx].name, capture[cdx].pin, Datas, UTL_VOID);
      std::cout << "captured data: " << capture[cdx].name << " " << Datas << std::endl;
      //for (int idx = 0; idx < 100; ++idx)
        //std::cout << " [" << std::setw(2) << idx << "]=" << Datas[0][idx] << std::endl;
      //  std::cout << Datas[0][idx] << std::endl;
BREAK("AfterCapture");

      int const numPins(capture[cdx].pin.GetNumPins());
      if (numPins * points[SITE_1] != Datas.GetSize(0))
        std::cout << "Error: invalid size: " << (numPins * points[SITE_1]) << " != " << Datas.GetSize(0) << std::endl;
      if (points[SITE_1] != Datas.GetSize(1))
        std::cout << "Error: invalid points: " << points[SITE_1] << " != " << Datas.GetSize(1) << std::endl;

      // fft processing
      //for (PinMLIter pItr = capture[cdx].pin.Begin()), int idx = 0; !pItr.End(); ++pItr, ++idx) {
      for (int idx = 0; idx < numPins; ++idx) {
        FloatM1D resultfft = MATH.DFTHarmonics(Datas[idx], frequency, capture[cdx].rate / capture[cdx].decimation, numHarms);
        FloatM snr(CONV.MagRatioTodB(resultfft[0] / resultfft[1]));

        //if (isDebug() || snr < ((capture[cdx].decimation > 1) ? 70.0 : 45.0)) {
        if (snr < ((capture[cdx].decimation > 1) ? 70.0 : 45.0)) {
          std::cout << "fft results: pin " << capture[cdx].pin[idx]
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
        if (snr < ((capture[cdx].decimation > 1) ? 70.0 : 45.0))
          std::cout << "Error: SNR: " << snr << " < " << ((capture[cdx].decimation > 1) ? 70.0 : 45.0) << std::endl;
        for (int jdx = numHarms; jdx >= 2; --jdx)
          if (resultfft[jdx * 3] > resultfft[1])
            std::cout << "Error: noisy: " << resultfft[jdx * 3] << " > " << resultfft[1] << std::endl;
        std::cout << std::endl;
      }
    }
    }
    DSP.DeleteAllWaveforms();

   return Result;
  }
  return TM_PARAM_FAIL;
}
