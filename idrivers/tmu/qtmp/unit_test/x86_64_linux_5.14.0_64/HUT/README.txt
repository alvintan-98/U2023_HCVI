List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. tmuQtmpHUT.ut
   Purpose: Test TMU APIs
   Owner:   Artur Aslanyan
   Created: 04/14/2016

   Merged HUT for DMDx and Xseries testers.

   History DMDx:
   Date:    Name     Description of change
   ================================================
   04/08/2014 arhovsep Created by based on the X-Series test
   07/18/2014 lbabayan The HUT modified in accordance Osprey SA_SQA LoadBoard for DMDx tester
   02/04/2015 lbabayan The HUT modified in accordance with the observations SPR156737.


   Supported Tester Model: DMDx, Simulator
   Required HW: Digital pins [0..31]
                VI pins      [1..8]
                ATMPx pins   [1..4]
   Simulator Supported: YES
   Load Board Name: Osprey SA_SQA LoadBoard -979-1574-00
   Associated Adapter Board: my_lb_phx


   History Xseries:
   Date:    Name     Description of change
   ================================================
   12/21/2011 smardiya Created
   07/04/2012 dbaghdas Prepared for Final CleanUp
   03/13/2013 smardiya Changed initial (default) values for the range (SPR 147187)
   03/29/2013 smardiya Changed the order of API calls SetRange(), SetFilter() and Connect() (SPR 147487)
   06/20/2013 smardiya The HUT modified to support X-series SQA UT Loadboard (SPR 148221)
   09/02/2014 lbabayan Changes were made in the tests SetRiseTimeMeasureTest, SetFallTimeMeasureTest, SetDelayMeasureTest,
                       SetPulseWidthTimeMeasureTest_100V_BufferedPath and SetFrequencyMeasure_AllVariants.
                       Added additional delays, changed voltage rails, the path connections and boundaries of measurement VOH and VOL.(SPR 154149)
   09/18/2013 hhovakim Updated due to a change default value of "Invalid measure value" to UTL_FAIL_VALUE (SPR145651)
   03/03/2015 vkurkchi Replace SetupEntryObject with UnitTestSetupObjects
   10/13/2016 tmankuly Enlarged tolerance values for "SetDutyCycleMeasure_Mux" and "SetDigitizeMeasure_Mux" tests (SPR 164072)

   Supported Tester Model: LX/MX/EX
   Required HW: digital LX/MX/EX pins [0..31]
   Load Board Name: SQA_UT_Loadboard p/n 979-1555-00
   Associated Adapter Board: my_lb_xs

   Pins used in DMDx:

   Pins                Unison Channels
   -------------------------------------------
   P00     0
   P01     1
   P02     2
   P03     3
   P04     4
   P05     5
   P06     6
   P07     7
   P08     8
   P09     9
   P10    10
   P11    11
   tmuA12   QTMU1_D_A   QTMU2_D_A
   tmuB12   QTMU1_D_B   QTMU2_D_B
   tmuTrig12  QTMU1_A_TRIG  QTMU2_A_TRIG
   tmuA34   QTMU3_D_A   QTMU4_D_A
   tmuB34   QTMU3_D_B   QTMU4_D_B
   tmuTrig34  QTMU3_A_TRIG  QTMU4_A_TRIG
   hvviA12  VI_1_AltB_HF  VI_2_AltB_HF
   hvviB12  VI_5_AltB_HF  VI_6_AltB_HF
   hvviA34  VI_3_AltB_HF  VI_4_AltB_HF
   hvviB34  VI_7_AltB_HF  VI_8_AltB_HF
   trigpinA @SYSTRIGOUT1  @SYSTRIGOUT1
   trigpinB @SYSTRIGOUT2  @SYSTRIGOUT2


   PinGroups           Pins
   --------------------------------------------------
   pinGroup1      tmuA12    tmuTrig12
   groupTmuA      tmuA12DP  tmuA34DP
   groupTmuB      tmuB12DP  tmuB34DP
   groupTmuAB     groupTmuA groupTmuB
   groupTmu_A12_B12 tmuA12    tmuB12
   groupTmu_A34_B34 tmuA34DP  tmuB34DP
   groupTmu_B34_A34 tmuA34DP  tmuA34DP
   groupTmu_A12_B34 tmuA12    tmuB34
   groupTmu_B12_A34 tmuB12    tmuA34
   groupTmuTrig   tmuTrig12 tmuTrig34
   tmuTrig34_34   tmuTrig34 tmuTrig34
   groupDigSigs   P00 P01 P03 P04 P06 P07 P09 P10
   tmuDigPins     P00 P01 P02 P03 P04 P05 P06 P07 P08 P09 P10 P11
   DigTrigSigs    P02 P05 P08 P11
   MyPatternPins    P00 P01 P02 P03 P04 P05 P06 P07 P08 P09 P10 P11
   AllPins      MyPatternPins
   groupHVVI      hvviA12 hvviB12



   Pins used in Xseries:

   Pins        Unison Channels
   -------------------------------
   P00    32
   P01    33
   P02    34
   P03    35
   P04    36
   P05    37
   P06    38
   P07    39
   P08    40
   P09    41
   P10    42
   P11    43
   P15    47
   tmuA12   QTMU1_A   QTMU2_A
   tmuB12   QTMU1_B   QTMU2_B
   tmuTrig12  QTMU1_TRIG  QTMU2_TRIG
   tmuA34   QTMU3_A   QTMU4_A
   tmuB34   QTMU3_B   QTMU4_B
   tmuTrig34  QTMU3_TRIG  QTMU4_TRIG
   qfviA12  QFVI5   QFVI7
   qfviB12  QFVI6   QFVI8
   cbit1    CBIT51
   cbit2    CBIT52
   cbit4    CBIT54
   cbit6    CBIT56
   cbit51   CBIT35
   cbit52   CBIT36
   cbit60   CBIT62
   cbit61   CBIT63
   cbit62   CBIT64
   cbit63   CBIT65
   trigpin  @SYSTRIGOUT1  @SYSTRIGOUT3
   trigpinA @SYSTRIGOUT2  @SYSTRIGOUT4


   PinGroups           Pins
   -------------------------------
   grp_4_7K     pin10   pin11
   pinGroup1      tmuA12    tmuTrig12
   groupTmuA      tmuA12    tmuA34
   groupTmuB      tmuB12    tmuB34
   groupTmuAB     groupTmuA groupTmuB
   groupTmu_A12_B12 tmuA12    tmuB12
   groupTmu_A34_B34 tmuA34    tmuB34
   groupTmu_B34_A34 tmuA34    tmuA34
   groupTmu_A12_B34 tmuA12    tmuB34
   groupTmu_B12_A34 tmuB12    tmuA34
   groupTmuTrig   tmuTrig12 tmuTrig34
   tmuTrig34_34   tmuTrig34 tmuTrig34
   groupDigSigs   P00 P01 P03 P04
   tmuDigPins     P00 P01 P02 P03 P04 P05
   DigTrigSigs    P02 P05
   MyPatternPins    P00 P01 P02 P03 P04 P05 P15
   AllPins      MyPatternPins
   groupQfvi      qfviA12 qfviB12
   cbit_A12     cbit60 cbit51 cbit62 cbit52 cbit2
   cbit_B12     cbit61 cbit51 cbit1 cbit63 cbit52 cbit4 cbit6
   cbit_A12B12    cbit_A12 cbit_B12


   ================================================

   API's Tested:
     Connections
       TMU.Connect
       TMU.Disconnect
       TMU.GetConnectPath
       TMU.SetRange
       TMU.GetRangeMax
       TMU.GetRangeMin
       TMU.SetFilter
       TMU.GetFilterType
       TMU.GetFilterFrequency

     Levels
       TMU.SetVoh
       TMU.SetVol
       TMU.SetVohVol
       TMU.SetVtrig
       TMU.GetVoh
       TMU.GetVohHysteresis
       TMU.GetVol
       TMU.GetVolHysteresis
       TMU.GetVtrig
       TMU.GetVtrigHysteresis
       TMU.ReadCompareState
       TMU.TestCompareState

     Trigger Management
       TMU.SetTrigger
       TMU.GetTriggerType
       TMU.GetTriggerEdge
       TMU.GetTriggerSyncRef
       TMU.GetTriggerTimeDelay
       TMU.SetTriggerTimeDelay
       TMU.SetTriggerEventDelay
       TMU.GetTriggerEventDelay

     Measure
       TMU.SetInvalidMeasureValue
       TMU.GetInvalidMeasureValue
       TMU.GetMeasureSamples
       TMU.SetRiseTimeMeasure
       TMU.SetFallTimeMeasure
       TMU.SetPulseWidthMeasure
       TMU.SetDelayMeasure
       TMU.SetFrequencyMeasure
       TMU.SetPeriodMeasure
       TMU.SetDutyCycleMeasure
       TMU.SetDigitizeMeasure
       TMU.MeasureRiseTime
       TMU.MeasureFallTime
       TMU.MeasurePulseWidth
       TMU.MeasureDelay
       TMU.MeasureFrequency
       TMU.MeasurePeriod
       TMU.MeasureDutyCycle
       TMU.MeasureDigitize
       TMU.GetMeasurementType
       TMU.GetStartComparator
       TMU.GetStopComparator
       TMU.GetMeasureRefPins
       TMU.GetMeasureTriggerPin   - used in DMDx
       TMU.GetMeasureTriggerPins  - used in DMDx
       TMU.GetStartEdge
       TMU.GetStopEdge
       TMU.GetDigitizeMode
       TMU.Start
       TMU.Wait
       TMU.ReadStatus
       TMU.ReadMeasureSamples
       TMU.ReadMeasureAverage
       TMU.ReadMeasureStats

     Miscellaneous
       TMU.SetTimeout
       TMU.GetTimeout
       TMU.Initialize
       TMU.GetMuxMode
       TMU.GetConstraints


     Negative Tests SW only
       TMU.SetRange
       TMU.GetRangeMax
       TMU.GetRangeMin
       TMU.SetIoh
       TMU.SetIol
       TMU.SetIohIol
       TMU.GetIoh
       TMU.GetIol
       TMU.SetTrigger
       TMU.SetMeasureMode
       TMU.GetMeasureMode         - used in DMDx
       TMU.SetPrescaler
       TMU.GetPrescaler
       TMU.MeasureFrequencyByCount
       TMU.ReadPulseCount
       TMU.ReadGateTime
       TMU.ReadResolution
       TMU.GetTriggerMode

   Instructions: run tmuQtmpHUT.ut on tester
   There should be no error messages. All tests must pass.

================================================
2. tmuQtmpMuxHUT.ut
================================================
   Purpose: Test QTMPx Mux Mode on DMDx and Xseries
   Owner:   Artur Aslanyan
   Created: 04/14/2016

   Merged HUT for DMDx and Xseries testers.

   History DMDx:
   Date:        Name     Description of change
   ================================================
   04/08/2014  arhovsep Created by based on the X-Series test
   09/08/2014  lbabayan The HUT modified in accordance Osprey SA_SQA LoadBoard for DMDx tester
   10/05/2015  tmankuly Increased the tolerances in function SetFrequencyMeasure_Mux test. SPR159655
   11/16/2015  tmankuly The HUT modified in light of SPR 160080. The "SetDutyCycle_Mux" test was revised.
   01/05/2018 ayurtsev The test has been refactored

   Supported Tester Model: DMDx
   Required HW: One ATMPx in slot 5, one DPIN instriment in slot 15
   Simulator Supported: YES
   Load Board Name: Osprey SA_SQA LoadBoard -979-1574-00
   Associated Adapter Board(s): "lb_phx"


   History Xseries:
   Date:        Name     Description of change
   ================================================
   04/10/12   smardiya Created
   03/29/2013 smardiya Changed the order of API calls SetRange(), SetFilter() and Connect() (SPR 147487)
   07/02/2013 ksahakya The HUT modified to support X-series SQA UT Loadboard (SPR 148223)
   08/15/2014 smardiya Fixed bug described in the SPR 154314
   11/05/2014 smardiya The file XseriesTmuQtmpMuxHUT.una is modified to disable hardware multisite in _PatternSetup (SPR155670)
   01/05/2018 ayurtsev The test has been refactored

   Supported Tester: X-series
   Required HW: One QTMP in slot 5, one FX instriment in slot 15
   Simulator Supported: YES
   Required Load Board: SQA_UT_Loadboard p/n 974-1555-00
   Associated Adapter Board(s): "lb_xs"


   ================================================

   Instructions: run tmuQtmpMuxHUT.ut on tester
   There should be no error messages. All tests must pass.

