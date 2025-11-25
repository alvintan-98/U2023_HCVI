

PURPOSE : Test AWGHSB/SWGHSB with actual Hardware

OWNER   : Kyo Jin (kjin)

Created : January 12, 2011

History :   01/12/2011  kjin  Created
            08/08/2011  kjin  Enabled previously ifdef'ed tests.
                              - SineWaveforms, Ramp, sequence, sequencer flags, upconversion, sync, staticDC
            08/09/2011  kjin  Removed ConnectMarker(); Replaced with ConnectTrigger()
	    08/15/2011  kjin  Converted all tests to use LOOPBACK Loadboard.
	    02/14/2011  kjin  Added CHECKS for EnableInterpolationMode() test
	    03/07/2011  kjin  Added TEST for SetStaticDCOutputOnStop() and Stop(pins, holdlastvalue)
	    06/05/2013 	dgoddard    Modified the adapter board to support the new X-Series SQA_UT_LOADBOARD,
				    renamed TestAwghsb.{una,cpp} files to TestAwghsbXsHUT.{una,cpp} for X-Series tester,
				    created seperate TestAwghsbDMDxHUT.{una,cpp} files for DMDx tester.
	    06/21/2013 	dgoddard    Updated required AWG & DIG hardware to be baseline 3 (AWGHSB BL3 and DIGHSB BL3).
	    08/20/2013 	tlamson     Updated TestAwghsbDMDxHUT.una for UDIG syntax. No functional changes.
            03/03/2015  vkurkchi Replace SetupEntryObject with UnitTestSetupObjects
            08/17/2016  tlamson  Updated .una file to use Standard cal

SUPPORTED TESTER  :  X-Series MX/EX, and DMDx

REQUIRED HARDWARE :  X-Series: AWGHSB BL3[27..28] or SWGHSB[27..28]  AND DIGHSB BL3[25..26]
		     DMDx    : AWGHSB BL3[3..4] or SWGHSB[3..4]  AND DIGHSB BL3[1..2]

REQUIRED LOADBOARD:  X-Series: X-Series SQA xUT LOADBOARD (Part #: 974-1555-00)
                     DMDx    : HSB LOOPBACK LOADBOARD ( PART #: 954-1210-00 )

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

    DSP.SetStaticDCOutputOnStop(pins, 0.123);
    DSP.SetGain            (pins, 1.0, DSP_DIGITAL_GAIN);
    DSP.SetGain            (pins, 1.0, DSP_ANALOG_GAIN);
    DSP.Select             ("SourceWave", pins);
    DSP.Prepare            ();
    DSP.Start              (pins);
    DSP.Stop               (pins);
    DSP.Stop               (pins, holdLastValue);

    DSP.SetTimeout         (timout);
    DSP.Wait               (pins);

    DSP.DeleteAllWaveforms ();
    DSP.DeleteAllSequences ();

    DSP.ConnectTrigger    (awghsbPinML, DSP_TRIGGER_START, "MySyncRef");
    DSP.DisconnectTrigger (awghsbPinML, DSP_TRIGGER_START);
    DSP.SetStaticDCOutput (awghsbPinML, FloatM(staticDC));

    DSP.EnableInterpolationMode(awghsbPinML);
    DSP.DisableInterpolationMode(awghsbPinML);

INSTRUCTIONS:
    HUT mainly tests functionality of awghsb.  Most of validation and other verification of awghsb syntaxes 
    syntaxes and their overridden methods are (to be) tested in the EUT.
