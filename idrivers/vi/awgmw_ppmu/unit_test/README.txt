
List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. viAwgmwPpmuHUT.ut

   Purpose: Test all VI APIs on Diamond AWG Multiwave PPMU, including defaults
   Owner:   Anthony Thongkham
   Created: 11/05/2009

   History:
   Date:    Name     Description of change
   ================================================
   11/05/09 athongkh Created
   01/23/10 kgraham  Modified read statements to return value as parameter.
   03/17/10 jpridham entered for athongkh: added coverage for vi.wait, and 
                     vi.SetTimeout in refernece to SPR 127702 
   05/13/10 athongkh Updated to remove the tests on ConnectMeasureTrigger and 
                     DisconnectMeasureTrigger since Diamond legacy never
                     support this functionality.
   10/05/10 athongkh Updated to AWG_PPMU HUT to use the correct maximum and 
                     minimum voltage clamps.
   11/26/10 athongkh SPR130822 updated HUT to add VI.SelectWaveform
                     and VI.PrepareWaveform calls before VI.StartWaveform.
   12/01/10 athongkh SPR132504 updated HUT to use the bigger voltage limits.
   10/07/11 stang    Added support for Phoenix tester
   09/18/13 hhovakim SPR145651: Updated due to a change default value of 
                     "Invalid measure value" to UTL_FAIL_VALUE.                                
   03/03/15 vkurkchi Replace SetupEntryObject with UnitTestSetupObjects
   08/17/16 tlamson  Updated .una file to use Standard cal

   Supported Tester: Diamond and Phoenix
   Required HW: DIBU board on slot 10, MULTIWAVE on any other slot

   Supported Tester Models: D10
   Required Load Board: None
     Associated Adapter Board(s): using "my_lb"

   Channels, pins, pin groups, and resistor values

     Pins              Unison Channels
     ------------------------------------------------
     pin1P             1P, 3P
     pin2P             2P, 4P
     pin1N             1N, 3N
     pin2N             2N, 4N
     digPin1P          1P, 3P
     digPin2P          2P, 4P
     digPin1N          1N, 3N
     digPin2N          2N, 4N

     PinGroups         Pins
     ------------------------------------------------
     pinGroupOddP      pin1P
     pinGroupEvenP     pin2P
     pinGroupOddN      pin1N
     pinGroupEvenN     pin2N
     pinGroupP         pin1P, pin2P
     pinGroupN         pin1N, pin2N
     pinGroupPN        pin1P, pin1N, pin2P, pin2N
     digPinGroupOddP   digPin1P
     digPinGroupEvenP  digPin2P
     digPinGroupOddN   digPin1N
     digPinGroupEvenN  digPin2N
     digPinGroupP      digPin1P, digPin2P
     digPinGroupN      digPin1N, digPin2N
     digPinGroupPN     digPin1P, digPin1N, digPin2P, digPin2N

     Note: An internal 50 Ohm resistor in the DIG is used in testing
     measure current. A loopback path is needed to connect to this 
     resistor.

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
       VI.ConnectMeasureTrigger - not complete
       VI.ConnectSourceTrigger  - not complete
       VI.DisconnectMeasureTrigger - not complete
       VI.DisconnectSourceTrigger  - not complete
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
       VI.ReadMeasureGanged
       VI.ReadMeasureCount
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

   Limitations:

     Since an internal 50 Ohm resistor is used for testing measure current,
     forcing a small voltage in order to measure a small current is not 
     accurate. So the small measure ranges (2 uA, 20 uA, and 200 uA) cannot
     be tested with the VFIM.

   Instructions: run viAwgmwPpmuHUT.ut on tester
     There should be no error messages. All tests must pass.

AUT's
-----
None
