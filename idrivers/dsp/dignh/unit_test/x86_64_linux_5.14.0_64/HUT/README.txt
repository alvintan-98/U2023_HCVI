Nighthawk DSP HUT ReadMe

Test Name: TestDignhHUT.ut

Purpose:    Test Nighthawk Digitizer with actual hardware

Owner:      Brian Joss

Created:    May 19, 2014

History: 
            May 19, 2014: Created

Supported Testers:
            Diamond with Nighthawk
            DiamondX with Nighthawk
            Nighthawk single brick standalone configuration

Required HW: 
            Nighthawk

Required Loadboard:
    Diamond:  Nighthawk Interconnect Loadboard 974-1553-00
    DiamondX: Nighthawk Interconnect Loadboard 974-1554-00
    
    Nighthawk Standalone (bench test):
    Nighthawk I/O connections must be made as follows:
        LCRF_CLK : DIGNH_1
        AWGNH_1  : DIGNH_2
        AWGNH_2  : DIGNH_4
        RFNH_1   : RFNH_2
        RFNH_3   : RFNH_4

APIs Tested:

    DSP.DefineWaveform          (WaveformName, OutputPins);
    DSP.DefineWaveform          (WaveformName, InputPins ); 
	DSP.DefineComplexWaveform   (WaveformName, InputPins );

    DSP.SetLoopCount            (WaveformName, 0);

    DSP.SetFilter               (WaveformName, DSP_FILTER_BYPASS, 0.0);
    DSP.SetFilter               (WaveformName, DSP_FILTER_LOW_PASS, 50e6); 

    DSP.LoadWaveform            (WaveformName, OutputPins, awgData);

	DSP.SetSampleRate           (WaveformName, sampleRate);
    DSP.SetRange                (WaveformName, Range);					 
    DSP.SetPoints               (WaveformName, NumSamples); 

	DSP.SetOffsetMode           (OutputPins, DSP_OFFSET_INTERNAL);
    DSP.SetOffsetMode           (InputPins,  DSP_OFFSET_GROUND);
    DSP.SetCommonModeOffset     (OutputPins, offset);
    DSP.SetCommonModeOffset     (InputPins, 0.0);              

    DSP.Connect                 (OutputPins, DSP_TO_DUT, DSP_MODE_SE);
    DSP.Connect                 (InputPins,  DSP_TO_DUT, DSP_MODE_SE);
    DSP.Disconnect              (InputPins, DSP_TO_DUT);

	DSP.SetGain                 (OutputPins, 1.0, DSP_DIGITAL_GAIN);
	DSP.SetGain                 (OutputPins, 1.0, DSP_ANALOG_GAIN);

    DSP.Select                  (WaveformName, OutputPins);
    DSP.Select                  (WaveformName, InputPins);
    DSP.Prepare                 ();
    DSP.Start                   (OutputPins);
    DSP.Start                   (InputPins);
   	DSP.Stop                    (OutputPins);
	
	DSP.EnableDownconversionMode (InputPins, carrierFrequency, 0.0); 
	DSP.DisableDownconversionMode(InputPins);
    
    DSP.DisableLowSamplingMode  (InputPins);               

	DSP.SetTimeout(timeout);
    DSP.Wait(InputPins);

    DSP.ReadWaveform(WaveformName, InputPins, waveData, simData);
	DSP.ReadWaveform(waveformName, inputPins, FloatM1D(inputPins.GetNumPins(), numSamples / 2), FloatM1D(inputPins.GetNumPins(), numSamples / 4), slice, FloatM1D(UTL_VOID));

    DSP.ConnectTrigger(inputPins, DSP_TRIGGER_START);
    DSP.ConnectTrigger(inputPins, DSP_TRIGGER_AWG_START);
    DSP.ConnectTrigger(inputPins, DSP_TRIGGER_ENVELOPE_DETECTOR);

    DSP.DisconnectTrigger(inputPins, DSP_TRIGGER_AWG_START);
    DSP.DisconnectTrigger(inputPins, DSP_TRIGGER_START_TOGETHER);
    DSP.DisconnectTrigger(inputPins, DSP_TRIGGER_ENVELOPE_DETECTOR);

    DSP.ConnectDUTTrigger(inputPins, DSP_TRIGGER_START, DSP_TRIGGER_RISING);
    DSP.ConnectDUTTrigger(inputPins, DSP_TRIGGER_START, DSP_TRIGGER_FALLING);
    DSP.ConnectDUTTrigger(inputPins, DSP_TRIGGER_START_TOGETHER, DSP_TRIGGER_RISING);
    DSP.ConnectDUTTrigger(inputPins, DSP_TRIGGER_START_TOGETHER, DSP_TRIGGER_FALLING);

    DSP.GetTriggerSource(inputPins, DSP_TRIGGER_START);
    DSP.GetTriggerSource(inputPins, DSP_TRIGGER_START_TOGETHER);
    DSP.GetTriggerSource(inputPins, DSP_TRIGGER_AWG_START);
    DSP.GetTriggerSource(inputPins, DSP_TRIGGER_ENVELOPE_DETECTOR);

    DSP.GetTriggerEvent(inputPins, DSP_TRIGGER_START);
    DSP.GetTriggerEvent(inputPins, DSP_TRIGGER_START_TOGETHER);
    DSP.GetTriggerEvent(inputPins, DSP_TRIGGER_AWG_START);
    DSP.GetTriggerEvent(inputPins, DSP_TRIGGER_ENVELOPE_DETECTOR);

    DSP.GetTriggerConnectState(inputPins, DSP_TRIGGER_START_TOGETHER);
    DSP.GetTriggerConnectState(inputPins, DSP_TRIGGER_AWG_START);
    DSP.GetTriggerConnectState(inputPins, DSP_TRIGGER_ENVELOPE_DETECTOR);

    DSP.SetEnvelopeTriggerLevel(inputPins, ThresholdLevelInVolts, EnvelopeFilterParam, DSP_TRIGGER_RISING, true);
    DSP.SetEnvelopeTriggerLevel(inputPins, ThresholdLevelInVolts, EnvelopeFilterParam, DSP_TRIGGER_FALLING, true);
    DSP.SetEnvelopeTriggerLevel(inputPins, ThresholdLevelInVolts, EnvelopeFilterParam, DSP_TRIGGER_RISING, false);
    DSP.SetEnvelopeTriggerLevel(inputPins, ThresholdLevelInVolts, EnvelopeFilterParam, DSP_TRIGGER_FALLING, false);

    DSP.SetTriggerDelay(inputPins, trigDelay);
    DSP.GetTriggerDelay(inputPins);

Instructions:
    Install specified loadboard, or connect Nighthawk I/O as decribed in Loadboard section.
    Excecute the test program. At the command line prompt enter: TestDignhHUT.ut
    All tests should pass and no errors should be reported.
