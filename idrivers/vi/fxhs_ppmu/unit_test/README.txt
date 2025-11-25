

HUT's
-----
1. FxhsPpmuHUT.ut

   Purpose  :   Test FXHS PPMU APIs
   Owner    :   Jim Mosley,     (Andy Day originally, Tai-Wei Po and Stuart Nelson contributed)
   Created  :   09/12/2012
   Modified     09/17/13        SPR145651: Updated the common ppmuLIB.cpp module due to a change default value of 
                                "Invalid measure value" to UTL_FAIL_VALUE.                                


   History:
   Date       Name    Description of change
   ==================================================
   10/24/2017   tlamson         SPR169782 - Clarified Required HW
   10/19/2017   tlamson         SPR169782 - Changed Required Load Board to FVLB2.
   10/04/2016   KK              SPR164010 - Refactored ppmuLIB
   08/17/2016   tlamson         Updated .una file to use Standard cal
   09/17/2013   hhovakim        SPR145651: Updated the common ppmuLIB.cpp module due to a change
                                default value of "Invalid measure value" to UTL_FAIL_VALUE.                                
   09/12/2012   jimosley        Created

    Supported Tester Models     : Any X series with FXHS pins
    Required HW                 : Any combination of the following FXHS boards:
                                  - Site 1 uses Slot 14 and Slot 52
                                  - Site 2 uses Slot 20
                                  - Site 3 uses Slot 45 and Slot 52
                                  - Site 4 uses Slot 52 and Slot 53
    Required Load Board         : FVLB2
    Associated Adapter Board(s) : defined in FxhsPpmuHUT.una
    Simulation Supported        : Yes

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
   		
   		Run FxhsPpmuHUT.ut on tester or simulator

			*	syntax check done for both tester and simulator
			*	live measurements made and checked on tester only
			*	simulated measurements made and checked on simulator only
			*   Use FVLB2 loadboard to enable extended tests. Install FVLB2 loadboard before loading tests
			    (if you plan to cycle DUT power.)

     There should be no error messages in Dataviewer when running on tester. All tests must pass.
	 Errors are to be expected in ErrorTool.

	 NOTE : If running on a simulator, error messages arising due to the FxhsPpmuLIB.err file are expected 
	 		as the error checking infrastructure only allows one err file to be produced. It is not currently 
			possible to create one err file for when running on a tester and another err file for when running 
			on a simulator.
			
	 NOTE : HUT relies on tester events to initialize the PPMU hardware, to verify that tester event
			support is being handled properly. On the FX Series testers, cycling DUT power does not generate
			a tester event to tell the software to re-initialize hardware / software. Thus, the testprogram
			must be reloaded after cycling DUT power.



