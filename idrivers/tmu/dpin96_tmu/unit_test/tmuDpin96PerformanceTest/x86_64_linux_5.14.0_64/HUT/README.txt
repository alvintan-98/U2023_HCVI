List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. tmuDpin96Performance.una  -  DPIN96 TMU test
   Purpose: 1.Perform measuruments that not covered in didgitalTmsHUT. 
            2.Measure DPIN96 TMU API's performance
   Owner:   Anatoly Yurtsev
   Created: 04/12/2018
   
   Date:         Name      Description of change
   ================================================
   04/08/2014  ayurtev     Created 
   
   
   Supported Tester Model: DMDx, DMD
   Required HW: one or more DPIN96 in any slots.
   Simulator Supported: YES
   Load Board Name:  NONE

   API's Tested:
     TMU.SetPulseWidthMeasure
     TMU.SetDelayMeasure     
     TMU.SetFrequencyMeasure
     TMU.SetPeriodMeasure
     TMU.MeasurePulseWidth   
     TMU.MeasureDelay        
     TMU.MeasureFrequency
     TMU.MeasurePeriod
     TMU.Start
     TMU.Wait
     TMU.MeasureFrequencyByCount
     TMU.ReadMeasureAverage
     TMU.ReadPulseCount
     TMU.ReadGateTime  
     TMU.ReadResolution
     TMU.ReadStatus

   ================================================
    
   Instructions: Run tmuDpin96PerformanceHUT.ut on tester.
                 The test supports standard datalog.   
  
   There should be no error messages. All tests must pass.
    
                 To collect performance data load tmuDpin96Performance.una from optool.
                 Enable performance data collection by setting TRUE value for "PerformanceTest" operator variable, then run test.
                 Notes: performance data collection is for engineering purpose only.   
   
   
       
   

