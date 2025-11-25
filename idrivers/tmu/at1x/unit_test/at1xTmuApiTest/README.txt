EUT's
-----
1. at1xTmuApiEUT.ut

   Purpose: Test all AT1x TMU APIs on DMDx-AT1x simulator, including defaults
   Owner:   Anatoly Yurtsev
   Created: 06/10/2017

   History:
   Date:       Name        Description of change
   ================================================
   07/28/2017  dnguyen     Created
   
   Supported Tester Model: DMDx AT1x Tmu simulator model
        Required HW: none
        Required Load Board Name: None
        Associated Adapter Board: lb2
        Simulation Supported: Yes.

   API's Tested:
     Connections:
        TMU.Connect
        TMU.Disconnect
        TMU.GetConnectPath
        TMU.GetPathDelay
     Trigger
        TMU.GetTriggerSyncRef
        TMU.GetTriggerType
        TMU.SetTrigger
     Measure Setup
        TMU.GetInvalidMeasureValue
        TMU.GetMeasureMode
        TMU.GetMeasureSamples
        TMU.GetStartComparator
        TMU.GetStartEdge
        TMU.GetStopComparator
        TMU.GetStopEdge
        TMU.SetInvalidMeasureValue
        TMU.SetupWaveformMeasure
      Measure Statements
        TMU.GetMeasureType
        TMU.ReadMeasureDelayAverage  
        TMU.ReadMeasureDelaySamples
        TMU.ReadMeasureDutyCycleAverage  
        TMU.ReadMeasureDutyCycleSamples
        TMU.ReadMeasureFallTimeAverage  
        TMU.ReadMeasureFallTimeSamples
        TMU.ReadMeasurePulseWidthAverage  
        TMU.ReadMeasurePulseWidthSamples
        TMU.ReadMeasureRiseTimeAverage  
        TMU.ReadMeasureRiseTimeSamples
        TMU.ReadMeasureWaveform
        TMU.ReadMeasureWaveformCount
        TMU.ReadStatus
        TMU.Start
     Miscellaneous
        TMU.GetContraints
        TMU.GetTimeout
        TMU.SetTimeout
        TMU.Initialize
        TMU.Wait
 
   Instructions: run at1xTmuApiEUT.ut on simulator
     There should be no error messages. All tests must pass.


