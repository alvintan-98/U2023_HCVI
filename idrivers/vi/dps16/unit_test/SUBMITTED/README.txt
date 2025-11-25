List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. viDps16HUT.ut

   Purpose: Test all VI APIs on Diamond DPS16, including defaults
   Owner:   Seyran Mardiyan
   Created: 12/20/2009

   History:
   Date:    Name     Description of change
   ================================================
   12/20/09 smardiya Created
   01/23/10 kgraham  Modified read statements to return value as parameter.
   04/29/10 athongkh Added tests for gang by 2, gang by 4, and gang by 8.
   05/20/10 athongkh Added tests for current measurements on gang by 2.
   11/26/10 athongkh SPR130822 updated HUT's to add VI.SelectWaveform
                     and VI.PrepareWaveform calls before VI.StartWaveform.
   12/14/10 athongkh SPR132829 updated viVis16LIB.cpp not to check for
                     parallel measure method after calling InitializeMeasure.
   02/25/11 smardiya SPR133820 updated all HUTs to change measurement limits 
                     according to DPS16 specification. 
   03/11/11 smardiya SPR133800 updated all HUTs to test VI.ReadMeasureSamples(). 
   06/30/11 bwhite   Add the following tests (only) to the Phoenix HUT set:
                     viDps16HUT.ut
                     viDps16GangBy2HUT.ut
                     viDps16GangBy4HUT.ut
   
   Supported Tester: Diamond
   Required HW: DIBU board on slot 10, DPS16 on any other slot

   Supported Tester Models: D10
   Required Load Board:
     viDps16HUT.ut - None
     viDps16GangBy2HUT.ut - None
     viDps16GangBy4HUT.ut - None
     viDps16GangBy8HUT.ut - None
     viDps16GangBy2MeasHUT.ut - VIS16/DPS16 Measure JIG (Part # 671-9784-00)
   Associated Adapter Board(s): using "my_lb"

   Channels, pins, pin groups, and resistor values

     Diamond     Unison       Resistor
     Channels    Channels     Values
     ----------------------------------
     0-3         1-4          TBD 
     4-7         5-8          TBD
     8-11        9-12         TBD 
     12-15       13-16        TBD

     0-1         1-2          50 Ohms for current measurements in ganged by 2

     1. None Gang Pins and Pin Groups

     Pins        Unison Channels
     -------------------------------
     pin1        1, 9
     pin2        2, 10
     pin3        3, 11
     pin4        4, 12

     PinGroups   Pins
     -------------------------------
     pinGroup1   pin1, pin2, pin3, pin4

     2. Gang By 2 Pins and Pin Groups

     Pins        Unison Channels
     -------------------------------
     pin1        1, 9
     pin2        3, 11
     pin3        5, 13
     pin4        7, 15

     PinGroups   Pins
     -------------------------------
     pinGroup1   pin1, pin2, pin3, pin4

     3. Gang By 4 Pins and Pin Groups

     Pins        Unison Channels
     -------------------------------
     pin1        1, 9
     pin2        5, 13

     PinGroups   Pins
     -------------------------------
     pinGroup1   pin1, pin2

     4. Gang By 8 Pins and Pin Groups

     Pins        Unison Channels
     -------------------------------
     pin1        1, 9

     PinGroups   Pins
     -------------------------------
     pinGroup1   pin1

   API's Tested:
     Config
       VI.SetConfig
       VI.SetConfigIndependent
       VI.GetConfigV
       VI.GetConfigI
       VI.GetConfigMode
     Connect
       VI.Connect
       VI.ConnectDZ ?? Not in API
       VI.Disconnect
       VI.GetConnectPath
       VI.GetConnectMode  ?? Not in API 
       VI.GetConnectDZMode  ?? Not in API 
       VI.SetSwitchMode
       VI.GetSwitchMode
       VI.Gate
       VI.GetGateState
       VI.DisconnectMeasureTrigger
       VI.DisconnectSourceTrigger
     Clamp
       VI.SetClampsI
       VI.GetClampImax
       VI.GetClampImin

     Force
       VI.ForceV
       VI.GetForceV
       VI.GetForceVRange
       VI.Force
       VI.GetForceType
 
     Measure
       VI.SetInvalidMeasureValue
       VI.GetInvalidMeasureValue
       VI.SetMeasureVRange
       VI.GetMeasureVRange
       VI.SetMeasureIRange
       VI.GetMeasureIRange
       VI.SetMeasureSamples - not tested
       VI.GetMeasureSamples
       VI.SetMeasureDelay - not tested
       VI.GetMeasureDelay
       VI.SetMeasureFilter
       VI.GetMeasureFilterType
       VI.GetMeasureFilterFrequency ?? Not in API
       VI.SetMeasureMethod
       VI.GetMeasureMethod
       VI.InitializeMeasure
       VI.MeasureVAverage
       VI.MeasureVSamples
       VI.MeasureIAverage - not tested
       VI.MeasureISamples - not tested
       VI.ClearMeasurements
       VI.StartMeasure ?? Not in API
       VI.GetMeasureType
       VI.GetMeasureMode
       VI.ReadMeasureAverage
       VI.ReadMeasureGanged - not tested
       VI.ReadMeasureCount

     Compensation
       VI.SetDefaultBandwidth
       VI.SetBandwidthV
       VI.GetCompensationVType
       VI.GetCompensationVCload
       
     Miscellaneous
       VI.SetTimeout
       VI.GetTimeout
       VI.Wait
       VI.WaitForCharge
       VI.ReadAlarms - not complete
       VI.ReadDutyCycleCredit
       VI.SetRailsV
       VI.GetRailVmax
       VI.GetRailVmin
       VI.SetAccuracy
       VI.GetAccuracy
       VI.Initialize
       VI.GetConstraints

Negative Tests (added by Jim Abbate)
       VI.ConnectMS
       VI.DisconnectMS
       VI.GetMSState
       VI.SetGateMode
       VI.SetGateTime
       VI.GetGateTime
       VI.ConnectMeasureTrigger
       VI.GetMeasureTriggerConnectState
       VI.GetMeasureTriggerSyncRef
       VI.ConnectSourceTrigger
       VI.GetSourceTriggerConnectState
       VI.GetSourceTriggerSyncRef
       VI.GetGateMode
       VI.GetForceIRange
       VI.MeasureVdiffAverage
       VI.MeasureVdiffSamples
       VI.GetMeasureRefPins();
       VI.ConnectRipple
       VI.DisconnectRipple
       VI.GetRippleConnectPath
       VI.GetRippleMode
       VI.GetRippleGain
       VI.SetRippleGain
       VI.SetAmmeterCompensation
       VI.GetAmmeterCompensationState
       VI.SetBandwidth
       VI.GetBandwidth
       VI.SetBandwidthFactors
       VI.GetBandwidthFactors
       VI.DefineWaveform ?? not in API
       VI.DefineSineWaveform ?? not in API
       VI.DefineRampWaveform ?? not in API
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
	
HW/SW Tests (added by Jim Abbate)
       VI.SetSwitchMode

   Limitations: None 

   Instructions: run viDps16HUT.ut, viDps16GangBy2HUT.ut, viDps16GangBy4HUT.ut,
     and viDps16GangBy8HUT.ut, and viDps16GangBy2MeasHUT.ut on tester.
     There should be no error messages. All tests must pass.

AUT's
-----
None

