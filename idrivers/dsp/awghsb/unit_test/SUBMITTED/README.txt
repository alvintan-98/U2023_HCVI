

PURPOSE : Test AWGHSB/SWGHSB with actual Hardware

OWNER   : Kyo Jin (kjin)

Created : January 12, 2011

History :   01/12/2011  kjin  Created
            08/08/2011  kjin  Enabled previously ifdef'ed tests.
                              - SineWaveforms, Ramp, sequence, sequencer flags, upconversion, sync, staticDC
            08/09/2011  kjin  Removed ConnectMarker(); Replaced with ConnectTrigger()
	    08/15/2011  kjin  Converted all tests to use LOOPBACK Loadboard.


SUPPORTED TESTER  :  X-Series LX/MX/EX

REQUIRED HARDWARE :  AWGHSB[3..4] or SWGHSB[3..4]  AND DIGHSB[1..2]

REQUIRED LOADBOARD:  HSB LOOPBACK LOADBOARD ( PART #: 954-1210-00 )

API TESTED:
    DSP.Initialize         (pins);
    DSP.DefineSineWaveform ("SourceWave", pins, amplitude, phase, frequency, offset, numPoints);
    DSP.DefineRampWaveform ("Ramp",       pins, start, stop, numPoints);
    DSP.DefineTriangleWaveform("Tri",     pins, -1.0, 1.0, numPoins);

    DSP.DefineSequence     ("Seq1", pins);
    DSP.AddWavelet         ("Seq1", WaveletSetup);

    DSP.SetSampleRate      ("Ramp", test[i].sampleRate);
    DSP.SetLoopCount       ("SourceWave", 0);
    DSP.SetRange           ("SourceWave", range);
    DSP.SetFilter          ("SourceWave", filterType, 50.0e6);
    DSP.LoadWaveform       ("SourceWave");
    DSP.GetSampleRate      ("SourceWave", pins);
    DSP.SetOffsetMode      (pins, DSP_OFFSET_GROUND);

    DSP.Connect            (pins, DSP_TO_DUT, DSP_MODE_SE);
    DSP.Disconnect         (awghsbPinML, DSP_TO_DUT);

    DSP.DisableLowSamplingMode(pins);
    DSP.EnableUpconversionMode(awghsbPinML, carrierFreqM1D, qInvertM1D); 

    DSP.SetGain            (pins, 1.0, DSP_DIGITAL_GAIN);
    DSP.SetGain            (pins, 1.0, DSP_ANALOG_GAIN);
    DSP.Select             ("SourceWave", pins);
    DSP.Prepare            ();
    DSP.Start              (pins);
    DSP.Stop               (pins);

    DSP.SetTimeout         (timout);
    DSP.Wait               (pins);

    DSP.DeleteAllWaveforms ();
    DSP.DeleteAllSequences ();

    DSP.ConnectTrigger    (awghsbPinML, DSP_TRIGGER_START, "MySyncRef");
    DSP.DisconnectTrigger (awghsbPinML, DSP_TRIGGER_START);
    DSP.SetStaticDCOutput (awghsbPinML, FloatM(staticDC));

INSTRUCTIONS:
    HUT mainly tests functionality of awghsb.  Most of validation and other verification of awghsb syntaxes 
    syntaxes and their overridden methods are (to be) tested in the EUT.
