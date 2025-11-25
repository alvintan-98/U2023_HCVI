
Benchmark UT's
--------------
1. viVis72BenchmarkHUT.ut

   Purpose: Test the performance of all VI APIs on Diamondx PMVIx for internal purposes
   Owner:   Kevin Wu
   Created: 01/05/2022

   History:
   Date:    Name     Description of change
   ================================================
   01/05/22 kwu      Created

   Supported Tester: Diamondx (can also be run on simulator)
   Required HW:      1 or 2 PMVIx instrument in any slot

   Supported Tester Models: DMDx, DxV
   Required Load Board: None

   API's Tested:
    Initialization
       Initialize
       Ganging Configuration
       SetConfig
       SetConfigIndependent
       GetConfigV
       GetConfigI
       GetConfigMode
    Connection
       Connect
       Disconnect
       ConnectDZ
       SetSwitchMode
       Gate
       GetConnectPath
       GetConnectMode
       GetConnectDZMode
       GetSwitchMode
       GetGateState
    Triggers
       ConnectMeasureTrigger
       DisconnectMeasureTrigger
       ConnectSourceTrigger
       DisconnectSourceTrigger
       GetMeasureTriggerConnectState
       GetMeasureTriggerSyncRef
       GetSourceTriggerConnectState
       GetSourceTriggerSyncRef
    Clamps
       SetClampsI
       GetClampImax
       GetClampImin
       GetClampVmax
       GetClampVmin
    Force
       ForceV
       ForceI
       Force
       GetForceV
       GetForceVRange
       GetForceI
       GetForceIRange
       GetForceType
    Measure
       InitializeMeasure
       SetInvalidMeasureValue
       SetMeasureVRange
       SetMeasureIRange
       SetMeasureSamples
       SetSamplesAverageCount
       SetMeasureDelay
       SetMeasureFilter
       SetMeasureMethod
       ClearMeasurements
       StartMeasure
       GetInvalidMeasureValue
       GetMeasureVRange
       GetMeasureIRange
       GetMeasureSamples
       GetSamplesAverageCount
       GetMeasureDelay
       GetMeasureFilterType
       GetMeasureFilterFrequency
       GetMeasureType
       GetMeasureMode
       GetMeasureMethod
       MeasureVAverage
       MeasureVSamples
       MeasureIAverage
       MeasureISamples
       ReadMeasureAverage
       ReadMeasureGanged
       ReadMeasureSamples
       ReadMeasureCount
    Ammeter and Load Compensation
       SetDefaultBandwidth
       SetBandwidthV
       GetCompensationVType
       GetCompensationVCload
    Waveform
       DefineWaveform
       DefineSineWaveform
       DefineRampWaveform
       DefineTriangleWaveform
       GetWaveformType
       GetWaveformForceType
       GetWaveformSamples
       SetWaveformSampleRate
       GetWaveformSampleRate
       SetWaveformRange
       SetWaveformLoopCount
       GetWaveformLoopCount
       GetSineWaveformAmplitude
       GetSineWaveformOffset
       GetSineWaveformPhase
       GetSineWaveformFrequency
       GetRampWaveformStartLevel
       GetRampWaveformStopLevel
       GetTriangleWaveformStartLevel
       GetTriangleWaveformPeakLevel
       LoadWaveform
       SelectWaveform
       PrepareWaveform
       StartWaveform
       StopWaveform
       DeleteWaveform
       DeleteAllWaveforms
       GetWaveformNames
    Miscellaneous Instructions
       SetTimeout
       Wait
       GetTimeout
       ReadAlarms
       GetRailVmax
       GetRailVmin
       SetAccuracy
       GetAccuracy
       GetConstraints

   Instructions: run viVis72BenchmarkHUT.ut on tester or simulator
     There should be no error messages. All tests must pass.
     The dataviewer will have comma separated data that can be exported into a CSV file for analysis
