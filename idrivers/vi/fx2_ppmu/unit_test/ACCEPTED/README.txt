

HUT's
-----
1. Fx2PpmuHUT.ut

   Purpose	:	Test FX2 PPMU APIs
   Owner	:	Ta-Wei Po, (Andy Day originally, Stuart Nelson contributed)
   Created	:	11/19/2009
   Modified	:	3/2/2010		Added note concerning err file.
   Modified	:	3/17/2011		updated for FX2

   History:
   Date       Name    Description of change
   ==================================================
   3/17/2011  SHN     Initial FX2 submittal to SQA for UOX
   11/19/2010 JEP     Removed the Submitted and accepted directories
                      currently this test is not executable do to TPA removal. 
   11/19/09   aday    Created

	Supported Tester Models		: Any X series with FX2 pins
	Required HW					: FX2[ 1..64 ]
	Required Load Board			: None, but additional tests will run with FVLB2
	Associated Adapter Board(s)	: defined in Fx2PpmuHUT.una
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
   		
   		Run Fx2PpmuHUT.ut on tester or simulator

			*	syntax check done for both tester and simulator
			*	live measurements made and checked on tester only
			*	simulated measurements made and checked on simulator only

     There should be no error messages in Dataviewer when running on tester. All tests must pass.
	 Errors are to be expected in ErrorTool.

	 NOTE : If running on a simulator, error messages arising due to the Fx1PpmuLIB.err file are expected 
	 		as the error checking infrastructure only allows one err file to be produced. It is not currently 
			possible to create one err file for when running on a tester and another err file for when running 
			on a simulator.



AUT's
-----
None

