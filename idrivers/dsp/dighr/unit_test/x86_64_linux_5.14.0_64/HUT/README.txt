HUT's
-----
1. TestDighrHUT.ut

   Purpose: Test all DSP APIs on X-series DIGHR
   Owner:   
   Created: 

   History:
   Date:    Name     Description of change
   ================================================
   07/10/18 ryoung   Added Triggers_Clocks test to HUT
   11/14/17 tlamson  Removed Phoenix as a supported tester
   01/07/14 kbasque  Removed references to DSP output clock APIs in this file
   11/17/11 dbaghdas Created
   10/25/2013 	kbasque  Removed the SetOutputClock and GetOutputClock test since this functionality moved to the CLOCK driveri

   Supported Tester: X-series  LX/MX/EX
   Required HW: AWGHR[1..2], DIGHR[1..2] and OVI[1..2], and one FX1/FX2/FXHV in any slot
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
       //DSP.SetStaticDCOutput

     Waveform
       DSP.DefineWaveform
       DSP.DefineSineWaveform
       DSP.LoadWaveform
       DSP.SetSampleRate
       //DSP.GetSampleRate
       DSP.SetPoints
       DSP.SetFilter
       DSP.SetRange
    
       DSP.SetTimeout
       DSP.Select
       DSP.Prepare
       DSP.Start
       DSP.Stop
       DSP.Wait
       DSP.ReadWaveform
   
       DSP.DeleteAllWaveforms
       DSP.DeleteAllSequences



    Negative Tests SW only

Instructions: run TestDighrHUT.ut on tester
    There should be no error messages. All tests must pass.
    HUT mainly tests functionality of dighr.  Most of validation and other verification
    of dighr syntaxes and their overridden methods are (to be) tested in the EUT.

