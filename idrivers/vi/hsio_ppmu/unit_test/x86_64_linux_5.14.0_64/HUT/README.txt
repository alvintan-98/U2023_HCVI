
HUT's
-----
1. TestHsioPpmuHUT.ut

   Purpose :    Test HSIO PPMU APIs
   Owner   :    Ta-Wei Po	
   Created :    05/23/2011	
   Modified:    04/04/2013
   History:
   
   Date       Name    Description of change
   ==================================================
    10/26/2011 tpo       add HUT 
    09/06/2012 tpo       remove negative test from HUT (No additional test coverage, same test is in EUT) 
    04/04/2013 jimosley  Added test for IClamp and VClamp set to UTL_VOID (disabled)
    09/17/2013 hhovakim  SPR145651: Updated due to a change default value of "Invalid measure value" to UTL_FAIL_VALUE                                
    08/17/2016 tlamson   Updated .una file to use Standard cal
    07/26/2018 zzhang    Updated README.txt with the PhoenixMainstreet as the Requried Load Board(ERT: 172481)

   Supported Tester Models : X-Series or Phoenix tester with HSIO 
   Required HW : X-Series or Phoenix with HSIO
   Required Load Board : FVLB2 + Loopback cables connected to the HSIO instrument on X-Series, HSIO Loopback Board on Phoenix, PhoenixMainstreet
   Associated Adapter Board(s) : FVLB2_2_Site
   Simulation Supported : Yes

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
     VI.Force
     VI.GetForceV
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
     VI.GetTimeoute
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
     VI.InitializeMeasure
     VI.LoadWaveform
     VI.MeasureIAverage
     VI.MeasureISamples
     VI.MeasureVAverage
     VI.MeasureVdiffAverage
     VI.MeasureVdiffSamples
     VI.MeasureVSamples
     VI.PrepareWaveform
     VI.ReadAlarms
     VI.ReadDutyCycleCredit
     VI.ReadMeasureAverage
     VI.ReadMeasureCount
     VI.ReadMeasureGanged
     VI.ReadMeasureSamples
     VI.ReadOutputResistance
     VI.SelectWaveform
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
     VI.SetSamplesAverageCount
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

   1. Run TestHsioPpmuHUT.ut on tester or simulator.

       - syntax check done for both tester and simulator
       - live measurements made and checked on tester only
       - simulated measurements made and checked on simulator only

    2. There should be no error messages in Dataviewer when running on tester. 
    3. All tests must pass.

AUT's
-----
None

