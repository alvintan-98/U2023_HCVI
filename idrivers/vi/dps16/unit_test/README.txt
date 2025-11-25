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
   10/11/11 dbaghdas SPR137332: corrected usage of SyncTables in the *LIB.cpp files
   10/05/12 dlam     SPR143637: share LIB.cpp, add debug, cleanup, 2 or 4 sites
   09/18/13 hhovakim SPR145651: Updated due to a change default value of 
                     "Invalid measure value" to UTL_FAIL_VALUE.                                
   03/03/15 vkurkchi Replace SetupEntryObject with UnitTestSetupObjects
   08/17/16 tlamson  Updated .una file to use Standard cal
   
   Supported Tester: D10, Diamondx
   Required HW: D10    : DIBU board on slot 10, one or two DPS16 on any other slot(s)
                Diamond: one or two DPS16 on any slot(s)

   Supported Tester Models: D10, Diamondx
   Required Load Board:
     viDps16HUT.ut - None
     viDps16GangBy2HUT.ut - None
     viDps16GangBy4HUT.ut - None
     viDps16GangBy8HUT.ut - None
     viDps16GangBy2MeasHUT.ut - D10(DMD): VIS16/DPS16 Measure I.V.R (Part # 671-9784-00)
                                DMDx    : VIS16/DPS16 MEASURE JIG L (Part # 974-1648-00)
   Associated Adapter Board(s): using "my_lb"

   Channels, pins, pin groups, and resistor values

     Diamond     Unison    Gang by     Resistor
     Channels    Channels  1 2 4 8     Values
     ------------------------------------------
     0           1         x x x x     None
     1           2         x           None
     2           3         x x         None
     3           4         x           None
     4           5           x x x     None
     6           7           x         None
     8           9         x x x x     None
     9           10        x           None
     10          11        x x x       None
     11          12        x           None
     12          13          x x x     None
     14          15          x         None
  
     0-1         1-2                   50 Ohms for current measurements in ganged by 2

     Pins        Unison    Gang by 1
                 Channels  (no gang)
     ------------------------------------------
     pin1        1, 9      x
     pin2        2, 10     x
     pin3        3, 11     x
     pin4        4, 12     x
  
     Pins        Unison    Gang by
                 Channels    2 4 8
     ------------------------------------------
     pin1        1, 9        x x x
     pin2        3, 11       x
     pin3        5, 13       x x
     pin4        7, 15       x
  
     PinGroups   Pins
     ------------------------------------------
     pinGroup1   pin1, pin2, pin3, pin4 (Gang by 1 = no gang)
     pinGroup1   pin1, pin2, pin3, pin4 (Gang by 2)
     pinGroup1   pin1, pin2             (Gang by 4)
     pinGroup1   pin1                   (Gang by 8)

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
     There should be no error messages (Advisories are ok). All tests must pass.

AUT's
-----
None

