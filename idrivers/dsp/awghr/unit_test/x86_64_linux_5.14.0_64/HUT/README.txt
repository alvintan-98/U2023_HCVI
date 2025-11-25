HUT's
-----
1. TestAwghrHUT.ut

   Purpose: Test all DSP APIs on X-series AWGHR
   Owner:   
   Created: 

   History:
   Date:    Name     Description of change
   ================================================
   06/15/18 ryoung   Added Triggers_clocks test to HUT
   11/14/17 tlamson  Removed Phoenix as a supported tester
   09/03/14 dlam     Allow DMM34401A or DMM3458A as system DMM Slot208.DMM_1
   01/07/14 kbasque  Removed references to DSP output clock APIs
   10/25/13 kbasque  Removed the SetOutputClock and GetOutputClock test since this functionality moved to the CLOCK driveri
   10/15/12 ksahakya Added testing connection through ABUS (SYS.Connect) using awghr and ovi boards
   09/17/12 ksahakya Added testing sine waveform  using both awghr and dighr boards
                     connected through ABUS (SYS.Connect)
   11/17/11 dbaghdas Moved existing content to the botom part of document (under #### line)

   Supported Tester: X-series  LX/MX/EX
   Required HW: AWGHR[1..2], DIGHR[1..2], OVI[1..2], and one FX1/FX2/FXHV in any slot
   Simulator Supported:  No
   Supported Tester Models: 
   Required Load Board:  None


   API's Tested:
     Connect
       DSP.Connect
       DSP.GetConnectState
       DSP.GetConnectMode
       DSP.SetResolution
       DSP.GetResolution
       DSP.Disconnect
     
     Sampling clocks
       DSP.SetClockSource
       DSP.GetClockSource
       DSP.SetClockReference
       DSP.GetClockReference
       DSP.EnableLowSamplingMode
       DSP.DisableLowSamplingMode
       DSP.GetLowSamplingMode

     Miscellaneous
       DSP.Initialize
       DSP.SetStaticDCOutput

     Waveform
       DSP.DefineWaveform(WaveformName, InputPins);
       DSP.DefineSineWaveform("SourceWave", awghrPinML, amplitude, 0.0, toneFrequency,offset, numPoints);
       DSP.LoadWaveform ("SourceWave");
       DSP.SetSampleRate(WaveformName, SampleRate);
       DSP.GetSampleRate
       DSP.SetPoints    (WaveformName, NumSamples);
       DSP.SetFilter    (WaveformName, DSP_FILTER_LOW_PASS, 500e3); 
       DSP.SetRange     (WaveformName, Range);
    
       DSP.SetTimeout
       DSP.Select
       DSP.Prepare
       DSP.Start
       DSP.Stop
       DSP.Wait
       DSP.ReadWaveform(WaveformName, InputPins, waveData, simData);
   
       DSP.DeleteAllWaveforms
       DSP.DeleteAllSequences



    Negative Tests SW only

Instructions: run TestAwghrHUT.ut on tester
    There should be no error messages. All tests must pass.
    HUT mainly tests functionality of awghr.  Most of validation and other verification
    of awghr syntaxes and their overridden methods are (to be) tested in the EUT.
