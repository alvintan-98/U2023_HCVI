
List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. viHSI2xPpmuHUT.ut

   Purpose: Test all VI APIs on Diamondx HSI2x PPMU, including defaults
   Owner:   Anthony Thongkham
   Created: 08/15/2018

   History:
   Date:    Name     Description of change
   ================================================
   08/15/18 athongkh Created

   Supported Tester: Phoenix
   Required HW: HSI2x on any slot

   Supported Tester Models: DMDx
   Required Load Board: Helios TX to RX LoadBoard (974-1721-03-AB)
     Associated Adapter Board(s): using "my_lb"

   Notes: To optimize the SQA HUT testing time, some API's that are not
     required to test on hardware are tested in EUT (viHSI2xPpmuEUTLIB.cpp)
     in the following tests:
     - Defaults
     - NoOp
     - Constraints
     - NegativeTests

   Limitations:

   Instructions: run viHSI2xPpmuHUT.ut on tester
     There should be no error messages. All tests must pass.

   Channels, pins, and pin groups

   Pins                                 Unison Channels          
                                        site1    site2    site3
   --------------------------------------------------------------------------------
   port1_T1p                            TX_1_P,  TX_7_P,  TX_10_P
   port1_T1n                            TX_1_N,  TX_7_N,  TX_10_N
   port1_R1p                            RX_1_P,  RX_7_P,  RX_10_P
   port1_R1n                            RX_1_N,  RX_7_N,  RX_10_N
   port1_T2p                            TX_2_P,  TX_8_P,  TX_12_P
   port1_T2n                            TX_2_N,  TX_8_N,  TX_12_N
   port1_R2p                            RX_2_P,  RX_8_P,  RX_12_P
   port1_R2n                            RX_2_N,  RX_8_N,  RX_12_N
   port1_T3p                            TX_3_P,  TX_9_P,  TX_14_P
   port1_T3n                            TX_3_N,  TX_9_N,  TX_14_N
   port1_R3p                            RX_3_P,  RX_9_P,  RX_14_P
   port1_R3n                            RX_3_N,  RX_9_N,  RX_14_N
   port2_T1p                            TX_17_P, TX_15_P, TX_31_P
   port2_T1n                            TX_17_N, TX_15_N, TX_31_N
   port2_R1p                            RX_17_P, RX_15_P, RX_31_P
   port2_R1n                            RX_17_N, RX_15_N, RX_31_N
   port2_T2p                            TX_18_P, TX_24_P, TX_28_P
   port2_T2n                            TX_18_N, TX_24_N, TX_28_N
   port2_R2p                            RX_18_P, RX_24_P, RX_28_P
   port2_R2n                            RX_18_N, RX_24_N, RX_28_N
   port2_T3p                            TX_20_P, TX_25_P, TX_29_P
   port2_T3n                            TX_20_N, TX_25_N, TX_29_N
   port2_R3p                            RX_20_P, RX_25_P, RX_29_P
   port2_R3n                            RX_20_N, RX_25_N, RX_29_N

   PinGroups Pins/PinGroups
   --------------------------------------------------------------------------------
   TXp       "port1_T1p+port1_T2p+port1_T3p+port2_T1p+port2_T2p+port2_T3p"
   TXn       "port1_T1n+port1_T2n+port1_T3n+port2_T1n+port2_T2n+port2_T3n"
   RXp       "port1_R1p+port1_R2p+port1_R3p+port2_R1p+port2_R2p+port2_R3p"
   RXn       "port1_R1n+port1_R2n+port1_R3n+port2_R1n+port2_R2n+port2_R3n"
   AllPins   "TXp+TXn+RXp+RXn"

   API's Tested:
     Config
       VI.SetConfig
       VI.SetConfigIndependent
       VI.GetConfigV
       VI.GetConfigI
       VI.GetConfigMode
     Connect
       VI.Connect
       VI.ConnectDZ
       VI.Gate
       VI.Disconnect
       VI.ConnectMS
       VI.DisconnectMS
       VI.SetSwitchMode
       VI.SetGateMode
       VI.SetGateTime
       VI.ConnectMeasureTrigger - not supported 
       VI.ConnectSourceTrigger  - not supported
       VI.DisconnectMeasureTrigger - not supported
       VI.DisconnectSourceTrigger  - not supported
       VI.GetConnectPath
       VI.GetConnectMode
       VI.GetConnectDZMode
       VI.GetSwitchMode
       VI.GetGateState
       VI.GetMeasureTriggerConnectState
       VI.GetMeasureTriggerSyncRef
       VI.GetSourceTriggerConnectState
       VI.GetSourceTriggerSyncRef
       VI.GetMSState
       VI.GetGateTime
     Clamp
       VI.SetClampsI
       VI.GetClampImax
       VI.GetClampImin
       VI.SetClampsV
       VI.GetClampVmax
       VI.GetClampVmin
     Force
       VI.ForceV
       VI.ForceI
       VI.Force
       VI.GetForceV
       VI.GetForceVRange
       VI.GetForceI
       VI.GetForceIRange
       VI.GetForceType
     Measure
       VI.SetInvalidMeasureValue
       VI.GetInvalidMeasureValue
       VI.SetMeasureVRange
       VI.GetMeasureVRange
       VI.SetMeasureIRange
       VI.GetMeasureIRange
       VI.SetMeasureSamples
       VI.GetMeasureSamples
       VI.SetMeasureDelay
       VI.GetMeasureDelay
       VI.SetMeasureFilter
       VI.GetMeasureFilterType
       VI.GetMeasureFilterFrequency
       VI.SetMeasureMethod
       VI.GetMeasureMethod
       VI.InitializeMeasure
       VI.MeasureVAverage
       VI.MeasureVSamples
       VI.MeasureVdiffAverage
       VI.MeasureVdiffSamples
       VI.MeasureIAverage
       VI.MeasureISamples
       VI.ClearMeasurements
       VI.StartMeasure
       VI.StartMeasureDiff
       VI.GetMeasureType
       VI.GetMeasureMode
       VI.GetMeasureRefPins
       VI.ReadMeasureAverage
       VI.ReadMeasureSamples
     Ripple
       VI.ConnectRipple
       VI.DisconnectRipple
       VI.GetRippleConnectPath
       VI.GetRippleMode
       VI.SetRippleGain
       VI.GetRippleGain
     Waveform
       VI.DefineWaveform
       VI.DefineSineWaveform
       VI.DefineRampWaveform
       VI.DefineTriangleWaveform
       VI.GetWaveformType
       VI.GetWaveformForceType
       VI.GetWaveformSamples
       VI.SetWaveformSampleRate
       VI.GetWaveformSampleRate
       VI.SetWaveformRange
       VI.GetWaveformRange
       VI.SetWaveformLoopCount
       VI.GetWaveformLoopCount
       VI.GetSineWaveformAmplitude
       VI.GetSineWaveformOffset
       VI.GetSineWaveformPhase
       VI.GetSineWaveformFrequency
       VI.GetRampWaveformStartLevel
       VI.GetRampWaveformStopLevel
       VI.GetTriangleWaveformStartLevel
       VI.GetTriangleWaveformPeakLevel
       VI.LoadWaveform
       VI.SelectWaveform
       VI.PrepareWaveform
       VI.StartWaveform
       VI.StopWaveform
       VI.DeleteWaveform
       VI.DeleteAllWaveforms
       VI.GetWaveformNames
     Compensation
       VI.SetDefaultBandwidth
       VI.SetBandwidthV
       VI.GetCompensationVType
       VI.GetCompensationVCload
       VI.SetBandwidth
       VI.SetAmmeterCompensation
       VI.SetBandwidthFactors
       VI.GetBandwidth
       VI.GetAmmeterCompensation
       VI.GetBandwidthFactors
     Miscellaneous
       VI.SetTimeout
       VI.GetTimeout
       VI.Wait
       VI.WaitForCharge
       VI.ReadAlarms
       VI.ReadDutyCycleCredit
       VI.EnableAutomaticRails
       VI.SetRailsV
       VI.GetRailVmax
       VI.GetRailVmin
       VI.SetSource
       VI.GetSource
       VI.SetAccuracy
       VI.GetAccuracy
       VI.Initialize
       VI.GetConstraints

AUT's
-----
None
