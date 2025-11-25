
List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. dspAwgmwHUT.ut

   Purpose: Test all DSP APIs on Multiwave AWG, including defaults
   Owner: David Lam
   Created: 10/27/2009

   History:
   Date:    Name     Description of change
   ================================================
   08/17/16 tlamson  Updated .una file to use Standard cal
   01/07/14 kbasque  Removed references to DSP output clock APIs
   03/26/12 dlam     cleanup, rerunnable
   02/24/12 dlam     SPR141337 default timeout is 1.0, reset after testing
   10/31/11 athongkh SPR138426: updated sync negative tests to work with 
                     PHX simulator.
   10/11/11 dbaghdas SPR137332: updated *.una file
   06/30/11 bwhite   Add this test to the Phoenix HUT set.
   04/28/11 athongkh SPR134675 Updated EUT/HUT to test the filter switching
                     from low-pass to bypass when filter frequency is out of
                     maximum range.
   03/31/11 athongkh SPR133398 Updated EUT/HUT to support SetGain statement
   03/24/11 dlam     SPR134230 properly validate data range at prepare
   02/2/11  athongkh SPR132799 updated EUT to test the filter for NullPin pintype.
   08/04/10 jpridham SUBMITTED and ACCEPTED new HUT Dirived from SPR130357
   07/28/10 athongkh SPR130357 Updated negative tests for EUT to have default
                     loop count equals to 0.
   05/24/10 dlam     SPR129165 temporarily disable STEP trigger
   05/20/10 dlam     SPR128934 test triggers (EUT)
   05/10/10 dlam     Add new DSP_OFFSET_DUT_REF, update SetOffsetMode
   04/13/10 dlam     Default connection mode is DSP_MODE_SE, not DSP_MODE_DIFF
   02/26/10 dlam     SPR127998
   02/26/10 dlam     SPR127997
   02/09/10 jabbate  Added some missing API's after refactoring the API Dashboard from current
		     include files.
   02/02/10 jpridham Accepted HUT in Josue build to prevent compiler errors do to code change
                     reviewed changed syntax and that is all that changed.
   02/02/10 jfulco   ReadWaveform and ReadMarkers calls modified to new model 
   01/13/10 dlam     support SetDUTImpedance, add GrossTestBaselineOffset
   12/15/09 dlam     support SetStaticDCOutput, add GrossTestXxx tests to scope
   10/29/09 dlam     Add list of tested APIs in README.txt
   10/27/09 dlam     Created

   Supported Tester: Diamond, Diamondx
   Required HW: MULTIWAVE on any other slot

   Supported Tester Models: D10, Dmdx
   Required Load Board: None,
       except for GrossTestXxx tests:
       GrossTestXxx tests runs without loadboard.
       Outputed signals may optionally be observed on scope.
       In this case, a Multiwave loopback loadboard with connection to a scope with over 50 Ohm input impedance are required.
     Associated Adapter Board(s): using "my_lb"

   API's Tested:
     ExtendedValidation
     Defaults
     NoOp (EUT only)
       DSP.SetConfiguration
       DSP.GetConfiguration
       DSP.SetClockSource
       DSP.GetClockSource
       DSP.SetInterpolationRatio
       DSP.GetInterpolationRatio
       DSP.EnableInterpolationMode
       DSP.DisableInterpolationMode
       DSP.GetInterpolationMode
       DSP.EnableLowSamplingMode
       DSP.DisableLowSamplingMode
       DSP.GetLowSamplingMode
       DSP.SetFunction
       DSP.GetFunction
       DSP.Select(const StringS& Waveform, const PinML& Pins, const UnsignedM& Offset, const UnsignedM& Points)
       DSP.SetGain
       DSP.GetGain
     Constraints (EUT only)
       DSP.GetConstraints
     NegativeTestsConnect (EUT only)
       DSP.Connect
       DSP.GetConnectState
       DSP.GetConnectMode
       DSP.GetClockSourceSyncRef
     NegativeTestsOffsetGain (EUT only)
       DSP.SetCommonModeOffset
       DSP.SetGain
       DSP.GetGain
     NegativeTestsSampleClock (EUT only)
       DSP.SetClockSource
       DSP.SetClockSourceSyncRef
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
       DSP.GetDecimationRatio
     NegativeTestsSampling (EUT only)
       DSP.EnableLowPrecisionMode
       DSP.DisableLowPrecisionMode
       DSP.GetLowPrecisionMode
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
       DSP.Wait
       DSP.SetStaticDCOutput
       DSP.SetSequencerFlag
       DSP.WaitForSequencerFlag
       DSP.ReadSequencerFlag
       DSP.ReadAllSequencerFlags
       DSP.SetInvalidMeasureValue
       DSP.GetInvalidMeasureValue
     NegativeTestsWaveformArbiComplex (EUT only)
       DSP.DefineComplexWaveform
       DSP.LoadWaveform
       DSP.LoadNormalizedWaveform
       DSP.Prepare
     NegativeTestsWaveformSine (EUT only)
       DSP.LoadWaveform
       DSP.Prepare
     NegativeTestsWaveformRamp (EUT only)
       DSP.LoadWaveform
       DSP.Prepare
     NegativeTestsWaveformTriangle (EUT only)
       DSP.LoadWaveform
       DSP.Prepare
     NegativeTestsWaveformArbi (EUT only)
       DSP.LoadWaveform
       DSP.Prepare
NoTest DSP.SetPoints          - cannot neg test, code only in generic idriver
NoTest DSP.SetSamplesPerPoint - cannot neg test, code only in generic idriver
NoTest DSP.GetSamplesPerPoint - cannot neg test, code only in generic idriver
NoTest DSP.GetMeasureMode     - cannot neg test, code only in generic idriver
       DSP.ReadWaveform
     NegativeTestsExecution (EUT only)
       DSP.Prepare
       DSP.ReadOverrangeFlag
     NegativeTestsMarker (EUT only)
       DSP.EnableMarker
       DSP.DisableMarker
       DSP.GetMarkerState
       DSP.LoadMarkers
       DSP.ReadMarkers
     Connect
       DSP.SetResolution
       DSP.GetResolution
       DSP.Connect
       DSP.Disconnect
       DSP.GetConnectState
       DSP.GetConnectMode
       DSP.ConnectDZ
       DSP.GetConnectDZMode
       DSP.SetDUTImpedance
       DSP.GetDUTImpedance
     Gain/Offset
       DSP.SetOffsetMode
       DSP.GetOffsetMode
       DSP.SetCommonModeOffset
       DSP.GetCommonModeOffset
       DSP.SetGain
       DSP.SetGain
     SampleClock
       DSP.SetClockReference
       DSP.GetClockReference
     Trigger
       DSP.ConnectTrigger
       DSP.ConnectDUTTrigger
       DSP.GetTriggerConnectState
       DSP.GetTriggerSource
       DSP.GetTriggerEvent
       DSP.GetTriggerSyncRef
       DSP.DisconnectTrigger
     Miscellaneous
       DSP.Initialize
       DSP.SetTimeout
       DSP.GetTimeout
       DSP.SetStaticDCOutput
       DSP.SetFunction
       DSP.GetFunction
     Waveform
       DSP.DefineWaveform
       DSP.DefineSineWaveform
       DSP.DefineRampWaveform
       DSP.DefineTriangleWaveform
       DSP.LoadWaveform
       DSP.GetWaveformType
       DSP.GetPoints
       DSP.SetRange
       DSP.GetRange
       DSP.SetSampleRate
       DSP.GetSampleRate
       DSP.SetBandRejectFilter
       DSP.GetBandRejectFilter
       DSP.SetFilter
       DSP.GetFilter
       DSP.GetFilterFrequency
       DSP.SetLoopCount
       DSP.GetLoopCount
       DSP.Select
       DSP.Prepare
       DSP.Start
       DSP.Stop
       DSP.GetSineAmplitude
       DSP.GetSineOffset
       DSP.GetSineFrequency
       DSP.GetSinePhase
       DSP.GetRampStartLevel
       DSP.GetRampStopLev
       DSP.GetTriangleStartLevel
       DSP.GetTrianglePeakLevel
       DSP.GetWaveformNames
       DSP.DeleteWaveform
       DSP.DeleteAllWaveforms
     Execution
     DefaultAtEndOfTest
     GrossTestBaselineOffset
     GrossTestSine
     GrossTestRamp
     GrossTestTriangle
     GrossTestSineUsingArbi
     GrossTestArbi

   Instructions: run dspAwgmwHUT.ut on tester
     There should be no error messages. All tests must pass.
     Also run digmw/dspDigmwHUT.ut for additional gross tests on tester.

     Optionally, GrossTestXxxx output signals may be visualized on scope
     via the Multiwave loopback loadboard.
     Each GrossTestXxxx test displays information on outputed signals and
     generates the signals for 10 seconds.
     Follow the displayed information for what to expect.
     'setenv HOLD_DEBUG' overwrites the 10 seconds duration: signals are outputed until enter is hit on keyboard.
     GrossTestXxxx are not intended to be run as automated functional tests,
     digmw/dspDigmwHUT.ut provides the same tests more suitable for automation
     as internal loopback are used to capture samples on DIGMW.

AUT's
-----
None
