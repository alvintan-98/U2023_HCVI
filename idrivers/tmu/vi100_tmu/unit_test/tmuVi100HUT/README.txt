List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. tmuVi100HUT.ut

   Purpose: Test all TMU APIs on Diamondx VI100, including defaults
   Owner:   Jimmy Hsieh
   Created: 04/16/2021

   History:
   Date:      Name     Description of change
   ================================================
   04/16/2021 jhsieh    Created

   Supported Tester: Phoenix
   Supported Tester Models: Diamondx

   Required HW: SDU in slot 0, and 1 or 2 VI100 on any other slot.
   Required Load Board Name: None

   API's Tested:
     Levels
       TMU.SetVoh
       TMU.SetVol
       TMU.SetVohVol
       TMU.SetIoh
       TMU.SetIol
       TMU.SetIohIol
       TMU.GetVoh
       TMU.GetVol
       TMU.GetIoh
       TMU.GetIol
       TMU.ReadCompareState
       TMU.TestCompareState
     Trigger Management
       TMU.SetTrigger
       TMU.GetTriggerType
       TMU.GetTriggerSyncRef
       TMU.SetTriggerTimeDelay
       TMU.SetTriggerEventDelay
     Measure Setup
       TMU.SetInvalidMeasureValue
       TMU.SetMeasureMode
       TMU.GetMeasureSamples
       TMU.SetRiseTimeMeasure
       TMU.SetFallTimeMeasure
       TMU.SetPulseWidthMeasure
       TMU.SetDelayMeasure
       TMU.SetFrequencyMeasure
       TMU.SetPeriodMeasure
       TMU.SetDutyCycleMeasure
       TMU.SetDigitizeMeasure
     Measure Statements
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
       TMU.GetStartEdge
       TMU.GetStopEdge
       TMU.GetDigitizeMode
       TMU.Start
       TMU.Wait
       TMU.ReadStatus
       TMU.ReadMeasureSamples
       TMU.ReadMeasureAverage
     Frequency Counter
       TMU.MeasureFrequencyByCount
       TMU.ReadPulseCount
       TMU.ReadGateTime
       TMU.ReadResolution
     Miscellaneous
       TMU.SetTimeout
       TMU.GetTimeout
       TMU.Initialize

   Limitations:

   Notes: To optimize the SQA HUT testing time, properties that are not
     required to test on hardware are tested in the EUT (e.g. tmuVi100EUTLIB.cpp)

   Instructions: run tmuVi100HUT.ut on tester
     There should be no error messages. All tests must pass.

AUT's
-----
None
