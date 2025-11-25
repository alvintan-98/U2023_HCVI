List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. dspPrismHUT.ut

   Purpose: Test all DSP APIs on Diamondx PRISM AWG & DIG, including defaults
   Owner:   David Lam, Raya Young
   Created: 07/13/2018

   History:
   Date:    Name     Description of change
   ================================================
   07/13/18 dlam     Created
   10/08/19 ryoung   Submitted HUT to SQA for approval

   Supported Tester: Diamondx
   Required HW:      At least 1 PRISM instrument in any slot (can test up to 2)

   Supported Tester Models: DMDx, DxV
   Required Load Board: None, if running as is

   To test the connection state machine, enable operator variables "Test_DspConnections",
   "Test_AltConnections", "Test_DisconnectNoOp", and "Test_ConnectAllPathsComplex".
   If running these tests, the Cal DUT IO Loadboard is required.

   Test Plan: http://pdeng.ltx.com/projects/Mockingbird/Phase_3_-_Design/Software/PRISMHUT_TestPlan.docx

   API's Tested:
     Initialize
       DSP.Initialize
     Connect
       DSP.Connect
       DSP.Disconnect
       DSP.GetConnectState
       DSP.GetConnectMode
     Sampling Clocks
       DSP.SetSampleRate
       DSP.GetSampleRate
       DSP.GetDecimationRatio (EUT only)
     Gain and Range
       DSP.SetRange
       DSP.GetRange
     Offset
       DSP.SetCommonModeOffset
       DSP.GetCommonModeOffset
       DSP.SetOffsetMode
       DSP.GetOffsetMode
     Triggers
       DSP.ConnectTrigger
       DSP.DisconnectTrigger
       DSP.GetTriggerConnectState
       DSP.GetTriggerSource (EUT only)
       DSP.GetTriggerEvent (EUT only)
       DSP.GetTriggerSyncRef
       DSP.SetTriggerDelay
       DSP.GetTriggerDelay
     DUT Impedance
       DSP.SetDUTImpedance
       DSP.GetDUTImpedance
     Waveform Measure
       DSP.DisableTimeDomainCalibration (EUT only)
       DSP.EnableTimeDomainCalibration (EUT only)
       DSP.SetInvalidMeasureValue
       DSP.GetInvalidMeasureValue
       DSP.SetUTPAveraging
       DSP.GetUTPAveraging (EUT only)
       DSP.ReadWaveform
     Sequencing
       DSP.AddWavelet
       DSP.DefineSequence
       DSP.DeleteSequence
       DSP.DeleteAllSequences
       DSP.GetSequenceNames (EUT only)
       DSP.GetWaveletCount (EUT only)
       DSP.GetWaveletSettings (EUT only)
     Execution
       DSP.SetTimeout
       DSP.GetTimeout (EUT only)
       DSP.Select
       DSP.Prepare
       DSP.Start
       DSP.Stop
       DSP.Wait
       DSP.ReadOverrangeFlag
     Constraints
       DSP.GetConstraints (EUT only)
     Waveforms
       DSP.DefineSineWaveform
       DSP.DeleteWaveform
       DSP.DeleteAllWaveforms
       DSP.SetLoopCount (EUT only)
       DSP.GetLoopCount (EUT only)
       DSP.SetPoints
       DSP.GetPoints (EUT only)
       DSP.GetSineAmplitude (EUT only)
       DSP.GetSineFrequency (EUT only)
       DSP.GetSineOffset (EUT only)
       DSP.GetSinePhase (EUT only)
       DSP.GetWaveformNames (EUT only)
       DSP.GetWaveformType (EUT only)
       DSP.SetStaticDCOutput

   Notes: To optimize the SQA HUT testing time, some API's that are not
     required to test on hardware are tested in EUT (dspDigPrismLIB.cpp)
     in the following tests:
     NoOp (EUT only)
       DSP.SetConfiguration
       DSP.GetConfiguration
       DSP.SetClockSource
       DSP.GetClockSource
       DSP.GetDecimationRatio
       DSP.EnableLowPrecisionMode
       DSP.DisableLowPrecisionMode
       DSP.GetLowPrecisionMode
       DSP.EnableLowSamplingMode
       DSP.DisableLowSamplingMode
       DSP.GetLowSamplingMode
       DSP.SetTriggerDelay
       DSP.GetTriggerDelay
       DSP.SetFunction
       DSP.SetSamplesPerPoint
       DSP.GetSamplesPerPoint
       DSP.GetMeasureMode
     Constraints (EUT only)
       DSP.GetConstraints
     NegativeTestsOffsetGain (EUT only)
       DSP.SetGain
       DSP.GetGain
     NegativeTestsSampleClock (EUT only)
       DSP.SetClockSource
       DSP.SetClockSourceSyncRef
       DSP.GetClockSourceSyncRef
     NegativeTestsInterpolation (EUT only)
       DSP.SetInterpolationRatio
       DSP.GetInterpolationRatio
       DSP.EnableInterpolationMode
       DSP.DisableInterpolationMode
       DSP.GetInterpolationMode
     NegativeTestsConversion (EUT only)
       DSP.EnableUpconversionMode
       DSP.DisableUpconversionMode
       DSP.GetUpconversionMode
       DSP.GetQInversion
       DSP.EnableDownconversionMode
       DSP.DisableDownconversionMode
       DSP.GetDownconversionMode
       DSP.GetCarrier
       DSP.GetLOFrequency
       DSP.GetIF
     NegativeTestsSampling (EUT only)
     NegativeTestsTrigger (EUT only)
       DSP.ConnectTrigger
       DSP.ConnectDUTTrigger
       DSP.GetTriggerConnectState
       DSP.GetTriggerSource
       DSP.GetTriggerEvent
       DSP.GetTriggerSyncRef
       DSP.DisconnectTrigger
       DSP.SetTriggerDelay
       DSP.GetTriggerDelay
       DSP.GenerateInternalTriggers
     NegativeTestsMiscellaneous (EUT only)
       DSP.SetSequencerFlag
       DSP.WaitForSequencerFlag
       DSP.ReadSequencerFlag
       DSP.ReadAllSequencerFlags
       DSP.SetStaticDCOutput
     NegativeTestsWaveformArbiComplex (EUT only)
       DSP.DefineComplexWaveform
       DSP.LoadWaveform
       DSP.Prepare
     NegativeTestsWaveformSine (EUT only)
       DSP.GetSineAmplitude
       DSP.GetSineOffset
       DSP.GetSineFrequency
       DSP.GetSinePhase
       DSP.LoadWaveform
       DSP.Prepare
     NegativeTestsWaveformRamp (EUT only)
       DSP.DefineRampWaveform
       DSP.GetRampStartLevel
       DSP.GetRampStopLevel
       DSP.LoadWaveform
       DSP.Prepare
     NegativeTestsWaveformTriangle (EUT only)
       DSP.DefineTriangleWaveform
       DSP.GetTriangleStartLevel
       DSP.GetTriangleStartLevel
       DSP.LoadWaveform
       DSP.Prepare
     NegativeTestsWaveformArbi (EUT only)
       DSP.LoadWaveform
       DSP.Prepare
       DSP.SetUTPAveraging
     NegativeTestsExecution (EUT only)
       DSP.Select(const StringS& Waveform, const PinML& Pins, const UnsignedM& Offset, const UnsignedM& Points)
       DSP.Prepare
       DSP.ReadOverrangeFlag
     NegativeTestsMarker (EUT only)
       DSP.EnableMarker
       DSP.DisableMarker
       DSP.GetMarkerState
       DSP.LoadMarkers
       DSP.ReadMarkers
     GDT_Support_Properties

   Instructions: run dspPrismHUT.ut on tester
     There should be no error messages. All tests must pass.

   Debug support:
   'setenv PRISM_DEBUG' enables output of basic debug messages
   'setenv PRISM_DEBUG level' enables output of more detailed debug messages.
      When level is greater than the value 1, the contents of captured/measured sample buffers is displayed.

   Verbose levels:
   Use the operator variable 'Verbose' to control the level of detail that the dataviewer outputs.

   Level    Information
   ============================================================================
     0      Test headers
     1      On FAIL only, prints out pass/fail information
     2      Sub-test headers
     3      Sub-sub-test headers
     4      Information for VERBOSE(), what is being checked for VERBOSE_CHECK()
     5      For PinML checks, prints out pass/fail information for each pin    
     6      For M2D checks (usually with PinML and multiple samples), prints out pass/fail info for each pin and each sample

