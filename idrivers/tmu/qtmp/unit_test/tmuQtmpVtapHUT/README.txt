HUT's
-----
1. tmuQtmpVtapHUT.ut
   Purpose: Test TMU APIs on DxV
   Owner:   Artur Aslanyan, ported to DxV by Russ Poffenberger
   Created: 01/10/2017
   Note: Created for one-time verification of QTMP in DxV. NOT to be run as part of SQA. Archived in clearcase for posterity only.
   History:
   Date:    Name     Description of change
   ================================================
   01/10/2017 rpoffen  Ported from tmuQtmpHUT for one-time verification on DxV


   Supported Tester Model: DxV, Simulator
   Required HW: Digital pins [0..31]
                ATMPx pins   [1..4]
   Simulator Supported: YES
   Load Board Name: Special loadboard built one-time from Osprey SA_SQA LoadBoard -979-1574-00
   Associated Adapter Board: my_lb_vtap


   Pins used in DxV:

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
   Purpose: Test QTMPx Mux Mode on DxV
   Owner:   Artur Aslanyan, ported to DxV by Russ Poffenberger
   Created: 01/10/2017
   Note: Created for one-time verification of QTMP in DxV. NOT to be run as part of SQA. Archived in clearcase for posterity only.

   History:
   Date:        Name     Description of change
   ================================================
   01/10/2017  rpoffen  Ported from tmuQtmpHUT for DMDx

   Supported Tester Model: DxV
   Required HW: One ATMPx,
                Digital pins [0..11]
   Simulator Supported: NO
   Load Board Name:  Special loadboard built one-time from Osprey SA_SQA LoadBoard -979-1574-00
   Associated Adapter Board(s): using "my_lb_vtap"

   Pins used in DxV:

   Channels, pins, pin groups, and resistor values

   Pins         Unison Channels
   -------------------------------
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
   tmuCh    QTMU1_A_A
   trigpin  @SYSTRIGOUT1

   PinGroups    Pins
   -------------------------------
   groupDigSigs P00 P01 P03 P04 P06 P07 P09 P10
   MyPatternPins  P00 P01 P02 P03 P04 P05 P06 P07 P08 P09 P10 P11
   AllPins    MyPatternPins

   ================================================

   Instructions: run tmuQtmpMuxHUT.ut on tester
   There should be no error messages. All tests must pass.
