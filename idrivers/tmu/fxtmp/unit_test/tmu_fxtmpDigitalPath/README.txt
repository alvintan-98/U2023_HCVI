
List each HUT and AUT in this directory separately in this file:

HUT's
-----
1. tmu_fxtmpDigitalPathHUT.ut
   Purpose: Test TMU APIs
   Owner:   Anatoly Yurstev
   Created: 06/26/2011

   History:
   Date:    Name     Description of change
   ================================================
   12/01/2014 ayurstev Created
   12/07/2017 ayurstev Removed incorrect test scenario and made prophylactic changes in patterns.   
   
   Supported Tester Model: ca-sqa-ex1, simulator
    Required HW: MX/EX tester with 2 cages; 
                     4 FX TMP boards, 2 per cage; 
   Load Board Name: Don't Care
   Associated Adapter Board: 

   API's Tested:
     TMU.SetRiseTimeMeasure
     TMU.SetFallTimeMeasure
     TMU.SetPulseWidthTimeMeasure
     TMU.SetDigitizeMeasure
     TMU.SetDutyCycleMeasure
     TMU.SetFrequencyMeasure
     TMU.SetPeriodMeasure
     TMU.SetDelayMeasure
     
     TMU.MeasureDelay
     TMU.MeasureDigitize
     TMU.MeasureDutyCycle
     TMU.MeasureFrequency
     TMU.MeasurePeriod
     TMU.MeasureRiseTime
     TMU.MeasureFallTime
     TMU.MeasurePulseWidth

     TMU.Initialize
     TMU.ReadMeasureAverage
     TMU.ReadMeasureSamples
     TMU.SetInvalidMeasureValue 
     TMU.SetTimeout
     TMU.SetTrigger
     TMU.SetTriggerEventDelay
     TMU.SetTriggerTimeDelay
     TMU.Start
     TMU.Wait     

     TMU.Connect
     TMU.Disconnect

Instructions: Execute tmu_fxtmpDigitalPathHUT.ut from command line.