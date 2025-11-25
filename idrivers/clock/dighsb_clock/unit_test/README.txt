

PURPOSE : Test DIGHSB with actual Hardware

OWNER   : Kyo Jin (kjin)

Created : March 10, 2011

History :   03/10/2011  Created
            08/08/2011  tpetrov  Resolved settling issues.
            03/03/2015  vkurkchi Replace SetupEntryObject with UnitTestSetupObjects




SUPPORTED TESTER  :  X-Series LX/MX/EX, and Phoenix

REQUIRED HARDWARE :  AWGHSB[3..4] or SWGHSB[3..4]  AND DIGHSB[1..2]

REQUIRED LOADBOARD:  HSB LOOPBACK LOADBOARD ( PART #: 954-1210-00 )

API TESTED:

    DSP.DefineComplexWaveform ("MeasureWave", inputPins);
    DSP.DefineWaveform (WaveformName, InputPins ); 

    DSP.SetLoopCount   (WaveformName, 4);
    DSP.SetSampleRate  (WaveformName, SampleRate); 
    DSP.SetRange       (WaveformName, Range     );					 
    DSP.SetPoints      (WaveformName, NumSamples); 
    DSP.SetFilter      (WaveformName, DSP_FILTER_LOW_PASS, 50e6); 

    DSP.Initialize (InputPins);

    DSP.EnableDownconversionMode  (InputPins, carrierFrequency, 0.0); 
    DSP.DisableDownconversionMode (InputPins);

    DSP.Connect        (InputPins, DSP_TO_DUT, DSP_MODE_DIFF);
    DSP.ConnectTrigger (inputPins, DSP_TRIGGER_LOOP, "MySyncRef");

    DSP.DisableLowSamplingMode (InputPins);               

    DSP.SetOffsetMode       (InputPins, DSP_OFFSET_GROUND);
    DSP.SetCommonModeOffset (InputPins, 0.0);              

    DSP.Select (WaveformName, InputPins);
    DSP.Prepare();
    DSP.SetTimeout(1.0);
    DSP.Wait(InputPins);

    DSP.ReadWaveform(WaveformName, InputPins, waveData, simData);

    DSP.Start (InputPins);
    DSP.Stop  (inputPins);





INSTRUCTIONS:
    HUT mainly tests functionality of dighsb.  Most of validation and other verification of dighsb syntaxes 
    syntaxes and their overridden methods are (to be) tested in the EUT.
