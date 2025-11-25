List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. viVi1HUT.ut

   Purpose: Test all VI APIs on Diamondx VI1, including defaults
   Owner:   Tom Lamson
   Created: 09/21/2017

   History:
   Date:    Name     Description of change
   ================================================
   09/21/17 aday     SPR167547  Created from VIS16.
   01/25/18 gschuman SPR169364  Add TEST(Initialize) to cover VI.Initialize() testing
   04/04/18 aday     SPR171233  Extend test coverage for VI1x operations w.r.t. SEQ recordings
   05/15/18 aday     SPR171954  Updated for VI1x matrix checks
   05/24/18 ayurtsev SPR171879  TEST(FVMVAverageTriggerStep) new test
   06/02/18 tlamson  SPR170860  Fix waveform tests
   06/06/18 gschuman SPR169364  Updated loadboard info See SPR172834
   06/21/18 tlamson  SPR171061  Fix some incorrect waveform parameters
   06/30/18 dlam     SPR172550  Remove checks for unsupported Gate Time and Gate Mode.
                                TEST(Triggers) new test
   08/21/18 tlamson  SPR172889  TEST(NegativeTests) Add negative test for "bad_instruments_lb" which has an unsupported mix of VIS16 and VI1x instruments across sites.
   08/24/18 lli      SPR173280  TEST(NegativeTests) Remove VI.SetMeasureMethod as an illegal call within a data sequence recording
   09/08/18 gschuman SPR173327  TEST(Initialize) Revise expected values for VI.ReadAlarms
   09/14/18 tlamson  SPR173453  TEST(MeasureInit) Revise VI.GetMeasureIRange to return 300E-3 instead of 300E-6
   03/07/19 dnguyen  SPR175421  Add TEST(FVMI_SPR175421) and TEST(FVMI_LevelObject_SPR175421)
   04/01/19 gtellgre SPR175421  Update to add DC_TEST.Measue API for VIOPT
   11/06/23 cnguyen  SPR191100  Update to add VmMode unit test for UTL_VI_SURETEST_CHANGE_DISCONNECTED_STATE_TO_VOLTMETER_MODE_TASK and UTL_VI_SURETEST_RESTORE_DISCONNECTED_STATE_TASK

   Supported Tester: Phoenix
   SQA Supported Tester Models: DxV
   Required HW: VI1x in Slot 2
   Required Load Board: SQA DxV Fixture; Part Number 979-1706 
                        (containing 974-1717 Shark Fin VI1x SQA Jig)
   Associated Adapter Board(s): using "my_bd"

   Additional Supported Tester Models: DMDx (for engineering, non-SQA configs)
   Required HW: VI1x in any supported slot
   Required Load Board: 974-1717 Shark Fin VI1x SQA Jig in correct location

   Channels, pins, pin groups, and resistor values

     Diamond     Unison       Resistor
     Channels    Channels     Values(A ports)
     ----------------------------------
     0, 1           1, 2        50  Ohms (2 channels are tied together for ganged by 2)
     2              3         3.92M Ohms
     3              4
     4              5           22M Ohms
     5              6
     6              7
     7              8             2 Ohms
     8              9           500 Ohms
     9             10
     10            11            5K Ohms
     11            12
     12            13          511K Ohms
     13            14
     14            15            1M Ohms
     15            16           10  Ohms

     Pins        Unison Channels
     -------------------------------
     pin1         3,  5
     pin2        12, 14
     pin3        11, 13
     pin4         4,  6
     pin5         1,  9
     pin6a        7, 16

     PinGroups        Pins
     -------------------------------
     pinGroup1        pin1, pin2, pin3, pin4
     pinGroupOdd1     pin1, pin3
     pinGroupEven1    pin2, pin4
     pinGroupGangBy2  pin5

     PinGroups for Matrix Testing
     ----------------------------
     pinGroup10      10 Ohm loads
     pinGroup1M      1M Ohm loads
     pin510b         510 Ohm loads
     gangPin1       100 Ohm gang loads
     gangPin2        50 Ohm gang loads
     gangPin3        50 Ohm gang loads
     -------------------------------------
    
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
       VI.Disconnect
       VI.GetConnectPath
       VI.GetConnectMode
       VI.GetConnectDZMode
       VI.SetSwitchMode
       VI.GetSwitchMode
       VI.Gate
       VI.GetGateState
       VI.GetGateMode
       VI.SetGateTime
       VI.GetGateTime
       VI.ConnectMeasureTrigger          (tested in viVi1SyncSSiteHUT.ut and viVi1SyncMSiteHUT.ut)
       VI.DisconnectMeasureTrigger       (tested in viVi1SyncSSiteHUT.ut and viVi1SyncMSiteHUT.ut)
       VI.GetMeasureTriggerConnectState  (tested in viVi1SyncSSiteHUT.ut)
       VI.GetMeasureTriggerSyncRef       (tested in viVi1SyncSSiteHUT.ut)
       VI.ConnectSourceTrigger           (tested in viVi1SyncSSiteHUT.ut)
       VI.DisconnectSourceTrigger        (tested in viVi1SyncSSiteHUT.ut)
       VI.GetSourceTriggerConnectState   (tested in viVi1SyncSSiteHUT.ut)
       VI.GetSourceTriggerSyncRef        (tested in viVi1SyncSSiteHUT.ut)

     Clamp
       VI.SetClampsI
       VI.GetClampImax
       VI.GetClampImin
       VI.SetClampsV
       VI.GetClampVmax
       VI.GetClampVmin

     Force
       VI.ForceV
       VI.GetForceV
       VI.GetForceVRange
       VI.ForceI
       VI.GetForceI
       VI.GetForceIRange
       VI.Force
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
       VI.ReadMeasureGanged
       VI.ReadMeasureCount
       VI.SetSamplesAverageCount
       VI.GetSamplesAverageCount
       DC_TEST.Measure

     Ripple
       VI.ConnectRipple
       VI.DisconnectRipple
       VI.GetRippleConnectPath
       VI.GetRippleMode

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

     Compensation
       VI.SetDefaultBandwidth
       VI.SetBandwidthV
       VI.GetCompensationVType
       VI.GetCompensationVCload
       VI.SetBandwidth
       VI.GetBandwidth

     Miscellaneous
       VI.SetTimeout
       VI.GetTimeout
       VI.Wait
       VI.WaitForCharge
       VI.ReadAlarms
       VI.ReadDutyCycleCredit
       VI.SetRailsV
       VI.GetRailVmax
       VI.GetRailVmin
       VI.SetAccuracy
       VI.GetAccuracy
       VI.Initialize
       VI.GetConstraints

     Negative Tests
       VI.Connect
       VI.ConnectMS
       VI.DisconnectMS
       VI.GetMSState
       VI.Gate
       VI.SetGateMode
       VI.StartMeasure
       VI.ConnectRipple
       VI.GetRippleGain
       VI.SetRippleGain
       VI.SetAmmeterCompensation
       VI.GetAmmeterCompensationState
       VI.SetBandwidthFactors
       VI.GetBandwidthFactors
       VI.EnableAutomaticRails
       VI.SetSource
  
   Limitations: None

   Instructions: run viVi1HUT.ut on tester
     There should be no error messages. All tests must pass.

2. viVi1SyncSSiteHUT.ut

   Purpose: Test all VI APIs on Diamondx VI1 for sync trigger on single site
   Owner:   Tom Lamson
   Created: 09/21/2017

   History:
   Date:    Name     Description of change
   ================================================
   09/21/17 aday     Created from VIS16.
   01/09/18 tlamson  Replaced DIGITAL triggers (DIGITAL.TestPattern()) with SYSTRIG (SYS.GenerateTrigger())
                      Removed DPIN96 from required HW
   10/01/18 tlamson  This HUT is a symbolic link to viVis16SyncSSiteHUT.ut
                     See /vobs/idrivers/vi/vis16/unit_test/README.txt for history
   03/17/31 vtien    SPR179847 Added tests ForceVAfterWaveformStopped and ForceIAfterWaveformStopped for the fix
   03/08/22 kwu      SPR170870 Added test RampWaveform_170870 for ramp waveform using STEP trigger

   Supported Tester: Phoenix
   Supported Tester Models: DxV(SQA config), DMDx
   Required HW: SDU in slot 0, VI1x (DxV Slot 2; on any other slot for simulation or Eng)
   Required Load Board: 979-1706 SQA DxV loadboard with
                        974-1717 Shark Fin VI1x SQA Jig in appropriate location

   Channels, pins, pin groups, and resistor values

     Diamond     Unison       Resistor
     Channels    Channels     Values
     ----------------------------------
     2              3          3.9M Ohms
     3              4
     4              5           22M Ohms
     5              6
     10            11            5K Ohms
     11            12
     12            13          510K Ohms
     13            14

     Pins        Unison Channels
     -------------------------------
     PwrPin1        4
     PwrPin2        3
     PwrPin3        6
     PwrPin4        5
     PwrPin5        12
     PwrPin6        14
     PwrPin7        13
     PwrPin8        11

     PinGroups   Pins
     -------------------------------
     OddPwrPins  PwrPin1, PwrPin3
     EvenPwrPins PwrPin2, PwrPin4
     AllPwrPins  PwrPin1, PwrPin2, PwrPin3, PwrPin4
     OddPwrPins2 PwrPin5, PwrPin7
     EvenPwrPins2PwrPin6, PwrPin8
     AllPwrPins2 PwrPin5, PwrPin6, PwrPin7, PwrPin8
    

   API's Tested:
     Config
       None (tested in viVi1HUT.ut)
     Connect
       VI.Connect
       VI.Gate
       VI.Disconnect
       VI.ConnectMeasureTrigger
       VI.ConnectSourceTrigger
       VI.DisconnectMeasureTrigger
       VI.DisconnectSourceTrigger
     Clamp
       VI.SetClampsI
       VI.SetClampsV
     Force
       VI.Force
     Measure
       VI.SetInvalidMeasureValue
       VI.SetMeasureMethod
       VI.InitializeMeasure
       VI.ClearMeasurements
       VI.StartMeasure
       VI.ReadMeasureAverage
       VI.ReadMeasureSamples
       VI.ReadMeasureCount
     Ripple
       VI.ConnectRipple
       VI.DisconnectRipple
     Waveform
       VI.DefineWaveform
       VI.DefineSineWaveform
       VI.DefineRampWaveform
       VI.DefineTriangleWaveform
       VI.SetWaveformSampleRate
       VI.SetWaveformRange
       VI.SetWaveformLoopCount
       VI.LoadWaveform
       VI.SelectWaveform
       VI.PrepareWaveform
       VI.StartWaveform
       VI.StopWaveform
       VI.DeleteWaveform
     Compensation
       None (tested in viVi1HUT.ut)
     Miscellaneous
       VI.SetTimeout
       VI.Wait

   Instructions:  run viVi1SyncSSiteHUT.ut on tester.
     There should be no error messages. All tests must pass.

3. viVi1SyncMSiteHUT.ut

   Purpose: Test all VI APIs on Diamondx VI1 for sync trigger on multiple sites
   Owner:   Tom Lamson
   Created: 09/21/2017

   History:
   Date:    Name     Description of change
   ================================================
   09/21/17 aday     Created from VIS16.
   01/09/18 tlamson  Replaced DIGITAL triggers (DIGITAL.TestPattern()) with SYSTRIG (SYS.GenerateTrigger())
                      Removed DPIN96 from required HW
   10/01/18 tlamson  This HUT is a symbolic link to viVis16SyncMSiteHUT.ut
                     See /vobs/idrivers/vi/vis16/unit_test/README.txt for history
   03/07/23 azunino  SPR189602 ammending VI1x .una to match the change made in VIS16 from SPR188966: 
                     Added new SyncTable for test SPR171041 so it creates a new EventFolder that doesn't
                     conflict with the EventFolder created with the TriggerGenerator class using sequencer.

   Supported Tester: Phoenix
   Supported Tester Models: DxV(SQA config), DMDx
   Required HW: SDU in slot 0, VI1x (DxV Slot 2; on any other slot for simulation or Eng)
   Required Load Board: 979-1706 SQA DxV loadboard with
                        974-1717 Shark Fin VI1x SQA Jig in appropriate location

   Channels, pins, pin groups, and resistor values

     Diamond     Unison       Resistor
     Channels    Channels     Values
     ----------------------------------
     0, 1           1, 2         50 Ohms (2 channels are tied together for ganged by 2)
     2              3          3.9M Ohms
     3              4
     4              5           22M Ohms
     5              6
     8              9           499 Ohms
     10            11            5K Ohms
     11            12
     12            13          510K Ohms
     13            14

     Pins        Unison Channels
     -------------------------------
     pin1         3,  5
     pin2        12, 14
     pin3        11, 13
     pin4         4,  6
     pin5         1,  9

     PinGroups           Pins
     -------------------------------
     pinGroupOdd1        Pin1, Pin3
     pinGroupEven1       Pin2, Pin4
     pinGroupAll1        Pin1, Pin2, Pin3, Pin4
     pinGroupOdd4        Pin1
     pinGroupEven4       Pin2
     pinGroupAll4        Pin1, Pin2
     pinGroupOdd5        Pin3
     pinGroupEven5       Pin4
     pinGroupAll5        Pin3, Pin4
     pinGroupGangBy2     pin5

   API's Tested:
     Config
       None (tested in viVi1HUT.ut)
     Connect
       VI.Connect
       VI.Disconnect
       VI.Gate
       VI.ConnectMeasureTrigger
       VI.DisconnectMeasureTrigger
     Clamp
       VI.SetClampsI
       VI.SetClampsV
     Force
       VI.Force
       VI.ForceV
       VI.ForceI
     Measure
       VI.SetInvalidMeasureValue
       VI.InitializeMeasure
       VI.ClearMeasurements
       VI.SetMeasureMethod
       VI.GetMeasureMethod
       VI.StartMeasure
       VI.StartMeasureDiff
       VI.ReadMeasureAverage
       VI.ReadMeasureSamples
       VI.ReadMeasureCount
       VI.SetSamplesAverageCount
       VI.GetSamplesAverageCount
     Ripple
       None (tested in viVi1HUT.ut and viVi1SyncSSiteHUT.ut)
     Waveform
       None (tested in viVi1HUT.ut and viVi1SyncSSiteHUT.ut)
     Compensation
       None (tested in viVi1HUT.ut)
     Miscellaneous
       VI.SetTimeout
       VI.GetTimeout
       VI.Wait
       VI.Initialize

   Instructions: run viVi1SyncMSiteHUT.ut on tester.
     There should be no error messages. All tests must pass.

AUT's
-----
None

