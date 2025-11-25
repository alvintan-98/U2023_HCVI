
List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. viMp1PpmuHUT.ut

   Purpose: Test all VI APIs on Diamondx MP1 PPMU, including defaults
   Owner:   Anthony Thongkham
   Created: 03/06/2014

   History:
   Date:    Name     Description of change
   ================================================
   03/06/14 athongkh Created
   03/03/15 vkurkchi Replace SetupEntryObject with UnitTestSetupObjects
   08/17/16 tlamson  Updated .una file to use Standard cal

   Supported Tester: Phoenix
   Required HW: MP1 on any slot but the una must be updated accordingly

   Supported Tester Models: DMDx
   Required Load Board: MPT xUT Jig
			974-1544-00-AC PCB
			And resistor loads on all channels. 
     Associated Adapter Board(s): using "my_lb"

   Notes: To optimize the SQA HUT testing time, some API's that are not
     required to test on hardware are tested in EUT (viMp1PpmuHUTLIB.cpp)
     in the following tests:
     - Defaults
     - NoOp
     - Constraints
     - NegativeTests

   Channels, pins, pin groups, and resistor values

     Pins                                 Unison Channels          Resistors
     --------------------------------------------------------------------------------
     pin1-2,pin7-8,pin31-32               0-3,12-15,60-63          50 Ohm to 0V
     pin3,pin9,pin33                      4-5,16-17,64-65          500 Ohm to 0V
     pin4,pin10,pin34                     6-7,18-19,66-67          5 KOhm to 0V
     pin5,pin11,pin35                     8-9,20-21,68-69          50 KOhm to 0V
     pin6,pin12,pin36                     10-11,22-23,70-71        500 KOhm to 0V
     pin13-14,pin19-20,pin25-26,pin37-38  24-27,36-39,48-51,72-75  50 Ohm to 3.3V
     pin15,pin21,pin27,pin39              28-29,40-41,52-53,76-77  500 Ohm to 3.3V
     pin16,pin22,pin28,pin40              30-31,42-43,54-55,78-79  5 KOhm to 3.3V
     pin17,pin23,pin29,pin41              32-33,44-45,56-57,80-81  50 KOhm to 3.3V
     pin18,pin24,pin30,pin42              34-35,46-47,58-59,82-83  500 KOhm to 3.3V

     PinGroups         Pins
     --------------------------------------------------------------------------------
     pgAll             "pin1+pin2+pin3+pin4+pin5+pin6+pin7+pin8+pin9+pin10+pin11+pin12+
                       pin13+pin14+pin15+pin16+pin17+pin18+pin19+pin20+pin21+pin22+pin23+pin24+
                       pin25+pin26+pin27+pin28+pin29+pin30+pin31+pin32+pin33+pin34+pin35+pin36+
                       pin37+pin38+pin39+pin40+pin41+pin42"
     pgAllPos          "pin1+pin2+pin3+pin4+pin5+pin6+pin7+pin8+pin9+pin10+pin11+pin12+
                       pin31+pin32+pin33+pin34+pin35+pin36"
     pgAllNeg          "pin13+pin14+pin15+pin16+pin17+pin18+pin19+pin20+pin21+pin22+pin23+pin24+
                       pin25+pin26+pin27+pin28+pin29+pin30+pin37+pin38+pin39+pin40+pin41+pin42"
     pgOdd             "pin1"
     pgEven            "pin2"
     pgRange40mA       "pin1+pin2+pin7+pin8+pin13+pin14+pin19+pin20+pin25+pin26+pin31+pin32+pin37+pin38"
     pgRange4mA        "pin3+pin9+pin15+pin21+pin27+pin33+pin39"
     pgRange400uA      "pin4+pin10+pin16+pin22+pin28+pin34+pin40"
     pgRange40uA       "pin5+pin11+pin17+pin23+pin29+pin35+pin41"
     pgRange4uA        "pin6+pin12+pin18+pin24+pin30+pin36+pin42"
     pgRange40mAPos    "pin1+pin2+pin7+pin8+pin31+pin32"
     pgRange40mANeg    "pin13+pin14+pin19+pin20+pin25+pin26+pin37+pin38"
     pgRange4mAPos     "pin3+pin9+pin33"
     pgRange4mANeg     "pin15+pin21+pin27+pin39"
     pgRange400uAPos   "pin4+pin10+pin34"
     pgRange400uANeg   "pin16+pin22+pin28+pin40"
     pgRange40uAPos    "pin5+pin11+pin35"
     pgRange40uANeg    "pin17+pin23+pin29+pin41"
     pgRange4uAPos     "pin6+pin12+pin36"
     pgRange4uANeg     "pin18+pin24+pin30+pin42"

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

1. viMp1MultiSitesHUT.ut

   Purpose: Test multiple site values for FVMV and FIMI.
   Owner:   Anthony Thongkham
   Created: 07/12/2016

   History:
   Date:    Name     Description of change
   ================================================
   07/12/16 athongkh Created

   Supported Tester: Phoenix
   Required HW: MP1 on first slot if tester has 1 MP1 stot; otherwise,
                first 2 MP1 slots.

   Supported Tester Models: DMDx
   Required Load Board: Tornado Loopback Adapter
     Associated Adapter Board(s): using "AdapterBoard_MP1"

   Channels, pins, and pin groups

     Pins                                 Unison Channels
     --------------------------------------------------------------------------------
     P0D0                                 DP_0_D0
     P0D1                                 DP_0_D1
     P0D2                                 DP_0_D2
     P0D3                                 DP_0_D3
     P0D4                                 DP_0_D4
     P0D5                                 DP_0_D5
     P0D6                                 DP_0_D6
     P0D7                                 DP_0_D7
     P0D8                                 DP_0_D8
     P0D9                                 DP_0_D9
     P0CP                                 DP_0_CP
     P0CN                                 DP_0_CN

     P1D0                                 DP_1_D0
     P1D1                                 DP_1_D1
     P1D2                                 DP_1_D2
     P1D3                                 DP_1_D3
     P1D4                                 DP_1_D4
     P1D5                                 DP_1_D5
     P1D6                                 DP_1_D6
     P1D7                                 DP_1_D7
     P1D8                                 DP_1_D8
     P1D9                                 DP_1_D9
     P1CP                                 DP_1_CP
     P1CN                                 DP_1_CN

     P2D0                                 DP_2_D0
     P2D1                                 DP_2_D1
     P2D2                                 DP_2_D2
     P2D3                                 DP_2_D3
     P2D4                                 DP_2_D4
     P2D5                                 DP_2_D5
     P2D6                                 DP_2_D6
     P2D7                                 DP_2_D7
     P2D8                                 DP_2_D8
     P2D9                                 DP_2_D9
     P2CP                                 DP_2_CP
     P2CN                                 DP_2_CN

     P3D0                                 DP_3_D0
     P3D1                                 DP_3_D1
     P3D2                                 DP_3_D2
     P3D3                                 DP_3_D3
     P3D4                                 DP_3_D4
     P3D5                                 DP_3_D5
     P3D6                                 DP_3_D6
     P3D7                                 DP_3_D7
     P3D8                                 DP_3_D8
     P3D9                                 DP_3_D9
     P3CP                                 DP_3_CP
     P3CN                                 DP_3_CN

     PinGroups         Pins
     --------------------------------------------------------------------------------
     Port0_Data        "P0D0+P0D1+P0D2+P0D3+P0D4+P0D5+P0D6+P0D7+P0D8"
     Port1_Data        "P1D0+P1D1+P1D2+P1D3+P1D4+P1D5+P1D6+P1D7+P1D8"
     Port2_Data        "P3D0+P3D1+P3D2+P3D3+P3D4+P3D5+P3D6+P3D7+P3D8"
     Port3_Data        "P3D0+P3D1+P3D2+P3D3+P3D4+P3D5+P3D6+P3D7+P3D8"

   API's Tested:
     Connect/Disconnect: 
       VI.Connect()
       VI.Disconnect()
       VI.Gate()
     Force/Clamps:
       VI.SetClampsI()
       VI.SetClampsV()
       VI.ForceV()
       VI.ForceI()
     Measure:
       VI.InitializeMeasure()
       VI.SetMeasureSamples()
       VI.SetMeasureIRange()
       VI.SetMeasureVRange()
       VI.SetMeasureMethod()
       VI.MeasureVAverage()
       VI.MeasureIAverage()
       VI.StartMeasure()
       VI.ReadMeasureAverage()

   Limitations:

   Instructions: run viMp1PpmuHUT.ut and viMp1MultiSitesHUT.ut on tester
     There should be no error messages. All tests must pass.

AUT's
-----
None
