

HUT's
-----
1. FxhvPpmuHUT.ut

   Purpose  :   Test FXHV PPMU APIs
   Owner    :   Jim Mosley, (Tai-Wei Po, Andy Day, Stuart Nelson contributed)
   Created  :   03/07/2012
   Modified :   03/20/2012      Added test for group with different force values
                                and ranges per pin. More "Hardware" test can now
                                be run in simulate.
   Modified:    04/26/2012      Updated for SPR 142454 changes to driver.
   Modified:    05/03/2012      Updated to test SPR 141907 use model changes for VClamp and IClamp
                                (validation, min/max value truncation to constraint limits, and disabling
                                clamps using UTL_VOID.)
   Modified:    05/24/2012      Updated to test SPR 142454 changes where the use model has been updated to
                                execute an optimized register sequence for VI.ForceI when the FORCE_TYPE
                                and FORCE_RANGE remain the same as previously programmed. This was done to
                                eliminate glitches for all typical user scenarios.
   Modified     07/18/2012      Updated to test SPR 143587 changes where software checks to ensure that force
                                value lies within the range value specified (not just physical range), and
                                SPR 143517 changes where and error is issued if the FX Series PPMUs are used
                                withing a SEQUENCE.
   Modified     08/07/2012      SPR143587 - Test to ensure force value does not exceed range value.
                                SPR143607 - Test that VI.InitializeMeasure does not change current range while forcing current.
                                SPR142647 - Upated test for VClamp and IClamp enable and disable works.
   Modified     09/17/13        SPR145651: Updated the common ppmuLIB.cpp module due to a change default value of 
                                "Invalid measure value" to UTL_FAIL_VALUE.                                

   History:
   Date       Name    Description of change
   ==================================================
   07/31/2020 JEP     SPR181116 - update pingroup definition syntax error for PG_1Pin 
   03/01/2018 AY      SPR169861 - Changed AdapterBoard to allow the test run on 1,2,3 or 4 FXHV instruments
   10/24/2017 tlamson SPR169782 - Clarified Required HW
   10/19/2017 tlamson SPR169782 - Changed AdapterBoard back to require 4 boards instead of 5 and Required Load Board to FVLB2
   10/04/2016 KK      SPR164010 - Changed AdapterBoard to auto config & restricted Instrument to "FXHV" only
                                - Refactored ppmuLIB
   08/17/2016 tlamson Updated .una file to use Standard cal
   09/17/2013 hhovakim SPR145651: Updated the common ppmuLIB.cpp module due to a change
                       default value of "Invalid measure value" to UTL_FAIL_VALUE.                                
   08/07/2012 JRM     SPR143587 - Test to ensure force value does not exceed range value.
                      SPR143607 - Test that VI.InitializeMeasure does not change current range while forcing current.
                      SPR142647 - Upated test for VClamp and IClamp enable and disable works.
   07/18/2012 JRM     Updated to test SPR 143587 changes where software checks to ensure that force value
                      lies within the range value specified (not just physical range), and SPR 143517 changes
                      where and error is issued if the FX Series PPMUs are used withing a SEQUENCE.
   05/24/2012 JRM     Updated to test SPR 142454 changes where the use model has been updated to execute
                      an optimized register sequence for VI.ForceI when the FORCE_TYPE and FORCE_RANGE
                      remain the same as previously programmed. This was done to eliminate glitches for
                      all typical user scenarios.
   05/03/2012 JRM     Updated to test SPR 141907 use model changes for VClamp and IClamp
                      (validation, min/max value truncation to constraint limits, and disabling
                      clamps using UTL_VOID.)
   4/26/2012  JRM     Updated register comparisons to match for SPR 142454 changes to driver.
   3/20/2012  JRM     Added test for group with different force values and ranges per 
                      pin. More "Hardware" test are run in simulation and EUT.
   03/07/12   JRM     Created
   

	Supported Tester Models		: Any X series with FXHV pins
	Required HW			: 1,2,3, or 4 FXHV boards
	Required Load Board		: None, but additional tests will run with FVLB2.
	Required HW					: At least one FXHV board (will test up to 4 boards on different sites)
	Required Load Board			: FVLB2.
	Associated Adapter Board(s)	: defined in FxhvPpmuHUT.una
	Simulation Supported		: Yes

   API's Tested:

	VI.ClearMeasurements
	VI.Connect
	VI.ConnectDZ
	VI.ConnectMeasureTrigger
	VI.ConnectMS
	VI.ConnectRipple
	VI.ConnectSourceTrigger
	VI.DefineRampWaveform
	VI.DefineSineWaveform
	VI.DefineTriangleWaveform
	VI.DefineWaveform
	VI.DeleteAllWaveforms
	VI.DeleteWaveform
	VI.Disconnect
	VI.DisconnectMeasureTrigger
	VI.DisconnectMS
	VI.DisconnectRipple
	VI.DisconnectSourceTrigger
	VI.EnableAutomaticRails
	VI.Force
	VI.ForceI
	VI.ForceV
	VI.Gate
	VI.GetAccuracy
	VI.GetAmmeterCompensationState
	VI.GetBandwidth
	VI.GetBandwidthFactors
	VI.GetClampImax
	VI.GetClampImin
	VI.GetClampVmax
	VI.GetClampVmin
	VI.GetCompensationVCload
	VI.GetCompensationVType
	VI.GetConfigI
	VI.GetConfigMode
	VI.GetConfigV
	VI.GetConnectDZMode
	VI.GetConnectMode
	VI.GetConnectPath
	VI.GetConstraints
	VI.GetForceI
	VI.GetForceIRange
	VI.GetForceType
	VI.GetForceV
	VI.GetForceVRange
	VI.GetGateMode
	VI.GetGateState
	VI.GetGateTime
	VI.GetInvalidMeasureValue
	VI.GetMeasureDelay
	VI.GetMeasureFilterFrequency
	VI.GetMeasureFilterType
	VI.GetMeasureIRange
	VI.GetMeasureMethod
	VI.GetMeasureMode
	VI.GetMeasureRefPins
	VI.GetMeasureSamples
	VI.GetMeasureTriggerConnectState
	VI.GetMeasureTriggerSyncRef
	VI.GetMeasureType
	VI.GetMeasureVRange
	VI.GetMSState
	VI.GetRailVmax
	VI.GetRailVmin
	VI.GetRampWaveformStartLevel
	VI.GetRampWaveformStopLevel
	VI.GetRippleConnectPath
	VI.GetRippleGain
	VI.GetRippleMode
	VI.GetSineWaveformAmplitude
	VI.GetSineWaveformFrequency
	VI.GetSineWaveformOffset
	VI.GetSineWaveformPhase
	VI.GetSource
	VI.GetSourceTriggerConnectState
	VI.GetSourceTriggerSyncRef
	VI.GetSwitchMode
	VI.GetTimeout
	VI.GetTriangleWaveformPeakLevel
	VI.GetTriangleWaveformStartLevel
	VI.GetWaveformForceType
	VI.GetWaveformLoopCount
	VI.GetWaveformNames
	VI.GetWaveformRange
	VI.GetWaveformSampleRate
	VI.GetWaveformSamples
	VI.GetWaveformType
  	VI.Initialize
	VI.Initialize
	VI.InitializeMeasure
	VI.LoadWaveform
	VI.MeasureIAverage
	VI.MeasureISamples
	VI.MeasureVAverage
	VI.MeasureVdiffAverage
	VI.MeasureVdiffSamples
	VI.MeasureVSamples
	VI.ReadAlarms
	VI.ReadDutyCycleCredit
	VI.ReadMeasureAverage
	VI.ReadMeasureCount
	VI.ReadMeasureGanged
	VI.ReadMeasureSamples
	VI.SetAccuracy
	VI.SetAmmeterCompensation
	VI.SetBandwidth
	VI.SetBandwidthFactors
	VI.SetBandwidthV
	VI.SetClampsI
	VI.SetClampsV
	VI.SetConfig
	VI.SetConfigIndependent
	VI.SetDefaultBandwidth
	VI.SetGateMode
	VI.SetGateTime
	VI.SetInvalidMeasureValue
	VI.SetMeasureDelay
	VI.SetMeasureFilter
	VI.SetMeasureIRange
	VI.SetMeasureMethod
	VI.SetMeasureSamples
	VI.SetMeasureVRange
	VI.SetRailsV
	VI.SetRippleGain
	VI.SetSource
	VI.SetSwitchMode
	VI.SetTimeout
	VI.SetWaveformLoopCount
	VI.SetWaveformRange
	VI.SetWaveformSampleRate
	VI.StartMeasure
	VI.StartMeasureDiff
	VI.StartWaveform
	VI.StopWaveform
	VI.Wait
	VI.WaitForCharge


   Instructions: 
   		
   		Run FxhvPpmuHUT.ut on tester or simulator

			*	syntax check done for both tester and simulator
			*	live measurements made and checked on tester only
			*	simulated measurements made and checked on simulator only
			*   Use FVLB2 loadboard to enable extended tests. Install FVLB2 loadboard before loading tests
			    (if you plan to cycle DUT power.)

     There should be no error messages in Dataviewer when running on tester. All tests must pass.
	 Errors are to be expected in ErrorTool.

	 NOTE : If running on a simulator, error messages arising due to the FxhvPpmuLIB.err file are expected 
	 		as the error checking infrastructure only allows one err file to be produced. It is not currently 
			possible to create one err file for when running on a tester and another err file for when running 
			on a simulator.
			
	 NOTE : HUT relies on tester events to initialize the PPMU hardware, to verify that tester event
			support is being handled properly. On the FX Series testers, cycling DUT power does not generate
			a tester event to tell the software to re-initialize hardware / software. Thus, the testprogram
			must be reloaded after cycling DUT power.

AUT's
-----
None

