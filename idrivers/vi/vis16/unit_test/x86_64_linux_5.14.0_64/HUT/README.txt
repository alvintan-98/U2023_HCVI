List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. viVis16HUT.ut

   Purpose: Test all VI APIs on Diamond VIS16, including defaults
   Owner:   Tom Lamson
   Created: 11/11/2009

   History:
   Date:    Name     Description of change
   ================================================
   11/11/09 cko      Created
   02/22/10 smardiya Modified according to SQA requirements
   05/10/10 pkoike   Noted items not found in viVis16LIB.cpp
   06/01/10 smardiya Added HUT's for sync trigger tests on both single site
                     multiple sites.
   09/24/10 smardiya Added 60V voltage range testing. 
   11/20/10 smardiya SPR131921 updated HUT to support the samples average count
   11/26/10 athongkh SPR130822 updated viVis16LIB.cpp to add VI.SelectWaveform
                               and VI.PrepareWaveform calls before VI.StartWaveform.
   12/14/10 athongkh SPR132829 updated viVis16LIB.cpp not to check for
                               parallel measure method after calling MeasureInitialize.
   01/13/11 smardiya SPR131921 updated viVis16SyncMSiteLIB.cpp and viVis16SyncMSiteLIB.cpp
                               because behaviour of APIs VI.ReadMeasureSamples and 
                               VI.ReadMeasureCount was changed.
   02/2/11  athongkh SPR132799 updated EUT to test the filter for NullPin pintype.
   02/10/11 smardiya SPR132863 updated viVis16SyncMSiteHUT to test the new behaviour of 
                               measure triggers implemented in VIS16 driver to support the measure 
                               models appropriately.
   03/08/11 smardiya SPR132899 updated viVis16HUT to test the new possibility to set measure 
                               samples values bigger than 4096 due to implemented VIS16 dynamic memory rellocation.
   03/15/11 smardiya SPR132899 updated viVis16HUT to test waveforms size up to 6K.
   10/11/11 dbaghdas SPR137332: corrected usage of SyncTables and Patterns in the *LIB.cpp file
   10/18/11 chengwle SPR138179: Updated to support test on Phoenix system with D2B adaptor.
   12/27/11 vsaghate SPR139886: Updated according to changes in VI.SetBandwidthV (SPR134705).
   01/17/12 vsaghate SPR134705: Updated to test VI.SetBandwidth and VI.GetBandwidth.
   01/31/12 vsaghate SPR140599: Updated to fix failures on 3.6GHz CPUs. 
   05/11/12 smardiya SPR142170: The test viVis16SyncMSiteHUT is modified in order to 
                                become less sensitive to the tester.
   05/15/12 smardiya SPR142428: Updated viVis16Hut and viVis16SyncSSiteHUT for testing modified behaviour of 
                                APIs ConnectRipple and StartWaveform.
   06/21/12 smardiya SPR142989: Fixed bug in VI.PrepareWaveform and VI.StartWaveform. Updated viVis16SyncSSiteHUT.
   11/12/13 dbaghdas SPR150540: Added coverage for the VI.MeasureISamples API in the gang mode ( TEST(MeasureGangedFVMI) ).
   11/02/14 smardiya SPR151559: Added test case for the VIS16 Samples Memory relocation testing in APIs VI.Measure*Samples. 
   08/01/13 hhovakim SPR140339: Updated viVis16HUT to test the equality farce and measure ranges for voltage and current
                                (added test Force_Measure_Ranges).
   08/27/13 hhovakim SPR149608: Updated viVis16HUT to test VI.Gate function posts settling delay.                                
   09/15/13 hhovakim SPR145651: Updated viVis16HUT due to a change default value of "Invalid measure value" to UTL_FAIL_VALUE                                
   03/03/15 vkurkchi            Replace SetupEntryObject with UnitTestSetupObjects
   04/14/15 KG                  Updated .una file to use Standard cal
   04/30/15 smardiya SPR157985: Updated viVis16SyncMSiteHUT and viVis16SyncSSiteHUT to make HUTs passing when any of the DPIN96 fingerboards
                                is installed         
   03/07/16 lbabayan SPR160799: Added two test case for CalBus connection testing using SYS.Connect() API. 
                                The test cases are TEST(SYSConnectVIS16toDVM) and TEST(CALBUSConnection).
                                They runs only on DMDx testers, because SYS.Connect() API for Diamond testers currently support only Dpin96.
   08/15/16 tlamson  SPR163178: Changed DMDx loadboard from "JIG load board" to "CCTEST SQA loadboard"
   08/17/16 tlamson  SPR157225  Updated .una file to use Standard cal
   11/10/17 hsun     SPR168601  Added mixed gang and individual pin group tests.
   01/25/18 gschuman SPR169364  Add TEST(Initialize) to cover VI.Initialize() testing
   04/04/18 aday     SPR171233  Extend test coverage for VIS16 operations w.r.t. SEQ recordings
   04/21/18 tlamson  SPR166403  Added checks for VI.Wait() == false to verify new firmware and driver changes.
                                This requires new firmware vis16_ic_4_1_11.svf (DMDx) or vis16_ls_4_1_4_ic_4_1_11.mcs (D10)
   05/24/18 ayurtsev SPR171879  TEST(FVMVAverageTriggerStep) new test
   06/02/18 tlamson  SPR170860  Fix waveform tests
   06/10/18 gschuman SPR172143  Fix various problems found during review of HUT as a result of rebase induced problems
   06/14/18 dlam     SPR172070  TEST(TestSPR172261) new test for bad first captured sample
   06/21/18 tlamson  SPR171061  Fix some incorrect waveform parameters
   06/30/18 dlam     SPR172550  Remove checks for unsupported Gate Time and Gate Mode
   07/12/18 gschuman SPR169364  TEST(Triggers) new test
   08/21/18 tlamson  SPR172889  TEST(NegativeTests) Add negative test for "bad_instruments_lb" which has an unsupported mix of VIS16 and VI1x instruments across sites.
   08/24/18 lli      SPR173280  TEST(NegativeTests) Remove VI.SetMeasureMethod as an illegal call within a data sequence recording
   09/08/18 gschuman SPR173327  TEST(Initialize) Revise expected values for VI.ReadAlarms
   09/14/18 tlamson  SPR173453  TEST(MeasureInit) Revise VI.GetMeasureIRange to return 300E-3 instead of 300E-6
   03/07/19 dnguyen  SPR175421  Add TEST(FVMI_SPR175421) and TEST(FVMI_LevelObject_SPR175421)
   04/01/19 gtellgre SPR175421  Update to add DC_TEST.Measue API for VIOPT
   12/03/20 vtien    SPR181173  TEST(NegativeTests) Add negative test for displaying the error messages from API StartMeasure and StartMeasureDiff.
   12/15/20 vtien    SPR181173  TEST(NegativeTests) Add negative test to test the validation of waveform force type for sine waveform. Also add test for the validation of sample memory.
                                
   Supported Tester: Diamond, Phoenix
   Required HW: DIBU board on slot 10, VIS16 on any other slot (D10)
                SDU in slot 0, VIS16 in any supported slot (DiamondX, DxV)

   SQA Supported Tester Models: D10
   Required Load Board: VIS16/DPS16 Measure I,V,R Load Board
   Associated Adapter Board(s): using "my_bd"

   SQA Supported Tester Model: DMDx
   Required Load Board: CCTEST SQA loadboard

   Additional Supported Tester Model: DxV (for engineering, non SQA configs)
   Required Load Board: 974-1648 "VIS16/DPS16 MEASURE JIG L" in correct location

   Channels, pins, pin groups, and resistor values

     Diamond     Unison       Resistor
     Channels    Channels     Values
     ----------------------------------
     0, 1           1, 2        50  Ohms (2 channels are tied together for ganged by 2)
     2              3          3.9M Ohms
     3              4
     4              5           22M Ohms
     5              6
     6              7
     7              8             2 Ohms
     8              9           499 Ohms
     9             10
     10            11          5.1K Ohms
     11            12
     12            13          510K Ohms
     13            14
     14            15
     15            16            10 Ohms
     
     Pins        Unison Channels
     -------------------------------
     pin1         3,  5
     pin2        12, 14
     pin3        11, 13
     pin4         4,  6
     pin5         1,  9
     pin6a       16, 16
     
     PinGroups   Pins
     -------------------------------
     pinGroup1        pin1, pin2, pin3, pin4
     pinGroupOdd1     pin1, pin3
     pinGroupEven1    pin2, pin4
     pinGroupGangBy2  pin5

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
       VI.ConnectMeasureTrigger          (tested in viVis16SyncSSiteHUT.ut and viVis16SyncMSiteHUT.ut)
       VI.DisconnectMeasureTrigger       (tested in viVis16SyncSSiteHUT.ut and viVis16SyncMSiteHUT.ut)
       VI.GetMeasureTriggerConnectState  (tested in viVis16SyncSSiteHUT.ut)
       VI.GetMeasureTriggerSyncRef       (tested in viVis16SyncSSiteHUT.ut)
       VI.ConnectSourceTrigger           (tested in viVis16SyncSSiteHUT.ut)
       VI.DisconnectSourceTrigger        (tested in viVis16SyncSSiteHUT.ut)
       VI.GetSourceTriggerConnectState   (tested in viVis16SyncSSiteHUT.ut)
       VI.GetSourceTriggerSyncRef        (tested in viVis16SyncSSiteHUT.ut)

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

   Instructions: run viVis16HUT.ut on tester
     There should be no error messages. All tests must pass.

2. viVis16SyncSSiteHUT.ut

   Purpose: Test all VI APIs on Diamond and Diamondx VIS16 for sync trigger on single site
   Owner:   Tom Lamson
   Created: 05/19/2010

   History:
   Date:    Name     Description of change
   ================================================
   08/09/10 smardiya Updated to test sync triggers generated by 
                     DIGITAL.ConnectSyncRefTrigger with EDGE_FALLING edge type
   09/09/10 FDN      Added digital pin connection before PatternBurst.
   11/26/10 athongkh SPR130822 updated viVis16SyncSSiteLIB.cpp to add 
                     VI.SelectWaveform and VI.PrepareWaveform calls before 
                     VI.StartWaveform.
   02/21/13 smardiya Added README note to require 2 DPIN96s
   06/21/13 tlamson  Translated to UDIG
   08/15/16 tlamson  SPR163178: Changed DMDx loadboard from "JIG load board" to "CCTEST SQA loadboard"
   01/09/18 tlamson  Replaced DIGITAL triggers (DIGITAL.TestPattern()) with SYSTRIG (SYS.GenerateTrigger())
                     Removed DPIN96 from required HW
   04/21/18 tlamson  SPR166403  Added checks for VI.Wait() == false to verify new firmware and driver changes.
                     This requires new firmware vis16_ic_4_1_11.svf (DMDx) or vis16_ls_4_1_4_ic_4_1_11.mcs (D10)
   08/22/18 tlamson  Disabled all tests for VI.ConnectSourceTrigger with VI_TRIGGER_STEP.
                     See SPR170870.
   08/23/18 tlamson  SPR172909 Fix TriggerGenerator() bug when using a data sequencer.
   09/26/18 tlamson  SPR173554 Fix TriggerGenerator() destructor when running on D10
   03/17/21 vtien    SPR179847 Added tests ForceVAfterWaveformStopped and ForceIAfterWaveformStopped for the fix
   03/08/22 kwu      SPR170870 Added test RampWaveform_170870 for ramp waveform using STEP trigger
   07/12/22 azunino  SPR187799 Updated so SYS.GenerateTrigger() is in context
                     of SYS.ConnectSyncRef() and SYS.DisconnectSyncRef()

   Supported Tester: Diamond, DiamondX
   Required HW: DIBU board on slot 10, VIS16 on any other slot (DMD)
                SDU in slot 0, VIS16 on any other slot (DiamondX, Dxv)

   SQA Supported Tester Models: D10
   Required Load Board: VIS16/DPS16 Measure I,V,R Load Board

   SQA Supported Tester Model: DMDx
   Required Load Board: CCTEST SQA loadboard

   Additional Supported Tester Model: DxV (for engineering, non SQA configs)
   Required Load Board: 974-1648 "VIS16/DPS16 MEASURE JIG L" in correct location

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
       None (tested in viVis16HUT.ut)
 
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
       None (tested in viVis16HUT.ut)
 
     Miscellaneous
       VI.SetTimeout
       VI.Wait
       
   Instructions:  run viVis16SyncSSiteHUT.ut on tester.
     There should be no error messages. All tests must pass.

3. viVis16SyncMSiteHUT.ut

   Purpose: Test all VI APIs on Diamond VIS16 for sync trigger on multiple sites
   Owner:   Tom Lamson
   Created: 05/18/2010

   History:
   Date:    Name     Description of change
   ================================================
   08/09/10 smardiya Updated to test sync triggers generated by 
                     DIGITAL.ConnectSyncRefTrigger with EDGE_FALLING edge type
   09/09/10 FDN      Added digital pin connection before PatternBurst.
   11/20/10 smardiya SPR131921 updated HUT to support the samples average count
   10/18/11 chengwle SPR138179: Updated to support test on Phoenix system with D2B adaptor.
   12/27/11 vsaghate SPR139886: Updated according to changes in VI.SetBandwidthV (SPR134705).
   02/21/13 smardiya Added README note to require 2 DPIN96s
   06/21/13 tlamson  Translated to UDIG
   08/15/16 tlamson  Changed DMDx loadboard from "JIG load board" to "CCTEST SQA loadboard"
                     Updates to make test reliable with odd-even fingercard.
                     Add datalog, breakpoints, and debug for triggers.
   01/09/18 tlamson  Replaced DIGITAL triggers (DIGITAL.TestPattern()) with SYSTRIG (SYS.GenerateTrigger())
                     Removed DPIN96 from required HW
   04/21/18 tlamson  SPR166403  Added checks for VI.Wait() == false to verify new firmware and driver changes.
                     This requires new firmware vis16_ic_4_1_11.svf (DMDx) or vis16_ls_4_1_4_ic_4_1_11.mcs (D10)
   08/23/18 tlamson  SPR172909 Fix TriggerGenerator() bug when using a data sequencer.
   09/26/18 tlamson  SPR173554 Fix TriggerGenerator() destructor when running on D10
   06/15/22 azunino  SPR186879 Updated so SYS.GenerateTrigger() is in context
                     of SYS.ConnectSyncRef() and SYS.DisconnectSyncRef()
   01/19/23 azunino  SPR188966 Added new SyncTable for test SPR171041 so it creates a new EventFolder that doesn't
                     conflict with the EventFolder created with the TriggerGenerator class using sequencer.

   Supported Tester: Diamond, DiamondX
   Required HW: DIBU board on slot 10, VIS16 on any other slot (DMD)
                SDU in slot 0, VIS16 on any other slot (DiamondX)

   SQA Supported Tester Models: D10
   Required Load Board: VIS16/DPS16 Measure I,V,R Load Board

   SQA Supported Tester Model: DMDx
   Required Load Board: CCTEST SQA loadboard

   Additional Supported Tester Model: DxV (for engineering, non SQA configs)
   Required Load Board: 974-1648 "VIS16/DPS16 MEASURE JIG L" in correct location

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

     PinGroups   Pins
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
       None (tested in viVis16HUT.ut)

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
       None (tested in viVis16HUT.ut and viVis16SyncSSiteHUT.ut)   

     Waveform
       None (tested in viVis16HUT.ut and viVis16SyncSSiteHUT.ut)

     Compensation
       None (tested in viVis16HUT.ut)    

     Miscellaneous
       VI.SetTimeout
       VI.GetTimeout
       VI.Wait
       VI.Initialize

   Instructions: run viVis16SyncMSiteHUT.ut on tester.
     There should be no error messages. All tests must pass.

AUT's
-----
None

