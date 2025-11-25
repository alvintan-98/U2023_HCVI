
List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. dspDigmwHUT.ut

   Purpose: Test all DSP APIs on Multiwave DIG, including defaults
   Owner: David Lam
   Created: 10/27/2009

   History:
   Date:    Name     Description of change
   ================================================
   08/17/16 tlamson  Updated .una file to use Standard cal
   Apr 14, 2015 KG      Updated .una file to use Standard cal
   03/03/15 vkurkchi Replace SetupEntryObject with UnitTestSetupObjects
   01/07/14 kbasque  Removed references to DSP output clock APIs in this file
   09/19/13 hhovakim SPR145651: Updated due to a change default value of
                     "Invalid measure value" to UTL_FAIL_VALUE.                                
   03/23/12 dlam     SPR140361 Support API GetMeasureInvertFlag, cleanup.
   02/22/12 dlam     SPR139439 Filter wave from awg for stability.
   12/08/11 athongkh SPR139099: Updated the HUT to test different number of
                     points (425984, 96, 64, and 16) for DMA using the
                     GrossTestBaselineOffset test.
   10/31/11 athongkh SPR138426: updated sync negative tests to work with 
                     PHX simulator.
   06/30/11 bwhite   Add this test to the Phoenix HUT suite.
   08/25/11 athongkh SPR134520 Updated the dspDigmwLIB.cpp to add a settling
                     delay (10ms) before calling to DSP.Start on DIG. This is
                     a workaround the issue in digitizer on capturing garbage
                     at the first start.
   04/27/11 athongkh SPR134675 Updated EUT/HUT to test the filter switching
                     from low-pass to bypass when filter frequency is out of
                     maximum range.
   04/23/11 athongkh SPR132729 Updated EUT/HUT to test the GetDecimationRatio
                     statement.
   04/04/11 athongkh SPR133398 Updated EUT/HUT to support SetGain statement.
   02/03/11 lschaefe SPR129384 requires that no pattern .uno files contain
                     the old enVision or enVisionObject header.  Provided a
                     Unison header in the .uno files so the compiler will not
                     fail.
   11/15/10 athongkh SPR130310 Added testing combinations of DSP.Connect and DSP.SetDUTImpedance
   11/02/10 athongkh SPR132310 Loosen the min limit since we are not testing
                     against the spec. This is a gross test on API
                     functionalities.
   10/12/10 athongkh SPR130289 Improve the GrossTestSineSE test and updated
                     the error gold file for Band Reject Filter test.
   09/02/10 dlam     SPR131300 take into account fact that HS DIGMW default DUTImpedance is 50 Ohm
   05/24/10 dlam     SPR129165 temporarily disable STEP trigger
   05/20/10 dlam     SPR128934 test triggers (EUT)
   02/26/10 dlam     SPR127998
   02/26/10 dlam     SPR127997
   02/19/10 dlam     Add Automated AWGMW HUTs (requiring DIGMW)
   02/09/10 jabbate  Modified README.txt only - API's Tested didn't match the code
   02/03/10 dlam     Support UTPAveraging, fix DUTImpedance, update ReadWaveform, test SetInvalidMeasureValue
   02/02/10 jfulco   ReadWaveform and ReadMarkers calls modified to new model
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
     NegativeTestsConnect (EUT only)
       DSP.Connect
       DSP.GetConnectState
       DSP.GetConnectMode
     NegativeTestsOffsetGain (EUT only)
       DSP.SetOffsetMode
       DSP.SetCommonModeOffset
       DSP.GetCommonModeOffset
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
     AWGMWBaselineOffsetAtLoad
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
     Offset
       DSP.SetOffsetMode
       DSP.GetOffsetMode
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
       DSP.Wait
       DSP.SetInvalidMeasureValue
       DSP.GetInvalidMeasureValue
       DSP.GetMeasureInvertFlag
       DSP.SetFunction
       DSP.GetFunction
     Waveform
       DSP.DefineWaveform
       DSP.GetWaveformType
       DSP.SetPoints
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
       DSP.SetUTPAveraging
       DSP.GetUTPAveraging
       DSP.Select
       DSP.Prepare
       DSP.Start
       DSP.Stop
       DSP.GetWaveformNames
       DSP.DeleteWaveform
       DSP.DeleteAllWaveforms
     Execution
     DefaultAtEndOfTest
     GrossTestBaselineOffset
     GrossTestSineDiff
       DSP.Wait
       DSP.ReadWaveform
       DSP.GetInvalidMeasureValue
       DSP.SetUTPAveraging
     GrossTestSineSE
       DSP.Wait
       DSP.ReadWaveform
       DSP.SetGain
       DSP.GetGain

   Instructions: run dspDigmwHUT.ut on tester
     There should be no error messages. All tests must pass.

     GrossTestXxxx are intended to be run as automated functional tests.
     DIGMW capture samples generated by AWGMW.
     By default, onboard internal loopbacks connect AWGMWx to DIGMWx.
     Following are debug options:
     'setenv MW_DEBUG_2DUT' connect AWGMWx to DIGMWx via the Multiwave loopback loadboard.
     'setenv HOLD_DEBUG' allows visualization of sourced signals on the scope until enter is hit on keyboard.
     'setenv MW_DEBUG' adds many helpful debug printouts.

2. dspDigmwSyncSHUT.ut

   Purpose: Test DSP trigger APIs on Multiwave AWG and DIG in single site
   Owner: David Lam
   Created: 05/20/2010

   History:
   Date:    Name     Description of change
   ================================================
   04/08/15 tlamson  Replace SetupEntryObject with UnitTestSetupObjects
   11/04/13 tlamson  Fixed a bug that prevented testing of awg settling time.
   11/01/13 tlamson  Changed DrNorm NRZ format to match original waveform to fix intermittant failures.
   07/24/13 tlamson  Fixed a bug in WaveformTable
   06/21/13 tlamson  Translated to UDIG
   10/29/10 athongkh SPR131603 Test that we can do the following sequence:
                               - DSP.Prepare, DSP.Start, DSP.Stop, DSP.Start
                               - DSP.Prepare, DSP.Start, DSP.Start, DSP.Stop
   09/09/10 fnguyen  Added digital pin connection before PatternBurst.
   09/02/10 dlam     SPR131300 take into account fact that HS DIGMW default DUTImpedance is 50 Ohm
   05/20/10 dlam     Created, SPR128934, fully test triggers

   Supported Tester: Diamond, Diamondx
   Required HW: MULTIWAVE on any other slot, 2 DPIN96 boards (any flavor) on any other slots

   Supported Tester Models: D10, Dmdx
   Required Load Board: None,
       Tests run without loadboard.
       Outputed signals may optionally be observed on scope.
       In this case, a Multiwave loopback loadboard with connection to a scope with over 50 Ohm input impedance are required.
     Associated Adapter Board(s): using "my_lb"

   API's Tested:
     SyncTriggerStart
       DSP.ConnectTrigger

   Instructions: run dspDigmwSyncSHUT.ut on tester
     There should be no error messages. All tests must pass.

     Tests are intended to be run as automated functional tests.
     DIGMW capture samples generated by AWGMW.
     By default, onboard internal loopbacks connect AWGMWx to DIGMWx.
     Following are debug options:
     'setenv MW_DEBUG_2DUT' connect AWGMWx to DIGMWx via the Multiwave loopback loadboard.
     'setenv MW_DEBUG' adds many helpful debug printouts.

3. dspDigmwSyncMHUT.ut

   Purpose: Test DSP trigger APIs on Multiwave AWG and DIG in Multi site
   Owner: David Lam
   Created: 05/20/2010

   History:
   Date:    Name     Description of change
   ================================================
   11/01/13 tlamson  Changed DrNorm NRZ format to match original waveform to fix intermittant failures.
   07/24/13 tlamson  Fixed a bug in WaveformTable
   06/21/13 tlamson  Translated to UDIG
   04/06/12 fnguyen  Added serialized shared digital trigger tests
   10/29/10 athongkh SPR131603 Test that we can do the following sequence:
                               - DSP.Prepare, DSP.Start, DSP.Stop, DSP.Start
                               - DSP.Prepare, DSP.Start, DSP.Start, DSP.Stop
   09/09/10 fnguyen  Added digital pin connection before PatternBurst.
   09/02/10 dlam     SPR131300 take into account fact that HS DIGMW default DUTImpedance is 50 Ohm
   05/20/10 dlam     Created, SPR128934, fully test triggers

   Supported Tester: Diamond, Diamondx
   Required HW: MULTIWAVE on any other slot, 2 DPIN96 boards (any flavor) on any other slots

   Supported Tester Models: D10
   Required Load Board: None, Dmdx
       Tests run without loadboard.
       Outputed signals may optionally be observed on scope.
       In this case, a Multiwave loopback loadboard with connection to a scope with over 50 Ohm input impedance are required.
     Associated Adapter Board(s): using "my_lb"

   API's Tested:
     SyncTriggerStart
       DSP.ConnectTrigger

   Instructions: run dspDigmwSyncSHUT.ut on tester
     There should be no error messages. All tests must pass.

     Tests are intended to be run as automated functional tests.
     DIGMW capture samples generated by AWGMW.
     By default, onboard internal loopbacks connect AWGMWx to DIGMWx.
     Following are debug options:
     'setenv MW_DEBUG_2DUT' connect AWGMWx to DIGMWx via the Multiwave loopback loadboard.
     'setenv MW_DEBUG' adds many helpful debug printouts.
     
AUT's
-----
None
