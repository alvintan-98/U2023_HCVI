
Benchmark UT's
--------------
1. vis72TmuBenchmark.ut

    Purpose: Test the performance of all TMU APIs on Diamondx PMVI for internal purposes
    Owner:   Kevin Wu
    Created: 12/27/2021
 
    History:
    Date:    Name     Description of change
    ================================================
    12/27/21 kwu      Created
 
    Supported Tester: Diamondx (can also be run on simulator)
    Required HW:      1 or 2 PMVIx instrument in any slot
 
    Supported Tester Models: DMDx, DxV
    Required Load Board: None
 
    API's Tested:
    TMU Connections
        TMU.GetConnectPath
        TMU.GetRangeMax
        TMU.GetRangeMin
    TMU Levels
        TMU.SetVohVol
        TMU.SetIoh
        TMU.SetIol
        TMU.SetIohIol
        TMU.GetVoh
        TMU.GetVohHysteresis
        TMU.GetVol
        TMU.GetVolHysteresis
        TMU.GetIoh
        TMU.GetIol
        TMU.ReadCompareState
        TMU.TestCompareState
        TMU.GetConstraints
    TMU Trigger Management
        TMU.SetTrigger
        TMU.GetTriggerType
        TMU.GetTriggerEdge
        TMU.GetTriggerSyncRef
        TMU.SetTriggerTimeDelay
        TMU.SetTriggerEventDelay
        TMU.GetTriggerTimeDelay
        TMU.GetTriggerEventDelay
        TMU.GetTriggerMode
    TMU Measure Setup
        TMU.SetInvalidMeasureValue
        TMU.SetMeasureMode
        TMU.GetInvalidMeasureValue
        TMU.GetMeasureSamples
        TMU.GetMeasureMode
        TMU.SetRiseTimeMeasure
        TMU.SetFallTimeMeasure
        TMU.SetPulseWidthMeasure
        TMU.SetDelayMeasure
        TMU.SetFrequencyMeasure
        TMU.SetPeriodMeasure
        TMU.SetDutyCycleMeasure
        TMU.SetDigitizeMeasure
        TMU.GetStartComparator
        TMU.GetStopComparator
        TMU.GetMeasureRefPins
        TMU.GetMeasureTriggerPins
        TMU.GetMeasureRefPin
        TMU.GetMeasureTriggerPin
        TMU.GetStartEdge
        TMU.GetStopEdge
        TMU.GetDigitizeMode
        TMU.SetTimeout
        TMU.GetTimeout
        TMU.Initialize
        TMU.GetMuxMode
    TMU Measure Statements
        TMU.MeasureRiseTime
        TMU.MeasureFallTime
        TMU.MeasurePulseWidth
        TMU.MeasureDelay
        TMU.MeasureFrequency
        TMU.MeasurePeriod
        TMU.MeasureDutyCycle
        TMU.MeasureDigitize
        TMU.GetMeasurementType
        TMU.Start
        TMU.Wait
        TMU.ReadStatus
        TMU.ReadMeasureSamples
        TMU.ReadMeasureAverage
    TMU Frequency Counter
        TMU.MeasureFrequencyByCount
        TMU.ReadPulseCount
        TMU.ReadGateTime
        TMU.ReadResolution

    Instructions: run vis72TmuBenchmark.ut on tester or simulator
        There should be no error messages. All tests must pass.
        The dataviewer will have comma separated data that can be exported into a CSV file for analysis
