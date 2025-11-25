Nighthawk AWG HUT ReadMe

Test Name: TestAwgnhHUT.ut

Purpose:    Test Nighthawk AWG with actual hardware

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

    DSP.ClearMarker             (WaveformName, awgnhPinML);

    DSP.Connect                 (dignhPinML, DSP_TO_DUT, DSP_MODE_SE);
    DSP.Connect                 (awgnhPinML, DSP_TO_DUT, DSP_MODE_SE);

    DSP.ConnectTrigger          (dignhPinML, DSP_TRIGGER_AWG_START);

    DSP.DefineWaveform          (WaveformName, dignhPinML);
    DSP.DefineWaveform          (WaveformName, awgnhPinML);

    DSP.DeleteAllSequences      ();

	DSP.DeleteAllWaveforms      ();

    DSP.DisableLowSamplingMode  (dignhPinML);

	DSP.Disconnect              (awgnhPinML, DSP_TO_DUT);
	DSP.Disconnect              (dignhPinML, DSP_TO_DUT);

    DSP.EnableInterpolationMode (awgnhPinML);

    DSP.EnableMarker            (awgnhPinML, DSP_MARKER_ALL);

    DSP.EnableUpconversionMode  (awgnhPinML, carrierFreqM1D, qInvertM1D); 

    DSP.GetPoints               (WaveformName);

    DSP.Initialize              (awgnhPinML );
    DSP.Initialize              (dignhPinML);

    DSP.LoadMarkers             (WaveformName, awgnhPinML, DSP_MARKER_ALL, mCount, false);

    DSP.LoadWaveform            (WaveformName, waveSourceData);
    DSP.LoadWaveform            (WaveformName, waveSourceData, true);

    DSP.Prepare                 ();

    DSP.ReadWaveform            (WaveformName, dignhPinML, waveData, simData);

    DSP.Select                  (WaveformName, dignhPinML);
    DSP.Select                  (WaveformName, awgnhPinML);

    DSP.SetCommonModeOffset     (awgnhPinML, offset);
	DSP.SetCommonModeOffset     (dignhPinML, offset);

    DSP.SetDUTImpedance         (awgnhPinML,10e6);
    DSP.SetDUTImpedance         (dignhPinML,10e6);

    DSP.SetFilter               (WaveformName, DSP_FILTER_LOW_PASS, 0.0);
    DSP.SetFilter               (WaveformName, DSP_FILTER_BYPASS,   0.0);

	DSP.SetGain                 (awgnhPinML, 1.0, DSP_DIGITAL_GAIN);
	DSP.SetGain                 (awgnhPinML, 1.0, DSP_ANALOG_GAIN);

    DSP.SetLoopCount            ("SourceWave", 0);

    DSP.SetOffsetMode           (dignhPinML, DSP_OFFSET_GROUND);
    DSP.SetOffsetMode           (dignhPinML, DSP_OFFSET_INTERNAL);
	DSP.SetOffsetMode           (awgnhPinML, DSP_OFFSET_INTERNAL);

    DSP.SetPoints               (WaveformName, numSamples);

    DSP.SetRange                (WaveformName, Range);

    DSP.SetSampleRate           (WaveformName, SampleRate);

    DSP.SetStaticDCOutput       (awgnhPinML, staticDC);

   	DSP.SetStaticDCOutputOnStop (awgnhPinML, stopDC);

    DSP.SetTimeout              (timeout);

    DSP.Start                   (dignhPinML);
    DSP.Start                   (awgnhPinML);

	DSP.Stop                    (awgnhPinML);
    DSP.Stop                    (awgnhPinML, BoolM1D(awgnhPinML.GetNumPins(), true));

    DSP.Wait                    (dignhPinML);


Instructions:
    Install specified loadboard, or connect Nighthawk I/O as decribed in Loadboard section.
    Excecute the test program. At the command line prompt enter: TestAwgnhHUT.ut
    All tests should pass and no errors should be reported.
