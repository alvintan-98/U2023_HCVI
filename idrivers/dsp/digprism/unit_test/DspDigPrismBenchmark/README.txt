
Benchmark UT's
--------------
1. dspDigPrismBenchmarkHUT.ut

   Purpose: Test the performance of all DSP APIs on Diamondx DIGPRISM for internal purposes
   Owner:   Raya Young
   Created: 03/18/2019

   History:
   Date:    Name     Description of change
   ================================================
   03/18/19 ryoung   Created

   Supported Tester: Diamondx (can also be run on simulator)
   Required HW:      1 or 2 PRISM instrument in any slot

   Supported Tester Models: DMDx, DxV
   Required Load Board: None

   API's Tested:
     Connect
       DSP.Connect
       DSP.Disconnect
       DSP.GetConnectState
       DSP.GetConnectMode
       DSP.SetDUTImpedance
       DSP.GetDUTImpedance
     Offset
       DSP.SetOffsetMode
       DSP.GetOffsetMode
     SampleClock
       DSP.SetSampleRate
       DSP.GetSampleRate
     Trigger
       DSP.ConnectTrigger
       DSP.GetTriggerConnectState
       DSP.GetTriggerSyncRef
       DSP.DisconnectTrigger
     Miscellaneous
       DSP.Initialize
       DSP.SetTimeout
       DSP.GetTimeout
       DSP.Wait
     Waveform
       DSP.DefineWaveform
       DSP.GetWaveformType
       DSP.SetPoints
       DSP.GetPoints
       DSP.SetRange
       DSP.GetRange
       DSP.GetWaveformNames
       DSP.DeleteWaveform
       DSP.DeleteAllWaveforms
     Execution
       DSP.Select
       DSP.Prepare
       DSP.Start
       DSP.Stop
       DSP.ReadOverrangeFlag
     Waveform Measure
       DSP.ReadWaveform
       DSP.SetInvalidMeasureValue
       DSP.GetInvalidMeasureValue
       DSP.GetMeasureInvertFlag
       DSP.SetUTPAveraging
       DSP.GetUTPAveraging

   Instructions: run dspDigPrismBenchmarkHUT.ut on tester or simulator
     There should be no error messages. All tests must pass.
     The dataviewer will have comma separated data that can be exported into a CSV file for analysis

   Debug support:
   'setenv PRISM_DEBUG' enables output of basic debug messages
   'setenv PRISM_DEBUG level' enables output of more detailed debug messages.
      When level is greater than the value 1, the contents of captured/measured sample buffers is displayed.
